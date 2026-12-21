#include "settings_panel.h"

#include "core/ai_engine.h"

#include <algorithm>
#include <cctype>
#include <sstream>
#include <wx/button.h>
#include <wx/checkbox.h>
#include <wx/choice.h>
#include <wx/listctrl.h>
#include <wx/msgdlg.h>
#include <wx/notebook.h>
#include <wx/sizer.h>
#include <wx/spinctrl.h>
#include <wx/statbox.h>
#include <wx/stattext.h>
#include <wx/textctrl.h>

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

std::string ToLower(std::string s)
{
    std::transform(s.begin(), s.end(), s.begin(), [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
    return s;
}

} // namespace

NovaSettingsPanel::NovaSettingsPanel(wxWindow* parent, std::function<void(const NovaSettings&)> onApplied)
    : m_onApplied(std::move(onApplied))
{
    Create(parent, wxID_ANY);
    m_taskMgr = std::make_unique<TaskManager>(this);
    m_catalogue = AIEngine::GetVerifiedModelCatalogue();

    auto* root = new wxBoxSizer(wxVERTICAL);
    auto* nb = new wxNotebook(this, wxID_ANY);

    // --- Tab 1: Providers & Security ---
    auto* provPage = new wxPanel(nb);
    auto* provSizer = new wxBoxSizer(wxVERTICAL);

    auto* grid = new wxFlexGridSizer(2, 6, 8);
    grid->AddGrowableCol(1, 1);

    grid->Add(new wxStaticText(provPage, wxID_ANY, _T("Processing Mode:")), 0, wxALIGN_CENTER_VERTICAL);
    m_modeChoice = new wxChoice(provPage, wxID_ANY);
    m_modeChoice->Append(_T("Local (Ollama only — offline & private)"));
    m_modeChoice->Append(_T("Cloud (Configured API provider)"));
    m_modeChoice->Append(_T("Hybrid (Cloud or Local)"));
    grid->Add(m_modeChoice, 1, wxEXPAND);

    grid->Add(new wxStaticText(provPage, wxID_ANY, _T("Active Provider:")), 0, wxALIGN_CENTER_VERTICAL);
    m_providerChoice = new wxChoice(provPage, wxID_ANY);
    m_providerChoice->Append(_T("Hugging Face Inference Providers"));
    m_providerChoice->Append(_T("Google Gemini (AI Studio Free Tier)"));
    m_providerChoice->Append(_T("Groq API (Free Tier)"));
    m_providerChoice->Append(_T("Cerebras API (Free Tier)"));
    m_providerChoice->Append(_T("OpenRouter (Free & Open Models)"));
    m_providerChoice->Append(_T("Ollama (Local Inference)"));
    m_providerChoice->Append(_T("OpenAI-Compatible Custom"));
    grid->Add(m_providerChoice, 1, wxEXPAND);

    grid->Add(new wxStaticText(provPage, wxID_ANY, _T("Endpoint URL:")), 0, wxALIGN_CENTER_VERTICAL);
    m_endpointCtrl = new wxTextCtrl(provPage, wxID_ANY);
    grid->Add(m_endpointCtrl, 1, wxEXPAND);

    grid->Add(new wxStaticText(provPage, wxID_ANY, _T("API Token (OS Secure):")), 0, wxALIGN_CENTER_VERTICAL);
    auto* tokenRow = new wxBoxSizer(wxHORIZONTAL);
    m_tokenCtrl = new wxTextCtrl(provPage, wxID_ANY, wxEmptyString, wxDefaultPosition, wxDefaultSize, wxTE_PASSWORD);
    m_tokenCtrl->SetHint(_T("Enter token (stored securely in Windows Credential Manager)"));
    auto* btnSaveTok = new wxButton(provPage, wxID_ANY, _T("Save Token"));
    auto* btnClearTok = new wxButton(provPage, wxID_ANY, _T("Clear"));
    tokenRow->Add(m_tokenCtrl, 1, wxEXPAND | wxRIGHT, 4);
    tokenRow->Add(btnSaveTok, 0, wxRIGHT, 4);
    tokenRow->Add(btnClearTok, 0);
    grid->Add(tokenRow, 1, wxEXPAND);

    provSizer->Add(grid, 0, wxEXPAND | wxALL, 8);

    m_tokenStatus = new wxStaticText(provPage, wxID_ANY, _T("Token status: Checking..."));
    provSizer->Add(m_tokenStatus, 0, wxEXPAND | wxLEFT | wxRIGHT | wxBOTTOM, 8);

    auto* testRow = new wxBoxSizer(wxHORIZONTAL);
    m_btnTest = new wxButton(provPage, wxID_ANY, _T("Test Connection"));
    m_testResultLabel = new wxStaticText(provPage, wxID_ANY, _T("Click 'Test Connection' to verify endpoint, credentials, and hardware/account info."));
    testRow->Add(m_btnTest, 0, wxRIGHT | wxALIGN_CENTER_VERTICAL, 8);
    testRow->Add(m_testResultLabel, 1, wxALIGN_CENTER_VERTICAL);
    provSizer->Add(testRow, 0, wxEXPAND | wxALL, 8);

    provPage->SetSizer(provSizer);
    nb->AddPage(provPage, _T("Providers & Auth"));

    // --- Tab 2: Model Manager ---
    auto* modPage = new wxPanel(nb);
    auto* modSizer = new wxBoxSizer(wxVERTICAL);

    auto* manualRow = new wxBoxSizer(wxHORIZONTAL);
    manualRow->Add(new wxStaticText(modPage, wxID_ANY, _T("Selected / Manual Model ID:")), 0, wxALIGN_CENTER_VERTICAL | wxRIGHT, 6);
    m_manualModelCtrl = new wxTextCtrl(modPage, wxID_ANY);
    manualRow->Add(m_manualModelCtrl, 1, wxEXPAND);
    modSizer->Add(manualRow, 0, wxEXPAND | wxALL, 6);

    auto* searchRow = new wxBoxSizer(wxHORIZONTAL);
    searchRow->Add(new wxStaticText(modPage, wxID_ANY, _T("Search:")), 0, wxALIGN_CENTER_VERTICAL | wxRIGHT, 6);
    m_searchCtrl = new wxTextCtrl(modPage, wxID_ANY);
    m_searchCtrl->SetHint(_T("Filter by model name, ID, or provider..."));
    m_btnRefresh = new wxButton(modPage, wxID_ANY, _T("Refresh Catalogue"));
    m_btnRemoveUnavailable = new wxButton(modPage, wxID_ANY, _T("Remove Unavailable"));
    searchRow->Add(m_searchCtrl, 1, wxEXPAND | wxRIGHT, 6);
    searchRow->Add(m_btnRefresh, 0, wxRIGHT, 4);
    searchRow->Add(m_btnRemoveUnavailable, 0);
    modSizer->Add(searchRow, 0, wxEXPAND | wxLEFT | wxRIGHT | wxBOTTOM, 6);

    m_modelList = new wxListCtrl(modPage, wxID_ANY, wxDefaultPosition, wxDefaultSize, wxLC_REPORT | wxLC_SINGLE_SEL);
    m_modelList->InsertColumn(0, _T("Provider"), wxLIST_FORMAT_LEFT, 120);
    m_modelList->InsertColumn(1, _T("Model ID"), wxLIST_FORMAT_LEFT, 200);
    m_modelList->InsertColumn(2, _T("Context"), wxLIST_FORMAT_RIGHT, 70);
    m_modelList->InsertColumn(3, _T("Status"), wxLIST_FORMAT_LEFT, 90);
    m_modelList->InsertColumn(4, _T("Pricing / Free Tier"), wxLIST_FORMAT_LEFT, 210);
    modSizer->Add(m_modelList, 1, wxEXPAND | wxLEFT | wxRIGHT | wxBOTTOM, 6);

    modPage->SetSizer(modSizer);
    nb->AddPage(modPage, _T("Model Manager"));

    // --- Tab 3: Behavior, Privacy & Shortcuts ---
    auto* behPage = new wxPanel(nb);
    auto* behSizer = new wxBoxSizer(wxVERTICAL);

    auto* bGrid = new wxFlexGridSizer(2, 6, 8);
    bGrid->AddGrowableCol(1, 1);

    bGrid->Add(new wxStaticText(behPage, wxID_ANY, _T("Request Timeout (sec):")), 0, wxALIGN_CENTER_VERTICAL);
    m_timeoutSpin = new wxSpinCtrl(behPage, wxID_ANY, _T("60"), wxDefaultPosition, wxDefaultSize, wxSP_ARROW_KEYS, 5, 300, 60);
    bGrid->Add(m_timeoutSpin, 0);

    bGrid->Add(new wxStaticText(behPage, wxID_ANY, _T("Max Context Size (chars):")), 0, wxALIGN_CENTER_VERTICAL);
    m_maxCtxSpin = new wxSpinCtrl(behPage, wxID_ANY, _T("8000"), wxDefaultPosition, wxDefaultSize, wxSP_ARROW_KEYS, 500, 64000, 8000);
    bGrid->Add(m_maxCtxSpin, 0);

    bGrid->Add(new wxStaticText(behPage, wxID_ANY, _T("Response Style:")), 0, wxALIGN_CENTER_VERTICAL);
    m_styleChoice = new wxChoice(behPage, wxID_ANY);
    m_styleChoice->Append(_T("Concise & Structured"));
    m_styleChoice->Append(_T("Detailed Explanation"));
    m_styleChoice->Append(_T("Code-First Minimal"));
    bGrid->Add(m_styleChoice, 1, wxEXPAND);

    bGrid->Add(new wxStaticText(behPage, wxID_ANY, _T("Shortcut (Open BlockMate):")), 0, wxALIGN_CENTER_VERTICAL);
    m_shortcutOpen = new wxTextCtrl(behPage, wxID_ANY);
    bGrid->Add(m_shortcutOpen, 1, wxEXPAND);

    bGrid->Add(new wxStaticText(behPage, wxID_ANY, _T("Shortcut (Analyze Selection):")), 0, wxALIGN_CENTER_VERTICAL);
    m_shortcutAnalyze = new wxTextCtrl(behPage, wxID_ANY);
    bGrid->Add(m_shortcutAnalyze, 1, wxEXPAND);

    bGrid->Add(new wxStaticText(behPage, wxID_ANY, _T("Shortcut (Open Answer):")), 0, wxALIGN_CENTER_VERTICAL);
    m_shortcutAnswer = new wxTextCtrl(behPage, wxID_ANY);
    bGrid->Add(m_shortcutAnswer, 1, wxEXPAND);

    behSizer->Add(bGrid, 0, wxEXPAND | wxALL, 8);

    m_chkMarkers = new wxCheckBox(behPage, wxID_ANY, _T("Automatically detect // BLOCKMATE: or // NOVA: question markers"));
    m_chkSurrounding = new wxCheckBox(behPage, wxID_ANY, _T("Allow surrounding code context (explicit user consent)"));
    m_chkHistory = new wxCheckBox(behPage, wxID_ANY, _T("Enable AI query history"));
    m_chkVerifyModel = new wxCheckBox(behPage, wxID_ANY, _T("Verify Hugging Face model availability before sending requests"));
    m_chkFallback = new wxCheckBox(behPage, wxID_ANY, _T("Allow fallback to another free-tier or local provider on rate-limit (never paid)"));

    behSizer->Add(m_chkMarkers, 0, wxLEFT | wxRIGHT | wxBOTTOM, 6);
    behSizer->Add(m_chkSurrounding, 0, wxLEFT | wxRIGHT | wxBOTTOM, 6);
    behSizer->Add(m_chkHistory, 0, wxLEFT | wxRIGHT | wxBOTTOM, 6);
    behSizer->Add(m_chkVerifyModel, 0, wxLEFT | wxRIGHT | wxBOTTOM, 6);
    behSizer->Add(m_chkFallback, 0, wxLEFT | wxRIGHT | wxBOTTOM, 6);

    auto* btnReset = new wxButton(behPage, wxID_ANY, _T("Reset to Defaults"));
    behSizer->Add(btnReset, 0, wxALL, 8);

    behPage->SetSizer(behSizer);
    nb->AddPage(behPage, _T("Behavior & Privacy"));

    root->Add(nb, 1, wxEXPAND | wxALL, 6);
    SetSizer(root);

    // Bind events
    m_providerChoice->Bind(wxEVT_CHOICE, &NovaSettingsPanel::OnProviderChanged, this);
    btnSaveTok->Bind(wxEVT_BUTTON, &NovaSettingsPanel::OnSaveToken, this);
    btnClearTok->Bind(wxEVT_BUTTON, &NovaSettingsPanel::OnClearToken, this);
    m_btnTest->Bind(wxEVT_BUTTON, &NovaSettingsPanel::OnTestConnection, this);
    m_btnRefresh->Bind(wxEVT_BUTTON, &NovaSettingsPanel::OnRefreshCatalogue, this);
    m_btnRemoveUnavailable->Bind(wxEVT_BUTTON, &NovaSettingsPanel::OnRemoveUnavailable, this);
    m_searchCtrl->Bind(wxEVT_TEXT, &NovaSettingsPanel::OnFilterChanged, this);
    m_modelList->Bind(wxEVT_LIST_ITEM_SELECTED, &NovaSettingsPanel::OnModelRowSelected, this);
    btnReset->Bind(wxEVT_BUTTON, &NovaSettingsPanel::OnResetDefaults, this);

    Bind(wxEVT_NOVA_TEST_COMPLETED, &NovaSettingsPanel::OnTestCompleted, this);
    Bind(wxEVT_NOVA_MODELS_COMPLETED, &NovaSettingsPanel::OnModelsCompleted, this);

    m_settings = SettingsManager::Load();
    LoadFromSettings(m_settings);
    PopulateModelTable();
}

NovaSettingsPanel::~NovaSettingsPanel()
{
    m_taskMgr.reset();
}

ProviderKind NovaSettingsPanel::GetSelectedProvider() const
{
    int sel = m_providerChoice->GetSelection();
    if (sel < 0 || sel > 6) return ProviderKind::HuggingFace;
    return static_cast<ProviderKind>(sel);
}

void NovaSettingsPanel::LoadFromSettings(const NovaSettings& s)
{
    m_modeChoice->SetSelection(static_cast<int>(s.processingMode));
    m_providerChoice->SetSelection(static_cast<int>(s.activeProvider));

    ProviderKind p = s.activeProvider;
    if (p == ProviderKind::HuggingFace) m_endpointCtrl->SetValue(ToWx(s.hfBaseUrl));
    else if (p == ProviderKind::Gemini) m_endpointCtrl->SetValue(ToWx(s.geminiBaseUrl));
    else if (p == ProviderKind::Groq) m_endpointCtrl->SetValue(ToWx(s.groqBaseUrl));
    else if (p == ProviderKind::Cerebras) m_endpointCtrl->SetValue(ToWx(s.cerebrasBaseUrl));
    else if (p == ProviderKind::OpenRouter) m_endpointCtrl->SetValue(ToWx(s.openRouterBaseUrl));
    else if (p == ProviderKind::Ollama) m_endpointCtrl->SetValue(ToWx(s.ollamaEndpoint));
    else m_endpointCtrl->SetValue(ToWx(s.customBaseUrl));

    m_manualModelCtrl->SetValue(ToWx(p == ProviderKind::Ollama ? s.localModelId : s.selectedModelId));

    m_timeoutSpin->SetValue(s.requestTimeoutSeconds);
    m_maxCtxSpin->SetValue(s.maxContextChars);
    int styleIdx = m_styleChoice->FindString(ToWx(s.responseStyle));
    m_styleChoice->SetSelection(styleIdx != wxNOT_FOUND ? styleIdx : 0);

    m_chkMarkers->SetValue(s.autoDetectMarkers);
    m_chkSurrounding->SetValue(s.allowSurroundingCode);
    m_chkHistory->SetValue(s.enableHistory);
    m_chkVerifyModel->SetValue(s.verifyModelBeforeInference);
    m_chkFallback->SetValue(s.allowFallbackToFreeOrLocal);

    m_shortcutOpen->SetValue(ToWx(s.shortcutOpen));
    m_shortcutAnalyze->SetValue(ToWx(s.shortcutAnalyze));
    m_shortcutAnswer->SetValue(ToWx(s.shortcutAnswer));

    UpdateTokenStatusLabel();
}

NovaSettings NovaSettingsPanel::CollectToSettings() const
{
    NovaSettings s = m_settings;
    int m = m_modeChoice->GetSelection();
    if (m >= 0 && m <= 2) s.processingMode = static_cast<ProcessingMode>(m);
    s.activeProvider = GetSelectedProvider();

    std::string ep = FromWx(m_endpointCtrl->GetValue());
    if (s.activeProvider == ProviderKind::HuggingFace && !ep.empty()) s.hfBaseUrl = ep;
    else if (s.activeProvider == ProviderKind::Gemini && !ep.empty()) s.geminiBaseUrl = ep;
    else if (s.activeProvider == ProviderKind::Groq && !ep.empty()) s.groqBaseUrl = ep;
    else if (s.activeProvider == ProviderKind::Cerebras && !ep.empty()) s.cerebrasBaseUrl = ep;
    else if (s.activeProvider == ProviderKind::OpenRouter && !ep.empty()) s.openRouterBaseUrl = ep;
    else if (s.activeProvider == ProviderKind::Ollama && !ep.empty()) s.ollamaEndpoint = ep;
    else if (s.activeProvider == ProviderKind::OpenAICompatible && !ep.empty()) s.customBaseUrl = ep;

    std::string mod = FromWx(m_manualModelCtrl->GetValue());
    if (!mod.empty())
    {
        if (s.activeProvider == ProviderKind::Ollama) s.localModelId = mod;
        else s.selectedModelId = mod;
    }

    s.requestTimeoutSeconds = m_timeoutSpin->GetValue();
    s.maxContextChars = m_maxCtxSpin->GetValue();
    s.responseStyle = FromWx(m_styleChoice->GetStringSelection());
    s.autoDetectMarkers = m_chkMarkers->GetValue();
    s.allowSurroundingCode = m_chkSurrounding->GetValue();
    s.enableHistory = m_chkHistory->GetValue();
    s.verifyModelBeforeInference = m_chkVerifyModel->GetValue();
    s.allowFallbackToFreeOrLocal = m_chkFallback->GetValue();

    s.shortcutOpen = FromWx(m_shortcutOpen->GetValue());
    s.shortcutAnalyze = FromWx(m_shortcutAnalyze->GetValue());
    s.shortcutAnswer = FromWx(m_shortcutAnswer->GetValue());
    return s;
}

void NovaSettingsPanel::UpdateTokenStatusLabel()
{
    ProviderKind p = GetSelectedProvider();
    if (p == ProviderKind::Ollama)
    {
        m_tokenCtrl->Enable(false);
        m_tokenStatus->SetLabel(_T("Token status: Not required for local Ollama inference."));
        return;
    }
    m_tokenCtrl->Enable(true);
    bool has = SettingsManager::HasApiToken(p);
    m_tokenStatus->SetLabel(has
        ? _T("Token status: Configured securely in Windows Credential Manager.")
        : _T("Token status: Not configured."));
}

void NovaSettingsPanel::PopulateModelTable()
{
    m_modelList->DeleteAllItems();
    std::string filter = ToLower(FromWx(m_searchCtrl->GetValue()));

    long row = 0;
    for (const auto& m : m_catalogue)
    {
        if (!filter.empty())
        {
            std::string combined = ToLower(m.providerLabel + " " + m.name + " " + m.id);
            if (combined.find(filter) == std::string::npos) continue;
        }
        long idx = m_modelList->InsertItem(row++, ToWx(m.providerLabel));
        m_modelList->SetItem(idx, 1, ToWx(m.id));
        m_modelList->SetItem(idx, 2, m.contextWindow > 0 ? ToWx(std::to_string(m.contextWindow)) : _T("-"));
        m_modelList->SetItem(idx, 3, ToWx(m.availabilityStatus));
        m_modelList->SetItem(idx, 4, ToWx(m.pricingInfo));
    }
}

void NovaSettingsPanel::OnProviderChanged(wxCommandEvent& /*evt*/)
{
    ProviderKind p = GetSelectedProvider();
    if (p == ProviderKind::HuggingFace)
    {
        m_endpointCtrl->SetValue(ToWx(m_settings.hfBaseUrl));
        m_manualModelCtrl->SetValue(_T("Qwen/Qwen3-Coder-Next"));
    }
    else if (p == ProviderKind::Gemini)
    {
        m_endpointCtrl->SetValue(ToWx(m_settings.geminiBaseUrl));
        m_manualModelCtrl->SetValue(_T("gemini-2.5-flash"));
    }
    else if (p == ProviderKind::Groq)
    {
        m_endpointCtrl->SetValue(ToWx(m_settings.groqBaseUrl));
        m_manualModelCtrl->SetValue(_T("llama-3.3-70b-versatile"));
    }
    else if (p == ProviderKind::Cerebras)
    {
        m_endpointCtrl->SetValue(ToWx(m_settings.cerebrasBaseUrl));
        m_manualModelCtrl->SetValue(_T("openai/gpt-oss-120b"));
    }
    else if (p == ProviderKind::OpenRouter)
    {
        m_endpointCtrl->SetValue(ToWx(m_settings.openRouterBaseUrl));
        m_manualModelCtrl->SetValue(_T("qwen/qwen3-coder:free"));
    }
    else if (p == ProviderKind::Ollama)
    {
        m_endpointCtrl->SetValue(ToWx(m_settings.ollamaEndpoint));
        m_manualModelCtrl->SetValue(ToWx(m_settings.localModelId));
    }
    else
    {
        m_endpointCtrl->SetValue(ToWx(m_settings.customBaseUrl));
    }
    m_tokenCtrl->Clear();
    UpdateTokenStatusLabel();
}

void NovaSettingsPanel::OnSaveToken(wxCommandEvent& /*evt*/)
{
    ProviderKind p = GetSelectedProvider();
    std::string tok = FromWx(m_tokenCtrl->GetValue());
    if (tok.empty())
    {
        wxMessageBox(_T("Please enter a token before clicking Save Token."), _T("BlockMate"), wxOK | wxICON_INFORMATION, this);
        return;
    }
    if (SettingsManager::SaveApiToken(p, tok))
    {
        m_tokenCtrl->Clear();
        UpdateTokenStatusLabel();
        m_taskMgr->UpdateSettings(CollectToSettings());
        m_btnRefresh->Enable(false);
        m_testResultLabel->SetLabel(_T("Token saved securely. Auto-detecting available models..."));
        m_taskMgr->StartListModels(p);
    }
    else
    {
        wxMessageBox(_T("Failed to store token in Windows Credential Manager."), _T("BlockMate"), wxOK | wxICON_ERROR, this);
    }
}

void NovaSettingsPanel::OnClearToken(wxCommandEvent& /*evt*/)
{
    ProviderKind p = GetSelectedProvider();
    SettingsManager::SaveApiToken(p, "");
    m_tokenCtrl->Clear();
    UpdateTokenStatusLabel();
    m_taskMgr->UpdateSettings(CollectToSettings());
}

void NovaSettingsPanel::OnTestConnection(wxCommandEvent& /*evt*/)
{
    m_btnTest->Enable(false);
    m_testResultLabel->SetLabel(_T("Testing connection..."));
    m_taskMgr->UpdateSettings(CollectToSettings());
    m_taskMgr->StartConnectionTest(GetSelectedProvider());
}

std::string NovaSettingsPanel::PickBestModelForProvider(ProviderKind p, const std::vector<ModelInfo>& models)
{
    if (models.empty()) return "";

    std::vector<std::string> prefs;
    if (p == ProviderKind::HuggingFace)
        prefs = {"Qwen/Qwen3-Coder-Next", "openai/gpt-oss-120b", "deepseek-ai/DeepSeek-V3.2", "zai-org/GLM-4.7-Flash"};
    else if (p == ProviderKind::Gemini)
        prefs = {"gemini-2.5-flash", "gemini-2.5-flash-lite", "gemini-2.5-pro", "gemini-2.0-flash"};
    else if (p == ProviderKind::Groq)
        prefs = {"llama-3.3-70b-versatile", "openai/gpt-oss-120b", "llama-3.1-8b-instant"};
    else if (p == ProviderKind::Cerebras)
        prefs = {"openai/gpt-oss-120b", "llama-3.3-70b", "qwen-3-32b"};
    else if (p == ProviderKind::OpenRouter)
        prefs = {"qwen/qwen3-coder:free", "meta-llama/llama-3.3-70b-instruct:free"};
    else if (p == ProviderKind::Ollama)
        prefs = {"qwen2.5-coder:7b", "qwen2.5-coder:3b", "qwen2.5-coder"};

    for (const auto& pref : prefs)
    {
        for (const auto& m : models)
        {
            if (m.id == pref && m.isAvailable) return m.id;
        }
    }

    // For OpenRouter, prefer any :free model rather than paid
    if (p == ProviderKind::OpenRouter)
    {
        for (const auto& m : models)
        {
            if (m.costTier == CostTier::FreeTier && m.isAvailable) return m.id;
        }
    }

    for (const auto& m : models)
    {
        if (m.isAvailable) return m.id;
    }
    return models.front().id;
}

void NovaSettingsPanel::OnTestCompleted(wxCommandEvent& /*evt*/)
{
    m_btnTest->Enable(true);
    ConnectionTestResult res = m_taskMgr->TakeLastTestResult();
    std::string msg = res.message;
    if (!res.hardwareOrAccountInfo.empty())
    {
        msg += " | " + res.hardwareOrAccountInfo;
    }
    if (!res.discoveredModels.empty())
    {
        for (const auto& dm : res.discoveredModels)
        {
            auto it = std::find_if(m_catalogue.begin(), m_catalogue.end(), [&](const ModelInfo& ex) {
                return ex.id == dm.id && ex.provider == dm.provider;
            });
            if (it == m_catalogue.end()) m_catalogue.push_back(dm);
            else *it = dm;
        }
        PopulateModelTable();

        std::string best = PickBestModelForProvider(GetSelectedProvider(), res.discoveredModels);
        if (!best.empty())
        {
            m_manualModelCtrl->SetValue(ToWx(best));
            msg += " | Auto-selected: " + best;
        }
    }
    m_testResultLabel->SetLabel(ToWx(msg));
    Layout();
}

void NovaSettingsPanel::OnRefreshCatalogue(wxCommandEvent& /*evt*/)
{
    m_btnRefresh->Enable(false);
    m_testResultLabel->SetLabel(_T("Refreshing model catalogue..."));
    m_taskMgr->UpdateSettings(CollectToSettings());
    m_taskMgr->StartListModels(GetSelectedProvider());
}

void NovaSettingsPanel::OnModelsCompleted(wxCommandEvent& /*evt*/)
{
    m_btnRefresh->Enable(true);
    std::string err;
    auto models = m_taskMgr->TakeLastModels(err);
    if (!err.empty())
    {
        m_testResultLabel->SetLabel(ToWx("Auto-detect failed: " + err));
        return;
    }
    for (const auto& dm : models)
    {
        auto it = std::find_if(m_catalogue.begin(), m_catalogue.end(), [&](const ModelInfo& ex) {
            return ex.id == dm.id && ex.provider == dm.provider;
        });
        if (it == m_catalogue.end()) m_catalogue.push_back(dm);
        else *it = dm;
    }
    PopulateModelTable();
    std::string best = PickBestModelForProvider(GetSelectedProvider(), models);
    if (!best.empty())
    {
        m_manualModelCtrl->SetValue(ToWx(best));
        m_testResultLabel->SetLabel(ToWx("Found " + std::to_string(models.size()) + " models — Auto-selected: " + best));
    }
    else
    {
        m_testResultLabel->SetLabel(ToWx("Catalogue refreshed: " + std::to_string(models.size()) + " models loaded."));
    }
}

void NovaSettingsPanel::OnRemoveUnavailable(wxCommandEvent& /*evt*/)
{
    m_catalogue.erase(
        std::remove_if(m_catalogue.begin(), m_catalogue.end(), [](const ModelInfo& m) { return !m.isAvailable; }),
        m_catalogue.end());
    PopulateModelTable();
}

void NovaSettingsPanel::OnFilterChanged(wxCommandEvent& /*evt*/)
{
    PopulateModelTable();
}

void NovaSettingsPanel::OnModelRowSelected(wxListEvent& evt)
{
    long idx = evt.GetIndex();
    if (idx < 0) return;
    wxString modelId = m_modelList->GetItemText(idx, 1);
    m_manualModelCtrl->SetValue(modelId);
}

void NovaSettingsPanel::OnResetDefaults(wxCommandEvent& /*evt*/)
{
    SettingsManager::ResetToDefaults();
    m_settings = SettingsManager::Load();
    LoadFromSettings(m_settings);
}

void NovaSettingsPanel::OnApply()
{
    m_settings = CollectToSettings();
    SettingsManager::Save(m_settings);
    if (m_onApplied)
    {
        m_onApplied(m_settings);
    }
}

void NovaSettingsPanel::OnCancel()
{
}

} // namespace nova
