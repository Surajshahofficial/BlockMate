#include "response_parser.h"

#include <sstream>

namespace nova
{

std::vector<ResponseSegment> ResponseParser::Parse(const std::string& markdownText)
{
    std::vector<ResponseSegment> segments;
    std::istringstream iss(markdownText);
    std::string line;

    bool inCode = false;
    std::string currentLang;
    std::ostringstream buffer;

    auto flush = [&](bool code)
    {
        std::string text = buffer.str();
        while (!text.empty() && (text.back() == '\n' || text.back() == '\r'))
        {
            text.pop_back();
        }
        if (!text.empty())
        {
            ResponseSegment seg;
            seg.isCode = code;
            seg.language = code ? currentLang : "";
            seg.content = std::move(text);
            segments.push_back(std::move(seg));
        }
        buffer.str("");
        buffer.clear();
    };

    while (std::getline(iss, line))
    {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line.rfind("```", 0) == 0)
        {
            if (!inCode)
            {
                flush(false);
                inCode = true;
                currentLang = line.substr(3);
            }
            else
            {
                flush(true);
                inCode = false;
                currentLang.clear();
            }
        }
        else
        {
            buffer << line << "\n";
        }
    }
    flush(inCode);
    return segments;
}

std::string ResponseParser::ExtractInsertableCode(const std::string& markdownText)
{
    auto segs = Parse(markdownText);
    std::ostringstream out;
    bool anyCode = false;
    for (const auto& s : segs)
    {
        if (s.isCode)
        {
            if (anyCode) out << "\n\n";
            out << s.content;
            anyCode = true;
        }
    }
    return anyCode ? out.str() : markdownText;
}

} // namespace nova
