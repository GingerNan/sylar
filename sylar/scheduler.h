/**
 * @brief 协程调度器
 */
#ifndef __SYLAR_SCHEDULER_H__
#define __SYLAR_SCHEDULER_H__

#include <memory>
#include <vector>
#include <list>
#include <map>

#include "fiber.h"
#include "mutex.h"
#include "thread.h"

namespace sylar
{

class Scheduler
{
public:
    using ptr = std::shared_ptr<Scheduler>;
    using MutexType = Mutex;

    Scheduler(size_t threads = 1, bool use_caller = true, const std::string& name = "");
    virtual ~Scheduler();

    const std::string& getName() const { return m_name; }

    static Scheduler* GetThis();
    static Fiber* GetMainFiber();

    void start();
    void stop();

    template<class FiberOrCb>
    void scheduler(FiberOrCb fc, int thread = -1)
    {
        bool need_tickle = false;
        {
            MutexType::Lock lock(m_mutex);
            need_tickle = schedulerNoLock(fc, thread);
        }

        if (need_tickle)
        {
            tickle();
        }
    }

    template<class InputIterator>
    void scheduler(InputIterator begin, InputIterator end)
    {
        bool need_tickle = false;
        {
            MutexType::Lock lock(m_mutex);
            while (begin != end)
            {
                need_tickle = schedulerNoLock(&*begin, -1) || need_tickle;
                ++begin;
            }
        }

        if (need_tickle)
        {
            tickle();
        }
    }

    void switchTo(int thread = -1);
    std::ostream& dump(std::ostream& os);
protected:
    virtual void tickle();
    void run();
    virtual bool stopping();
    virtual void idle();

    void setThis();

    // 是否有空闲线程
    bool hasIdleThreads() { return m_idleThreadCount > 0; }

private:
    template<class FiberOrCb>
    bool schedulerNoLock(FiberOrCb fc, int thread)
    {
        bool need_tickle = m_fibers.empty();
        FiberAndThread ft(fc, thread);
        if (ft.fiber || ft.cb)
        {
            m_fibers.push_back(ft);
        }
        return need_tickle;
    }

private:
    struct FiberAndThread
    {
        Fiber::ptr fiber;
        std::function<void()> cb;
        int thread;

        FiberAndThread(Fiber::ptr f, int thr)
            : fiber(f), thread(thr) {}

        FiberAndThread(Fiber::ptr* f, int thr)
            : thread(thr)
        {
            fiber.swap(*f);
        }

        FiberAndThread(std::function<void()> f, int thr)
            : cb(f), thread(thr) {}

        FiberAndThread(std::function<void()>* f, int thr)
            : thread(thr)
        {
            cb.swap(*f);
        }

        FiberAndThread()
            : thread(-1) {}

        void reset()
        {
            fiber = nullptr;
            cb = nullptr;
            thread = -1;
        }
    };

private:
    MutexType m_mutex;
    std::vector<Thread::ptr> m_threads;             // 线程池
    std::list<FiberAndThread> m_fibers;             // 待执行的协程队列
    Fiber::ptr m_rootFiber;                         // use_caller为true时有效吗，调度协程
    std::string m_name;                             // 协程调度器名称

protected:
    std::vector<int> m_threadIds;                   // 协程下的线程id数组
    size_t m_threadCount = 0;                       // 线程数量
    std::atomic<size_t> m_activeThreadCount{0};     // 工作线程数量
    std::atomic<size_t> m_idleThreadCount{0};       // 空闲线程数量
    bool m_stopping = true;                         // 是否正在停止
    bool m_autoStop = false;                        // 是否自动停止
    int m_rootThread = 0;                           // 主线程id
};

class SchedulerSwitcher : public Noncopyable
{
public:
    SchedulerSwitcher(Scheduler* target = nullptr);
    ~SchedulerSwitcher();
private:
    Scheduler* m_caller;
};

} // namespace sylar



#endif 