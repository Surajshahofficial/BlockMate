#ifndef NOVA_CONTEXT_ANALYZER_H
#define NOVA_CONTEXT_ANALYZER_H

#include "core/nova_types.h"
#include "storage/settings_manager.h"

#include <string>

namespace nova
{

class ContextAnalyzer
{
public:
    static std::string DetectLanguage(const std::string& fileName, const std::string& codeSnippet);
    static AIRequest BuildRequest(
        const std::string& questionText,
        const std::string& selectedCode,
        const std::string& surroundingCode,
        const std::string& fileName,
        TaskKind taskKind,
        const NovaSettings& settings);
};

} // namespace nova

#endif // NOVA_CONTEXT_ANALYZER_H
