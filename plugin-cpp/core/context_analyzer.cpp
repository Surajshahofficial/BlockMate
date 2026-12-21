#include "context_analyzer.h"

#include <algorithm>
#include <cctype>
#include <sstream>

namespace nova
{
namespace
{

std::string LowerExt(const std::string& fileName)
{
    auto dot = fileName.find_last_of('.');
    if (dot == std::string::npos) return "";
    std::string ext = fileName.substr(dot + 1);
    std::transform(ext.begin(), ext.end(), ext.begin(), [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
    return ext;
}

std::string TruncateBounded(const std::string& s, size_t maxChars)
{
    if (s.size() <= maxChars) return s;
    return s.substr(0, maxChars) + "\n... [truncated to max context size]";
}

} // namespace

std::string ContextAnalyzer::DetectLanguage(const std::string& fileName, const std::string& codeSnippet)
{
    std::string ext = LowerExt(fileName);
    if (ext == "c") return "C";
    if (ext == "cpp" || ext == "cc" || ext == "cxx" || ext == "hpp" || ext == "hh" || ext == "hxx") return "C++";
    if (ext == "h") return "C/C++ Header";
    if (ext == "py") return "Python";
    if (ext == "java") return "Java";
    if (ext == "js" || ext == "ts") return "JavaScript/TypeScript";

    if (codeSnippet.find("std::") != std::string::npos ||
        codeSnippet.find("#include <iostream>") != std::string::npos ||
        codeSnippet.find("class ") != std::string::npos ||
        codeSnippet.find("template<") != std::string::npos)
    {
        return "C++";
    }
    if (codeSnippet.find("printf(") != std::string::npos ||
        codeSnippet.find("#include <stdio.h>") != std::string::npos)
    {
        return "C";
    }
    return "C/C++";
}

AIRequest ContextAnalyzer::BuildRequest(
    const std::string& questionText,
    const std::string& selectedCode,
    const std::string& surroundingCode,
    const std::string& fileName,
    TaskKind taskKind,
    const NovaSettings& settings)
{
    AIRequest req;
    req.language = DetectLanguage(fileName, selectedCode.empty() ? surroundingCode : selectedCode);
    req.fileName = fileName;
    req.taskKind = taskKind;
    req.selectedText = selectedCode;
    req.includeSurroundingCode = settings.allowSurroundingCode;
    req.timeoutSeconds = settings.requestTimeoutSeconds;

    if (settings.processingMode == ProcessingMode::Local)
    {
        req.provider = ProviderKind::Ollama;
        req.modelId = settings.localModelId;
    }
    else
    {
        req.provider = settings.activeProvider;
        req.modelId = (settings.activeProvider == ProviderKind::Ollama)
            ? settings.localModelId
            : settings.selectedModelId;
    }

    std::ostringstream sys;
    sys << "You are NOVA AI, a direct, precise coding assistant inside Code::Blocks IDE.\n"
        << "Language: " << req.language << ". Task: " << TaskKindToString(taskKind) << ".\n"
        << "Rules:\n"
        << "- Give the exact answer to the user's question with zero filler or conversational fluff.\n"
        << "- For code generation or bug fixes: output clean, compiling, ready-to-insert code inside a single fenced code block (```" << (req.language == "C" ? "c" : "cpp") << " ... ```).\n"
        << "- Do NOT add unnecessary inline comments inside generated code unless the user asks for comments.\n"
        << "- If fixing an error, briefly state the bug in 1-2 sentences and provide the complete corrected code.\n"
        << "- Never invent APIs or libraries.";
    req.systemPrompt = sys.str();

    size_t maxChars = settings.maxContextChars > 500 ? static_cast<size_t>(settings.maxContextChars) : 4000;
    std::ostringstream usr;
    usr << questionText;

    if (!selectedCode.empty())
    {
        usr << "\n\nSelected code:\n```" << (req.language == "C" ? "c" : "cpp") << "\n"
            << TruncateBounded(selectedCode, maxChars)
            << "\n```";
    }

    if (settings.allowSurroundingCode && !surroundingCode.empty() && surroundingCode != selectedCode)
    {
        size_t rem = maxChars > selectedCode.size() ? (maxChars - selectedCode.size()) : (maxChars / 2);
        if (rem > 200)
        {
            usr << "\n\nAuthorized surrounding context:\n```" << (req.language == "C" ? "c" : "cpp") << "\n"
                << TruncateBounded(surroundingCode, rem)
                << "\n```";
        }
    }

    req.userQuestion = usr.str();
    return req;
}

} // namespace nova
