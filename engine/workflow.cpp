#include <engine/workflow.h>
using namespace yazi::engine;

bool Workflow::load(const string & config)
{
    Xml root;
    root.load(config);
    for (Xml::iterator it = root.begin(); it != root.end(); it++)
    {
        int id = it->attr("id");
        const string & flag = it->attr("switch");
        auto work = new Work();
        work->set_id(id);
        if (flag == "on")
        {
            work->set_switch(true);
        }
        else if (flag == "off")
        {
            work->set_switch(false);
        }
        if (!load_plugin(work, *it))
        {
            log_error("workflow load plugin error: %d", id);
            return false;
        }
        m_works[id] = work;
    }
    log_info("load workflow success: %s", config.c_str());
    return true;
}

void Workflow::unload()
{
    for (auto it = m_works.begin(); it != m_works.end(); ++it)
    {
        delete it->second;
        it->second = nullptr;
    }
    m_works.clear();
}

bool Workflow::run(int id, const string & input, string & output)
{
    auto it = m_works.find(id);
    if (it == m_works.end())
    {
        log_error("work not found: work id=%d", id);
        return false;
    }
    if (!it->second->get_switch())
    {
        log_error("work switch off: work id=%d", id);
        return false;
    }

    Context ctx;
    ctx.set("input", input);
    if (!it->second->run(ctx))
    {
        log_error("work: %d run error!", id);
        return false;
    }
    output = ctx.get<string>("output");
    return true;
}

bool Workflow::load_plugin(Work * work, Xml & elem)
{
    for (Xml::iterator it = elem.begin(); it != elem.end(); it++)
    {
        if (it->name() != "plugin")
        {
            log_error("plugin %s is not supported", it->name().c_str());
            return false;
        }
        const string & name = it->attr("name");
        create_plugin func = (create_plugin)Singleton<PluginHelper>::instance()->symbol(name, "create");
        Plugin * plugin = func();
        plugin->set_name(name);

        const string & flag = it->attr("switch");
        if (flag == "on")
        {
            plugin->set_switch(true);
        }
        else if (flag == "off")
        {
            plugin->set_switch(false);
        }
        else
        {
            log_error("plugin %s switch: %s is not supported", name.c_str(), flag.c_str());
            return false;
        }
        work->append(plugin);
    }
    return true;
}

