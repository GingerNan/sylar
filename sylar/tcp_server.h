#ifndef __SYLAR_TCP_SERVER_H__
#define __SYLAR_TCP_SERVER_H__

#include <functional>
#include <map>
#include <memory>
#include <vector>

#include "address.h"
#include "iomanager.h"
#include "socket.h"
#include "noncopyable.h"

namespace sylar
{
    
// struct TcpServerConf
// {
//     using ptr = std::shared_ptr<TcpServerConf>;

//     std::vector<std::string> address;
//     int keepalive = 0;
//     int timeout = 1000 * 2 * 60;
//     int ssl = 0;
//     std::string id;
//     std::string type = "http";
//     std::string name;
//     std::string cert_file;
//     std::string key_file;
//     std::string accept_worker;
//     std::string io_worker;
//     std::string process_worker;
//     std::map<std::string, std::string> args;

//     bool isValid() const {
//         return !address.empty();
//     }

//     bool operator==(const TcpServerConf& oth) const {
//         return address == oth.address
//             && keepalive == oth.keepalive
//             && timeout == oth.timeout
//             && name == oth.name
//             && ssl == oth.ssl
//             && cert_file == oth.cert_file
//             && key_file == oth.key_file
//             && accept_worker == accept_worker
//             && io_worker == oth.io_worker
//             && process_worker == oth.process_worker
//             && args == oth.args
//             && id == oth.id
//             && type == oth.type;
//     }
// };

class TcpServer : public std::enable_shared_from_this<TcpServer> , Noncopyable
{
public:
    using ptr = std::shared_ptr<TcpServer>;

    TcpServer(IOManager* woker = IOManager::GetThis(), IOManager* accept_worker = sylar::IOManager::GetThis());
    virtual ~TcpServer();

    virtual bool bind(Address::ptr addr);
    virtual bool bind(const std::vector<Address::ptr>& addrs, std::vector<Address::ptr>& fails);

    virtual bool start();
    virtual void stop();

    uint64_t getRecvTimeout() const { return m_recvTimeout; }
    void setRecvTimeout(uint64_t v) { m_recvTimeout = v; }
    std::string getName() const { return m_name; }
    void setName(const std::string& v) { m_name = v; }

    bool isStop() const { return m_isStop; }

protected:
    virtual void handleClient(Socket::ptr client);
    virtual void startAccept(Socket::ptr sock);

private:
    std::vector<Socket::ptr> m_socks;   // 监听Socket数组

    IOManager* m_worker;                // 新连接的Socket工作的调度器
    IOManager* m_ioWorker;
    IOManager* m_acceptWorker;          // 服务器Socket接受连接的调度器

    uint64_t m_recvTimeout;             // 接收超时时间（毫秒）

    std::string m_name;                 // 服务器名称
    std::string m_type = "tcp";         // 服务器名称
    
    bool m_isStop;                      // 服务是否停止

    // TcpServerConf::ptr m_conf;
};

} // namespace sylar



#endif