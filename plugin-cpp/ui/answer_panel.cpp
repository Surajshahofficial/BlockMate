#include "answer_panel.h"

#include "core/ai_engine.h"
#include "core/response_parser.h"
#include "editor/editor_manager.h"

#include <cctype>
#include <set>
#include <sstream>
#include <wx/button.h>
#include <wx/choice.h>
#include <wx/clipbrd.h>
#include <wx/dataobj.h>
#include <wx/msgdlg.h>
#include <wx/sizer.h>
#include <wx/statline.h>
#include <wx/stattext.h>
#include <wx/textctrl.h>
#include <wx/wrapsizer.h>

namespace nova
{
namespace
{

wxString ToWx(const std::string& s)
{
    return wxString::FromUTF8(s.data(), s.size());
}

std::string FromWx(const wxString& w)
{
    wxCharBuffer buf = w.ToUTF8();
    return buf.data() ? std::string(buf.data()) : std::string();
}

const std::set<std::string>& CppKeywords()
{
    static const std::set<std::string> kw = {
        "alignas", "alignof", "auto", "bool", "break", "case", "catch", "char",
        "class", "const", "constexpr", "continue", "default", "delete", "do",
        "double", "else", "enum", "explicit", "extern", "false", "float", "for",
        "friend", "goto", "if", "inline", "int", "long", "namespace", "new",
        "noexcept", "nullptr", "operator", "override", "private", "protected",
        "public", "return", "short", "signed", "sizeof", "static", "static_cast",
        "struct", "switch", "template", "this", "throw", "true", "try", "typedef",
        "typename", "union", "unsigned", "using", "virtual", "void", "volatile",
        "while", "size_t", "uint32_t", "int64_t", "std", "string", "vector"
    };
    return kw;
}

} // namespace

AnswerPanel::AnswerPanel(wxWindow* parent, Callbacks callbacks)
    : wxPanel(parent, wxID_ANY), m_cb(std::move(callbacks))
{
    auto* rootSizer = new wxBoxSizer(wxVERTICAL);

    // Top bar: Mode/Provider/Model + Settings/History
    auto* topRow = new wxBoxSizer(wxHORIZONTAL);
    m_modeBadge = new wxStaticText(this, wxID_ANY, _T("BlockMate | Ready"));
    wxFont badgeFont = m_modeBadge->GetFont();
    badgeFont.MakeBold();
    m_modeBadge->SetFont(badgeFont);
    topRow->Add(m_modeBadge, 1, wxALIGN_CENTER_VERTICAL | wxRIGHT, 6);

    m_btnHistory = new wxButton(this, wxID_ANY, _T("History"), wxDefaultPosition, wxSize(-1, 24));
    m_btnSettings = new wxButton(this, wxID_ANY, _T("Settings"), wxDefaultPosition, wxSize(-1, 24));
    topRow->Add(m_btnHistory, 0, wxRIGHT, 4);
    topRow->Add(m_btnSettings, 0);
    rootSizer->Add(topRow, 0, wxEXPAND | wxALL, 6);

    // Status row
    m_statusLabel = new wxStaticText(this, wxID_ANY, _T("Status: Idle"));
    m_statusLabel->SetForegroundColour(wxColour(90, 95, 105));
    rootSizer->Add(m_statusLabel, 0, wxEXPAND | wxLEFT | wxRIGHT | wxBOTTOM, 4);

    // Quick Model Switcher row
    auto* modelRow = new wxBoxSizer(wxHORIZONTAL);
    modelRow->Add(new wxStaticText(this, wxID_ANY, _T("Model:")), 0, wxALIGN_CENTER_VERTICAL | wxRIGHT, 6);
    m_modelChoice = new wxChoice(this, wxID_ANY);
    m_quickModels = AIEngine::GetVerifiedModelCatalogue();
    for (const auto& m : m_quickModels)
    {
        m_modelChoice->Append(ToWx(m.providerLabel + " — " + m.name));
    }
    modelRow->Add(m_modelChoice, 1, wxEXPAND);
    rootSizer->Add(modelRow, 0, wxEXPAND | wxLEFT | wxRIGHT | wxBOTTOM, 6);

    // Input row
    auto* inputRow = new wxBoxSizer(wxHORIZONTAL);
    m_inputBox = new wxTextCtrl(this, wxID_ANY, wxEmptyString, wxDefaultPosition, wxDefaultSize, wxTE_PROCESS_ENTER);
    m_inputBox->SetHint(_T("Ask a question or leave empty to analyze selection / // BLOCKMATE: marker..."));
    m_btnAsk = new wxButton(this, wxID_ANY, _T("Ask"), wxDefaultPosition, wxSize(64, -1));
    m_btnCancel = new wxButton(this, wxID_ANY, _T("Cancel"), wxDefaultPosition, wxSize(64, -1));
    m_btnCancel->Enable(false);

    inputRow->Add(m_inputBox, 1, wxEXPAND | wxRIGHT, 4);
    inputRow->Add(m_btnAsk, 0, wxRIGHT, 4);
    inputRow->Add(m_btnCancel, 0);
    rootSizer->Add(inputRow, 0, wxEXPAND | wxLEFT | wxRIGHT | wxBOTTOM, 6);

    // Question preview
    m_questionPreview = new wxStaticText(this, wxID_ANY, _T("Question: (none)"));
    m_questionPreview->SetForegroundColour(wxColour(65, 70, 80));
    rootSizer->Add(m_questionPreview, 0, wxEXPAND | wxLEFT | wxRIGHT | wxBOTTOM, 4);

    rootSizer->Add(new wxStaticLine(this), 0, wxEXPAND | wxLEFT | wxRIGHT, 6);

    // Answer output (editable rich text2 so user can cut, copy, trim, or edit before inserting)
    m_answerView = new wxTextCtrl(
        this,
        wxID_ANY,
        wxEmptyString,
        wxDefaultPosition,
        wxDefaultSize,
        wxTE_MULTILINE | wxTE_RICH2 | wxTE_WORDWRAP);
    m_answerView->SetBackgroundColour(wxColour(250, 251, 252));
    rootSizer->Add(m_answerView, 1, wxEXPAND | wxALL, 6);

    // Action bar
    auto* actionRow = new wxWrapSizer(wxHORIZONTAL);
    m_btnInsert = new wxButton(this, wxID_ANY, _T("Insert at Cursor"));
    m_btnReplace = new wxButton(this, wxID_ANY, _T("Replace Selection"));
    m_btnCopyCode = new wxButton(this, wxID_ANY, _T("Copy Code"));
    m_btnCopyAnswer = new wxButton(this, wxID_ANY, _T("Copy All"));
    m_btnRegenerate = new wxButton(this, wxID_ANY, _T("Regenerate"));
    m_btnExplain = new wxButton(this, wxID_ANY, _T("Explain Answer"));
    m_btnClear = new wxButton(this, wxID_ANY, _T("Clear"));

    actionRow->Add(m_btnInsert, 0, wxRIGHT | wxBOTTOM, 4);
    actionRow->Add(m_btnReplace, 0, wxRIGHT | wxBOTTOM, 4);
    actionRow->Add(m_btnCopyCode, 0, wxRIGHT | wxBOTTOM, 4);
    actionRow->Add(m_btnCopyAnswer, 0, wxRIGHT | wxBOTTOM, 4);
    actionRow->Add(m_btnRegenerate, 0, wxRIGHT | wxBOTTOM, 4);
    actionRow->Add(m_btnExplain, 0, wxRIGHT | wxBOTTOM, 4);
    actionRow->Add(m_btnClear, 0, wxBOTTOM, 4);
    rootSizer->Add(actionRow, 0, wxEXPAND | wxLEFT | wxRIGHT | wxBOTTOM, 6);

    SetSizer(rootSizer);

    // Bind events
    m_btnAsk->Bind(wxEVT_BUTTON, &AnswerPanel::OnAskClicked, this);
    m_inputBox->Bind(wxEVT_TEXT_ENTER, &AnswerPanel::OnAskClicked, this);
    m_btnCancel->Bind(wxEVT_BUTTON, &AnswerPanel::OnCancel, this);
    m_btnCopyAnswer->Bind(wxEVT_BUTTON, &AnswerPanel::OnCopyAnswer, this);
    m_btnCopyCode->Bind(wxEVT_BUTTON, &AnswerPanel::OnCopyCode, this);
    m_btnInsert->Bind(wxEVT_BUTTON, &AnswerPanel::OnInsertCursor, this);
    m_btnReplace->Bind(wxEVT_BUTTON, &AnswerPanel::OnReplaceSelection, this);
    m_btnRegenerate->Bind(wxEVT_BUTTON, &AnswerPanel::OnRegenerate, this);
    m_btnExplain->Bind(wxEVT_BUTTON, &AnswerPanel::OnExplainAnswer, this);
    m_btnClear->Bind(wxEVT_BUTTON, &AnswerPanel::OnClear, this);
    m_btnSettings->Bind(wxEVT_BUTTON, &AnswerPanel::OnSettings, this);
    m_btnHistory->Bind(wxEVT_BUTTON, &AnswerPanel::OnHistory, this);
    m_modelChoice->Bind(wxEVT_CHOICE, &AnswerPanel::OnModelChoiceChanged, this);
    RefreshQuickModelLabels();
}

void AnswerPanel::RefreshQuickModelLabels()
{
    int prevSel = m_modelChoice->GetSelection();
    m_modelChoice->Clear();
    for (const auto& m : m_quickModels)
    {
        bool ready = (m.provider == ProviderKind::Ollama) || SettingsManager::HasApiToken(m.provider);
        std::string prefix = ready ? "[Ready] " : "[No Key] ";
        m_modelChoice->Append(ToWx(prefix + m.providerLabel + " — " + m.name));
    }
    if (prevSel != wxNOT_FOUND && prevSel < static_cast<int>(m_quickModels.size()))
    {
        m_modelChoice->SetSelection(prevSel);
    }
}

void AnswerPanel::UpdateModeBadge(const NovaSettings& settings)
{
    RefreshQuickModelLabels();
    std::string mode = ProcessingModeToString(settings.processingMode);
    std::string prov = (settings.processingMode == ProcessingMode::Local)
        ? "Ollama (Local)"
        : ProviderKindToString(settings.activeProvider);
    std::string model = (settings.processingMode == ProcessingMode::Local || settings.activeProvider == ProviderKind::Ollama)
        ? settings.localModelId
        : settings.selectedModelId;
    m_modeBadge->SetLabel(ToWx(mode + " · " + prov + " · " + model));

    for (size_t i = 0; i < m_quickModels.size(); ++i)
    {
        if (m_quickModels[i].id == model &&
            (m_quickModels[i].provider == settings.activeProvider ||
             (settings.processingMode == ProcessingMode::Local && m_quickModels[i].provider == ProviderKind::Ollama)))
        {
            m_modelChoice->SetSelection(static_cast<int>(i));
            break;
        }
    }
    Layout();
}

void AnswerPanel::SetStatusState(NovaStatus status, const std::string& statusDetail)
{
    bool busy = (status == NovaStatus::Processing);
    m_btnAsk->Enable(!busy);
    m_btnCancel->Enable(busy);
    m_btnRegenerate->Enable(!busy && !m_lastAnswer.empty());
    m_btnExplain->Enable(!busy && !m_lastAnswer.empty());

    wxString text;
    wxColour col(90, 95, 105);
    switch (status)
    {
        case NovaStatus::Idle:
            text = _T("Status: Idle");
            break;
        case NovaStatus::Processing:
            text = _T("Status: Processing...");
            col = wxColour(190, 45, 45);
            break;
        case NovaStatus::Ready:
            text = _T("Status: Ready");
            col = wxColour(34, 134, 58);
            break;
        case NovaStatus::Error:
            text = _T("Status: Error");
            col = wxColour(180, 110, 15);
            break;
    }
    if (!statusDetail.empty())
    {
        text += _T(" — ") + ToWx(statusDetail);
    }
    m_statusLabel->SetForegroundColour(col);
    m_statusLabel->SetLabel(text);
    Layout();
}

void AnswerPanel::SetQuestionPreview(const std::string& question, const std::string& language, TaskKind task)
{
    std::string q = question;
    if (q.size() > 140) q = q.substr(0, 137) + "...";
    std::string full = "[" + language + " | " + TaskKindToString(task) + "] " + q;
    m_questionPreview->SetLabel(ToWx(full));
    m_questionPreview->Wrap(std::max(260, GetClientSize().GetWidth() - 16));
    Layout();
}

void AnswerPanel::DisplayResponse(const AIResponse& resp)
{
    m_lastAnswer = resp.text;
    std::ostringstream meta;
    meta << resp.providerName << " (" << resp.modelUsed << ") · " << resp.latencyMs << " ms";
    if (!resp.usageSummary.empty())
    {
        meta << " · " << resp.usageSummary;
    }
    SetStatusState(NovaStatus::Ready, meta.str());
    RenderFormattedAnswer(resp.text);
}

void AnswerPanel::DisplayError(const std::string& errorText)
{
    SetStatusState(NovaStatus::Error, errorText);
    m_answerView->Clear();
    m_answerView->SetDefaultStyle(wxTextAttr(wxColour(160, 40, 40)));
    m_answerView->AppendText(_T("Error:\n") + ToWx(errorText) + _T("\n"));
}

void AnswerPanel::ClearInput()
{
    m_inputBox->Clear();
}

void AnswerPanel::RenderFormattedAnswer(const std::string& markdownText)
{
    m_answerView->Freeze();
    m_answerView->Clear();

    wxFont proseFont = GetFont();
    wxTextAttr proseStyle(wxColour(30, 34, 42), wxNullColour, proseFont);

    auto segments = ResponseParser::Parse(markdownText);
    for (const auto& seg : segments)
    {
        if (!seg.isCode)
        {
            m_answerView->SetDefaultStyle(proseStyle);
            m_answerView->AppendText(ToWx(seg.content + "\n\n"));
        }
        else
        {
            wxFont headerFont(9, wxFONTFAMILY_MODERN, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_BOLD);
            m_answerView->SetDefaultStyle(wxTextAttr(wxColour(90, 100, 115), wxColour(238, 241, 245), headerFont));
            std::string label = seg.language.empty() ? "code" : seg.language;
            m_answerView->AppendText(ToWx("[ " + label + " ]\n"));
            AppendCppHighlighted(seg.content);
            m_answerView->SetDefaultStyle(proseStyle);
            m_answerView->AppendText(_T("\n"));
        }
    }

    m_answerView->ShowPosition(0);
    m_answerView->DiscardEdits();
    m_answerView->Thaw();
}

void AnswerPanel::AppendCppHighlighted(const std::string& code)
{
    wxFont mono(9, wxFONTFAMILY_TELETYPE, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_NORMAL);
    wxColour bg(242, 244, 248);
    wxTextAttr normalAttr(wxColour(36, 41, 47), bg, mono);
    wxTextAttr kwAttr(wxColour(175, 45, 95), bg, mono);
    wxTextAttr commentAttr(wxColour(106, 115, 125), bg, mono);
    wxTextAttr strAttr(wxColour(10, 110, 60), bg, mono);
    wxTextAttr prepAttr(wxColour(130, 80, 223), bg, mono);

    std::istringstream iss(code);
    std::string line;
    const auto& kws = CppKeywords();

    while (std::getline(iss, line))
    {
        size_t i = 0;
        // Preprocessor line
        size_t firstNonWs = 0;
        while (firstNonWs < line.size() && std::isspace(static_cast<unsigned char>(line[firstNonWs]))) ++firstNonWs;
        if (firstNonWs < line.size() && line[firstNonWs] == '#')
        {
            m_answerView->SetDefaultStyle(prepAttr);
            m_answerView->AppendText(ToWx(line + "\n"));
            continue;
        }

        while (i < line.size())
        {
            if (i + 1 < line.size() && line[i] == '/' && line[i + 1] == '/')
            {
                m_answerView->SetDefaultStyle(commentAttr);
                m_answerView->AppendText(ToWx(line.substr(i)));
                break;
            }
            if (line[i] == '"' || line[i] == '\'')
            {
                char q = line[i];
                size_t j = i + 1;
                while (j < line.size())
                {
                    if (line[j] == '\\' && j + 1 < line.size()) { j += 2; continue; }
                    if (line[j] == q) { ++j; break; }
                    ++j;
                }
                m_answerView->SetDefaultStyle(strAttr);
                m_answerView->AppendText(ToWx(line.substr(i, j - i)));
                i = j;
                continue;
            }
            if (std::isalpha(static_cast<unsigned char>(line[i])) || line[i] == '_')
            {
                size_t j = i + 1;
                while (j < line.size() && (std::isalnum(static_cast<unsigned char>(line[j])) || line[j] == '_')) ++j;
                std::string word = line.substr(i, j - i);
                m_answerView->SetDefaultStyle(kws.count(word) ? kwAttr : normalAttr);
                m_answerView->AppendText(ToWx(word));
                i = j;
                continue;
            }
            size_t j = i + 1;
            while (j < line.size() &&
                   !std::isalpha(static_cast<unsigned char>(line[j])) &&
                   line[j] != '_' && line[j] != '"' && line[j] != '\'' &&
                   !(j + 1 < line.size() && line[j] == '/' && line[j + 1] == '/'))
            {
                ++j;
            }
            m_answerView->SetDefaultStyle(normalAttr);
            m_answerView->AppendText(ToWx(line.substr(i, j - i)));
            i = j;
        }
        m_answerView->SetDefaultStyle(normalAttr);
        m_answerView->AppendText(_T("\n"));
    }
}

void AnswerPanel::OnAskClicked(wxCommandEvent& /*evt*/)
{
    if (m_cb.onAsk)
    {
        m_cb.onAsk(FromWx(m_inputBox->GetValue()));
    }
}

void AnswerPanel::OnCancel(wxCommandEvent& /*evt*/)
{
    if (m_cb.onCancel) m_cb.onCancel();
}

void AnswerPanel::OnCopyAnswer(wxCommandEvent& /*evt*/)
{
    std::string current = FromWx(m_answerView->GetValue());
    if (current.empty()) return;
    if (wxTheClipboard->Open())
    {
        wxTheClipboard->SetData(new wxTextDataObject(ToWx(current)));
        wxTheClipboard->Close();
        SetStatusState(NovaStatus::Ready, "Answer copied to clipboard.");
    }
}

void AnswerPanel::OnCopyCode(wxCommandEvent& /*evt*/)
{
    std::string current = FromWx(m_answerView->GetValue());
    if (current.empty()) return;
    std::string code = ResponseParser::ExtractInsertableCode(m_lastAnswer.empty() ? current : m_lastAnswer);
    if (wxTheClipboard->Open())
    {
        wxTheClipboard->SetData(new wxTextDataObject(ToWx(code)));
        wxTheClipboard->Close();
        SetStatusState(NovaStatus::Ready, "Code copied to clipboard.");
    }
}

void AnswerPanel::OnInsertCursor(wxCommandEvent& /*evt*/)
{
    std::string current = FromWx(m_answerView->GetValue());
    if (current.empty()) return;
    // If user edited the text box directly, prefer their edited text if it differs from raw render; otherwise extract clean code
    std::string code = m_answerView->IsModified()
        ? current
        : ResponseParser::ExtractInsertableCode(m_lastAnswer.empty() ? current : m_lastAnswer);
    std::string err;
    if (!EditorIntegration::InsertAtCursor(code, err))
    {
        wxMessageBox(ToWx(err), _T("BlockMate — Insert at Cursor"), wxOK | wxICON_WARNING, this);
        return;
    }
    SetStatusState(NovaStatus::Ready, "Inserted into editor at cursor (Ctrl+Z to undo).");
}

void AnswerPanel::OnReplaceSelection(wxCommandEvent& /*evt*/)
{
    std::string current = FromWx(m_answerView->GetValue());
    if (current.empty()) return;
    EditorSnapshot snap = EditorIntegration::CaptureSnapshot(0);
    if (!snap.hasEditor || !snap.hasSelection)
    {
        wxMessageBox(_T("Select text in the active editor first before replacing."), _T("BlockMate — Replace Selection"), wxOK | wxICON_INFORMATION, this);
        return;
    }

    std::string code = m_answerView->IsModified()
        ? current
        : ResponseParser::ExtractInsertableCode(m_lastAnswer.empty() ? current : m_lastAnswer);
    std::string preview = code.size() > 350 ? code.substr(0, 347) + "..." : code;
    wxString msg = _T("Replace the selected code in the active editor with:\n\n") + ToWx(preview);
    if (wxMessageBox(msg, _T("BlockMate — Confirm Replacement"), wxYES_NO | wxICON_QUESTION, this) != wxYES)
    {
        return;
    }

    std::string err;
    if (!EditorIntegration::ReplaceSelection(code, err))
    {
        wxMessageBox(ToWx(err), _T("BlockMate — Replace Selection"), wxOK | wxICON_WARNING, this);
        return;
    }
    SetStatusState(NovaStatus::Ready, "Selection replaced (Ctrl+Z to undo).");
}

void AnswerPanel::OnClear(wxCommandEvent& /*evt*/)
{
    m_lastAnswer.clear();
    m_answerView->Clear();
    m_inputBox->Clear();
    m_questionPreview->SetLabel(_T("Question: (none)"));
    SetStatusState(NovaStatus::Idle, "");
}

void AnswerPanel::OnRegenerate(wxCommandEvent& /*evt*/)
{
    if (m_cb.onRegenerate) m_cb.onRegenerate();
}

void AnswerPanel::OnExplainAnswer(wxCommandEvent& /*evt*/)
{
    if (m_cb.onExplainAnswer) m_cb.onExplainAnswer();
}

void AnswerPanel::OnSettings(wxCommandEvent& /*evt*/)
{
    if (m_cb.onOpenSettings) m_cb.onOpenSettings();
}

void AnswerPanel::OnHistory(wxCommandEvent& /*evt*/)
{
    if (m_cb.onOpenHistory) m_cb.onOpenHistory();
}

void AnswerPanel::OnModelChoiceChanged(wxCommandEvent& /*evt*/)
{
    int sel = m_modelChoice->GetSelection();
    if (sel < 0 || static_cast<size_t>(sel) >= m_quickModels.size()) return;
    const auto& chosen = m_quickModels[static_cast<size_t>(sel)];
    if (m_cb.onModelQuickSwitch)
    {
        m_cb.onModelQuickSwitch(chosen.provider, chosen.id);
    }
}

} // namespace nova
