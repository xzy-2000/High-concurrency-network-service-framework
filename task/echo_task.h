#pragma once

#include <socket/socket.h>
using namespace yazi::socket;

#include <thread/task.h>
using namespace yazi::thread;

namespace yazi
{
    namespace task
    {
        class EchoTask : public Task
        {
        public:
            EchoTask() = delete;
            EchoTask(int sockfd);
            ~EchoTask() = default;

            virtual void run();
            virtual void destroy();

        private:
            int m_sockfd = 0;
            bool m_closed = false;
        };
    }
}