#include "mutex.h"
#include "log.h"
#include "macro.h"
#include "scheduler.h"
#include <stdexcept>

namespace sylar
{

Semaphore::Semaphore(uint32_t count)
{
    if (sem_init(&m_semaphore, 0, count))
    {
        throw std::logic_error("sem_init error");
    }
}

Semaphore::~Semaphore()
{
    sem_destroy(&m_semaphore);
}

void Semaphore::wait()
{
    if (sem_wait(&m_semaphore))
    {
        throw std::logic_error("sem_wait error");
    }
}

void Semaphore::notify()
{
    if (sem_post(&m_semaphore))
    {
        throw std::logic_error("sem_post error");
    }
}

FiberSemaphore::FiberSemaphore(size_t inital_concurrency)
    : m_concurrency(inital_concurrency) {
}

FiberSemaphore::~FiberSemaphore()
{
    SYLAR_ASSERT(m_waiters.empty());
}

bool FiberSemaphore::tryWait()
{
    SYLAR_ASSERT(Scheduler::GetThis());
    {
        MutexType::Lock lock(m_mutex);
        if (m_concurrency > 0u)
        {
            --m_concurrency;
            return true;
        }
        return false;
    }
}

void FiberSemaphore::wait()
{
    SYLAR_ASSERT(Scheduler::GetThis());
    {
        MutexType::Lock lock(m_mutex);
        if (m_concurrency > 0u)
        {
            --m_concurrency;
            return;
        }
        m_waiters.emplace_back(Scheduler::GetThis(), Fiber::GetThis());
    }
    Fiber::YeildToHold();
}

void FiberSemaphore::notify()
{
    MutexType::Lock lock(m_mutex);
    if (!m_waiters.empty())
    {
        auto next = m_waiters.front();
        m_waiters.pop_front();
        next.first->scheduler(next.second);
    }
    else
    {
        ++m_concurrency;
    }
}

} // namespace sylar