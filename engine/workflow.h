#pragma once

#include <map>
#include <string>
using std::string;

#include <utility/singleton.h>
using namespace yazi::utility;

#include <xml/xml.h>
using namespace yazi::xml;

#include <engine/work.h>

namespace yazi
{
    namespace engine
    {
        class Workflow
        {
            SINGLETON(Workflow);
        public:
            bool load(const string & config);
            void unload();
            bool run(int id, const string & input, string & output);

        private:
            bool load_plugin(Work * work, Xml & elem);

        private:
            std::map<int, Work *> m_works;
        };
    }
}
