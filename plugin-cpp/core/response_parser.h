#ifndef NOVA_RESPONSE_PARSER_H
#define NOVA_RESPONSE_PARSER_H

#include <string>
#include <vector>

namespace nova
{

struct ResponseSegment
{
    bool isCode = false;
    std::string language;
    std::string content;
};

class ResponseParser
{
public:
    static std::vector<ResponseSegment> Parse(const std::string& markdownText);
    static std::string ExtractInsertableCode(const std::string& markdownText);
};

} // namespace nova

#endif // NOVA_RESPONSE_PARSER_H
