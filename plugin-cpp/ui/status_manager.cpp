#include "status_manager.h"

#include <prep.h>
#include <cbstatusbar.h>
#include <wx/dcmemory.h>
#include <wx/toolbar.h>

namespace nova
{

StatusManager::StatusManager() = default;

void StatusManager::AttachToolbar(wxToolBar* toolbar, int toolId)
{
    m_toolbar = toolbar;
    m_toolId = toolId;
    RefreshUI();
}

void StatusManager::AttachStatusBar(cbStatusBar* statusBar, cbPlugin* plugin)
{
    m_statusBar = statusBar;
    m_plugin = plugin;
    RefreshUI();
}

void StatusManager::Detach()
{
    m_toolbar = nullptr;
    m_toolId = wxID_NONE;
    m_statusBar = nullptr;
    m_plugin = nullptr;
}

void StatusManager::SetStatus(NovaStatus status, const std::string& detail)
{
    m_status = status;
    m_detail = detail;
    if (status != NovaStatus::Processing)
    {
        m_pulseAlt = false;
    }
    RefreshUI();
}

void StatusManager::TogglePulse()
{
    if (m_status != NovaStatus::Processing) return;
    m_pulseAlt = !m_pulseAlt;
    RefreshUI();
}

wxBitmap StatusManager::MakeIndicatorBitmap(NovaStatus status, bool pulseAlt, int size)
{
    wxBitmap bmp(size, size, 32);
    wxMemoryDC dc(bmp);

    dc.SetBackground(*wxTRANSPARENT_BRUSH);
    dc.Clear();

    wxColour fillCol;
    wxColour borderCol;
    switch (status)
    {
        case NovaStatus::Idle:
            fillCol = wxColour(138, 143, 152);   // Neutral grey
            borderCol = wxColour(95, 100, 108);
            break;
        case NovaStatus::Processing:
            fillCol = pulseAlt ? wxColour(235, 90, 90) : wxColour(210, 50, 50); // Red
            borderCol = wxColour(150, 30, 30);
            break;
        case NovaStatus::Ready:
            fillCol = wxColour(46, 160, 67);     // Green
            borderCol = wxColour(28, 110, 44);
            break;
        case NovaStatus::Error:
            fillCol = wxColour(210, 153, 34);    // Amber warning
            borderCol = wxColour(150, 102, 16);
            break;
    }

    int cx = size / 2;
    int cy = size / 2;
    int r = (size / 2) - 2;

    dc.SetPen(wxPen(borderCol, 1));
    dc.SetBrush(wxBrush(fillCol));
    dc.DrawCircle(cx, cy, r);

    // Subtle highlight dot for crispness
    dc.SetPen(*wxTRANSPARENT_PEN);
    dc.SetBrush(wxBrush(wxColour(255, 255, 255, 180)));
    dc.DrawCircle(cx - r / 3, cy - r / 3, std::max(1, r / 4));

    dc.SelectObject(wxNullBitmap);
    return bmp;
}

void StatusManager::RefreshUI()
{
    wxString label;
    wxString tooltip;
    switch (m_status)
    {
        case NovaStatus::Idle:
            label = _T("BlockMate: Idle");
            tooltip = _T("BlockMate (Idle) — Click to open or analyze selection");
            break;
        case NovaStatus::Processing:
            label = _T("BlockMate: Processing...");
            tooltip = _T("BlockMate (Processing) — Generating answer...");
            break;
        case NovaStatus::Ready:
            label = _T("BlockMate: Ready");
            tooltip = _T("BlockMate (Ready) — Click to view generated answer");
            break;
        case NovaStatus::Error:
            label = _T("BlockMate: Error");
            tooltip = _T("BlockMate (Error) — Click to view error details");
            break;
    }

    if (!m_detail.empty())
    {
        tooltip += _T("\n") + wxString::FromUTF8(m_detail.data(), m_detail.size());
    }

    if (m_toolbar && m_toolId != wxID_NONE)
    {
        m_toolbar->SetToolNormalBitmap(m_toolId, MakeIndicatorBitmap(m_status, m_pulseAlt, 16));
        m_toolbar->SetToolShortHelp(m_toolId, tooltip);
    }

    if (m_statusBar && m_plugin)
    {
        m_statusBar->SetStatusTextByPlugin(label, m_plugin);
    }
}

} // namespace nova
