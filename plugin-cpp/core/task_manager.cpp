#include "task_manager.h"

namespace nova
{

wxDEFINE_EVENT(wxEVT_NOVA_AI_COMPLETED, wxCommandEvent);
wxDEFINE_EVENT(wxEVT_NOVA_TEST_COMPLETED, wxCommandEvent);
wxDEFINE_EVENT(wxEVT_NOVA_MODELS_COMPLETED, wxCommandEvent);

TaskManager::TaskManager(wxEvtHandler* targetHandler)
    : m_target(targetHandler)
{
}

TaskManager::~TaskManager()
{
    CancelCurrent();
    JoinWorker();
}

void TaskManager::UpdateSettings(const NovaSettings& settings)
{
    std::lock_guard<std::mutex> lk(m_mutex);
    m_engine.ApplySettings(settings);
}

const NovaSettings& TaskManager::GetSettings() const
{
    return m_engine.GetSettings();
}

void TaskManager::CancelCurrent()
{
    m_cancelFlag.store(true);
}

void TaskManager::JoinWorker()
{
    if (m_worker.joinable())
    {
        m_worker.join();
    }
}

void TaskManager::StartAIRequest(const AIRequest& req)
{
    CancelCurrent();
    JoinWorker();

    m_cancelFlag.store(false);
    m_busy.store(true);

    m_worker = std::thread([this, req]()
    {
        AIResponse resp;
        {
            resp = m_engine.ExecuteRequest(req, &m_cancelFlag);
        }
        {
            std::lock_guard<std::mutex> lk(m_mutex);
            m_lastResponse = std::move(resp);
        }
        m_busy.store(false);
        if (m_target)
        {
            auto* evt = new wxCommandEvent(wxEVT_NOVA_AI_COMPLETED);
            wxQueueEvent(m_target, evt);
        }
    });
}

void TaskManager::StartConnectionTest(ProviderKind kind)
{
    CancelCurrent();
    JoinWorker();

    m_cancelFlag.store(false);
    m_busy.store(true);

    m_worker = std::thread([this, kind]()
    {
        ConnectionTestResult res = m_engine.TestProviderConnection(kind, &m_cancelFlag);
        {
            std::lock_guard<std::mutex> lk(m_mutex);
            m_lastTest = std::move(res);
        }
        m_busy.store(false);
        if (m_target)
        {
            auto* evt = new wxCommandEvent(wxEVT_NOVA_TEST_COMPLETED);
            wxQueueEvent(m_target, evt);
        }
    });
}

void TaskManager::StartListModels(ProviderKind kind)
{
    CancelCurrent();
    JoinWorker();

    m_cancelFlag.store(false);
    m_busy.store(true);

    m_worker = std::thread([this, kind]()
    {
        std::string err;
        std::vector<ModelInfo> models = m_engine.ListProviderModels(kind, err, &m_cancelFlag);
        {
            std::lock_guard<std::mutex> lk(m_mutex);
            m_lastModels = std::move(models);
            m_lastModelsErr = std::move(err);
        }
        m_busy.store(false);
        if (m_target)
        {
            auto* evt = new wxCommandEvent(wxEVT_NOVA_MODELS_COMPLETED);
            wxQueueEvent(m_target, evt);
        }
    });
}

AIResponse TaskManager::TakeLastAIResponse()
{
    std::lock_guard<std::mutex> lk(m_mutex);
    return m_lastResponse;
}

ConnectionTestResult TaskManager::TakeLastTestResult()
{
    std::lock_guard<std::mutex> lk(m_mutex);
    return m_lastTest;
}

std::vector<ModelInfo> TaskManager::TakeLastModels(std::string& errOut)
{
    std::lock_guard<std::mutex> lk(m_mutex);
    errOut = m_lastModelsErr;
    return m_lastModels;
}

} // namespace nova
