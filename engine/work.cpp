#include <engine/work.h>
using namespace yazi::engine;

Work::Work() : m_id(0), m_switch(false)
{
}

Work::~Work()
{
    for (auto it = m_plugins.begin(); it != m_plugins.end(); ++it)
    {
        const string & plugin = (*it)->get_name();
        destroy_plugin func = (destroy_plugin)Singleton<PluginHelper>::instance()->symbol(plugin, "destroy");
        func(*it);
    }
}

void Work::append(Plugin* plugin)
{
    m_plugins.push_back(plugin);
}

bool Work::run(Context & ctx)
{
    for (auto it = m_plugins.begin(); it != m_plugins.end(); ++it)
    {
        if ((*it)->get_switch())
        {
            if (!(*it)->run(ctx)) {
                break;
            }
        }
    }
    return true;
}
