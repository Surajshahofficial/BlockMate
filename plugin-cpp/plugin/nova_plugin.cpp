#include "nova_plugin.h"

#include "core/context_analyzer.h"
#include "core/question_detector.h"
#include "editor/editor_manager.h"
#include "ui/answer_panel.h"
#include "ui/history_panel.h"
#include "ui/settings_panel.h"

#include <cbstatusbar.h>
#include <configurationpanel.h>
#include <logmanager.h>
#include <manager.h>
#include <sdk_events.h>

#include <wx/menu.h>
#include <wx/msgdlg.h>
#include <wx/toolbar.h>

namespace
{
    PluginRegistrant<NovaPlugin> reg(_T("BlockMate"));

    const int idToolbarNova = wxNewId();
    const int idMenuOpen = wxNewId();
    const int idMenuAnalyze = wxNewId();
    const int idMenuAnswer = wxNewId();
    const int idMenuExplain = wxNewId();
    const int idMenuDebug = wxNewId();
    const int idMenuSettings = wxNewId();
    const int idMenuHistory = wxNewId();
    const int idPulseTimer = wxNewId();
}

BEGIN_EVENT_TABLE(NovaPlugin, cbPlugin)
    EVT_TOOL(idToolbarNova, NovaPlugin::OnToolbarClick)
    EVT_MENU(idMenuOpen, NovaPlugin::OnMenuOpenPanel)
    EVT_MENU(idMenuAnalyze, NovaPlugin::OnMenuAnalyzeSelection)
    EVT_MENU(idMenuAnswer, NovaPlugin::OnMenuShowAnswer)
    EVT_MENU(idMenuExplain, NovaPlugin::OnMenuExplainSelection)
    EVT_MENU(idMenuDebug, NovaPlugin::OnMenuDebugSelection)
    EVT_MENU(idMenuSettings, NovaPlugin::OnMenuSettings)
    EVT_MENU(idMenuHistory, NovaPlugin::OnMenuHistory)
    EVT_TIMER(idPulseTimer, NovaPlugin::OnPulseTimer)
END_EVENT_TABLE()

NovaPlugin::NovaPlugin()
    : m_pulseTimer(this, idPulseTimer)
{
    if (!Manager::LoadResource(_T("BlockMate.zip")))
    {
        NotifyMissingFile(_T("BlockMate.zip"));
    }
}

NovaPlugin::~NovaPlugin() = default;

void NovaPlugin::OnAttach()
{
    m_settings = nova::SettingsManager::Load();
    m_taskMgr = std::make_unique<nova::TaskManager>(this);
    m_taskMgr->UpdateSettings(m_settings);

    Bind(nova::wxEVT_NOVA_AI_COMPLETED, &NovaPlugin::OnAICompleted, this);

    nova::AnswerPanel::Callbacks cbs;
    cbs.onAsk = [this](const std::string& manualQ) { StartQuery(manualQ); };
    cbs.onCancel = [this]()
    {
        if (m_taskMgr) m_taskMgr->CancelCurrent();
        m_pulseTimer.Stop();
        m_statusMgr.SetStatus(nova::NovaStatus::Idle, "Cancelled");
        if (m_answerPanel) m_answerPanel->SetStatusState(nova::NovaStatus::Idle, "Cancelled");
    };
    cbs.onRegenerate = [this]()
    {
        if (!m_taskMgr || m_lastRequest.userQuestion.empty()) return;
        nova::AIRequest regen = m_lastRequest;
        regen.isRegeneration = true;
        m_statusMgr.SetStatus(nova::NovaStatus::Processing, "Regenerating...");
        m_pulseTimer.Start(450);
        if (m_answerPanel) m_answerPanel->SetStatusState(nova::NovaStatus::Processing, "Regenerating...");
        m_taskMgr->StartAIRequest(regen);
    };
    cbs.onExplainAnswer = [this]()
    {
        if (!m_answerPanel || m_answerPanel->GetLastAnswer().empty()) return;
        std::string prompt = "Explain the reasoning behind this previous answer step by step:\n\n" + m_answerPanel->GetLastAnswer();
        StartQuery(prompt, nova::TaskKind::ExplainCode, true);
    };
    cbs.onOpenSettings = [this]() { OpenSettingsDialog(); };
    cbs.onOpenHistory = [this]() { OpenHistoryDialog(); };
    cbs.onModelQuickSwitch = [this](nova::ProviderKind prov, const std::string& modelId)
    {
        m_settings.activeProvider = prov;
        if (prov == nova::ProviderKind::Ollama)
        {
            m_settings.processingMode = nova::ProcessingMode::Local;
            m_settings.localModelId = modelId;
        }
        else
        {
            m_settings.processingMode = nova::ProcessingMode::Cloud;
            m_settings.selectedModelId = modelId;
        }
        nova::SettingsManager::Save(m_settings);
        if (m_taskMgr) m_taskMgr->UpdateSettings(m_settings);
        if (m_answerPanel) m_answerPanel->UpdateModeBadge(m_settings);
    };

    m_answerPanel = new nova::AnswerPanel(Manager::Get()->GetAppWindow(), std::move(cbs));
    m_answerPanel->UpdateModeBadge(m_settings);
    m_answerPanel->SetStatusState(nova::NovaStatus::Idle, "");

    CodeBlocksDockEvent evt(cbEVT_ADD_DOCK_WINDOW);
    evt.name = _T("BlockMatePanel");
    evt.title = _T("BlockMate");
    evt.pWindow = m_answerPanel;
    evt.dockSide = CodeBlocksDockEvent::dsRight;
    evt.desiredSize.Set(380, 520);
    evt.floatingSize.Set(420, 560);
    evt.minimumSize.Set(260, 220);
    evt.shown = false;
    evt.hideable = true;
    Manager::Get()->ProcessEvent(evt);

    if (Manager::Get()->GetLogManager())
    {
        Manager::Get()->GetLogManager()->Log(_T("BlockMate: Attached successfully."));
    }
}

