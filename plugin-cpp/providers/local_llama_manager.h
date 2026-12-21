#ifndef NOVA_LOCAL_LLAMA_MANAGER_H
#define NOVA_LOCAL_LLAMA_MANAGER_H

#include <string>
#include <vector>

namespace nova
{

class LocalLlamaManager
{
public:
    LocalLlamaManager() = default;
    ~LocalLlamaManager();

    static std::string GetLocalFolder();
    static std::string FindServerExecutable();
    static std::vector<std::string> FindGgufModels();
    static std::string GetSystemRamInfo();

    bool EnsureStarted(const std::string& ggufPath, std::string& errorOut, int port = 18080);
    void Stop();
    bool IsRunning() const;
    std::string GetEndpointUrl() const;
    const std::string& GetActiveModelPath() const { return m_activeModelPath; }

private:
    void* m_processHandle = nullptr;
    int m_port = 18080;
    std::string m_activeModelPath;
};

} // namespace nova

#endif // NOVA_LOCAL_LLAMA_MANAGER_H
