#ifndef __SYLAR_HTTP_SERVER_H__
#define __SYLAR_HTTP_SERVER_H__

#include "sylar/tcp_server.h"
#include "http_servlet.h"

namespace sylar
{
namespace http
{
    
class HttpServer : public TcpServer
{
public:
    using ptr = std::shared_ptr<HttpServer>;
    HttpServer(bool keepalive = false
        , sylar::IOManager* worker = sylar::IOManager::GetThis()
        , sylar::IOManager* io_worker = sylar::IOManager::GetThis()
        , sylar::IOManager* accept_worker = sylar::IOManager::GetThis());

    ServletDispatch::ptr getServletDispatch() const { return m_dispatch; }
    void setServletDispatch(ServletDispatch::ptr v) { m_dispatch = v; }

protected:
    void handleClient(Socket::ptr client) override;

private:
    bool m_isKeepalive;
    ServletDispatch::ptr m_dispatch;
};

} // namespace http
} // namespace sylar



#endif