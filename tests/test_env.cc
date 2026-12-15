#include "sylar/env.h"
#include <iostream>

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

    if (sylar::EvnMgr::GetInstance()->has("p"))
    {
        sylar::EvnMgr::GetInstance()->printHelp();
    }

    return 0;
}
