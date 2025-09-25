#include <frame/server.h>
using namespace yazi::frame;

int main()
{
    Singleton<Server>::instance()->start();
    return 0;
}
