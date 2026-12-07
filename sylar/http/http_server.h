#ifndef __SYLAR_HTTP_SERVER_H__
#define __SYLAR_HTTP_SERVER_H__

#include "sylar/tcp_server.h"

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
        , sylar::IOManager* accept_worker = sylar::IOManager::GetThis());

protected:
    void handleClient(Socket::ptr client) override;

private:
    bool m_isKeepalive;
};

} // namespace http
} // namespace sylar



#endif