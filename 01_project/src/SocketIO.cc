#include "SocketIO.hpp"

#include <stdio.h>
#include <unistd.h>
#include <errno.h>
//定义了各种系统数据类型和宏,它在系统调用和底层编程中广泛使用
#include <sys/types.h>
#include <sys/socket.h>

namespace wd
{
SocketIO::SocketIO(int fd)
:_fd(fd)
{

}

int SocketIO::readPacket(Packet &packet)
{
    // TLV:type(4B)|length(4B)|value
    //         \     /          |
    //          消息头        消息体
    
    int type, length;
    // 将type强转为char*进行读取
    readn((char*)&type, sizeof(type));
    // 将length强转为char*进行读取
    readn((char*)&length, sizeof(length));
    if(length > 0)
    {
        char *pbuf = new char[length + 1]();
        int ret = readn(pbuf, length);
        // 逐个写入packet
        packet.type = type;
        packet.length = length;
        // 复制length个字节的数据到string中
        packet.msg.assign(pbuf, length);
        delete [] pbuf;
        return ret + 8; //消息头 + 消息体
    }
    return 8;//固定的消息头
}

// 确定读取len个字节的数据
int SocketIO::readn(char *buf, int len)
{
    int left = len;
    char *p = buf;
    while(left > 0)
    {
        int ret = recv(_fd, p, left, 0);
        if(ret == -1 && errno == EINTR)
        {
            // 发生中断异常
            continue;
        }
        else if(ret == -1)
        {
            // 读取过程中出错
            perror("read");
            return len - left;
        }
        else if(ret == 0)
        {
            // 可能是客户端连接断开或读取完毕了
            return len - left;
        }
        else
        {
            left -= ret;
            p += ret;
        }
    }
    return len - left;
}

// 每一次读一行数据,以'\n'作为结尾
int SocketIO::readline(char *buf, int maxlen)
{
    int left = maxlen - 1;
    char *p = buf;
    int ret;
    int total = 0;
    while(left > 0)
    {
        // 先拷贝一份看看
        ret = recvPeek(p, left);
        for(int idx = 0; idx != ret; ++idx)
        {
            if(p[idx] == '\n')
            {
                // '\n'也算一个字符
                int sz = idx + 1;
                readn(p, sz); // 从内核缓冲区移走
                total += sz;
                p += sz;
                *p = '\0'; // 将读到的最后一个字符设置为空字符，表示截断
                return total;
            }
        }
        // 如果没有发现'\n'
        readn(p, ret);
        left -= ret;
        p += ret;
        total += ret;
    }
    // 读到最大字节数还是没有发现'\n'
    *p ='\0';
    return total;
}

int SocketIO::recvPeek(char *buf, int len) const
{
    int ret;
    do
    {
        ret = recv(_fd, buf, len, MSG_PEEK); // 只拷贝不移走内核缓冲区数据
    }while(ret == -1 && errno == EINTR);
    return ret;
}

int SocketIO::writen(const char *buf, int len)
{
    int left = len;
    const char *p = buf;
    while(left > 0)
    {
        int ret = send(_fd, p, left, 0);
        if(ret == -1 && errno == EINTR)
        {
            // 发生中断错误
            continue;
        }
        else if(ret == -1)
        {
            perror("write");
            return len - left;
        }
        else 
        {
            left -= ret;
            p += ret;
        }
    }
    return len - left;
}

} // end of namespace wd


