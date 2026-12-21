#ifndef NOVA_PLUGIN_H
#define NOVA_PLUGIN_H

#include "core/nova_types.h"
#include "core/task_manager.h"
#include "storage/history_manager.h"
#include "storage/settings_manager.h"
#include "ui/status_manager.h"

#include <cbplugin.h>
#include <memory>
#include <wx/timer.h>

namespace nova
{
class AnswerPanel;
}

class NovaPlugin : public cbPlugin
{
public:
    NovaPlugin();
    ~NovaPlugin() override;

    int GetConfigurationPriority() const override { return 50; }
    int GetConfigurationGroup() const override { return cgContribPlugin; }
    cbConfigurationPanel* GetConfigurationPanel(wxWindow* parent) override;

    void BuildMenu(wxMenuBar* menuBar) override;
    void BuildModuleMenu(const ModuleType type, wxMenu* menu, const FileTreeData* data = nullptr) override;
    bool BuildToolBar(wxToolBar* toolBar) override;
    int GetToolBarPriority() override { return 60; }
#if wxUSE_STATUSBAR
    void CreateStatusField(cbStatusBar* statusBar) override;
#endif

protected:
    void OnAttach() override;
    void OnRelease(bool appShutDown) override;

private:
    void ShowAnswerPanel(bool show = true);
    void StartQuery(const std::string& manualQuestion, nova::TaskKind forcedTask = nova::TaskKind::GeneralQuestion, bool forceTask = false);
    void OpenSettingsDialog();
    void OpenHistoryDialog();

    void OnToolbarClick(wxCommandEvent& evt);
    void OnMenuOpenPanel(wxCommandEvent& evt);
    void OnMenuAnalyzeSelection(wxCommandEvent& evt);
    void OnMenuShowAnswer(wxCommandEvent& evt);
    void OnMenuExplainSelection(wxCommandEvent& evt);
    void OnMenuDebugSelection(wxCommandEvent& evt);
    void OnMenuSettings(wxCommandEvent& evt);
    void OnMenuHistory(wxCommandEvent& evt);

    void OnAICompleted(wxCommandEvent& evt);
    void OnPulseTimer(wxTimerEvent& evt);

    nova::NovaSettings m_settings;
    std::unique_ptr<nova::TaskManager> m_taskMgr;
    nova::HistoryManager m_historyMgr;
    nova::StatusManager m_statusMgr;
    nova::AnswerPanel* m_answerPanel = nullptr;
    wxTimer m_pulseTimer;

    nova::AIRequest m_lastRequest;
    std::string m_lastQuestionPreview;

    DECLARE_EVENT_TABLE()
};

#endif // NOVA_PLUGIN_H
