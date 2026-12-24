#ifndef __SYLAR_ENV_H__
#define __SYLAR_ENV_H__

#include "sylar/singleton.h"
#include "sylar/thread.h"

#include <string>
#include <map>
#include <vector>

namespace sylar
{

class Env
{
public:
    using RWMutexType = RWMutex;

    bool init(int argc, char** argv);

    void add(const std::string& key, const std::string& val);
    bool has(const std::string& key);
    void del(const std::string& key);
    std::string get(const std::string& key, const std::string& default_value = "");

    void addHelp(const std::string& key, const std::string& desc);
    void removeHelp(const std::string& key);
    void printHelp();

    const std::string& getExe() const { return m_exe; }
    const std::string& getCwd() const { return m_cwd; }

    bool setEnv(const std::string& key, const std::string& val);
    std::string getEnv(const std::string& key, const std::string& default_value = "");

    // 获取绝对路径
    std::string getAbsolutePath(const std::string& path) const;
    std::string getConfigPath();

private:
    RWMutexType m_mutex;
    std::map<std::string, std::string> m_args;
    std::vector<std::pair<std::string, std::string>> m_helps;

    std::string m_program;          // 程序名称
    std::string m_exe;              // 程序执行的绝对路径
    std::string m_cwd;
};
using EnvMgr = sylar::Singleton<Env>;

} // namespace sylar

#endif