void NovaPlugin::OnRelease(bool appShutDown)
{
    m_pulseTimer.Stop();
    Unbind(nova::wxEVT_NOVA_AI_COMPLETED, &NovaPlugin::OnAICompleted, this);

    if (m_taskMgr)
    {
        m_taskMgr->CancelCurrent();
        m_taskMgr.reset();
    }

    m_statusMgr.Detach();

    if (!appShutDown && m_answerPanel)
    {
        CodeBlocksDockEvent evt(cbEVT_REMOVE_DOCK_WINDOW);
        evt.pWindow = m_answerPanel;
        Manager::Get()->ProcessEvent(evt);
        m_answerPanel->Destroy();
    }
    m_answerPanel = nullptr;
}

cbConfigurationPanel* NovaPlugin::GetConfigurationPanel(wxWindow* parent)
{
    return new nova::NovaSettingsPanel(parent, [this](const nova::NovaSettings& updated)
    {
        m_settings = updated;
        if (m_taskMgr) m_taskMgr->UpdateSettings(m_settings);
        if (m_answerPanel) m_answerPanel->UpdateModeBadge(m_settings);
    });
}

void NovaPlugin::BuildMenu(wxMenuBar* menuBar)
{
    if (!IsAttached() || !menuBar) return;

    int toolsIdx = menuBar->FindMenu(_("&Tools"));
    if (toolsIdx == wxNOT_FOUND) toolsIdx = menuBar->FindMenu(_T("Tools"));
    if (toolsIdx == wxNOT_FOUND) return;

    wxMenu* toolsMenu = menuBar->GetMenu(static_cast<size_t>(toolsIdx));
    auto* novaSub = new wxMenu();

    wxString scOpen = wxString::FromUTF8(m_settings.shortcutOpen.data(), m_settings.shortcutOpen.size());
    wxString scAnalyze = wxString::FromUTF8(m_settings.shortcutAnalyze.data(), m_settings.shortcutAnalyze.size());
    wxString scAnswer = wxString::FromUTF8(m_settings.shortcutAnswer.data(), m_settings.shortcutAnswer.size());

    novaSub->Append(idMenuOpen, _T("Open BlockMate Panel\t") + scOpen);
    novaSub->Append(idMenuAnalyze, _T("Analyze Selection / Marker\t") + scAnalyze);
    novaSub->Append(idMenuAnswer, _T("Show Answer Panel\t") + scAnswer);
    novaSub->AppendSeparator();
    novaSub->Append(idMenuHistory, _T("AI History..."));
    novaSub->Append(idMenuSettings, _T("BlockMate Settings..."));

    toolsMenu->AppendSeparator();
    toolsMenu->AppendSubMenu(novaSub, _T("BlockMate"));
}

