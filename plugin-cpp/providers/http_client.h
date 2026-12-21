#ifndef NOVA_HTTP_CLIENT_H
#define NOVA_HTTP_CLIENT_H

#include <atomic>
#include <map>
#include <string>

namespace nova
{

struct HttpResponse
{
    bool transportOk = false;
    bool cancelled = false;
    int statusCode = 0;
    int retryAfterSeconds = 0;
    std::string body;
    std::string errorMessage;
};

class HttpClient
{
public:
    static HttpResponse Request(
        const std::string& method,
        const std::string& url,
        const std::map<std::string, std::string>& headers,
        const std::string& body,
        int timeoutSeconds,
        const std::atomic<bool>* cancelFlag = nullptr);
};

} // namespace nova

#endif // NOVA_HTTP_CLIENT_H
