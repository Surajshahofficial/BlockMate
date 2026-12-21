#ifndef NOVA_OLLAMA_PROVIDER_H
#define NOVA_OLLAMA_PROVIDER_H

#include "provider_interface.h"

#include <string>

namespace nova
{

struct OllamaConfig
{
    std::string endpoint = "http://127.0.0.1:11434";
    int timeoutSeconds = 90;
};

class OllamaProvider : public ProviderInterface
{
public:
    explicit OllamaProvider(OllamaConfig cfg = {});

    void UpdateConfig(OllamaConfig cfg);
    const OllamaConfig& GetConfig() const { return m_cfg; }

    ProviderKind GetKind() const override { return ProviderKind::Ollama; }
    std::string GetDisplayName() const override { return "Ollama (Local)"; }
    bool IsLocal() const override { return true; }
    bool IsConfigured() const override { return !m_cfg.endpoint.empty(); }

    AIResponse GenerateAnswer(const AIRequest& req, const std::atomic<bool>* cancelFlag = nullptr) override;
    ConnectionTestResult TestConnection(const std::atomic<bool>* cancelFlag = nullptr) override;
    std::vector<ModelInfo> ListModels(std::string& errorOut, const std::atomic<bool>* cancelFlag = nullptr) override;

    static std::string GetHardwareCompatibilitySummary();

private:
    std::string BuildUrl(const std::string& path) const;
    OllamaConfig m_cfg;
};

} // namespace nova

#endif // NOVA_OLLAMA_PROVIDER_H
