#pragma once

#include <dlfcn.h>

#include <map>
#include <string>
using std::string;

#include <utility/logger.h>
#include <utility/system.h>
using namespace yazi::utility;

#include <engine/plugin.h>

namespace yazi
{
    namespace engine
    {
        typedef Plugin * (*create_plugin)();
        typedef void (*destroy_plugin)(Plugin * plugin);

        class PluginHelper
        {
            SINGLETON(PluginHelper);
        public:
            bool load(const string & plugin);
            void unload(const string & plugin);
            void * symbol(const string & plugin, const string & symbol);
            void show();

        private:
            std::map<string, void *> m_plugins;
        };
    }
}
