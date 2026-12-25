#ifndef __SYLAR_STREAMS_ASYNC_SOCKET_STREAM_H__
#define __SYLAR_STREAMS_ASYNC_SOCKET_STREAM_H__

#include "socket_stream.h"
#include "sylar/fiber.h"
#include "sylar/timer.h"
#include "sylar/mutex.h"

#include <list>
#include <functional>
#include <unordered_map>
#include <boost/any.hpp>

namespace sylar
{

class IOManager;
class Scheduler;
class AsyncSocketStream : public SocketStream
                        , public std::enable_shared_from_this<AsyncSocketStream>
{
public:
    using ptr = std::shared_ptr<AsyncSocketStream>;
    using RWMutexType = RWMutex;
    using connect_callback = std::function<bool(AsyncSocketStream::ptr)>;
    using disconnect_callback = std::function<void(AsyncSocketStream::ptr)>;

    enum Error {
        OK = 0,
        TIMEOUT = -1,
        IO_ERROR = -2,
        NOT_CONNECT = -3
    };
public:
    AsyncSocketStream(Socket::ptr sock, bool owner = true);

    virtual bool start();
    virtual void close() override;

protected:
    struct SendCtx
    {
        using ptr = std::shared_ptr<SendCtx>;
        virtual ~SendCtx();

        virtual bool doSend(AsyncSocketStream::ptr stream) = 0;
    };
    
    struct Ctx : public SendCtx
    {
        using ptr = std::shared_ptr<Ctx>;
        
        Ctx();
        virtual ~Ctx() {}

        virtual void doRsp();

        uint32_t sn;
        uint32_t timeout;
        uint32_t result;
        bool timed;

        Scheduler* scheduler;
        Fiber::ptr fiber;
        Timer::ptr timer;
    };

public:
    void setWorker(sylar::IOManager* v) { m_worker = v; }
    IOManager* getWorker() const { return m_worker; }

    void setIOManager(IOManager* v) { m_iomanager = v; }
    IOManager* getIOManager() const { return m_iomanager; }

    bool isAutoConnect() const { return m_autoConnect; }
    void setAutoConnect(bool v) { m_autoConnect = v;}

    void setConnectCb(connect_callback v) { m_connectCb = v; }
    connect_callback getConnectCb() const { return m_connectCb; }
    void setDisonnectCb(disconnect_callback v) { m_disconnectCb = v; }
    disconnect_callback getDisconnectCb() const { return m_disconnectCb; }

    template <class T>
    void setData(const T& v) { m_data = v; }

    template <class T>
    T getData() const {
        try
        {
            return boost::any_cast<T>(m_data);
        }
        catch(...)
        {
        }
        return T();
    }
protected:
    virtual void doRead();
    virtual void doWrite();
    virtual void startRead();
    virtual void startWrite();
    virtual void onTimeOut(Ctx::ptr ctx);
    virtual Ctx::ptr doRecv() = 0;

    Ctx::ptr getCtx(uint32_t sn);
    Ctx::ptr getAndDelCtx(uint32_t sn);

    template <class T>
    std::shared_ptr<T> getCtxAs(uint32_t sn)
    {
        auto ctx = getCtx(sn);
        if (ctx)
        {
            return std::dynamic_pointer_cast<T>(ctx);
        }
        return nullptr;
    }

    template <class T>
    std::shared_ptr<T> getAndDelCtxAs(uint32_t sn)
    {
        auto ctx = getAndDelCtx(sn);
        if (ctx)
        {
            return std::dynamic_pointer_cast<T>(ctx);
        }
        return nullptr;
    }

    bool addCtx(Ctx::ptr ctx);
    bool enqueue(SendCtx::ptr ctx);

    bool innerClose();
    bool waitFiber();
protected:
    FiberSemaphore m_sem;
    FiberSemaphore m_waitSem;
    
    RWMutexType m_queueMutex;
    std::list<SendCtx::ptr> m_queue;

    RWMutexType m_mutex;
    std::unordered_map<uint32_t, Ctx::ptr> m_ctxs;

    uint32_t m_sn;
    bool m_autoConnect;

    Timer::ptr m_timer;
    IOManager* m_iomanager;
    IOManager* m_worker;

    connect_callback m_connectCb;
    disconnect_callback m_disconnectCb;

    boost::any m_data;
};

class AsyncSocketStreamManager
{
public:
    using RWMutexType = RWMutex;
    using connect_callback = AsyncSocketStream::connect_callback;
    using disconnect_callback = AsyncSocketStream::disconnect_callback;

    AsyncSocketStreamManager();
    virtual ~AsyncSocketStreamManager() {}

    void add(AsyncSocketStream::ptr stream);
    void clear();
    void setConnection(const std::vector<AsyncSocketStream::ptr>& streams);
    AsyncSocketStream::ptr get();

    template <class T>
    std::shared_ptr<T> getAs()
    {
        auto rt = get();
        if (rt)
        {
            return std::dynamic_pointer_cast<T>(rt);
        }
        return nullptr;
    }

    void setConnectCb(connect_callback v);
    connect_callback getConnectCb() const { return m_connectCb; }
    void setDisonnectCb(disconnect_callback v);
    disconnect_callback getDisconnectCb() const { return m_disconnectCb; }

private:
    RWMutexType m_mutex;
    uint32_t m_size;
    uint32_t m_idx;
    std::vector<AsyncSocketStream::ptr> m_datas;

    connect_callback m_connectCb;
    disconnect_callback m_disconnectCb;
};


} // namespace sylar


#endif