#include "InetAddress.hpp"
#include <string.h>

namespace wd
{

InetAddress::InetAddress(unsigned short port)
{
    memset(&_addr, 0, sizeof(struct sockaddr_in));
    _addr.sin_family = AF_INET; // 大端模式->小端模式
    _addr.sin_port = htons(port); // 主机字节序(CPU)转换为网络字节序(大端序)
    _addr.sin_addr.s_addr = INADDR_ANY; // 代表本机地址
}

InetAddress::InetAddress(const string &ip, unsigned short port)
{
    memset(&_addr, 0, sizeof(struct sockaddr_in));
    _addr.sin_family = AF_INET;
    _addr.sin_port = htons(port);
    _addr.sin_addr.s_addr = inet_addr(ip.c_str());
}

InetAddress::InetAddress(const struct sockaddr_in &addr)
:_addr(addr)
{

}

string InetAddress::ip() const
{
    //sin_addr 是结构体外壳, s_addr是实际的IP地址值
    return string(::inet_ntoa(_addr.sin_addr));
}

unsigned short InetAddress::port() const
{
    return ntohs(_addr.sin_port);
}

} // end of namespace wd
