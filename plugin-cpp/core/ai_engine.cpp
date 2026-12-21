#include "ai_engine.h"

#include <algorithm>
#include <chrono>
#include <thread>

namespace nova
{

AIEngine::AIEngine()
{
    ApplySettings(SettingsManager::Load());
}

void AIEngine::ApplySettings(const NovaSettings& settings)
{
    m_settings = settings;

    OpenAICompatConfig hfCfg;
    hfCfg.kind = ProviderKind::HuggingFace;
    hfCfg.displayName = "Hugging Face";
    hfCfg.baseUrl = settings.hfBaseUrl;
    hfCfg.apiToken = SettingsManager::LoadApiToken(ProviderKind::HuggingFace);
    hfCfg.verifyModelBeforeInference = settings.verifyModelBeforeInference;
    hfCfg.timeoutSeconds = settings.requestTimeoutSeconds;
    if (!m_hf) m_hf = std::make_unique<OpenAICompatProvider>(hfCfg);
    else m_hf->UpdateConfig(hfCfg);

    OpenAICompatConfig gemCfg;
    gemCfg.kind = ProviderKind::Gemini;
    gemCfg.displayName = "Google Gemini";
    gemCfg.baseUrl = settings.geminiBaseUrl;
    gemCfg.apiToken = SettingsManager::LoadApiToken(ProviderKind::Gemini);
    gemCfg.verifyModelBeforeInference = false;
    gemCfg.timeoutSeconds = settings.requestTimeoutSeconds;
    if (!m_gemini) m_gemini = std::make_unique<OpenAICompatProvider>(gemCfg);
    else m_gemini->UpdateConfig(gemCfg);

    OpenAICompatConfig groqCfg;
    groqCfg.kind = ProviderKind::Groq;
    groqCfg.displayName = "Groq";
    groqCfg.baseUrl = settings.groqBaseUrl;
    groqCfg.apiToken = SettingsManager::LoadApiToken(ProviderKind::Groq);
    groqCfg.verifyModelBeforeInference = false;
    groqCfg.timeoutSeconds = settings.requestTimeoutSeconds;
    if (!m_groq) m_groq = std::make_unique<OpenAICompatProvider>(groqCfg);
    else m_groq->UpdateConfig(groqCfg);

    OpenAICompatConfig cerCfg;
    cerCfg.kind = ProviderKind::Cerebras;
    cerCfg.displayName = "Cerebras";
    cerCfg.baseUrl = settings.cerebrasBaseUrl;
    cerCfg.apiToken = SettingsManager::LoadApiToken(ProviderKind::Cerebras);
    cerCfg.verifyModelBeforeInference = false;
    cerCfg.timeoutSeconds = settings.requestTimeoutSeconds;
    if (!m_cerebras) m_cerebras = std::make_unique<OpenAICompatProvider>(cerCfg);
    else m_cerebras->UpdateConfig(cerCfg);

    OpenAICompatConfig orCfg;
    orCfg.kind = ProviderKind::OpenRouter;
    orCfg.displayName = "OpenRouter";
    orCfg.baseUrl = settings.openRouterBaseUrl;
    orCfg.apiToken = SettingsManager::LoadApiToken(ProviderKind::OpenRouter);
    orCfg.verifyModelBeforeInference = false;
    orCfg.timeoutSeconds = settings.requestTimeoutSeconds;
    if (!m_openrouter) m_openrouter = std::make_unique<OpenAICompatProvider>(orCfg);
    else m_openrouter->UpdateConfig(orCfg);

    OpenAICompatConfig custCfg;
    custCfg.kind = ProviderKind::OpenAICompatible;
    custCfg.displayName = "OpenAI-Compatible";
    custCfg.baseUrl = settings.customBaseUrl;
    custCfg.apiToken = SettingsManager::LoadApiToken(ProviderKind::OpenAICompatible);
    custCfg.verifyModelBeforeInference = false;
    custCfg.timeoutSeconds = settings.requestTimeoutSeconds;
    if (!m_custom) m_custom = std::make_unique<OpenAICompatProvider>(custCfg);
    else m_custom->UpdateConfig(custCfg);

    OllamaConfig olCfg;
    olCfg.endpoint = settings.ollamaEndpoint;
    olCfg.timeoutSeconds = settings.requestTimeoutSeconds;
    if (!m_ollama) m_ollama = std::make_unique<OllamaProvider>(olCfg);
    else m_ollama->UpdateConfig(olCfg);

    if (!m_localLlama) m_localLlama = std::make_unique<LocalLlamaManager>();
    OpenAICompatConfig llamaCfg;
    llamaCfg.kind = ProviderKind::OpenAICompatible;
    llamaCfg.displayName = "Built-in Local AI (RAM/CPU)";
    llamaCfg.baseUrl = m_localLlama->GetEndpointUrl();
    llamaCfg.verifyModelBeforeInference = false;
    llamaCfg.timeoutSeconds = settings.requestTimeoutSeconds;
    if (!m_localLlamaClient) m_localLlamaClient = std::make_unique<OpenAICompatProvider>(llamaCfg);
    else m_localLlamaClient->UpdateConfig(llamaCfg);
}

ProviderInterface* AIEngine::GetProvider(ProviderKind kind)
{
    switch (kind)
    {
        case ProviderKind::HuggingFace: return m_hf.get();
        case ProviderKind::Gemini: return m_gemini.get();
        case ProviderKind::Groq: return m_groq.get();
        case ProviderKind::Cerebras: return m_cerebras.get();
        case ProviderKind::OpenRouter: return m_openrouter.get();
        case ProviderKind::Ollama: return m_ollama.get();
        case ProviderKind::OpenAICompatible: return m_custom.get();
    }
    return nullptr;
}

const ProviderInterface* AIEngine::GetProvider(ProviderKind kind) const
{
    switch (kind)
    {
        case ProviderKind::HuggingFace: return m_hf.get();
        case ProviderKind::Gemini: return m_gemini.get();
        case ProviderKind::Groq: return m_groq.get();
        case ProviderKind::Cerebras: return m_cerebras.get();
        case ProviderKind::OpenRouter: return m_openrouter.get();
        case ProviderKind::Ollama: return m_ollama.get();
        case ProviderKind::OpenAICompatible: return m_custom.get();
    }
    return nullptr;
}

bool AIEngine::IsFreeOrLocalProvider(ProviderKind kind) const
{
    return kind == ProviderKind::Ollama ||
           kind == ProviderKind::Gemini ||
           kind == ProviderKind::Groq ||
           kind == ProviderKind::Cerebras ||
           kind == ProviderKind::OpenRouter;
}

AIResponse AIEngine::ExecuteWithRetry(ProviderInterface* provider, const AIRequest& req, const std::atomic<bool>* cancelFlag)
{
    AIResponse resp = provider->GenerateAnswer(req, cancelFlag);
    if (!resp.success && resp.rateLimited && (!cancelFlag || !cancelFlag->load()))
    {
        int waitSec = resp.retryAfterSeconds > 0 ? std::min(resp.retryAfterSeconds, 5) : 2;
        for (int i = 0; i < waitSec * 10; ++i)
        {
            if (cancelFlag && cancelFlag->load())
            {
                resp.cancelled = true;
                resp.errorMessage = "Request cancelled during rate-limit backoff.";
                return resp;
            }
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
        }
        resp = provider->GenerateAnswer(req, cancelFlag);
    }
    return resp;
}

AIResponse AIEngine::ExecuteRequest(const AIRequest& req, const std::atomic<bool>* cancelFlag)
{
    ProviderKind targetKind = req.provider;
    AIRequest effectiveReq = req;

    if (m_settings.processingMode == ProcessingMode::Local)
    {
        // Prefer built-in llama.cpp engine if llama-server.exe + a .gguf model are present in BlockMateLocal
        if (m_localLlama && !LocalLlamaManager::FindServerExecutable().empty() && !LocalLlamaManager::FindGgufModels().empty())
        {
            std::string startErr;
            if (!m_localLlama->EnsureStarted("", startErr))
            {
                AIResponse err;
                err.providerUsed = ProviderKind::Ollama;
                err.providerName = "Built-in Local AI (RAM/CPU)";
                err.errorMessage = startErr;
                return err;
            }
            m_localLlamaClient->UpdateConfig([&]() {
                OpenAICompatConfig c = m_localLlamaClient->GetConfig();
                c.baseUrl = m_localLlama->GetEndpointUrl();
                return c;
            }());
            AIRequest localReq = effectiveReq;
            localReq.modelId = "local-gguf";
            return ExecuteWithRetry(m_localLlamaClient.get(), localReq, cancelFlag);
        }

        targetKind = ProviderKind::Ollama;
        effectiveReq.provider = ProviderKind::Ollama;
        if (effectiveReq.modelId.empty()) effectiveReq.modelId = m_settings.localModelId;
    }

    ProviderInterface* primary = GetProvider(targetKind);
    if (!primary)
    {
        AIResponse err;
        err.errorMessage = "Unknown AI provider.";
        return err;
    }

    if (!primary->IsConfigured())
    {
        AIResponse err;
        err.providerUsed = targetKind;
        err.providerName = primary->GetDisplayName();
        err.errorMessage = primary->GetDisplayName() + " is not configured. Open NOVA AI Settings to enter your token or endpoint.";
        return err;
    }

    AIResponse resp = ExecuteWithRetry(primary, effectiveReq, cancelFlag);
    if (resp.success || resp.cancelled)
    {
        return resp;
    }

    // Optional fallback ONLY to free-tier or local configured providers (never silently to paid)
    if (m_settings.allowFallbackToFreeOrLocal && (resp.rateLimited || resp.quotaExhausted || resp.modelUnavailable || resp.httpStatus == 0))
    {
        const std::vector<ProviderKind> candidates = {
            ProviderKind::Ollama,
            ProviderKind::Gemini,
            ProviderKind::Groq,
            ProviderKind::Cerebras,
            ProviderKind::OpenRouter
        };
        for (ProviderKind fb : candidates)
        {
            if (fb == targetKind) continue;
            if (!IsFreeOrLocalProvider(fb)) continue;
            // In Cloud-only mode, do not silently fall back unless Local is also allowed (Hybrid) or it's another free cloud tier
            if (m_settings.processingMode == ProcessingMode::Cloud && fb == ProviderKind::Ollama) continue;

            ProviderInterface* fbProv = GetProvider(fb);
            if (!fbProv || !fbProv->IsConfigured()) continue;

            AIRequest fbReq = effectiveReq;
            fbReq.provider = fb;
            if (fb == ProviderKind::Ollama)
            {
                fbReq.modelId = m_settings.localModelId;
            }
            else if (fb == ProviderKind::Gemini)
            {
                fbReq.modelId = "gemini-2.5-flash";
            }
            else if (fb == ProviderKind::OpenRouter)
            {
                fbReq.modelId = "qwen/qwen3-coder:free";
            }
            else
            {
                fbReq.modelId = "openai/gpt-oss-120b";
            }

            AIResponse fbResp = ExecuteWithRetry(fbProv, fbReq, cancelFlag);
            if (fbResp.success)
            {
                fbResp.usageSummary += (fbResp.usageSummary.empty() ? "" : " | ") +
                    std::string("Fallback from ") + primary->GetDisplayName();
                return fbResp;
            }
        }
    }

    return resp;
}

ConnectionTestResult AIEngine::TestProviderConnection(ProviderKind kind, const std::atomic<bool>* cancelFlag)
{
    ProviderInterface* prov = GetProvider(kind);
    if (!prov)
    {
        ConnectionTestResult r;
        r.message = "Invalid provider.";
        return r;
    }
    return prov->TestConnection(cancelFlag);
}

std::vector<ModelInfo> AIEngine::ListProviderModels(ProviderKind kind, std::string& errorOut, const std::atomic<bool>* cancelFlag)
{
    ProviderInterface* prov = GetProvider(kind);
    if (!prov)
    {
        errorOut = "Invalid provider.";
        return {};
    }
    return prov->ListModels(errorOut, cancelFlag);
}

std::vector<ModelInfo> AIEngine::GetVerifiedModelCatalogue()
{
    std::vector<ModelInfo> list;

    {
        ModelInfo m;
        m.provider = ProviderKind::HuggingFace;
        m.providerLabel = "Hugging Face (Router)";
        m.name = "Qwen3-Coder-Next (Preferred Coding)";
        m.id = "Qwen/Qwen3-Coder-Next";
        m.capabilities = "coding,agentic,tools,structured";
        m.contextWindow = 262144;
        m.availabilityStatus = "live (Parasail)";
        m.costTier = CostTier::PaidOrCredits;
        m.pricingInfo = "$0.12/$0.80 per 1M tok (HF monthly free credits if available)";
        m.rateLimitInfo = "HF Inference Providers";
        m.inputPricePer1M = 0.12;
        m.outputPricePer1M = 0.80;
        m.isPreferred = true;
        m.isAvailable = true;
        list.push_back(std::move(m));
    }

    {
        ModelInfo m;
        m.provider = ProviderKind::HuggingFace;
        m.providerLabel = "Hugging Face / Groq / Cerebras";
        m.name = "GPT-OSS 120B (Secondary Reasoning)";
        m.id = "openai/gpt-oss-120b";
        m.capabilities = "reasoning,coding,tools";
        m.contextWindow = 131072;
        m.availabilityStatus = "live (Cerebras/Groq/DeepInfra/Together)";
        m.costTier = CostTier::LimitedFreeQuota;
        m.pricingInfo = "Free tier on Groq/Cerebras; $0.10-$0.35/1M on HF";
        m.rateLimitInfo = "Provider rate limits apply";
        m.isAvailable = true;
        list.push_back(std::move(m));
    }

    {
        ModelInfo m;
        m.provider = ProviderKind::HuggingFace;
        m.providerLabel = "Hugging Face (Router)";
        m.name = "DeepSeek V3.2 (Backup)";
        m.id = "deepseek-ai/DeepSeek-V3.2";
        m.capabilities = "coding,reasoning,chat";
        m.contextWindow = 131072;
        m.availabilityStatus = "live (DeepInfra/Featherless)";
        m.costTier = CostTier::PaidOrCredits;
        m.pricingInfo = "HF Inference Providers (credits/pay-as-you-go)";
        m.rateLimitInfo = "Provider rate limits apply";
        m.isAvailable = true;
        list.push_back(std::move(m));
    }

    {
        ModelInfo m;
        m.provider = ProviderKind::HuggingFace;
        m.providerLabel = "Hugging Face (Router)";
        m.name = "GLM-4.7-Flash (Additional Option)";
        m.id = "zai-org/GLM-4.7-Flash";
        m.capabilities = "fast,chat,coding";
        m.contextWindow = 131072;
        m.availabilityStatus = "live (Cloudflare)";
        m.costTier = CostTier::PaidOrCredits;
        m.pricingInfo = "HF Inference Providers via Cloudflare";
        m.rateLimitInfo = "Provider rate limits apply";
        m.isAvailable = true;
        list.push_back(std::move(m));
    }

    {
        ModelInfo m;
        m.provider = ProviderKind::Gemini;
        m.providerLabel = "Google Gemini";
        m.name = "Gemini 2.5 Flash (Free Tier)";
        m.id = "gemini-2.5-flash";
        m.capabilities = "coding,reasoning,fast,multimodal";
        m.contextWindow = 1048576;
        m.availabilityStatus = "live (AI Studio)";
        m.costTier = CostTier::LimitedFreeQuota;
        m.pricingInfo = "Google AI Studio Free Tier (RPM/RPD limits)";
        m.rateLimitInfo = "Free tier rate limits apply";
        m.isAvailable = true;
        list.push_back(std::move(m));
    }

    {
        ModelInfo m;
        m.provider = ProviderKind::Gemini;
        m.providerLabel = "Google Gemini";
        m.name = "Gemini 2.5 Flash-Lite (Fast Free)";
        m.id = "gemini-2.5-flash-lite";
        m.capabilities = "fast,coding,chat";
        m.contextWindow = 1048576;
        m.availabilityStatus = "live (AI Studio)";
        m.costTier = CostTier::LimitedFreeQuota;
        m.pricingInfo = "Google AI Studio Free Tier (higher RPM)";
        m.rateLimitInfo = "Free tier rate limits apply";
        m.isAvailable = true;
        list.push_back(std::move(m));
    }

    {
        ModelInfo m;
        m.provider = ProviderKind::Gemini;
        m.providerLabel = "Google Gemini";
        m.name = "Gemini 2.5 Pro (Deep Reasoning)";
        m.id = "gemini-2.5-pro";
        m.capabilities = "reasoning,coding,analysis";
        m.contextWindow = 1048576;
        m.availabilityStatus = "live (AI Studio)";
        m.costTier = CostTier::LimitedFreeQuota;
        m.pricingInfo = "Google AI Studio Free Tier (stricter RPD)";
        m.rateLimitInfo = "Free tier rate limits apply";
        m.isAvailable = true;
        list.push_back(std::move(m));
    }

    {
        ModelInfo m;
        m.provider = ProviderKind::Groq;
        m.providerLabel = "Groq";
        m.name = "Llama 3.3 70B Versatile (Groq Free)";
        m.id = "llama-3.3-70b-versatile";
        m.capabilities = "fast,coding,chat";
        m.contextWindow = 131072;
        m.availabilityStatus = "live (Groq)";
        m.costTier = CostTier::LimitedFreeQuota;
        m.pricingInfo = "Groq Free Tier (RPM/TPM limits)";
        m.rateLimitInfo = "Groq free-tier limits apply";
        m.isAvailable = true;
        list.push_back(std::move(m));
    }

    {
        ModelInfo m;
        m.provider = ProviderKind::OpenRouter;
        m.providerLabel = "OpenRouter";
        m.name = "Qwen3 Coder (OpenRouter Free)";
        m.id = "qwen/qwen3-coder:free";
        m.capabilities = "coding,free";
        m.contextWindow = 262144;
        m.availabilityStatus = "free tier";
        m.costTier = CostTier::FreeTier;
        m.pricingInfo = "OpenRouter Free Tier ($0/tok, rate-limited)";
        m.rateLimitInfo = "OpenRouter free-tier limits apply";
        m.isAvailable = true;
        list.push_back(std::move(m));
    }

    {
        ModelInfo m;
        m.provider = ProviderKind::Ollama;
        m.providerLabel = "Ollama (Local)";
        m.name = "Qwen 2.5 Coder 1.5B (Offline Fast / 4GB+ RAM)";
        m.id = "qwen2.5-coder:1.5b";
        m.capabilities = "local,coding,offline";
        m.contextWindow = 32768;
        m.availabilityStatus = "offline local";
        m.costTier = CostTier::LocalFree;
        m.pricingInfo = "100% Local & Offline (No Internet)";
        m.rateLimitInfo = "Hardware bound (no API limits)";
        m.isAvailable = true;
        list.push_back(std::move(m));
    }

    {
        ModelInfo m;
        m.provider = ProviderKind::Ollama;
        m.providerLabel = "Ollama (Local)";
        m.name = "Qwen 2.5 Coder 3B (Offline Balanced / 8GB RAM)";
        m.id = "qwen2.5-coder:3b";
        m.capabilities = "local,coding,offline";
        m.contextWindow = 32768;
        m.availabilityStatus = "offline local";
        m.costTier = CostTier::LocalFree;
        m.pricingInfo = "100% Local & Offline (No Internet)";
        m.rateLimitInfo = "Hardware bound (no API limits)";
        m.isAvailable = true;
        list.push_back(std::move(m));
    }

    {
        ModelInfo m;
        m.provider = ProviderKind::Ollama;
        m.providerLabel = "Ollama (Local)";
        m.name = "Qwen 2.5 Coder 7B (Offline Pro / 16GB RAM)";
        m.id = "qwen2.5-coder:7b";
        m.capabilities = "local,coding,offline";
        m.contextWindow = 32768;
        m.availabilityStatus = "offline local";
        m.costTier = CostTier::LocalFree;
        m.pricingInfo = "100% Local & Offline (No Internet)";
        m.rateLimitInfo = "Hardware bound (no API limits)";
        m.isAvailable = true;
        list.push_back(std::move(m));
    }

    return list;
}

} // namespace nova
