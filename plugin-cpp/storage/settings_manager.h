#ifndef NOVA_SETTINGS_MANAGER_H
#define NOVA_SETTINGS_MANAGER_H

#include "core/nova_types.h"

#include <string>

namespace nova
{

struct NovaSettings
{
    ProcessingMode processingMode = ProcessingMode::Cloud;
    ProviderKind activeProvider = ProviderKind::HuggingFace;

    // Model selection (preferred default: Qwen/Qwen3-Coder-Next when HF is configured)
    std::string selectedModelId = "Qwen/Qwen3-Coder-Next";
    std::string localModelId = "qwen2.5-coder:7b";

    // Endpoints
    std::string ollamaEndpoint = "http://127.0.0.1:11434";
    std::string hfBaseUrl = "https://router.huggingface.co/v1";
    std::string geminiBaseUrl = "https://generativelanguage.googleapis.com/v1beta/openai";
    std::string groqBaseUrl = "https://api.groq.com/openai/v1";
    std::string cerebrasBaseUrl = "https://api.cerebras.ai/v1";
    std::string openRouterBaseUrl = "https://openrouter.ai/api/v1";
    std::string customBaseUrl = "https://api.openai.com/v1";

    // Behavior & Privacy
    int requestTimeoutSeconds = 60;
    int maxContextChars = 8000;
    bool autoDetectMarkers = true;
    bool allowSurroundingCode = false; // Explicit user consent required
    bool enableHistory = true;
    bool verifyModelBeforeInference = true;
    bool allowFallbackToFreeOrLocal = false; // Never silently switch to paid
    std::string responseStyle = "Concise & Structured";

    // Shortcuts (display strings, configurable)
    std::string shortcutOpen = "Ctrl+Shift+Space";
    std::string shortcutAnalyze = "Ctrl+Shift+Enter";
    std::string shortcutAnswer = "Ctrl+Shift+I";
};

class SettingsManager
{
public:
    static NovaSettings Load();
    static void Save(const NovaSettings& s);
    static void ResetToDefaults();

    static std::string GetTokenKeyForProvider(ProviderKind p);
    static std::string LoadApiToken(ProviderKind p);
    static bool SaveApiToken(ProviderKind p, const std::string& token);
    static bool HasApiToken(ProviderKind p);
};

} // namespace nova

#endif // NOVA_SETTINGS_MANAGER_H
