#include <plugin/test_plugin.h>
using namespace yazi::plugin;

TestPlugin::TestPlugin() : Plugin()
{
}

TestPlugin::~TestPlugin()
{
}

bool TestPlugin::run(Context & ctx)
{
    string input = ctx.get<string>("input");
    ctx.set("output", "test plugin run: " + input);
    return true;
}

