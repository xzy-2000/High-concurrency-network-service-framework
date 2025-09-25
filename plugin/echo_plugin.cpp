#include <plugin/echo_plugin.h>
using namespace yazi::plugin;

EchoPlugin::EchoPlugin() : Plugin()
{
}

EchoPlugin::~EchoPlugin()
{
}

bool EchoPlugin::run(Context & ctx)
{
    string input = ctx.get<string>("input");
    ctx.set("output", "echo plugin run: " + input);
    return true;
}