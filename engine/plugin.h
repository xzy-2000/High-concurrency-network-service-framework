#pragma once

#include <string>
using std::string;

#include <engine/context.h>

namespace yazi
{
    namespace engine
    {
        class Plugin
        {
        public:
            Plugin() : m_name(""), m_switch(false) {}
            virtual ~Plugin() {}

            void set_name(const string & name) { m_name = name; }
            const string & get_name() const { return m_name; }

            void set_switch(bool flag) { m_switch = flag; }
            bool get_switch() const { return m_switch; }

            virtual bool run(Context & ctx) = 0;

        protected:
            string m_name;
            bool m_switch;
        };

        #define DEFINE_PLUGIN(classType)                \
        extern "C" Plugin* create()                     \
        {                                               \
            return new (std::nothrow) classType();      \
        }                                               \
        extern "C" void destroy(Plugin *p)              \
        {                                               \
            delete p;                                   \
            p = NULL;                                   \
        }
    }
}
