#include "history_panel.h"

#include <wx/button.h>
#include <wx/listbox.h>
#include <wx/msgdlg.h>
#include <wx/sizer.h>
#include <wx/textctrl.h>

namespace nova
{
namespace
{

wxString ToWx(const std::string& s)
{
    return wxString::FromUTF8(s.data(), s.size());
}

} // namespace

HistoryDialog::HistoryDialog(
    wxWindow* parent,
    HistoryManager& historyMgr,
    std::function<void(const HistoryEntry&)> onLoadEntry)
    : wxDialog(parent, wxID_ANY, _T("BlockMate — History"), wxDefaultPosition, wxSize(680, 440), wxDEFAULT_DIALOG_STYLE | wxRESIZE_BORDER),
      m_historyMgr(historyMgr),
      m_onLoad(std::move(onLoadEntry))
{
    auto* root = new wxBoxSizer(wxVERTICAL);
    auto* split = new wxBoxSizer(wxHORIZONTAL);

    m_list = new wxListBox(this, wxID_ANY, wxDefaultPosition, wxSize(240, -1));
    m_preview = new wxTextCtrl(this, wxID_ANY, wxEmptyString, wxDefaultPosition, wxDefaultSize, wxTE_MULTILINE | wxTE_READONLY);

    split->Add(m_list, 0, wxEXPAND | wxRIGHT, 6);
    split->Add(m_preview, 1, wxEXPAND);
    root->Add(split, 1, wxEXPAND | wxALL, 8);

    auto* btns = new wxBoxSizer(wxHORIZONTAL);
    auto* btnLoad = new wxButton(this, wxID_ANY, _T("Open in Answer Panel"));
    auto* btnClear = new wxButton(this, wxID_ANY, _T("Clear History"));
    auto* btnClose = new wxButton(this, wxID_CLOSE, _T("Close"));
    btns->Add(btnLoad, 0, wxRIGHT, 6);
    btns->Add(btnClear, 0);
    btns->AddStretchSpacer();
    btns->Add(btnClose, 0);
    root->Add(btns, 0, wxEXPAND | wxLEFT | wxRIGHT | wxBOTTOM, 8);

    SetSizer(root);
    PopulateList();

    m_list->Bind(wxEVT_LISTBOX, &HistoryDialog::OnSelect, this);
    btnLoad->Bind(wxEVT_BUTTON, &HistoryDialog::OnLoadIntoPanel, this);
    btnClear->Bind(wxEVT_BUTTON, &HistoryDialog::OnClear, this);
    btnClose->Bind(wxEVT_BUTTON, [this](wxCommandEvent&) { EndModal(wxID_CLOSE); });
}

void HistoryDialog::PopulateList()
{
    m_list->Clear();
    m_preview->Clear();
    const auto& entries = m_historyMgr.GetEntries();
    for (const auto& e : entries)
    {
        std::string title = "[" + e.timestamp + "] " + e.questionPreview;
        m_list->Append(ToWx(title));
    }
    if (!entries.empty())
    {
        m_list->SetSelection(0);
        wxCommandEvent dummy;
        OnSelect(dummy);
    }
}

void HistoryDialog::OnSelect(wxCommandEvent& /*evt*/)
{
    int sel = m_list->GetSelection();
    const auto& entries = m_historyMgr.GetEntries();
    if (sel < 0 || static_cast<size_t>(sel) >= entries.size()) return;
    const auto& e = entries[static_cast<size_t>(sel)];
    std::string text = "Provider: " + e.providerName + " (" + e.modelId + ")\n"
        + "Language: " + e.language + "\n"
        + "Time: " + e.timestamp + "\n"
        + "----------------------------------------\n"
        + "Question:\n" + e.fullPrompt + "\n\n"
        + "Answer:\n" + e.answer;
    m_preview->SetValue(ToWx(text));
}

void HistoryDialog::OnClear(wxCommandEvent& /*evt*/)
{
    if (wxMessageBox(_T("Clear all BlockMate history entries?"), _T("Confirm"), wxYES_NO | wxICON_QUESTION, this) == wxYES)
    {
        m_historyMgr.Clear();
        PopulateList();
    }
}

void HistoryDialog::OnLoadIntoPanel(wxCommandEvent& /*evt*/)
{
    int sel = m_list->GetSelection();
    const auto& entries = m_historyMgr.GetEntries();
    if (sel < 0 || static_cast<size_t>(sel) >= entries.size()) return;
    if (m_onLoad)
    {
        m_onLoad(entries[static_cast<size_t>(sel)]);
    }
    EndModal(wxID_OK);
}

} // namespace nova
