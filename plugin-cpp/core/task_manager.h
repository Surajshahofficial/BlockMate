#ifndef NOVA_TASK_MANAGER_H
#define NOVA_TASK_MANAGER_H

#include "core/ai_engine.h"
#include "core/nova_types.h"

#include <atomic>
#include <functional>
#include <memory>
#include <mutex>
#include <thread>
#include <wx/event.h>

namespace nova
{

wxDECLARE_EVENT(wxEVT_NOVA_AI_COMPLETED, wxCommandEvent);
wxDECLARE_EVENT(wxEVT_NOVA_TEST_COMPLETED, wxCommandEvent);
wxDECLARE_EVENT(wxEVT_NOVA_MODELS_COMPLETED, wxCommandEvent);

class TaskManager
{
public:
    explicit TaskManager(wxEvtHandler* targetHandler);
    ~TaskManager();

    void UpdateSettings(const NovaSettings& settings);
    const NovaSettings& GetSettings() const;

    bool IsBusy() const { return m_busy.load(); }
    void CancelCurrent();

    void StartAIRequest(const AIRequest& req);
    void StartConnectionTest(ProviderKind kind);
    void StartListModels(ProviderKind kind);

    // Thread-safe retrieval of latest results when wxEVT_NOVA_* fires
    AIResponse TakeLastAIResponse();
    ConnectionTestResult TakeLastTestResult();
    std::vector<ModelInfo> TakeLastModels(std::string& errOut);

private:
    void JoinWorker();

    wxEvtHandler* m_target;
    AIEngine m_engine;
    std::atomic<bool> m_busy{false};
    std::atomic<bool> m_cancelFlag{false};
    std::thread m_worker;

    std::mutex m_mutex;
    AIResponse m_lastResponse;
    ConnectionTestResult m_lastTest;
    std::vector<ModelInfo> m_lastModels;
    std::string m_lastModelsErr;
};

} // namespace nova

#endif // NOVA_TASK_MANAGER_H