void NovaPlugin::BuildModuleMenu(const ModuleType type, wxMenu* menu, const FileTreeData* /*data*/)
{
    if (!IsAttached() || !menu) return;
    if (type != mtEditorManager) return;

    menu->AppendSeparator();
    menu->Append(idMenuAnalyze, _T("BlockMate: Analyze Selection / Marker"));
    menu->Append(idMenuExplain, _T("BlockMate: Explain Selected Code"));
    menu->Append(idMenuDebug, _T("BlockMate: Debug / Find Errors"));
}

bool NovaPlugin::BuildToolBar(wxToolBar* toolBar)
{
    if (!IsAttached() || !toolBar) return false;

    toolBar->AddTool(
        idToolbarNova,
        _T("BlockMate"),
        nova::StatusManager::MakeIndicatorBitmap(m_statusMgr.GetStatus(), false, 16),
        _T("BlockMate AI Assistant"));
    toolBar->Realize();
    m_statusMgr.AttachToolbar(toolBar, idToolbarNova);
    return true;
}

#if wxUSE_STATUSBAR
void NovaPlugin::CreateStatusField(cbStatusBar* statusBar)
{
    if (!IsAttached() || !statusBar) return;
    statusBar->AddField(this, 125);
    m_statusMgr.AttachStatusBar(statusBar, this);
}
#endif

void NovaPlugin::ShowAnswerPanel(bool show)
{
    if (!m_answerPanel) return;
    CodeBlocksDockEvent evt(show ? cbEVT_SHOW_DOCK_WINDOW : cbEVT_HIDE_DOCK_WINDOW);
    evt.pWindow = m_answerPanel;
    Manager::Get()->ProcessEvent(evt);
}

void NovaPlugin::StartQuery(const std::string& manualQuestion, nova::TaskKind forcedTask, bool forceTask)
{
    if (!m_taskMgr) return;

    nova::EditorSnapshot snap = nova::EditorIntegration::CaptureSnapshot(25);
    nova::DetectedQuery dq = nova::QuestionDetector::Detect(
        manualQuestion,
        snap.selectedText,
        snap.currentLine,
        snap.surroundingCode,
        m_settings.autoDetectMarkers);

    if (!dq.hasQuery)
    {
        ShowAnswerPanel(true);
        if (m_answerPanel)
        {
            m_answerPanel->SetStatusState(nova::NovaStatus::Idle, "Select code, write a // NOVA: comment, or type a question.");
        }
        return;
    }

    nova::TaskKind task = forceTask ? forcedTask : dq.taskKind;
    nova::AIRequest req = nova::ContextAnalyzer::BuildRequest(
        dq.questionText,
        dq.codeSnippet,
        snap.surroundingCode,
        snap.fileName,
        task,
        m_settings);

    m_lastRequest = req;
    m_lastQuestionPreview = dq.questionText;

    if (m_answerPanel)
    {
        m_answerPanel->SetQuestionPreview(dq.questionText, req.language, task);
        m_answerPanel->SetStatusState(nova::NovaStatus::Processing, "Contacting " + nova::ProviderKindToString(req.provider) + "...");
    }
    m_statusMgr.SetStatus(nova::NovaStatus::Processing, "Analyzing...");
    m_pulseTimer.Start(450);

    ShowAnswerPanel(true);
    m_taskMgr->StartAIRequest(req);
}

void NovaPlugin::OpenSettingsDialog()
{
    cbConfigurationDialog dlg(Manager::Get()->GetAppWindow(), wxID_ANY, _T("BlockMate — Settings & Model Manager"));
    auto* panel = GetConfigurationPanel(&dlg);
    dlg.AttachConfigurationPanel(panel);
    dlg.SetSize(760, 560);
    dlg.CentreOnParent();
    dlg.ShowModal();
}

