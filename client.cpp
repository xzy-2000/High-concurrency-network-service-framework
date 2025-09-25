#include <iostream>
#include <socket/client_socket.h>
using namespace yazi::socket;

#include <task/work_task.h>
using namespace yazi::task;

int main()
{
    Singleton<Logger>::instance()->open("./../client.log");

    ClientSocket client("127.0.0.1", 8080);

    string data = "hello world";

    // 自定义消息格式
    struct MsgHead msg_head;
    std::memset(&msg_head, 0, sizeof(msg_head));
    msg_head.cmd = 1;
    msg_head.len = data.size();
    client.send((char *)&msg_head, sizeof(msg_head));

    // 向服务端发送数据
    client.send(data.c_str(), data.size());

    // 接收服务端的数据
    char buf[1024] = {0};
    client.recv(buf, sizeof(buf));

    log_info("recv: %s", buf);

    client.close();

    return 0;
}
