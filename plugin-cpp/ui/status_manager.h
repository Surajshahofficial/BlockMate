#ifndef NOVA_STATUS_MANAGER_H
#define NOVA_STATUS_MANAGER_H

#include "core/nova_types.h"

#include <string>
#include <wx/bitmap.h>

class cbPlugin;
class cbStatusBar;
class wxToolBar;

namespace nova
{

class StatusManager
{
public:
    StatusManager();

    void AttachToolbar(wxToolBar* toolbar, int toolId);
    void AttachStatusBar(cbStatusBar* statusBar, cbPlugin* plugin);
    void Detach();

    void SetStatus(NovaStatus status, const std::string& detail = "");
    NovaStatus GetStatus() const { return m_status; }
    const std::string& GetDetail() const { return m_detail; }

    void TogglePulse();

    static wxBitmap MakeIndicatorBitmap(NovaStatus status, bool pulseAlt = false, int size = 16);

private:
    void RefreshUI();

    NovaStatus m_status = NovaStatus::Idle;
    std::string m_detail;
    bool m_pulseAlt = false;

    wxToolBar* m_toolbar = nullptr;
    int m_toolId = wxID_NONE;
    cbStatusBar* m_statusBar = nullptr;
    cbPlugin* m_plugin = nullptr;
};

} // namespace nova

#endif // NOVA_STATUS_MANAGER_H
