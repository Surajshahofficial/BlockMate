#include "json_mini.h"

#include <cctype>
#include <cstdlib>
#include <iomanip>
#include <sstream>

namespace nova
{
namespace
{

class Parser
{
public:
    explicit Parser(const std::string& s) : m_s(s), m_pos(0) {}

    bool ParseValue(JsonValue& out, std::string& err)
    {
        SkipWs();
        if (m_pos >= m_s.size())
        {
            err = "Unexpected end of JSON";
            return false;
        }
        char c = m_s[m_pos];
        if (c == '{') return ParseObject(out, err);
        if (c == '[') return ParseArray(out, err);
        if (c == '"')
        {
            std::string str;
            if (!ParseString(str, err)) return false;
            out = JsonValue::MakeString(std::move(str));
            return true;
        }
        if (c == 't' && m_s.compare(m_pos, 4, "true") == 0)
        {
            m_pos += 4;
            out = JsonValue::MakeBool(true);
            return true;
        }
        if (c == 'f' && m_s.compare(m_pos, 5, "false") == 0)
        {
            m_pos += 5;
            out = JsonValue::MakeBool(false);
            return true;
        }
        if (c == 'n' && m_s.compare(m_pos, 4, "null") == 0)
        {
            m_pos += 4;
            out = JsonValue::MakeNull();
            return true;
        }
        if (c == '-' || std::isdigit(static_cast<unsigned char>(c)))
        {
            return ParseNumber(out, err);
        }
        err = std::string("Unexpected character in JSON: ") + c;
        return false;
    }

    void SkipWs()
    {
        while (m_pos < m_s.size() && std::isspace(static_cast<unsigned char>(m_s[m_pos])))
            ++m_pos;
    }

    bool AtEnd() const { return m_pos >= m_s.size(); }

private:
    bool ParseObject(JsonValue& out, std::string& err)
    {
        out = JsonValue::MakeObject();
        ++m_pos; // '{'
        SkipWs();
        if (m_pos < m_s.size() && m_s[m_pos] == '}')
        {
            ++m_pos;
            return true;
        }
        while (m_pos < m_s.size())
        {
            SkipWs();
            if (m_pos >= m_s.size() || m_s[m_pos] != '"')
            {
                err = "Expected string key in JSON object";
                return false;
            }
            std::string key;
            if (!ParseString(key, err)) return false;
            SkipWs();
            if (m_pos >= m_s.size() || m_s[m_pos] != ':')
            {
                err = "Expected ':' after JSON key";
                return false;
            }
            ++m_pos;
            JsonValue val;
            if (!ParseValue(val, err)) return false;
            out.objVal[std::move(key)] = std::move(val);
            SkipWs();
            if (m_pos >= m_s.size())
            {
                err = "Unterminated JSON object";
                return false;
            }
            if (m_s[m_pos] == '}')
            {
                ++m_pos;
                return true;
            }
            if (m_s[m_pos] != ',')
            {
                err = "Expected ',' or '}' in JSON object";
                return false;
            }
            ++m_pos;
        }
        err = "Unterminated JSON object";
        return false;
    }

    bool ParseArray(JsonValue& out, std::string& err)
    {
        out = JsonValue::MakeArray();
        ++m_pos; // '['
        SkipWs();
        if (m_pos < m_s.size() && m_s[m_pos] == ']')
        {
            ++m_pos;
            return true;
        }
        while (m_pos < m_s.size())
        {
            JsonValue val;
            if (!ParseValue(val, err)) return false;
            out.arrVal.push_back(std::move(val));
            SkipWs();
            if (m_pos >= m_s.size())
            {
                err = "Unterminated JSON array";
                return false;
            }
            if (m_s[m_pos] == ']')
            {
                ++m_pos;
                return true;
            }
            if (m_s[m_pos] != ',')
            {
                err = "Expected ',' or ']' in JSON array";
                return false;
            }
            ++m_pos;
        }
        err = "Unterminated JSON array";
        return false;
    }

    static void AppendUtf8(std::string& out, unsigned int cp)
    {
        if (cp <= 0x7F)
        {
            out.push_back(static_cast<char>(cp));
        }
        else if (cp <= 0x7FF)
        {
            out.push_back(static_cast<char>(0xC0 | ((cp >> 6) & 0x1F)));
            out.push_back(static_cast<char>(0x80 | (cp & 0x3F)));
        }
        else if (cp <= 0xFFFF)
        {
            out.push_back(static_cast<char>(0xE0 | ((cp >> 12) & 0x0F)));
            out.push_back(static_cast<char>(0x80 | ((cp >> 6) & 0x3F)));
            out.push_back(static_cast<char>(0x80 | (cp & 0x3F)));
        }
        else
        {
            out.push_back(static_cast<char>(0xF0 | ((cp >> 18) & 0x07)));
            out.push_back(static_cast<char>(0x80 | ((cp >> 12) & 0x3F)));
            out.push_back(static_cast<char>(0x80 | ((cp >> 6) & 0x3F)));
            out.push_back(static_cast<char>(0x80 | (cp & 0x3F)));
        }
    }

