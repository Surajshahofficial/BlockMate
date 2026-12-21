#include "settings_manager.h"

#include "storage/secret_store.h"

#include <configmanager.h>
#include <manager.h>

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

} // namespace

NovaSettings SettingsManager::Load()
{
    NovaSettings s;
    ConfigManager* cfg = Manager::Get()->GetConfigManager(_T("NovaAI"));
    if (!cfg) return s;

    int mode = cfg->ReadInt(_T("/processing_mode"), static_cast<int>(s.processingMode));
    if (mode >= 0 && mode <= 2) s.processingMode = static_cast<ProcessingMode>(mode);

    int prov = cfg->ReadInt(_T("/active_provider"), static_cast<int>(s.activeProvider));
    if (prov >= 0 && prov <= 6) s.activeProvider = static_cast<ProviderKind>(prov);

    s.selectedModelId = FromWx(cfg->Read(_T("/selected_model_id"), ToWx(s.selectedModelId)));
    s.localModelId = FromWx(cfg->Read(_T("/local_model_id"), ToWx(s.localModelId)));

    s.ollamaEndpoint = FromWx(cfg->Read(_T("/ollama_endpoint"), ToWx(s.ollamaEndpoint)));
    s.hfBaseUrl = FromWx(cfg->Read(_T("/hf_base_url"), ToWx(s.hfBaseUrl)));
    s.geminiBaseUrl = FromWx(cfg->Read(_T("/gemini_base_url"), ToWx(s.geminiBaseUrl)));
    s.groqBaseUrl = FromWx(cfg->Read(_T("/groq_base_url"), ToWx(s.groqBaseUrl)));
    s.cerebrasBaseUrl = FromWx(cfg->Read(_T("/cerebras_base_url"), ToWx(s.cerebrasBaseUrl)));
    s.openRouterBaseUrl = FromWx(cfg->Read(_T("/openrouter_base_url"), ToWx(s.openRouterBaseUrl)));
    s.customBaseUrl = FromWx(cfg->Read(_T("/custom_base_url"), ToWx(s.customBaseUrl)));

    s.requestTimeoutSeconds = cfg->ReadInt(_T("/timeout_seconds"), s.requestTimeoutSeconds);
    s.maxContextChars = cfg->ReadInt(_T("/max_context_chars"), s.maxContextChars);
    s.autoDetectMarkers = cfg->ReadBool(_T("/auto_detect_markers"), s.autoDetectMarkers);
    s.allowSurroundingCode = cfg->ReadBool(_T("/allow_surrounding_code"), s.allowSurroundingCode);
    s.enableHistory = cfg->ReadBool(_T("/enable_history"), s.enableHistory);
    s.verifyModelBeforeInference = cfg->ReadBool(_T("/verify_model_before_inference"), s.verifyModelBeforeInference);
    s.allowFallbackToFreeOrLocal = cfg->ReadBool(_T("/allow_fallback_free_local"), s.allowFallbackToFreeOrLocal);
    s.responseStyle = FromWx(cfg->Read(_T("/response_style"), ToWx(s.responseStyle)));

    s.shortcutOpen = FromWx(cfg->Read(_T("/shortcut_open"), ToWx(s.shortcutOpen)));
    s.shortcutAnalyze = FromWx(cfg->Read(_T("/shortcut_analyze"), ToWx(s.shortcutAnalyze)));
    s.shortcutAnswer = FromWx(cfg->Read(_T("/shortcut_answer"), ToWx(s.shortcutAnswer)));

    return s;
}

void SettingsManager::Save(const NovaSettings& s)
{
    ConfigManager* cfg = Manager::Get()->GetConfigManager(_T("NovaAI"));
    if (!cfg) return;

    cfg->Write(_T("/processing_mode"), static_cast<int>(s.processingMode));
    cfg->Write(_T("/active_provider"), static_cast<int>(s.activeProvider));

    cfg->Write(_T("/selected_model_id"), ToWx(s.selectedModelId));
    cfg->Write(_T("/local_model_id"), ToWx(s.localModelId));

    cfg->Write(_T("/ollama_endpoint"), ToWx(s.ollamaEndpoint));
    cfg->Write(_T("/hf_base_url"), ToWx(s.hfBaseUrl));
    cfg->Write(_T("/gemini_base_url"), ToWx(s.geminiBaseUrl));
    cfg->Write(_T("/groq_base_url"), ToWx(s.groqBaseUrl));
    cfg->Write(_T("/cerebras_base_url"), ToWx(s.cerebrasBaseUrl));
    cfg->Write(_T("/openrouter_base_url"), ToWx(s.openRouterBaseUrl));
    cfg->Write(_T("/custom_base_url"), ToWx(s.customBaseUrl));

    cfg->Write(_T("/timeout_seconds"), s.requestTimeoutSeconds);
    cfg->Write(_T("/max_context_chars"), s.maxContextChars);
    cfg->Write(_T("/auto_detect_markers"), s.autoDetectMarkers);
    cfg->Write(_T("/allow_surrounding_code"), s.allowSurroundingCode);
    cfg->Write(_T("/enable_history"), s.enableHistory);
    cfg->Write(_T("/verify_model_before_inference"), s.verifyModelBeforeInference);
    cfg->Write(_T("/allow_fallback_free_local"), s.allowFallbackToFreeOrLocal);
    cfg->Write(_T("/response_style"), ToWx(s.responseStyle));

    cfg->Write(_T("/shortcut_open"), ToWx(s.shortcutOpen));
    cfg->Write(_T("/shortcut_analyze"), ToWx(s.shortcutAnalyze));
    cfg->Write(_T("/shortcut_answer"), ToWx(s.shortcutAnswer));
    cfg->Flush();
}

void SettingsManager::ResetToDefaults()
{
    NovaSettings defaults;
    Save(defaults);
}

std::string SettingsManager::GetTokenKeyForProvider(ProviderKind p)
{
    switch (p)
    {
        case ProviderKind::HuggingFace: return "hf_api_token";
        case ProviderKind::Gemini: return "gemini_api_token";
        case ProviderKind::Groq: return "groq_api_token";
        case ProviderKind::Cerebras: return "cerebras_api_token";
        case ProviderKind::OpenRouter: return "openrouter_api_token";
        case ProviderKind::OpenAICompatible: return "custom_openai_api_token";
        case ProviderKind::Ollama: return "";
    }
    return "";
}

std::string SettingsManager::LoadApiToken(ProviderKind p)
{
    std::string key = GetTokenKeyForProvider(p);
    if (key.empty()) return "";
    return SecretStore::LoadToken(key);
}

bool SettingsManager::SaveApiToken(ProviderKind p, const std::string& token)
{
    std::string key = GetTokenKeyForProvider(p);
    if (key.empty()) return false;
    return SecretStore::SaveToken(key, token);
}

bool SettingsManager::HasApiToken(ProviderKind p)
{
    std::string key = GetTokenKeyForProvider(p);
    if (key.empty()) return false;
    return SecretStore::HasToken(key);
}

} // namespace nova
