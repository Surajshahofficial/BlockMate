#ifndef NOVA_HISTORY_MANAGER_H
#define NOVA_HISTORY_MANAGER_H

#include "core/nova_types.h"

#include <vector>

namespace nova
{

class HistoryManager
{
public:
    void AddEntry(HistoryEntry entry);
    const std::vector<HistoryEntry>& GetEntries() const { return m_entries; }
    void Clear();

private:
    std::vector<HistoryEntry> m_entries;
    static constexpr size_t kMaxEntries = 100;
};

} // namespace nova

#endif // NOVA_HISTORY_MANAGER_H
