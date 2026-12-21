#include "question_detector.h"

#include <algorithm>
#include <cctype>
#include <sstream>

namespace nova
{
namespace
{

std::string Trim(const std::string& s)
{
    size_t b = 0;
    while (b < s.size() && std::isspace(static_cast<unsigned char>(s[b]))) ++b;
    size_t e = s.size();
    while (e > b && std::isspace(static_cast<unsigned char>(s[e - 1]))) --e;
    return s.substr(b, e - b);
}

std::string ToLower(std::string s)
{
    std::transform(s.begin(), s.end(), s.begin(), [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
    return s;
}

bool HasAny(const std::string& lower, const std::vector<std::string>& keywords)
{
    for (const auto& k : keywords)
    {
        if (lower.find(k) != std::string::npos) return true;
    }
    return false;
}

} // namespace

bool QuestionDetector::ExtractNovaMarker(const std::string& text, std::string& outQuestion)
{
    std::istringstream iss(text);
    std::string line;
    while (std::getline(iss, line))
    {
        std::string lower = ToLower(line);
        size_t pos = lower.find("nova:");
        size_t prefixLen = 5;
        if (pos == std::string::npos)
        {
            pos = lower.find("blockmate:");
            prefixLen = 10;
        }
        if (pos == std::string::npos) continue;

        // Ensure it is inside a comment (// or /*)
        size_t slashPos = line.find("//");
        size_t blockPos = line.find("/*");
        if ((slashPos != std::string::npos && slashPos < pos) ||
            (blockPos != std::string::npos && blockPos < pos))
        {
            std::string q = line.substr(pos + prefixLen);
            size_t endBlock = q.find("*/");
            if (endBlock != std::string::npos) q = q.substr(0, endBlock);
            q = Trim(q);
            if (!q.empty())
            {
                outQuestion = q;
                return true;
            }
        }
    }
    return false;
}

TaskKind QuestionDetector::ClassifyTask(const std::string& question, const std::string& code)
{
    std::string q = ToLower(question);
    if (HasAny(q, {"debug", "error", "bug", "fix", "crash", "segfault", "wrong", "why does", "issue", "warning"}))
        return TaskKind::DebugCode;
    if (HasAny(q, {"explain", "what does", "how does", "understand", "walkthrough", "trace"}))
        return TaskKind::ExplainCode;
    if (HasAny(q, {"analyze", "review", "complexity", "big o", "optimize", "refactor", "security", "leak"}))
        return TaskKind::AnalyzeCode;
    if (HasAny(q, {"write", "implement", "generate", "create", "function", "program", "code for", "algorithm"}))
        return TaskKind::GenerateCode;

    if (!code.empty() && question.empty())
        return TaskKind::AnalyzeCode;

    return TaskKind::GeneralQuestion;
}

DetectedQuery QuestionDetector::Detect(
    const std::string& manualInput,
    const std::string& selectedText,
    const std::string& currentLineText,
    const std::string& nearbyLines,
    bool autoDetectMarkers)
{
    DetectedQuery dq;

    std::string manual = Trim(manualInput);
    std::string selected = Trim(selectedText);

    if (!manual.empty())
    {
        dq.hasQuery = true;
        dq.questionText = manual;
        dq.codeSnippet = selected;
        dq.fromSelection = !selected.empty();
        dq.taskKind = ClassifyTask(dq.questionText, dq.codeSnippet);
        return dq;
    }

    if (autoDetectMarkers)
    {
        std::string markerQ;
        if (!selected.empty() && ExtractNovaMarker(selected, markerQ))
        {
            dq.hasQuery = true;
            dq.fromMarker = true;
            dq.fromSelection = true;
            dq.questionText = markerQ;
            dq.codeSnippet = selected;
            dq.taskKind = ClassifyTask(dq.questionText, dq.codeSnippet);
            return dq;
        }
        if (ExtractNovaMarker(currentLineText, markerQ))
        {
            dq.hasQuery = true;
            dq.fromMarker = true;
            dq.questionText = markerQ;
            dq.codeSnippet = Trim(nearbyLines);
            dq.taskKind = ClassifyTask(dq.questionText, dq.codeSnippet);
            return dq;
        }
    }

    if (!selected.empty())
    {
        dq.hasQuery = true;
        dq.fromSelection = true;
        // Check if selection looks like prose question or code
        bool looksLikeCode = (selected.find(';') != std::string::npos ||
                              selected.find('{') != std::string::npos ||
                              selected.find("#include") != std::string::npos ||
                              selected.find("int ") != std::string::npos ||
                              selected.find("void ") != std::string::npos);
        if (looksLikeCode)
        {
            dq.codeSnippet = selected;
            dq.questionText = "Analyze and explain this code, and point out any potential bugs or improvements.";
            dq.taskKind = TaskKind::AnalyzeCode;
        }
        else
        {
            dq.questionText = selected;
            dq.taskKind = ClassifyTask(dq.questionText, "");
        }
        return dq;
    }

    return dq;
}

} // namespace nova
