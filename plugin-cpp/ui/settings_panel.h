#ifndef NOVA_SETTINGS_PANEL_H
#define NOVA_SETTINGS_PANEL_H

#include "core/nova_types.h"
#include "core/task_manager.h"
#include "storage/settings_manager.h"

#include <configurationpanel.h>
#include <functional>
#include <memory>
#include <vector>

class wxButton;
class wxCheckBox;
class wxChoice;
class wxListCtrl;
class wxListEvent;
class wxSpinCtrl;
class wxStaticText;
class wxTextCtrl;

namespace nova
{

class NovaSettingsPanel : public cbConfigurationPanel
{
public:
    NovaSettingsPanel(wxWindow* parent, std::function<void(const NovaSettings&)> onApplied = nullptr);
    ~NovaSettingsPanel() override;

    wxString GetTitle() const override { return _T("BlockMate"); }
    wxString GetBitmapBaseName() const override { return _T("blockmate"); }
    void OnApply() override;
    void OnCancel() override;

private:
    void LoadFromSettings(const NovaSettings& s);
    NovaSettings CollectToSettings() const;
    void UpdateTokenStatusLabel();
    void PopulateModelTable();
    ProviderKind GetSelectedProvider() const;
    static std::string PickBestModelForProvider(ProviderKind p, const std::vector<ModelInfo>& models);

    void OnProviderChanged(wxCommandEvent& evt);
    void OnSaveToken(wxCommandEvent& evt);
    void OnClearToken(wxCommandEvent& evt);
    void OnTestConnection(wxCommandEvent& evt);
    void OnRefreshCatalogue(wxCommandEvent& evt);
    void OnRemoveUnavailable(wxCommandEvent& evt);
    void OnFilterChanged(wxCommandEvent& evt);
    void OnModelRowSelected(wxListEvent& evt);
    void OnResetDefaults(wxCommandEvent& evt);

    void OnTestCompleted(wxCommandEvent& evt);
    void OnModelsCompleted(wxCommandEvent& evt);

    std::function<void(const NovaSettings&)> m_onApplied;
    std::unique_ptr<TaskManager> m_taskMgr;
    NovaSettings m_settings;
    std::vector<ModelInfo> m_catalogue;

    wxChoice* m_modeChoice = nullptr;
    wxChoice* m_providerChoice = nullptr;
    wxTextCtrl* m_endpointCtrl = nullptr;
    wxTextCtrl* m_tokenCtrl = nullptr;
    wxStaticText* m_tokenStatus = nullptr;
    wxButton* m_btnTest = nullptr;
    wxStaticText* m_testResultLabel = nullptr;

    wxTextCtrl* m_manualModelCtrl = nullptr;
    wxTextCtrl* m_searchCtrl = nullptr;
    wxListCtrl* m_modelList = nullptr;
    wxButton* m_btnRefresh = nullptr;
    wxButton* m_btnRemoveUnavailable = nullptr;

    wxSpinCtrl* m_timeoutSpin = nullptr;
    wxSpinCtrl* m_maxCtxSpin = nullptr;
    wxChoice* m_styleChoice = nullptr;
    wxCheckBox* m_chkMarkers = nullptr;
    wxCheckBox* m_chkSurrounding = nullptr;
    wxCheckBox* m_chkHistory = nullptr;
    wxCheckBox* m_chkVerifyModel = nullptr;
    wxCheckBox* m_chkFallback = nullptr;

    wxTextCtrl* m_shortcutOpen = nullptr;
    wxTextCtrl* m_shortcutAnalyze = nullptr;
    wxTextCtrl* m_shortcutAnswer = nullptr;
};

} // namespace nova

#endif // NOVA_SETTINGS_PANEL_H
