#ifndef NOVA_HISTORY_PANEL_H
#define NOVA_HISTORY_PANEL_H

#include "storage/history_manager.h"

#include <functional>
#include <wx/dialog.h>

class wxListBox;
class wxTextCtrl;

namespace nova
{

class HistoryDialog : public wxDialog
{
public:
    HistoryDialog(wxWindow* parent, HistoryManager& historyMgr, std::function<void(const HistoryEntry&)> onLoadEntry);

private:
    void PopulateList();
    void OnSelect(wxCommandEvent& evt);
    void OnClear(wxCommandEvent& evt);
    void OnLoadIntoPanel(wxCommandEvent& evt);

    HistoryManager& m_historyMgr;
    std::function<void(const HistoryEntry&)> m_onLoad;
    wxListBox* m_list = nullptr;
    wxTextCtrl* m_preview = nullptr;
};

} // namespace nova

#endif // NOVA_HISTORY_PANEL_H
