#include "sylar/tcp_server.h"
#include "sylar/iomanager.h"
#include "sylar/log.h"

static sylar::Logger::ptr g_logger = SYLAR_LOG_ROOT();

void run()
{
    auto addr = sylar::Address::LookupAny("0.0.0.0:8033");
    // auto addr2 = std::make_shared<sylar::UnixAddress>("/tmp/unix_addr");
    // SYLAR_LOG_INFO(g_logger) << *addr << " - " << *addr2;

    std::vector<sylar::Address::ptr> addrs;
    std::vector<sylar::Address::ptr> fails;
    addrs.push_back(addr);
    // addrs.push_back(addr2);

    sylar::TcpServer::ptr tcp_server(new sylar::TcpServer);
    while (!tcp_server->bind(addrs, fails))
    {
        sleep(2);
    }
    tcp_server->start();
}

int main(int argc, char** argv)
{
    sylar::IOManager iom(2);
    iom.scheduler(&run);

    return 0;
}