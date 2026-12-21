#ifndef NOVA_SECRET_STORE_H
#define NOVA_SECRET_STORE_H

#include <string>

namespace nova
{

class SecretStore
{
public:
    static bool SaveToken(const std::string& keyName, const std::string& token);
    static std::string LoadToken(const std::string& keyName);
    static bool DeleteToken(const std::string& keyName);
    static bool HasToken(const std::string& keyName);
};

} // namespace nova

#endif // NOVA_SECRET_STORE_H
