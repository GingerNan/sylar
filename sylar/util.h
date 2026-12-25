#ifndef __SYLAR_UTIL_H__
#define __SYLAR_UTIL_H__

#include <unistd.h>
#include <cstdint>
#include <vector>
#include <string>
#include <boost/lexical_cast.hpp>

namespace sylar
{

// 获取当前线程的Id
pid_t GetThreadId();

// 获取当前协程的Id
uint32_t GetFiberId();

// 获取栈信息
void Backtrace(std::vector<std::string>& bt, int size = 64, int skip = 1);
std::string BacktraceToString(int size = 64, int skip = 2, const std::string& prefix = "");

// 毫秒
uint64_t GetCurrentMS();
// 微秒
uint64_t GetCurrentUS();    

std::string Time2Str(time_t ts, const std::string& format = "%Y-%m-%d %H:%M%S");

class FSUtil
{
public:
    static void ListAllFile(std::vector<std::string>& files
                        , const std::string& path
                        , const std::string& subfix);

    static bool IsRunningPidfile(const std::string& pidfile);

    static bool Mkdir(const std::string& dirname);
};

template <class V, class Map, class K>
V GetParamValue(const Map& m, const K& k, const V& def = V())
{
    auto it = m.find(k);
    if (it == m.end())
    {
        return def;
    }

    try
    {
        return boost::lexical_cast<V>(it->second);
    }
    catch(...)
    {
    }
    return def;
}

class Atomic
{
public:
    template <class T, class S = T>
    static T addFetch(volatile T& t, S v = 1)
    {
        return __sync_add_and_fetch(&t, (T)v);
    }

    template <class T, class S>
    static bool compareAndSwapBool(volatile T& t, S old_val, S new_val)
    {
        return __sync_bool_compare_and_swap(&t, (T)old_val, (T)new_val);
    }
};

} // namespace sylar


#endif