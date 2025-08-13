#ifndef __Socket_H__ 
#define __Socket_H__

#include "Noncopyable.hpp"

namespace wd
{
class Socket
    :private Noncopyable
{
public:
    Socket();
    explicit Socket(int fd);

    // 在类内部实现的函数都是inline函数
    int fd() const
    {
        return _fd;
    }

    // 主动断开连接,关闭写端
    void shutdownWrite();

    ~Socket();


private:
    int _fd; // 通信套接字fd
};




} // end of namespace wd


#endif

