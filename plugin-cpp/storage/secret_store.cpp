#include "secret_store.h"

#ifdef _WIN32
#include <windows.h>
#include <wincred.h>
#endif

namespace nova
{
namespace
{

#ifdef _WIN32
std::wstring BuildTargetName(const std::string& keyName)
{
    std::string full = "NovaAI_CodeBlocks_" + keyName;
    int len = MultiByteToWideChar(CP_UTF8, 0, full.data(), static_cast<int>(full.size()), nullptr, 0);
    std::wstring w(static_cast<size_t>(len), L'\0');
    MultiByteToWideChar(CP_UTF8, 0, full.data(), static_cast<int>(full.size()), &w[0], len);
    return w;
}
#endif

} // namespace

bool SecretStore::SaveToken(const std::string& keyName, const std::string& token)
{
#ifdef _WIN32
    if (token.empty())
    {
        return DeleteToken(keyName);
    }
    std::wstring target = BuildTargetName(keyName);
    CREDENTIALW cred{};
    cred.Type = CRED_TYPE_GENERIC;
    cred.TargetName = const_cast<LPWSTR>(target.c_str());
    cred.CredentialBlobSize = static_cast<DWORD>(token.size());
    cred.CredentialBlob = reinterpret_cast<LPBYTE>(const_cast<char*>(token.data()));
    cred.Persist = CRED_PERSIST_LOCAL_MACHINE;
    cred.UserName = const_cast<LPWSTR>(L"NovaAI");
    return CredWriteW(&cred, 0) == TRUE;
#else
    (void)keyName;
    (void)token;
    return false;
#endif
}

std::string SecretStore::LoadToken(const std::string& keyName)
{
#ifdef _WIN32
    std::wstring target = BuildTargetName(keyName);
    PCREDENTIALW pCred = nullptr;
    if (!CredReadW(target.c_str(), CRED_TYPE_GENERIC, 0, &pCred) || !pCred)
    {
        return "";
    }
    std::string result;
    if (pCred->CredentialBlob && pCred->CredentialBlobSize > 0)
    {
        result.assign(reinterpret_cast<const char*>(pCred->CredentialBlob), pCred->CredentialBlobSize);
    }
    CredFree(pCred);
    return result;
#else
    (void)keyName;
    return "";
#endif
}

bool SecretStore::DeleteToken(const std::string& keyName)
{
#ifdef _WIN32
    std::wstring target = BuildTargetName(keyName);
    return CredDeleteW(target.c_str(), CRED_TYPE_GENERIC, 0) == TRUE;
#else
    (void)keyName;
    return false;
#endif
}

bool SecretStore::HasToken(const std::string& keyName)
{
    return !LoadToken(keyName).empty();
}

} // namespace nova
