#ifndef NOVA_PROVIDER_INTERFACE_H
#define NOVA_PROVIDER_INTERFACE_H

#include "core/nova_types.h"

#include <atomic>
#include <string>
#include <vector>

namespace nova
{

class ProviderInterface
{
public:
    virtual ~ProviderInterface() = default;

    virtual ProviderKind GetKind() const = 0;
    virtual std::string GetDisplayName() const = 0;
    virtual bool IsLocal() const = 0;
    virtual bool IsConfigured() const = 0;

    virtual AIResponse GenerateAnswer(const AIRequest& req, const std::atomic<bool>* cancelFlag = nullptr) = 0;
    virtual AIResponse AnalyzeCode(const AIRequest& req, const std::atomic<bool>* cancelFlag = nullptr)
    {
        AIRequest r = req;
        r.taskKind = TaskKind::AnalyzeCode;
        return GenerateAnswer(r, cancelFlag);
    }
    virtual AIResponse ExplainCode(const AIRequest& req, const std::atomic<bool>* cancelFlag = nullptr)
    {
        AIRequest r = req;
        r.taskKind = TaskKind::ExplainCode;
        return GenerateAnswer(r, cancelFlag);
    }
    virtual AIResponse DebugCode(const AIRequest& req, const std::atomic<bool>* cancelFlag = nullptr)
    {
        AIRequest r = req;
        r.taskKind = TaskKind::DebugCode;
        return GenerateAnswer(r, cancelFlag);
    }
    virtual AIResponse RegenerateAnswer(const AIRequest& req, const std::atomic<bool>* cancelFlag = nullptr)
    {
        AIRequest r = req;
        r.isRegeneration = true;
        return GenerateAnswer(r, cancelFlag);
    }

    virtual ConnectionTestResult TestConnection(const std::atomic<bool>* cancelFlag = nullptr) = 0;
    virtual std::vector<ModelInfo> ListModels(std::string& errorOut, const std::atomic<bool>* cancelFlag = nullptr) = 0;
};

} // namespace nova

#endif // NOVA_PROVIDER_INTERFACE_H
