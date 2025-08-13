#ifndef __SocketIO_H__
#define __SocketIO_H__

#include "Message.hpp"
namespace wd
{
class SocketIO
{
public:
    explicit
    SocketIO(int fd);
    // 读指定字节数的数据
    int readn(char *buff, int len);
    // 读一行的数据(标志:'\n'或读到最大字节数)
    int readline(char *buff, int maxlen);
    // 读TLV数据包
    int readPacket(Packet &packet);
    // 写指定字节数数据进行发送
    int writen(const char *buff, int len);
    // 只拷贝内核缓冲区数据,并不移走
    int recvPeek(char *buff, int len) const;


private:
    // socket套接字_fd
    int _fd;

};

} // end of namespace wd


#endif

