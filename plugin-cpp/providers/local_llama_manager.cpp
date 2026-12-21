#include "local_llama_manager.h"

#include "providers/http_client.h"

#ifdef _WIN32
#include <windows.h>
#endif

#include <chrono>
#include <filesystem>
#include <iomanip>
#include <sstream>
#include <thread>

namespace fs = std::filesystem;

namespace nova
{

LocalLlamaManager::~LocalLlamaManager()
{
    Stop();
}

std::string LocalLlamaManager::GetLocalFolder()
{
#ifdef _WIN32
    wchar_t exePath[MAX_PATH] = {};
    if (GetModuleFileNameW(nullptr, exePath, MAX_PATH) > 0)
    {
        fs::path cbDir = fs::path(exePath).parent_path();
        fs::path localDir = cbDir / "share" / "CodeBlocks" / "BlockMateLocal";
        return localDir.string();
    }
#endif
    return "E:/CodeBlocks/share/CodeBlocks/BlockMateLocal";
}

std::string LocalLlamaManager::FindServerExecutable()
{
    fs::path p = fs::path(GetLocalFolder()) / "llama-server.exe";
    if (fs::exists(p)) return p.string();
    return "";
}

std::vector<std::string> LocalLlamaManager::FindGgufModels()
{
    std::vector<std::string> models;
    std::error_code ec;
    fs::path dir(GetLocalFolder());
    if (!fs::exists(dir, ec)) return models;

    for (const auto& entry : fs::directory_iterator(dir, ec))
    {
        if (entry.is_regular_file(ec) && entry.path().extension() == ".gguf")
        {
            models.push_back(entry.path().string());
        }
    }
    return models;
}

std::string LocalLlamaManager::GetSystemRamInfo()
{
#ifdef _WIN32
    MEMORYSTATUSEX mem{};
    mem.dwLength = sizeof(mem);
    if (GlobalMemoryStatusEx(&mem))
    {
        double totalGb = static_cast<double>(mem.ullTotalPhys) / (1024.0 * 1024.0 * 1024.0);
        double availGb = static_cast<double>(mem.ullAvailPhys) / (1024.0 * 1024.0 * 1024.0);
        std::ostringstream os;
        os << std::fixed << std::setprecision(1) << totalGb << " GB RAM (" << availGb << " GB free)";
        return os.str();
    }
#endif
    return "Local CPU/RAM";
}

bool LocalLlamaManager::IsRunning() const
{
#ifdef _WIN32
    if (!m_processHandle) return false;
    DWORD code = 0;
    if (GetExitCodeProcess(static_cast<HANDLE>(m_processHandle), &code))
    {
        return code == STILL_ACTIVE;
    }
#endif
    return false;
}

std::string LocalLlamaManager::GetEndpointUrl() const
{
    return "http://127.0.0.1:" + std::to_string(m_port) + "/v1";
}

void LocalLlamaManager::Stop()
{
#ifdef _WIN32
    if (m_processHandle)
    {
        HANDLE h = static_cast<HANDLE>(m_processHandle);
        TerminateProcess(h, 0);
        WaitForSingleObject(h, 2000);
        CloseHandle(h);
        m_processHandle = nullptr;
    }
#endif
    m_activeModelPath.clear();
}

bool LocalLlamaManager::EnsureStarted(const std::string& ggufPath, std::string& errorOut, int port)
{
    if (IsRunning() && m_activeModelPath == ggufPath && m_port == port)
    {
        return true;
    }
    Stop();

    std::string serverExe = FindServerExecutable();
    if (serverExe.empty())
    {
        errorOut = "Built-in llama-server.exe not found in " + GetLocalFolder();
        return false;
    }

    std::string modelToUse = ggufPath;
    if (modelToUse.empty())
    {
        auto found = FindGgufModels();
        if (found.empty())
        {
            errorOut = "No .gguf model found in " + GetLocalFolder() +
                       ". Place a .gguf model (e.g. qwen2.5-coder-1.5b-instruct-q4_k_m.gguf) in that folder to run 100% offline.";
            return false;
        }
        modelToUse = found.front();
    }

#ifdef _WIN32
    m_port = port;
    std::string cmd = "\"" + serverExe + "\" -m \"" + modelToUse +
                      "\" --host 127.0.0.1 --port " + std::to_string(port) + " -c 4096";

    std::wstring wCmd(cmd.begin(), cmd.end());
    STARTUPINFOW si{};
    si.cb = sizeof(si);
    si.dwFlags = STARTF_USESHOWWINDOW;
    si.wShowWindow = SW_HIDE;
    PROCESS_INFORMATION pi{};

    if (!CreateProcessW(nullptr, &wCmd[0], nullptr, nullptr, FALSE, CREATE_NO_WINDOW, nullptr, nullptr, &si, &pi))
    {
        errorOut = "Failed to start built-in llama-server.exe.";
        return false;
    }
    CloseHandle(pi.hThread);
    m_processHandle = pi.hProcess;
    m_activeModelPath = modelToUse;

    // Wait briefly until local server responds on /v1/models (up to 15 seconds)
    for (int i = 0; i < 30; ++i)
    {
        if (!IsRunning())
        {
            errorOut = "Built-in llama-server exited unexpectedly. Check available RAM (" + GetSystemRamInfo() + ").";
            Stop();
            return false;
        }
        HttpResponse r = HttpClient::Request("GET", GetEndpointUrl() + "/models", {}, "", 2);
        if (r.transportOk && r.statusCode == 200)
        {
            return true;
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(500));
    }

    errorOut = "Timed out waiting for built-in local AI server to load model into RAM.";
    return false;
#else
    (void)ggufPath;
    errorOut = "Built-in llama.cpp launcher is Windows-only.";
    return false;
#endif
}

} // namespace nova
