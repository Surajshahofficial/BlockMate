#ifndef NOVA_AI_ENGINE_H
#define NOVA_AI_ENGINE_H

#include "core/nova_types.h"
#include "providers/local_llama_manager.h"
#include "providers/ollama_provider.h"
#include "providers/openai_compat_provider.h"
#include "providers/provider_interface.h"
#include "storage/settings_manager.h"

#include <atomic>
#include <memory>
#include <string>
#include <vector>

namespace nova
{

class AIEngine
{
public:
    AIEngine();

    void ApplySettings(const NovaSettings& settings);
    const NovaSettings& GetSettings() const { return m_settings; }

    ProviderInterface* GetProvider(ProviderKind kind);
    const ProviderInterface* GetProvider(ProviderKind kind) const;

    AIResponse ExecuteRequest(const AIRequest& req, const std::atomic<bool>* cancelFlag = nullptr);
    ConnectionTestResult TestProviderConnection(ProviderKind kind, const std::atomic<bool>* cancelFlag = nullptr);
    std::vector<ModelInfo> ListProviderModels(ProviderKind kind, std::string& errorOut, const std::atomic<bool>* cancelFlag = nullptr);

    static std::vector<ModelInfo> GetVerifiedModelCatalogue();

private:
    bool IsFreeOrLocalProvider(ProviderKind kind) const;
    AIResponse ExecuteWithRetry(ProviderInterface* provider, const AIRequest& req, const std::atomic<bool>* cancelFlag);

    NovaSettings m_settings;
    std::unique_ptr<OpenAICompatProvider> m_hf;
    std::unique_ptr<OpenAICompatProvider> m_gemini;
    std::unique_ptr<OpenAICompatProvider> m_groq;
    std::unique_ptr<OpenAICompatProvider> m_cerebras;
    std::unique_ptr<OpenAICompatProvider> m_openrouter;
    std::unique_ptr<OpenAICompatProvider> m_custom;
    std::unique_ptr<OllamaProvider> m_ollama;
    std::unique_ptr<LocalLlamaManager> m_localLlama;
    std::unique_ptr<OpenAICompatProvider> m_localLlamaClient;
};

} // namespace nova

#endif // NOVA_AI_ENGINE_H
