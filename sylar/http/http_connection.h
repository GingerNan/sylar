#ifndef __SYLAR_HTTP_CONNECTION_H__
#define __SYLAR_HTTP_CONNECTION_H__

#include "sylar/streams/socket_stream.h"
#include "sylar/uri.h"
#include "sylar/mutex.h"
#include "http.h"

#include <map>
#include <list>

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
        SEND_CLOSE_BY_PEER = 4,     // 连接被对端关闭
        SEND_SOCKET_ERROR = 5,
        TIMEOUT = 6,
        CREATE_SOCKET_ERROR = 7,
        POOL_GET_CONNECTION = 8,    // 从连接池中取连接失败
        POOL_INVALID_CONNECTION = 9,
    };

    HttpResult(int _result, HttpResponse::ptr _rsp, const std::string& _err)
        : result(_result)
        , response(_rsp)
        , error(_err)
    {}

    std::string toString() const;

    int result;                     // 错误码
    HttpResponse::ptr response;     // HTTP响应结构体
    std::string error;              // 错误描述
};

class HttpConnectionPool;
/**
 * @brief HTTP客户端类
 */
class HttpConnection : public SocketStream
{
    friend class HttpConnectionPool;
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
    ~HttpConnection();

    // 接收Http响应
    HttpResponse::ptr recvResponse();
    // 发送HTTP请求
    int sendRequest(HttpRequest::ptr req);

private:
    uint64_t m_createTime = 0;
    uint64_t m_request = 0;
};

class HttpConnectionPool
{
public:
    using ptr = std::shared_ptr<HttpConnectionPool>;
    using MutexType = Mutex;

    HttpConnectionPool(const std::string& host
                    , const std::string& vhost
                    , uint32_t port
                    , uint32_t max_size
                    , uint32_t max_alive_time
                    , uint32_t max_request);

    HttpConnection::ptr getConnection();

    HttpResult::ptr doGet(const std::string& url
                        , uint64_t timeout_ms
                        , const std::map<std::string, std::string>& headers = {}
                        , const std::string& body = "");

    HttpResult::ptr doGet(Uri::ptr uri
                        , uint64_t timeout_ms
                        , const std::map<std::string, std::string>& headers = {}
                        , const std::string& body = "");

    HttpResult::ptr doPost(const std::string& url
                        , uint64_t timeout_ms
                        , const std::map<std::string, std::string>& headers = {}
                        , const std::string& body = "");

    HttpResult::ptr doPost(Uri::ptr uri
                        , uint64_t timeout_ms
                        , const std::map<std::string, std::string>& headers = {}
                        , const std::string& body = "");

    HttpResult::ptr doRequeset(HttpMethod method
                        , const std::string& url
                        , uint64_t timeout_ms
                        , const std::map<std::string, std::string>& headers = {}
                        , const std::string& body = "");

    HttpResult::ptr doRequeset(HttpMethod method
                        , Uri::ptr uri
                        , uint64_t timeout_ms
                        , const std::map<std::string, std::string>& headers = {}
                        , const std::string& body = "");

    HttpResult::ptr doRequeset(HttpRequest::ptr req
                        , uint64_t timeout_ms);
private:
    static void ReleasePtr(HttpConnection* ptr, HttpConnectionPool* pool);
    
private:
    std::string m_host;
    std::string m_vhost;
    uint32_t m_port;

    uint32_t m_maxSize;
    uint32_t m_maxAliveTime;
    uint32_t m_maxRequest;

    MutexType m_mutex;
    std::list<HttpConnection*> m_conns;
    std::atomic<int32_t> m_total{0};
};

} // namespace http
} // namespace sylar


#endif