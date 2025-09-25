#include <task/echo_task.h>
using namespace yazi::task;

#include <socket/socket_handler.h>
using namespace yazi::socket;

EchoTask::EchoTask(int sockfd) : Task(), m_sockfd(sockfd)
{
}

void EchoTask::run()
{
    log_debug("echo task run");

    // 接收客户端的数据
    char buf[1024] = {0};
    Socket socket(m_sockfd);
    int len = socket.recv(buf, sizeof(buf));
    if (len < 0)
    {
        if (errno == EAGAIN || errno == EWOULDBLOCK)
        {
            log_debug("socket recv would block: conn=%d errno=%d errmsg=%s", m_sockfd, errno, strerror(errno));
            return;
        }
        else if (errno == EINTR)
        {
            log_debug("socket recv interrupted: conn=%d errno=%d errmsg=%s", m_sockfd, errno, strerror(errno));
            return;
        }
        log_error("socket connection abort: conn=%d errno=%d errmsg=%s", m_sockfd, errno, strerror(errno));
        m_closed = true;
        return;
    }
    else if (len == 0)
    {
        log_debug("socket closed by peer: conn=%d", m_sockfd);
        m_closed = true;
        return;
    }
    log_debug("recv: conn=%d msg=%s", m_sockfd, buf);

    // 向客户端发送数据
    socket.send(buf, len);
}

void EchoTask::destroy()
{
    log_debug("echo task destroy");
    if (m_closed)
    {
        ::close(m_sockfd);
    }
    else
    {
        Singleton<SocketHandler>::instance()->attach(m_sockfd);
    }
    delete this;
}
