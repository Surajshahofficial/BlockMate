#ifndef NOVA_OPENAI_COMPAT_PROVIDER_H
#define NOVA_OPENAI_COMPAT_PROVIDER_H

#include "provider_interface.h"

#include <map>
#include <string>

namespace nova
{

struct OpenAICompatConfig
{
    ProviderKind kind = ProviderKind::HuggingFace;
    std::string displayName = "Hugging Face";
    std::string baseUrl = "https://router.huggingface.co/v1";
    std::string apiToken;
    bool verifyModelBeforeInference = true;
    int timeoutSeconds = 60;
};

class OpenAICompatProvider : public ProviderInterface
{
public:
    explicit OpenAICompatProvider(OpenAICompatConfig cfg);

    void UpdateConfig(OpenAICompatConfig cfg);
    const OpenAICompatConfig& GetConfig() const { return m_cfg; }

    ProviderKind GetKind() const override { return m_cfg.kind; }
    std::string GetDisplayName() const override { return m_cfg.displayName; }
    bool IsLocal() const override
    {
        return m_cfg.baseUrl.find("127.0.0.1") != std::string::npos ||
               m_cfg.baseUrl.find("localhost") != std::string::npos;
    }
    bool IsConfigured() const override
    {
        if (m_cfg.baseUrl.empty()) return false;
        return IsLocal() || !m_cfg.apiToken.empty();
    }

    AIResponse GenerateAnswer(const AIRequest& req, const std::atomic<bool>* cancelFlag = nullptr) override;
    ConnectionTestResult TestConnection(const std::atomic<bool>* cancelFlag = nullptr) override;
    std::vector<ModelInfo> ListModels(std::string& errorOut, const std::atomic<bool>* cancelFlag = nullptr) override;

private:
    std::string BuildUrl(const std::string& path) const;
    std::map<std::string, std::string> BuildHeaders() const;
    static std::string ExtractApiError(const std::string& body, int httpStatus);

    OpenAICompatConfig m_cfg;
};

} // namespace nova

#endif // NOVA_OPENAI_COMPAT_PROVIDER_H
