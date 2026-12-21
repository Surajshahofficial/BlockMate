#include "history_manager.h"

#include <chrono>
#include <ctime>
#include <iomanip>
#include <sstream>

namespace nova
{

void HistoryManager::AddEntry(HistoryEntry entry)
{
    if (entry.timestamp.empty())
    {
        auto now = std::chrono::system_clock::now();
        std::time_t t = std::chrono::system_clock::to_time_t(now);
        std::tm tmBuf{};
#ifdef _WIN32
        localtime_s(&tmBuf, &t);
#else
        localtime_r(&t, &tmBuf);
#endif
        std::ostringstream os;
        os << std::put_time(&tmBuf, "%Y-%m-%d %H:%M:%S");
        entry.timestamp = os.str();
    }
    if (entry.id.empty())
    {
        entry.id = std::to_string(m_entries.size() + 1) + "-" + entry.timestamp;
    }

    m_entries.insert(m_entries.begin(), std::move(entry));
    if (m_entries.size() > kMaxEntries)
    {
        m_entries.resize(kMaxEntries);
    }
}

void HistoryManager::Clear()
{
    m_entries.clear();
}

} // namespace nova