void NovaPlugin::OpenHistoryDialog()
{
    nova::HistoryDialog dlg(Manager::Get()->GetAppWindow(), m_historyMgr, [this](const nova::HistoryEntry& entry)
    {
        ShowAnswerPanel(true);
        if (m_answerPanel)
        {
            m_answerPanel->SetQuestionPreview(entry.questionPreview, entry.language, nova::TaskKind::GeneralQuestion);
            nova::AIResponse r;
            r.success = entry.success;
            r.text = entry.answer;
            r.providerName = entry.providerName;
            r.modelUsed = entry.modelId;
            m_answerPanel->DisplayResponse(r);
        }
    });
    dlg.ShowModal();
}

void NovaPlugin::OnToolbarClick(wxCommandEvent& /*evt*/)
{
    nova::NovaStatus st = m_statusMgr.GetStatus();
    if (st == nova::NovaStatus::Ready || st == nova::NovaStatus::Error || st == nova::NovaStatus::Processing)
    {
        ShowAnswerPanel(true);
        return;
    }

    // In Idle: if editor has selection or // NOVA: marker, analyze immediately; else open panel
    nova::EditorSnapshot snap = nova::EditorIntegration::CaptureSnapshot(25);
    nova::DetectedQuery dq = nova::QuestionDetector::Detect("", snap.selectedText, snap.currentLine, snap.surroundingCode, m_settings.autoDetectMarkers);
    if (dq.hasQuery)
    {
        StartQuery("");
    }
    else
    {
        ShowAnswerPanel(true);
    }
}

void NovaPlugin::OnMenuOpenPanel(wxCommandEvent& /*evt*/)
{
    ShowAnswerPanel(true);
}

void NovaPlugin::OnMenuAnalyzeSelection(wxCommandEvent& /*evt*/)
{
    StartQuery("");
}

void NovaPlugin::OnMenuShowAnswer(wxCommandEvent& /*evt*/)
{
    ShowAnswerPanel(true);
}

void NovaPlugin::OnMenuExplainSelection(wxCommandEvent& /*evt*/)
{
    StartQuery("Explain what this code does, step by step.", nova::TaskKind::ExplainCode, true);
}

void NovaPlugin::OnMenuDebugSelection(wxCommandEvent& /*evt*/)
{
    StartQuery("Debug this code: identify syntax, logical, or memory errors and provide a corrected version.", nova::TaskKind::DebugCode, true);
}

void NovaPlugin::OnMenuSettings(wxCommandEvent& /*evt*/)
{
    OpenSettingsDialog();
}

void NovaPlugin::OnMenuHistory(wxCommandEvent& /*evt*/)
{
    OpenHistoryDialog();
}

void NovaPlugin::OnAICompleted(wxCommandEvent& /*evt*/)
{
    m_pulseTimer.Stop();
    if (!m_taskMgr) return;

    nova::AIResponse resp = m_taskMgr->TakeLastAIResponse();
    if (resp.cancelled)
    {
        m_statusMgr.SetStatus(nova::NovaStatus::Idle, "Cancelled");
        if (m_answerPanel) m_answerPanel->SetStatusState(nova::NovaStatus::Idle, "Cancelled");
        return;
    }

    if (resp.success)
    {
        m_statusMgr.SetStatus(nova::NovaStatus::Ready, resp.providerName + " (" + resp.modelUsed + ")");
        if (m_answerPanel)
        {
            m_answerPanel->DisplayResponse(resp);
        }
        if (m_settings.enableHistory)
        {
            nova::HistoryEntry entry;
            entry.questionPreview = m_lastQuestionPreview.size() > 80
                ? m_lastQuestionPreview.substr(0, 77) + "..."
                : m_lastQuestionPreview;
            entry.fullPrompt = m_lastRequest.userQuestion;
            entry.answer = resp.text;
            entry.providerName = resp.providerName;
            entry.modelId = resp.modelUsed;
            entry.language = m_lastRequest.language;
            entry.success = true;
            m_historyMgr.AddEntry(std::move(entry));
        }
    }
    else
    {
        m_statusMgr.SetStatus(nova::NovaStatus::Error, resp.errorMessage);
        if (m_answerPanel)
        {
            m_answerPanel->DisplayError(resp.errorMessage);
        }
    }
}

void NovaPlugin::OnPulseTimer(wxTimerEvent& /*evt*/)
{
    m_statusMgr.TogglePulse();
}
