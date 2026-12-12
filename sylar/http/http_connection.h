#ifndef __SYLAR_HTTP_CONNECTION_H__
#define __SYLAR_HTTP_CONNECTION_H__

#include "sylar/socket_stream.h"
#include "sylar/uri.h"
#include "http.h"

#include <map>

namespace sylar
{
namespace http
{

struct HttpResult
{
    using ptr = std::shared_ptr<HttpResult>;

    enum class Error{
        OK = 0,
        INVALID_URL = 1,
        IVNALID_HOST = 2,
        CONNECT_FAIL = 3,
        SEND_CLOSE_BY_PEER = 4,     // 远端关闭
        SEND_SOCKET_ERROR = 5,
        TIMEOUT = 6,
        CREATE_SOCKET_ERROR = 7,
    };

    HttpResult(int _result, HttpResponse::ptr _rsp, const std::string& _err)
        : result(_result)
        , response(_rsp)
        , error(_err)
    {}

    int result;
    HttpResponse::ptr response;
    std::string error;
};

/**
 * @brief HTTP客户端类
 */
class HttpConnection : public SocketStream
{
public:
    using ptr = std::shared_ptr<HttpConnection>;
    
    static HttpResult::ptr DoGet(const std::string& url
        , uint64_t timeout_ms
        , const std::map<std::string, std::string>& headers = {}
        , const std::string& body = "");

    static HttpResult::ptr DoGet(Uri::ptr uri
        , uint64_t timeout_ms
        , const std::map<std::string, std::string>& headers = {}
        , const std::string& body = "");

    static HttpResult::ptr DoPost(const std::string& url
        , uint64_t timeout_ms
        , const std::map<std::string, std::string>& headers = {}
        , const std::string& body = "");

    static HttpResult::ptr DoPost(Uri::ptr uri
        , uint64_t timeout_ms
        , const std::map<std::string, std::string>& headers = {}
        , const std::string& body = "");

    static HttpResult::ptr DoRequeset(HttpMethod method
        , const std::string& url
        , uint64_t timeout_ms
        , const std::map<std::string, std::string>& headers = {}
        , const std::string& body = "");

    static HttpResult::ptr DoRequeset(HttpMethod method
        , Uri::ptr uri
        , uint64_t timeout_ms
        , const std::map<std::string, std::string>& headers = {}
        , const std::string& body = "");

    static HttpResult::ptr DoRequeset(HttpRequest::ptr req
        , Uri::ptr uri
        , uint64_t timeout_ms);

    // owner 是否掌握所有权s
    HttpConnection(Socket::ptr sock, bool owner = true);

    // 接收Http响应
    HttpResponse::ptr recvResponse();
    // 发送HTTP请求
    int sendRequest(HttpRequest::ptr req);

private:
};

} // namespace http
} // namespace sylar


#endif