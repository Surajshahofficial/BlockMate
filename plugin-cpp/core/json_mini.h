#ifndef NOVA_JSON_MINI_H
#define NOVA_JSON_MINI_H

#include <map>
#include <string>
#include <vector>

namespace nova
{

struct JsonValue
{
    enum class Type
    {
        Null,
        Bool,
        Number,
        String,
        Array,
        Object
    };

    Type type = Type::Null;
    bool boolVal = false;
    double numVal = 0.0;
    std::string strVal;
    std::vector<JsonValue> arrVal;
    std::map<std::string, JsonValue> objVal;

    static JsonValue MakeNull() { return JsonValue{}; }
    static JsonValue MakeBool(bool b) { JsonValue v; v.type = Type::Bool; v.boolVal = b; return v; }
    static JsonValue MakeNumber(double n) { JsonValue v; v.type = Type::Number; v.numVal = n; return v; }
    static JsonValue MakeString(std::string s) { JsonValue v; v.type = Type::String; v.strVal = std::move(s); return v; }
    static JsonValue MakeArray() { JsonValue v; v.type = Type::Array; return v; }
    static JsonValue MakeObject() { JsonValue v; v.type = Type::Object; return v; }

    bool IsNull() const { return type == Type::Null; }
    bool IsBool() const { return type == Type::Bool; }
    bool IsNumber() const { return type == Type::Number; }
    bool IsString() const { return type == Type::String; }
    bool IsArray() const { return type == Type::Array; }
    bool IsObject() const { return type == Type::Object; }

    const JsonValue* Get(const std::string& key) const
    {
        if (type != Type::Object) return nullptr;
        auto it = objVal.find(key);
        return (it != objVal.end()) ? &it->second : nullptr;
    }

    std::string GetString(const std::string& key, const std::string& def = "") const
    {
        const JsonValue* v = Get(key);
        return (v && v->IsString()) ? v->strVal : def;
    }

    double GetNumber(const std::string& key, double def = 0.0) const
    {
        const JsonValue* v = Get(key);
        return (v && v->IsNumber()) ? v->numVal : def;
    }

    bool GetBool(const std::string& key, bool def = false) const
    {
        const JsonValue* v = Get(key);
        return (v && v->IsBool()) ? v->boolVal : def;
    }

    static bool Parse(const std::string& input, JsonValue& out, std::string& err);
    std::string Dump() const;
};

} // namespace nova

#endif // NOVA_JSON_MINI_H
