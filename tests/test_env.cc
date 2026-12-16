#include "sylar/env.h"
#include <iostream>
#include <unistd.h>
#include <fstream>

struct A
{
    A() {
        std::ifstream ifs("/proc/" + std::to_string(getpid()) + "/cmdline", std::ios::binary);
        std::string content;
        content.resize(4096);

        ifs.read(&content[0], content.size());
        content.resize(ifs.gcount());

        for (size_t i = 0; i < content.size(); ++i)
        {
            std::cout << i << " - " << content[i] << " - " << (int)content[i] << std::endl;
        }
        std::cout << content << std::endl;
    }
};
A a;

int main(int argc, char** argv)
{
    std::cout << "argc=" << argc << std::endl;

    sylar::EvnMgr::GetInstance()->addHelp("s", "start with the terminal");
    sylar::EvnMgr::GetInstance()->addHelp("d", "run as daemon");
    sylar::EvnMgr::GetInstance()->addHelp("p", "print help");

    if (!sylar::EvnMgr::GetInstance()->init(argc, argv))
    {
        sylar::EvnMgr::GetInstance()->printHelp();
        return 0;
    }

    std::cout << "exe=" << sylar::EvnMgr::GetInstance()->getExe() << std::endl;
    std::cout << "cwd=" << sylar::EvnMgr::GetInstance()->getCwd() << std::endl;

    std::cout << "path=" << sylar::EvnMgr::GetInstance()->getEnv("PATH", "xxx") << std::endl;

    sylar::EvnMgr::GetInstance()->setEnv("TEST", "yy");
    std::cout << "test=" << sylar::EvnMgr::GetInstance()->getEnv("TEST", "xxx") << std::endl;


    if (sylar::EvnMgr::GetInstance()->has("p"))
    {
        sylar::EvnMgr::GetInstance()->printHelp();
    }

    return 0;
}
