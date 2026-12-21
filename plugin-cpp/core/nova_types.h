#ifndef NOVA_TYPES_H
#define NOVA_TYPES_H

#include <cstdint>
#include <string>
#include <vector>

namespace nova
{

enum class NovaStatus
{
    Idle = 0,
    Processing,
    Ready,
    Error
};

enum class ProcessingMode
{
    Local = 0,
    Cloud,
    Hybrid
};

enum class ProviderKind
{
    HuggingFace = 0,
    Gemini,
    Groq,
    Cerebras,
    OpenRouter,
    Ollama,
    OpenAICompatible
};

enum class TaskKind
{
    GeneralQuestion = 0,
    ExplainCode,
    AnalyzeCode,
    DebugCode,
    GenerateCode
};

enum class CostTier
{
    LocalFree = 0,
    FreeTier,
    LimitedFreeQuota,
    PaidOrCredits,
    Unknown
};

struct ModelInfo
{
    ProviderKind provider = ProviderKind::HuggingFace;
    std::string providerLabel;
    std::string name;
    std::string id;
    std::string capabilities = "chat,code";
    int contextWindow = 0;
    std::string availabilityStatus = "unknown";
    std::string pricingInfo = "Unknown";
    std::string rateLimitInfo = "Provider dependent";
    CostTier costTier = CostTier::Unknown;
    double inputPricePer1M = -1.0;
    double outputPricePer1M = -1.0;
    bool isPreferred = false;
    bool isAvailable = false;
};

struct AIRequest
{
    std::string userQuestion;
    std::string selectedText;
    std::string surroundingCode;
    std::string fileName;
    std::string language = "C/C++";
    TaskKind taskKind = TaskKind::GeneralQuestion;
    ProviderKind provider = ProviderKind::HuggingFace;
    std::string modelId;
    std::string systemPrompt;
    int maxTokens = 2048;
    double temperature = 0.2;
    int timeoutSeconds = 60;
    bool includeSurroundingCode = false;
    bool isRegeneration = false;
};

struct AIResponse
{
    bool success = false;
    bool cancelled = false;
    std::string text;
    std::string errorMessage;
    ProviderKind providerUsed = ProviderKind::HuggingFace;
    std::string providerName;
    std::string modelUsed;
    int httpStatus = 0;
    bool rateLimited = false;
    bool quotaExhausted = false;
    bool modelUnavailable = false;
    int retryAfterSeconds = 0;
    long long latencyMs = 0;
    std::string usageSummary;
};

struct ConnectionTestResult
{
    bool ok = false;
    int httpStatus = 0;
    std::string message;
    std::string hardwareOrAccountInfo;
    std::vector<ModelInfo> discoveredModels;
};

struct HistoryEntry
{
    std::string id;
    std::string timestamp;
    std::string questionPreview;
    std::string fullPrompt;
    std::string answer;
    std::string providerName;
    std::string modelId;
    std::string language;
    bool success = true;
};

inline std::string ProviderKindToString(ProviderKind p)
{
    switch (p)
    {
        case ProviderKind::HuggingFace: return "Hugging Face";
        case ProviderKind::Gemini: return "Google Gemini";
        case ProviderKind::Groq: return "Groq";
        case ProviderKind::Cerebras: return "Cerebras";
        case ProviderKind::OpenRouter: return "OpenRouter";
        case ProviderKind::Ollama: return "Ollama (Local)";
        case ProviderKind::OpenAICompatible: return "OpenAI-Compatible";
    }
    return "Unknown";
}

inline std::string ProcessingModeToString(ProcessingMode m)
{
    switch (m)
    {
        case ProcessingMode::Local: return "Local";
        case ProcessingMode::Cloud: return "Cloud";
        case ProcessingMode::Hybrid: return "Hybrid";
    }
    return "Local";
}

inline std::string CostTierToString(CostTier t)
{
    switch (t)
    {
        case CostTier::LocalFree: return "Local (Free)";
        case CostTier::FreeTier: return "Free Tier";
        case CostTier::LimitedFreeQuota: return "Limited Free Quota";
        case CostTier::PaidOrCredits: return "Paid / Credits";
        case CostTier::Unknown: return "Unknown Pricing";
    }
    return "Unknown";
}

inline std::string TaskKindToString(TaskKind t)
{
    switch (t)
    {
        case TaskKind::GeneralQuestion: return "General Question";
        case TaskKind::ExplainCode: return "Code Explanation";
        case TaskKind::AnalyzeCode: return "Code Analysis & Review";
        case TaskKind::DebugCode: return "Debugging & Error Detection";
        case TaskKind::GenerateCode: return "Code Generation";
    }
    return "General";
}

} // namespace nova

#endif // NOVA_TYPES_H
