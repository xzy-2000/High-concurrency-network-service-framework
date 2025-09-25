#pragma once

#include <vector>
#include <string>
using std::string;

#include <engine/plugin_helper.h>

namespace yazi
{
    namespace engine
    {
        class Work
        {
        public:
            Work();
            ~Work();

            void set_id(int id) { m_id = id; }
            int get_id() const { return m_id; }

            void set_switch(bool flag) { m_switch = flag; }
            bool get_switch() const { return m_switch; }

            void append(Plugin * plugin);
            bool run(Context & ctx);

        protected:
            int m_id;
            bool m_switch;
            std::vector<Plugin *> m_plugins;
        };
    }
}
