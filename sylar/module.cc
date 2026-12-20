#include "module.h"
#include "config.h"
#include "env.h"
#include "util.h"

namespace sylar
{

static sylar::ConfigVar<std::string>::ptr g_module_path
    = sylar::Config::Lookup("module.path", std::string("module"), "module path");
    
Module::Module(const std::string& name
            , const std::string& version
            , const std::string& filename)
    : m_name(name)
    , m_version(version)
    , m_filename(filename)
    , m_id(name + "/" + version)
{

}

void Module::onBeforeArgsParse(int argc, char** argv)
{

}

void Module::onAfterArgsParse(int argc, char** argv)
{

}

bool Module::onLoad()
{
    return true;
}

bool Module::onUnload()
{
    return true;
}

bool Module::onConnect(sylar::Stream::ptr stream)
{
    return true;
}

bool Module::onDisconnect(sylar::Stream::ptr stream)
{
    return true;
}

bool Module::onServerReady()
{
    return true;
}

bool Module::onServerUp()
{
    return true;
}

std::string Module::statusString()
{
    return "";
}

} // namespace sylar
