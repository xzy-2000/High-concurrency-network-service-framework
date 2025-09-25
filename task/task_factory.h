#pragma once

#include <thread/task.h>
using namespace yazi::thread;

#include <task/echo_task.h>
#include <task/work_task.h>
using namespace yazi::task;

namespace yazi
{
    namespace task
    {
        class TaskFactory
        {
        public:
            static Task * create(int sockfd)
            {
                return new WorkTask(sockfd);
            }
        };
    }
}