    bool ParseHex4(unsigned int& code, std::string& err)
    {
        if (m_pos + 4 > m_s.size())
        {
            err = "Incomplete \\uXXXX escape";
            return false;
        }
        code = 0;
        for (int i = 0; i < 4; ++i)
        {
            char h = m_s[m_pos++];
            code <<= 4;
            if (h >= '0' && h <= '9') code |= (h - '0');
            else if (h >= 'a' && h <= 'f') code |= (h - 'a' + 10);
            else if (h >= 'A' && h <= 'F') code |= (h - 'A' + 10);
            else { err = "Invalid hex in \\uXXXX"; return false; }
        }
        return true;
    }

    bool ParseString(std::string& out, std::string& err)
    {
        ++m_pos; // '"'
        out.clear();
        while (m_pos < m_s.size())
        {
            char c = m_s[m_pos++];
            if (c == '"') return true;
            if (c == '\\')
            {
                if (m_pos >= m_s.size())
                {
                    err = "Unterminated escape";
                    return false;
                }
                char esc = m_s[m_pos++];
                switch (esc)
                {
                    case '"': out.push_back('"'); break;
                    case '\\': out.push_back('\\'); break;
                    case '/': out.push_back('/'); break;
                    case 'b': out.push_back('\b'); break;
                    case 'f': out.push_back('\f'); break;
                    case 'n': out.push_back('\n'); break;
                    case 'r': out.push_back('\r'); break;
                    case 't': out.push_back('\t'); break;
                    case 'u':
                    {
                        unsigned int cp = 0;
                        if (!ParseHex4(cp, err)) return false;
                        if (cp >= 0xD800 && cp <= 0xDBFF && m_pos + 2 <= m_s.size() && m_s[m_pos] == '\\' && m_s[m_pos + 1] == 'u')
                        {
                            m_pos += 2;
                            unsigned int low = 0;
                            if (!ParseHex4(low, err)) return false;
                            cp = 0x10000 + (((cp - 0xD800) << 10) | (low - 0xDC00));
                        }
                        AppendUtf8(out, cp);
                        break;
                    }
                    default:
                        err = "Invalid JSON escape";
                        return false;
                }
            }
            else
            {
                out.push_back(c);
            }
        }
        err = "Unterminated JSON string";
        return false;
    }

    bool ParseNumber(JsonValue& out, std::string& err)
    {
        const char* start = m_s.c_str() + m_pos;
        char* end = nullptr;
        double val = std::strtod(start, &end);
        if (end == start)
        {
            err = "Invalid JSON number";
            return false;
        }
        m_pos += static_cast<size_t>(end - start);
        out = JsonValue::MakeNumber(val);
        return true;
    }

    const std::string& m_s;
    size_t m_pos;
};

void EscapeString(std::ostringstream& os, const std::string& s)
{
    os << '"';
    for (unsigned char c : s)
    {
        switch (c)
        {
            case '"': os << "\\\""; break;
            case '\\': os << "\\\\"; break;
            case '\b': os << "\\b"; break;
            case '\f': os << "\\f"; break;
            case '\n': os << "\\n"; break;
            case '\r': os << "\\r"; break;
            case '\t': os << "\\t"; break;
            default:
                if (c < 0x20)
                {
                    os << "\\u00" << std::hex << std::setw(2) << std::setfill('0') << static_cast<int>(c) << std::dec;
                }
                else
                {
                    os << static_cast<char>(c);
                }
                break;
        }
    }
    os << '"';
}

} // namespace

bool JsonValue::Parse(const std::string& input, JsonValue& out, std::string& err)
{
    Parser p(input);
    if (!p.ParseValue(out, err)) return false;
    p.SkipWs();
    if (!p.AtEnd())
    {
        err = "Trailing characters after JSON value";
        return false;
    }
    return true;
}

std::string JsonValue::Dump() const
{
    std::ostringstream os;
    switch (type)
    {
        case Type::Null: os << "null"; break;
        case Type::Bool: os << (boolVal ? "true" : "false"); break;
        case Type::Number: os << numVal; break;
        case Type::String: EscapeString(os, strVal); break;
        case Type::Array:
        {
            os << '[';
            for (size_t i = 0; i < arrVal.size(); ++i)
            {
                if (i > 0) os << ',';
                os << arrVal[i].Dump();
            }
            os << ']';
            break;
        }
        case Type::Object:
        {
            os << '{';
            bool first = true;
            for (const auto& kv : objVal)
            {
                if (!first) os << ',';
                first = false;
                EscapeString(os, kv.first);
                os << ':';
                os << kv.second.Dump();
            }
            os << '}';
            break;
        }
    }
    return os.str();
}

} // namespace nova
