#include "http_client.h"

#ifdef _WIN32
#include <windows.h>
#include <winhttp.h>
#endif

#include <algorithm>
#include <cctype>
#include <sstream>

namespace nova
{
namespace
{

#ifdef _WIN32
std::wstring Utf8ToWide(const std::string& s)
{
    if (s.empty()) return L"";
    int len = MultiByteToWideChar(CP_UTF8, 0, s.data(), static_cast<int>(s.size()), nullptr, 0);
    if (len <= 0) return L"";
    std::wstring w(static_cast<size_t>(len), L'\0');
    MultiByteToWideChar(CP_UTF8, 0, s.data(), static_cast<int>(s.size()), &w[0], len);
    return w;
}

std::string FormatWinError(DWORD err)
{
    LPWSTR buf = nullptr;
    DWORD flags = FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS;
    HMODULE winhttpMod = GetModuleHandleW(L"winhttp.dll");
    if (err >= 12000 && err < 13000 && winhttpMod)
    {
        flags |= FORMAT_MESSAGE_FROM_HMODULE;
    }
    DWORD len = FormatMessageW(flags, winhttpMod, err, 0, reinterpret_cast<LPWSTR>(&buf), 0, nullptr);
    std::string result;
    if (len > 0 && buf)
    {
        int utf8Len = WideCharToMultiByte(CP_UTF8, 0, buf, static_cast<int>(len), nullptr, 0, nullptr, nullptr);
        if (utf8Len > 0)
        {
            result.resize(static_cast<size_t>(utf8Len));
            WideCharToMultiByte(CP_UTF8, 0, buf, static_cast<int>(len), &result[0], utf8Len, nullptr, nullptr);
        }
        LocalFree(buf);
    }
    while (!result.empty() && (result.back() == '\r' || result.back() == '\n' || result.back() == ' '))
    {
        result.pop_back();
    }
    if (result.empty())
    {
        std::ostringstream os;
        os << "WinHTTP error " << err;
        result = os.str();
    }
    return result;
}
#endif

} // namespace

HttpResponse HttpClient::Request(
    const std::string& method,
    const std::string& url,
    const std::map<std::string, std::string>& headers,
    const std::string& body,
    int timeoutSeconds,
    const std::atomic<bool>* cancelFlag)
{
    HttpResponse resp;

#ifndef _WIN32
    resp.errorMessage = "WinHTTP client is only implemented on Windows.";
    return resp;
#else
    if (cancelFlag && cancelFlag->load())
    {
        resp.cancelled = true;
        resp.errorMessage = "Request cancelled.";
        return resp;
    }

    std::wstring wUrl = Utf8ToWide(url);
    URL_COMPONENTS urlComp{};
    urlComp.dwStructSize = sizeof(urlComp);
    wchar_t hostBuf[256] = {};
    wchar_t pathBuf[2048] = {};
    urlComp.lpszHostName = hostBuf;
    urlComp.dwHostNameLength = 256;
    urlComp.lpszUrlPath = pathBuf;
    urlComp.dwUrlPathLength = 2048;

    if (!WinHttpCrackUrl(wUrl.c_str(), static_cast<DWORD>(wUrl.size()), 0, &urlComp))
    {
        resp.errorMessage = "Invalid URL: " + FormatWinError(GetLastError());
        return resp;
    }

    HINTERNET hSession = WinHttpOpen(
        L"NOVA-AI-CodeBlocks/1.0",
        WINHTTP_ACCESS_TYPE_AUTOMATIC_PROXY,
        WINHTTP_NO_PROXY_NAME,
        WINHTTP_NO_PROXY_BYPASS,
        0);
    if (!hSession)
    {
        resp.errorMessage = "WinHttpOpen failed: " + FormatWinError(GetLastError());
        return resp;
    }

    int msTimeout = std::max(3, timeoutSeconds) * 1000;
    WinHttpSetTimeouts(hSession, msTimeout, msTimeout, msTimeout, msTimeout);

    HINTERNET hConnect = WinHttpConnect(hSession, hostBuf, urlComp.nPort, 0);
    if (!hConnect)
    {
        resp.errorMessage = "Connection failed: " + FormatWinError(GetLastError());
        WinHttpCloseHandle(hSession);
        return resp;
    }

    DWORD flags = (urlComp.nScheme == INTERNET_SCHEME_HTTPS) ? WINHTTP_FLAG_SECURE : 0;
    std::wstring wMethod = Utf8ToWide(method);
    HINTERNET hRequest = WinHttpOpenRequest(
        hConnect,
        wMethod.c_str(),
        pathBuf,
        nullptr,
        WINHTTP_NO_REFERER,
        WINHTTP_DEFAULT_ACCEPT_TYPES,
        flags);

    if (!hRequest)
    {
        resp.errorMessage = "WinHttpOpenRequest failed: " + FormatWinError(GetLastError());
        WinHttpCloseHandle(hConnect);
        WinHttpCloseHandle(hSession);
        return resp;
    }

    std::wstring headerBlock;
    for (const auto& kv : headers)
    {
        headerBlock += Utf8ToWide(kv.first + ": " + kv.second + "\r\n");
    }

    BOOL sent = WinHttpSendRequest(
        hRequest,
        headerBlock.empty() ? WINHTTP_NO_ADDITIONAL_HEADERS : headerBlock.c_str(),
        headerBlock.empty() ? 0 : static_cast<DWORD>(headerBlock.size()),
        body.empty() ? WINHTTP_NO_REQUEST_DATA : const_cast<char*>(body.data()),
        static_cast<DWORD>(body.size()),
        static_cast<DWORD>(body.size()),
        0);

    if (!sent)
    {
        resp.errorMessage = "Send failed: " + FormatWinError(GetLastError());
        WinHttpCloseHandle(hRequest);
        WinHttpCloseHandle(hConnect);
        WinHttpCloseHandle(hSession);
        return resp;
    }

    if (cancelFlag && cancelFlag->load())
    {
        resp.cancelled = true;
        resp.errorMessage = "Request cancelled.";
        WinHttpCloseHandle(hRequest);
        WinHttpCloseHandle(hConnect);
        WinHttpCloseHandle(hSession);
        return resp;
    }

    if (!WinHttpReceiveResponse(hRequest, nullptr))
    {
        resp.errorMessage = "Receive failed: " + FormatWinError(GetLastError());
        WinHttpCloseHandle(hRequest);
        WinHttpCloseHandle(hConnect);
        WinHttpCloseHandle(hSession);
        return resp;
    }

    DWORD statusCode = 0;
    DWORD statusSize = sizeof(statusCode);
    WinHttpQueryHeaders(
        hRequest,
        WINHTTP_QUERY_STATUS_CODE | WINHTTP_QUERY_FLAG_NUMBER,
        WINHTTP_HEADER_NAME_BY_INDEX,
        &statusCode,
        &statusSize,
        WINHTTP_NO_HEADER_INDEX);
    resp.statusCode = static_cast<int>(statusCode);

    wchar_t retryBuf[64] = {};
    DWORD retrySize = sizeof(retryBuf);
    if (WinHttpQueryHeaders(hRequest, WINHTTP_QUERY_RETRY_AFTER, WINHTTP_HEADER_NAME_BY_INDEX, retryBuf, &retrySize, WINHTTP_NO_HEADER_INDEX))
    {
        resp.retryAfterSeconds = _wtoi(retryBuf);
    }

    std::string outBody;
    DWORD available = 0;
    while (WinHttpQueryDataAvailable(hRequest, &available) && available > 0)
    {
        if (cancelFlag && cancelFlag->load())
        {
            resp.cancelled = true;
            resp.errorMessage = "Request cancelled.";
            WinHttpCloseHandle(hRequest);
            WinHttpCloseHandle(hConnect);
            WinHttpCloseHandle(hSession);
            return resp;
        }
        std::string chunk(available, '\0');
        DWORD bytesRead = 0;
        if (!WinHttpReadData(hRequest, &chunk[0], available, &bytesRead))
        {
            break;
        }
        outBody.append(chunk.data(), bytesRead);
    }

    resp.body = std::move(outBody);
    resp.transportOk = true;

    WinHttpCloseHandle(hRequest);
    WinHttpCloseHandle(hConnect);
    WinHttpCloseHandle(hSession);
    return resp;
#endif
}

} // namespace nova
