#pragma once

#include <typeinfo>
#include <map>
#include <string>
using std::string;

namespace yazi
{
    namespace engine
    {
        class Object
        {
        public:
            Object() = default;
            virtual ~Object() = default;
        };

        class Context
        {
        public:
            Context() = default;
            ~Context() { clear(); }

            template <typename T>
            void set(const string & key, T value);

            void set(const string & key, const char * value);
            void set(const string & key, const string & value);
            void set(const string & key, Object * value);

            template <typename T>
            T get(const string & key);

            void clear();

        private:
            std::map<string, bool> m_bool;
            std::map<string, char> m_char;
            std::map<string, int> m_int;
            std::map<string, double> m_double;
            std::map<string, string> m_str;
            std::map<string, Object *> m_obj;
        };

        template <typename T>
        void Context::set(const string & key, T value)
        {
            if (typeid(T) == typeid(bool))
            {
                m_bool[key] = value;
            }
            else if (typeid(T) == typeid(char))
            {
                m_char[key] = value;
            }
            else if (typeid(T) == typeid(int))
            {
                m_int[key] = value;
            }
            else if (typeid(T) == typeid(double))
            {
                m_double[key] = value;
            }
        }

        inline void Context::set(const string & key, const char * value)
        {
            m_str[key] = value;
        }

        inline void Context::set(const string & key, const string & value)
        {
            m_str[key] = value;
        }

        inline void Context::set(const string & key, Object * value)
        {
            m_obj[key] = value;
        }

        template <typename T>
        T Context::get(const string & key)
        {
            if (typeid(T) == typeid(bool))
            {
                auto it = m_bool.find(key);
                if (it != m_bool.end())
                    return it->second;
                return false;
            }
            else if (typeid(T) == typeid(char))
            {
                auto it = m_char.find(key);
                if (it != m_char.end())
                    return it->second;
                return 0;
            }
            else if (typeid(T) == typeid(int))
            {
                auto it = m_int.find(key);
                if (it != m_int.end())
                    return it->second;
                return 0;
            }
            else if (typeid(T) == typeid(double))
            {
                auto it = m_double.find(key);
                if (it != m_double.end())
                    return it->second;
                return 0;
            }
            return 0;
        }

        template <>
        inline string Context::get<string>(const string & key)
        {
            auto it = m_str.find(key);
            if (it != m_str.end())
                return it->second;
            return "";
        }

        template <>
        inline Object * Context::get<Object *>(const string & key)
        {
            auto it = m_obj.find(key);
            if (it != m_obj.end())
                return it->second;
            return nullptr;
        }

        inline void Context::clear()
        {
            m_bool.clear();
            m_char.clear();
            m_int.clear();
            m_double.clear();
            m_str.clear();
            for (auto it = m_obj.begin(); it != m_obj.end(); ++it)
            {
                delete it->second;
                it->second = nullptr;
            }
            m_obj.clear();
        }
    }
}
