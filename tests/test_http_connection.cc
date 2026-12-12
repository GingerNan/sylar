#include "sylar/http/http_connection.h"
#include "sylar/iomanager.h"
#include "sylar/log.h"

static sylar::Logger::ptr g_logger = SYLAR_LOG_ROOT();

void test_pool()
{
    sylar::http::HttpConnectionPool::ptr pool(new sylar::http::HttpConnectionPool(
                "www.baidu.com", "", 80, 10, 1000 * 30, 20));

    sylar::IOManager::GetThis()->addTimer(1000, [pool](){
        auto rt = pool->doGet("/", 300);
        SYLAR_LOG_INFO(g_logger) << rt->toString();
    }, true);
}

void run()
{
    sylar::Address::ptr addr = sylar::Address::LookupAnyIPAddress("cppguide.cn:80");
    if (!addr)
    {
        SYLAR_LOG_INFO(g_logger) << "get addr error";
        return;
    }

    sylar::Socket::ptr sock = sylar::Socket::CreateTcp(addr);
    bool rt = sock->connect(addr);
    if (!rt)
    {
        SYLAR_LOG_INFO(g_logger) << "connect " << *addr << " failed";
        return;
    }

    auto conn = std::make_shared<sylar::http::HttpConnection>(sock);
    auto req = std::make_shared<sylar::http::HttpRequest>();
    req->setHeader("host", "cppguide.cn");
    SYLAR_LOG_INFO(g_logger) << "req:" << std::endl << *req;

    conn->sendRequest(req);
    auto rsp = conn->recvResponse();
    if (!rsp)
    {
        SYLAR_LOG_INFO(g_logger) << "recv response error";
        return;
    }

    SYLAR_LOG_INFO(g_logger) << "rsp:" << std::endl << *rsp;

    SYLAR_LOG_INFO(g_logger) << "----------------------------------------";
    auto rt1 = sylar::http::HttpConnection::DoGet("http://www.baidu.com", 3000);
    SYLAR_LOG_INFO(g_logger) << "result=" << rt1->result
        << " error=" << rt1->error
        << " rsp=" << (rt1->response ? rt1->response->toString() : "");

    test_pool();
}

int main(int argc, char** argv)
{
    sylar::IOManager iom(2);
    iom.scheduler(&run);
    
    return 0;
}