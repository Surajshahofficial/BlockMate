#include "openai_compat_provider.h"

#include "core/json_mini.h"
#include "providers/http_client.h"

#include <algorithm>
#include <cctype>
#include <chrono>
#include <sstream>

namespace nova
{
namespace
{

std::string ToLowerCopy(std::string s)
{
    std::transform(s.begin(), s.end(), s.begin(), [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
    return s;
}

bool ContainsInsensitive(const std::string& haystack, const std::string& needle)
{
    return ToLowerCopy(haystack).find(ToLowerCopy(needle)) != std::string::npos;
}

std::string FormatPrice(double inP, double outP)
{
    std::ostringstream os;
    os.precision(2);
    os << std::fixed << "$" << inP << "/$" << outP << " per 1M tok";
    return os.str();
}

} // namespace

OpenAICompatProvider::OpenAICompatProvider(OpenAICompatConfig cfg)
    : m_cfg(std::move(cfg))
{
}

void OpenAICompatProvider::UpdateConfig(OpenAICompatConfig cfg)
{
    m_cfg = std::move(cfg);
}

std::string OpenAICompatProvider::BuildUrl(const std::string& path) const
{
    std::string base = m_cfg.baseUrl;
    if (m_cfg.kind == ProviderKind::Gemini &&
        (base.empty() || base.find("aistudio.google.com") != std::string::npos))
    {
        base = "https://generativelanguage.googleapis.com/v1beta/openai";
    }
    while (!base.empty() && base.back() == '/')
    {
        base.pop_back();
    }
    if (!path.empty() && path.front() == '/')
    {
        return base + path;
    }
    return base + "/" + path;
}

std::map<std::string, std::string> OpenAICompatProvider::BuildHeaders() const
{
    std::map<std::string, std::string> headers;
    headers["Content-Type"] = "application/json";
    headers["Accept"] = "application/json";
    if (!m_cfg.apiToken.empty())
    {
        headers["Authorization"] = "Bearer " + m_cfg.apiToken;
    }
    return headers;
}

std::string OpenAICompatProvider::ExtractApiError(const std::string& body, int httpStatus)
{
    JsonValue root;
    std::string parseErr;
    if (JsonValue::Parse(body, root, parseErr))
    {
        const JsonValue* obj = &root;
        if (root.IsArray() && !root.arrVal.empty() && root.arrVal[0].IsObject())
        {
            obj = &root.arrVal[0];
        }
        const JsonValue* errObj = obj->Get("error");
        if (errObj && errObj->IsObject())
        {
            std::string msg = errObj->GetString("message");
            if (!msg.empty()) return msg;
        }
        if (errObj && errObj->IsString())
        {
            return errObj->strVal;
        }
        std::string msg = obj->GetString("message");
        if (!msg.empty()) return msg;
    }
    if (!body.empty() && body.size() < 300)
    {
        return body;
    }
    std::ostringstream os;
    os << "HTTP " << httpStatus;
    return os.str();
}

AIResponse OpenAICompatProvider::GenerateAnswer(const AIRequest& req, const std::atomic<bool>* cancelFlag)
{
    AIResponse out;
    out.providerUsed = m_cfg.kind;
    out.providerName = m_cfg.displayName;
    out.modelUsed = req.modelId;

    if (!IsConfigured())
    {
        out.errorMessage = m_cfg.displayName + " API token is not configured.";
        return out;
    }
    if (req.modelId.empty())
    {
        out.errorMessage = "No model ID selected for " + m_cfg.displayName + ".";
        return out;
    }

    auto start = std::chrono::steady_clock::now();

    // Verify model availability on Hugging Face Router before sending inference request
    if (m_cfg.kind == ProviderKind::HuggingFace && m_cfg.verifyModelBeforeInference)
    {
        std::string listErr;
        auto models = ListModels(listErr, cancelFlag);
        if (cancelFlag && cancelFlag->load())
        {
            out.cancelled = true;
            out.errorMessage = "Cancelled.";
            return out;
        }
        if (!models.empty())
        {
            // Strip optional :fastest / :cheapest / :provider suffix for catalog lookup
            std::string baseModel = req.modelId;
            auto colonPos = baseModel.find(':');
            if (colonPos != std::string::npos)
            {
                baseModel = baseModel.substr(0, colonPos);
            }
            bool found = false;
            bool isLive = false;
            for (const auto& m : models)
            {
                if (m.id == baseModel || m.id == req.modelId)
                {
                    found = true;
                    isLive = m.isAvailable;
                    break;
                }
            }
            if (!found)
            {
                out.modelUnavailable = true;
                out.errorMessage = "Model '" + req.modelId + "' is not listed as an active Hugging Face Inference Provider model.";
                return out;
            }
            if (!isLive)
            {
                out.modelUnavailable = true;
                out.errorMessage = "Model '" + req.modelId + "' currently has no live inference provider on Hugging Face.";
                return out;
            }
        }
    }

    JsonValue bodyObj = JsonValue::MakeObject();
    bodyObj.objVal["model"] = JsonValue::MakeString(req.modelId);
    bodyObj.objVal["max_tokens"] = JsonValue::MakeNumber(req.maxTokens > 0 ? req.maxTokens : 2048);
    bodyObj.objVal["temperature"] = JsonValue::MakeNumber(req.isRegeneration ? std::min(0.7, req.temperature + 0.25) : req.temperature);
    bodyObj.objVal["stream"] = JsonValue::MakeBool(false);

    JsonValue msgs = JsonValue::MakeArray();
    if (!req.systemPrompt.empty())
    {
        JsonValue sysMsg = JsonValue::MakeObject();
        sysMsg.objVal["role"] = JsonValue::MakeString("system");
        sysMsg.objVal["content"] = JsonValue::MakeString(req.systemPrompt);
        msgs.arrVal.push_back(std::move(sysMsg));
    }
    JsonValue usrMsg = JsonValue::MakeObject();
    usrMsg.objVal["role"] = JsonValue::MakeString("user");
    usrMsg.objVal["content"] = JsonValue::MakeString(req.userQuestion);
    msgs.arrVal.push_back(std::move(usrMsg));
    bodyObj.objVal["messages"] = std::move(msgs);

    int timeoutSec = req.timeoutSeconds > 0 ? req.timeoutSeconds : m_cfg.timeoutSeconds;
    HttpResponse http = HttpClient::Request(
        "POST",
        BuildUrl("/chat/completions"),
        BuildHeaders(),
        bodyObj.Dump(),
        timeoutSec,
        cancelFlag);

    auto end = std::chrono::steady_clock::now();
    out.latencyMs = std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count();
    out.httpStatus = http.statusCode;
    out.retryAfterSeconds = http.retryAfterSeconds;

    if (http.cancelled)
    {
        out.cancelled = true;
        out.errorMessage = "Request cancelled by user.";
        return out;
    }
    if (!http.transportOk)
    {
        out.errorMessage = m_cfg.displayName + " network error: " + http.errorMessage;
        return out;
    }

    if (http.statusCode == 429)
    {
        out.rateLimited = true;
        std::string apiErr = ExtractApiError(http.body, http.statusCode);
        out.errorMessage = m_cfg.displayName + " rate limit reached (HTTP 429): " + apiErr;
        return out;
    }

    if (http.statusCode == 402 || ContainsInsensitive(http.body, "exceeded your monthly included credits") ||
        ContainsInsensitive(http.body, "insufficient") || ContainsInsensitive(http.body, "quota"))
    {
        out.quotaExhausted = true;
        std::string apiErr = ExtractApiError(http.body, http.statusCode);
        out.errorMessage = m_cfg.displayName + " quota/credits exhausted (HTTP " + std::to_string(http.statusCode) + "): " + apiErr;
        return out;
    }

    if (http.statusCode == 401 || http.statusCode == 403)
    {
        std::string apiErr = ExtractApiError(http.body, http.statusCode);
        out.errorMessage = m_cfg.displayName + " authentication failed (HTTP " + std::to_string(http.statusCode) + "): " + apiErr;
        return out;
    }

    if (http.statusCode == 404 || http.statusCode == 503)
    {
        out.modelUnavailable = true;
        std::string apiErr = ExtractApiError(http.body, http.statusCode);
        out.errorMessage = m_cfg.displayName + " model unavailable (HTTP " + std::to_string(http.statusCode) + "): " + apiErr;
        return out;
    }

    if (http.statusCode < 200 || http.statusCode >= 300)
    {
        std::string apiErr = ExtractApiError(http.body, http.statusCode);
        out.errorMessage = m_cfg.displayName + " error (HTTP " + std::to_string(http.statusCode) + "): " + apiErr;
        return out;
    }

    JsonValue respJson;
    std::string parseErr;
    if (!JsonValue::Parse(http.body, respJson, parseErr))
    {
        out.errorMessage = "Malformed JSON response from " + m_cfg.displayName + ": " + parseErr;
        return out;
    }

    const JsonValue* choices = respJson.Get("choices");
    if (!choices || !choices->IsArray() || choices->arrVal.empty())
    {
        out.errorMessage = "Response from " + m_cfg.displayName + " contained no completion choices.";
        return out;
    }

    const JsonValue& firstChoice = choices->arrVal[0];
    const JsonValue* message = firstChoice.Get("message");
    if (!message || !message->IsObject())
    {
        out.errorMessage = "Malformed choice object in " + m_cfg.displayName + " response.";
        return out;
    }

    std::string content = message->GetString("content");
    if (content.empty())
    {
        out.errorMessage = "Empty content returned by " + m_cfg.displayName + ".";
        return out;
    }

    std::string actualModel = respJson.GetString("model");
    if (!actualModel.empty())
    {
        out.modelUsed = actualModel;
    }

    const JsonValue* usage = respJson.Get("usage");
    if (usage && usage->IsObject())
    {
        int promptTok = static_cast<int>(usage->GetNumber("prompt_tokens", 0));
        int compTok = static_cast<int>(usage->GetNumber("completion_tokens", 0));
        if (promptTok > 0 || compTok > 0)
        {
            std::ostringstream os;
            os << promptTok << " in / " << compTok << " out tokens";
            out.usageSummary = os.str();
        }
    }

    out.success = true;
    out.text = std::move(content);
    return out;
}

ConnectionTestResult OpenAICompatProvider::TestConnection(const std::atomic<bool>* cancelFlag)
{
    ConnectionTestResult res;
    if (!IsConfigured())
    {
        res.message = m_cfg.displayName + " token is not set.";
        return res;
    }

    // For Hugging Face, also validate the token via whoami-v2 (does not consume inference credits)
    if (m_cfg.kind == ProviderKind::HuggingFace)
    {
        HttpResponse whoami = HttpClient::Request(
            "GET",
            "https://huggingface.co/api/whoami-v2",
            BuildHeaders(),
            "",
            15,
            cancelFlag);

        res.httpStatus = whoami.statusCode;
        if (whoami.cancelled)
        {
            res.message = "Connection test cancelled.";
            return res;
        }
        if (!whoami.transportOk)
        {
            res.message = "Network error reaching Hugging Face: " + whoami.errorMessage;
            return res;
        }
        if (whoami.statusCode == 401 || whoami.statusCode == 403)
        {
            res.message = "Invalid or unauthorized Hugging Face token (HTTP " + std::to_string(whoami.statusCode) + ").";
            return res;
        }
        if (whoami.statusCode == 200)
        {
            JsonValue whoJson;
            std::string err;
            if (JsonValue::Parse(whoami.body, whoJson, err))
            {
                std::string user = whoJson.GetString("name");
                std::string authType = whoJson.GetString("type");
                if (!user.empty())
                {
                    res.hardwareOrAccountInfo = "HF Account: " + user + (authType.empty() ? "" : " (" + authType + ")");
                }
            }
        }
    }

    std::string listErr;
    res.discoveredModels = ListModels(listErr, cancelFlag);
    if (cancelFlag && cancelFlag->load())
    {
        res.message = "Connection test cancelled.";
        return res;
    }
    if (!listErr.empty())
    {
        res.message = listErr;
        return res;
    }

    res.ok = true;
    std::ostringstream os;
    os << m_cfg.displayName << " connected. " << res.discoveredModels.size() << " models discovered.";
    res.message = os.str();
    return res;
}

std::vector<ModelInfo> OpenAICompatProvider::ListModels(std::string& errorOut, const std::atomic<bool>* cancelFlag)
{
    std::vector<ModelInfo> models;
    if (m_cfg.baseUrl.empty())
    {
        errorOut = "Base URL is empty.";
        return models;
    }
    if (m_cfg.kind != ProviderKind::HuggingFace && m_cfg.apiToken.empty())
    {
        errorOut = m_cfg.displayName + " API token is not configured.";
        return models;
    }

    std::string url = BuildUrl("/models");
    auto headers = BuildHeaders();
    if (m_cfg.kind == ProviderKind::Gemini)
    {
        url = "https://generativelanguage.googleapis.com/v1beta/models?key=" + m_cfg.apiToken;
        headers.erase("Authorization");
    }

    HttpResponse http = HttpClient::Request(
        "GET",
        url,
        headers,
        "",
        20,
        cancelFlag);

    if (http.cancelled)
    {
        errorOut = "Cancelled.";
        return models;
    }
    if (!http.transportOk)
    {
        errorOut = "Network error listing models: " + http.errorMessage;
        return models;
    }
    if (http.statusCode == 401 || http.statusCode == 403)
    {
        errorOut = m_cfg.displayName + " authentication failed (HTTP " + std::to_string(http.statusCode) + ").";
        return models;
    }
    if (http.statusCode < 200 || http.statusCode >= 300)
    {
        errorOut = m_cfg.displayName + " /models failed (HTTP " + std::to_string(http.statusCode) + "): " + ExtractApiError(http.body, http.statusCode);
        return models;
    }

    JsonValue root;
    std::string parseErr;
    if (!JsonValue::Parse(http.body, root, parseErr))
    {
        errorOut = "Malformed /models JSON: " + parseErr;
        return models;
    }

    const JsonValue* data = root.Get("data");
    if (!data && m_cfg.kind == ProviderKind::Gemini)
    {
        data = root.Get("models");
    }
    if (!data || !data->IsArray())
    {
        errorOut = "Unexpected /models response format.";
        return models;
    }

    for (const auto& item : data->arrVal)
    {
        if (!item.IsObject()) continue;
        std::string id = (m_cfg.kind == ProviderKind::Gemini)
            ? item.GetString("name")
            : item.GetString("id");
        if (id.empty()) continue;

        if (m_cfg.kind == ProviderKind::Gemini)
        {
            const JsonValue* methods = item.Get("supportedGenerationMethods");
            bool supportsChat = false;
            if (methods && methods->IsArray())
            {
                for (const auto& mth : methods->arrVal)
                {
                    if (mth.IsString() && mth.strVal == "generateContent")
                    {
                        supportsChat = true;
                        break;
                    }
                }
            }
            if (!supportsChat) continue;
        }

        ModelInfo m;
        m.provider = m_cfg.kind;
        m.providerLabel = m_cfg.displayName;
        m.id = id;
        m.name = id;

        if (m_cfg.kind == ProviderKind::HuggingFace)
        {
            const JsonValue* providersArr = item.Get("providers");
            if (providersArr && providersArr->IsArray() && !providersArr->arrVal.empty())
            {
                bool anyLive = false;
                bool anyFree = false;
                int maxCtx = 0;
                double bestIn = -1.0;
                double bestOut = -1.0;
                std::vector<std::string> liveNames;

                for (const auto& p : providersArr->arrVal)
                {
                    if (!p.IsObject()) continue;
                    std::string status = p.GetString("status");
                    if (status == "live")
                    {
                        anyLive = true;
                        std::string pname = p.GetString("provider_name", p.GetString("provider"));
                        if (!pname.empty()) liveNames.push_back(pname);
                    }
                    int ctx = static_cast<int>(p.GetNumber("context_length", 0));
                    if (ctx > maxCtx) maxCtx = ctx;
                    if (p.GetBool("is_free", false)) anyFree = true;

                    const JsonValue* pricing = p.Get("pricing");
                    if (pricing && pricing->IsObject())
                    {
                        double inP = pricing->GetNumber("input", -1.0);
                        double outP = pricing->GetNumber("output", -1.0);
                        if (inP >= 0.0 && (bestIn < 0.0 || inP < bestIn))
                        {
                            bestIn = inP;
                            bestOut = outP;
                        }
                    }
                }

                m.contextWindow = maxCtx;
                m.isAvailable = anyLive;
                m.availabilityStatus = anyLive ? "live" : "unavailable";
                m.inputPricePer1M = bestIn;
                m.outputPricePer1M = bestOut;

                if (anyFree)
                {
                    m.costTier = CostTier::FreeTier;
                    m.pricingInfo = "Free tier available";
                }
                else if (bestIn >= 0.0)
                {
                    m.costTier = CostTier::PaidOrCredits;
                    m.pricingInfo = FormatPrice(bestIn, bestOut) + " (HF monthly free credits apply if available)";
                }
                else
                {
                    m.costTier = CostTier::LimitedFreeQuota;
                    m.pricingInfo = "HF Inference Providers (credits/quota)";
                }

                if (!liveNames.empty())
                {
                    std::ostringstream pos;
                    pos << "Providers: ";
                    for (size_t i = 0; i < liveNames.size() && i < 4; ++i)
                    {
                        if (i > 0) pos << ", ";
                        pos << liveNames[i];
                    }
                    if (liveNames.size() > 4) pos << " (+" << (liveNames.size() - 4) << ")";
                    m.rateLimitInfo = pos.str();
                }
            }
            else
            {
                m.isAvailable = true;
                m.availabilityStatus = "listed";
                m.costTier = CostTier::LimitedFreeQuota;
                m.pricingInfo = "HF Router";
            }
        }
        else if (m_cfg.kind == ProviderKind::Gemini)
        {
            // Google AI Studio OpenAI-compat /models may prefix IDs with "models/"
            if (m.id.rfind("models/", 0) == 0)
            {
                m.id = m.id.substr(7);
                m.name = m.id;
            }
            m.contextWindow = static_cast<int>(item.GetNumber("context_window", 1048576));
            m.isAvailable = true;
            m.availabilityStatus = "live";
            m.costTier = CostTier::LimitedFreeQuota;
            m.pricingInfo = "Google AI Studio Free Tier (RPM/RPD limits; paid if billing enabled)";
            m.rateLimitInfo = "Gemini API free-tier rate limits apply";
        }
        else if (m_cfg.kind == ProviderKind::OpenRouter)
        {
            m.contextWindow = static_cast<int>(item.GetNumber("context_length", 0));
            std::string displayName = item.GetString("name");
            if (!displayName.empty()) m.name = displayName;
            m.isAvailable = true;
            m.availabilityStatus = "live";

            const JsonValue* pricing = item.Get("pricing");
            std::string pIn = pricing ? pricing->GetString("prompt", "") : "";
            std::string pOut = pricing ? pricing->GetString("completion", "") : "";
            bool isFree = (pIn == "0" && pOut == "0") || (m.id.size() >= 5 && m.id.compare(m.id.size() - 5, 5, ":free") == 0);
            if (isFree)
            {
                m.costTier = CostTier::FreeTier;
                m.pricingInfo = "OpenRouter Free Tier ($0/tok, rate-limited)";
            }
            else
            {
                m.costTier = CostTier::PaidOrCredits;
                m.pricingInfo = "OpenRouter Paid / Credits";
            }
            m.rateLimitInfo = "OpenRouter rate limits apply";
        }
        else if (m_cfg.kind == ProviderKind::Groq)
        {
            m.contextWindow = static_cast<int>(item.GetNumber("context_window", 0));
            bool active = item.GetBool("active", true);
            m.isAvailable = active;
            m.availabilityStatus = active ? "live" : "inactive";
            m.costTier = CostTier::LimitedFreeQuota;
            m.pricingInfo = "Groq Free Tier (RPM/TPM rate-limited)";
            m.rateLimitInfo = "Groq free-tier rate limits apply";
        }
        else if (m_cfg.kind == ProviderKind::Cerebras)
        {
            m.contextWindow = static_cast<int>(item.GetNumber("context_window", 0));
            m.isAvailable = true;
            m.availabilityStatus = "live";
            m.costTier = CostTier::LimitedFreeQuota;
            m.pricingInfo = "Cerebras Free Tier (rate-limited)";
            m.rateLimitInfo = "Cerebras free-tier token/req limits apply";
        }
        else
        {
            m.contextWindow = static_cast<int>(item.GetNumber("context_window", 0));
            m.isAvailable = true;
            m.availabilityStatus = "live";
            m.costTier = CostTier::Unknown;
            m.pricingInfo = "Custom OpenAI-Compatible Endpoint";
        }

        models.push_back(std::move(m));
    }

    return models;
}

} // namespace nova
