#include "ollama_provider.h"

#include "core/json_mini.h"
#include "providers/http_client.h"

#ifdef _WIN32
#include <windows.h>
#endif

#include <algorithm>
#include <chrono>
#include <iomanip>
#include <sstream>

namespace nova
{

OllamaProvider::OllamaProvider(OllamaConfig cfg)
    : m_cfg(std::move(cfg))
{
}

void OllamaProvider::UpdateConfig(OllamaConfig cfg)
{
    m_cfg = std::move(cfg);
}

std::string OllamaProvider::BuildUrl(const std::string& path) const
{
    std::string base = m_cfg.endpoint;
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

std::string OllamaProvider::GetHardwareCompatibilitySummary()
{
#ifdef _WIN32
    MEMORYSTATUSEX mem{};
    mem.dwLength = sizeof(mem);
    double totalGb = 0.0;
    double availGb = 0.0;
    if (GlobalMemoryStatusEx(&mem))
    {
        totalGb = static_cast<double>(mem.ullTotalPhys) / (1024.0 * 1024.0 * 1024.0);
        availGb = static_cast<double>(mem.ullAvailPhys) / (1024.0 * 1024.0 * 1024.0);
    }
    SYSTEM_INFO sys{};
    GetSystemInfo(&sys);
    std::ostringstream os;
    os << std::fixed << std::setprecision(1)
       << "System RAM: " << totalGb << " GB (" << availGb << " GB free), CPU Threads: " << sys.dwNumberOfProcessors;
    if (totalGb < 8.0)
        os << " — Recommended local models: 1B-3B quantized (e.g. qwen2.5-coder:1.5b / 3b).";
    else if (totalGb < 16.0)
        os << " — Recommended local models: up to 7B-8B Q4 (e.g. qwen2.5-coder:7b).";
    else
        os << " — Recommended local models: 7B-14B+ Q4/Q5.";
    return os.str();
#else
    return "Local hardware detection available on Windows.";
#endif
}

AIResponse OllamaProvider::GenerateAnswer(const AIRequest& req, const std::atomic<bool>* cancelFlag)
{
    AIResponse out;
    out.providerUsed = ProviderKind::Ollama;
    out.providerName = "Ollama (Local)";
    out.modelUsed = req.modelId;

    if (req.modelId.empty())
    {
        out.errorMessage = "No local Ollama model selected.";
        return out;
    }

    auto start = std::chrono::steady_clock::now();

    JsonValue bodyObj = JsonValue::MakeObject();
    bodyObj.objVal["model"] = JsonValue::MakeString(req.modelId);
    bodyObj.objVal["stream"] = JsonValue::MakeBool(false);

    JsonValue options = JsonValue::MakeObject();
    options.objVal["temperature"] = JsonValue::MakeNumber(req.isRegeneration ? std::min(0.7, req.temperature + 0.25) : req.temperature);
    if (req.maxTokens > 0)
    {
        options.objVal["num_predict"] = JsonValue::MakeNumber(req.maxTokens);
    }
    bodyObj.objVal["options"] = std::move(options);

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

    std::map<std::string, std::string> headers;
    headers["Content-Type"] = "application/json";

    int timeoutSec = req.timeoutSeconds > 0 ? req.timeoutSeconds : m_cfg.timeoutSeconds;
    HttpResponse http = HttpClient::Request("POST", BuildUrl("/api/chat"), headers, bodyObj.Dump(), timeoutSec, cancelFlag);

    auto end = std::chrono::steady_clock::now();
    out.latencyMs = std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count();
    out.httpStatus = http.statusCode;

    if (http.cancelled)
    {
        out.cancelled = true;
        out.errorMessage = "Request cancelled by user.";
        return out;
    }
    if (!http.transportOk)
    {
        out.errorMessage = "Ollama is unreachable at " + m_cfg.endpoint + " (" + http.errorMessage + "). Ensure Ollama is running.";
        return out;
    }
    if (http.statusCode == 404)
    {
        out.modelUnavailable = true;
        out.errorMessage = "Ollama model '" + req.modelId + "' is not pulled locally. Run: ollama pull " + req.modelId;
        return out;
    }
    if (http.statusCode < 200 || http.statusCode >= 300)
    {
        out.errorMessage = "Ollama returned HTTP " + std::to_string(http.statusCode) + ": " + http.body;
        return out;
    }

    JsonValue respJson;
    std::string parseErr;
    if (!JsonValue::Parse(http.body, respJson, parseErr))
    {
        out.errorMessage = "Malformed Ollama JSON response: " + parseErr;
        return out;
    }

    const JsonValue* msg = respJson.Get("message");
    if (!msg || !msg->IsObject())
    {
        out.errorMessage = "Ollama response missing 'message' field.";
        return out;
    }

    std::string content = msg->GetString("content");
    if (content.empty())
    {
        out.errorMessage = "Ollama returned an empty response.";
        return out;
    }

    out.success = true;
    out.text = std::move(content);
    out.usageSummary = "Local inference (0 cloud tokens)";
    return out;
}

ConnectionTestResult OllamaProvider::TestConnection(const std::atomic<bool>* cancelFlag)
{
    ConnectionTestResult res;
    res.hardwareOrAccountInfo = GetHardwareCompatibilitySummary();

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
    os << "Ollama connected at " << m_cfg.endpoint << ". " << res.discoveredModels.size() << " local model(s) installed.";
    res.message = os.str();
    return res;
}

std::vector<ModelInfo> OllamaProvider::ListModels(std::string& errorOut, const std::atomic<bool>* cancelFlag)
{
    std::vector<ModelInfo> models;
    std::map<std::string, std::string> headers;
    HttpResponse http = HttpClient::Request("GET", BuildUrl("/api/tags"), headers, "", 10, cancelFlag);

    if (http.cancelled)
    {
        errorOut = "Cancelled.";
        return models;
    }
    if (!http.transportOk)
    {
        errorOut = "Ollama not reachable at " + m_cfg.endpoint + ": " + http.errorMessage;
        return models;
    }
    if (http.statusCode < 200 || http.statusCode >= 300)
    {
        errorOut = "Ollama /api/tags failed (HTTP " + std::to_string(http.statusCode) + ")";
        return models;
    }

    JsonValue root;
    std::string parseErr;
    if (!JsonValue::Parse(http.body, root, parseErr))
    {
        errorOut = "Malformed Ollama /api/tags JSON: " + parseErr;
        return models;
    }

    const JsonValue* arr = root.Get("models");
    if (!arr || !arr->IsArray())
    {
        return models;
    }

    for (const auto& item : arr->arrVal)
    {
        if (!item.IsObject()) continue;
        std::string name = item.GetString("name");
        if (name.empty()) continue;

        double sizeBytes = item.GetNumber("size", 0.0);
        double sizeGb = sizeBytes / (1024.0 * 1024.0 * 1024.0);

        ModelInfo m;
        m.provider = ProviderKind::Ollama;
        m.providerLabel = "Ollama (Local)";
        m.id = name;
        m.name = name;
        m.capabilities = "local,chat,code";
        m.isAvailable = true;
        m.availabilityStatus = "installed";
        m.costTier = CostTier::LocalFree;
        m.pricingInfo = "Local (Free, private)";

        std::ostringstream ros;
        ros << std::fixed << std::setprecision(1) << "Disk size: " << sizeGb << " GB";
        m.rateLimitInfo = ros.str();
        models.push_back(std::move(m));
    }

    return models;
}

} // namespace nova
