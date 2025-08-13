#ifndef __InetAddress_H__
#define __InetAddress_H__
    
// 一个用于网络编程的头文件,主要提供 IP 地址转换和网络字节序操作的函数
#include <arpa/inet.h>
#include <string>
using std::string;

namespace wd
{

class InetAddress
{
public:
    // 禁止隐式类型转换
    explicit
    // 前两种构造函数,一个用来连自己,一个是用来与外界通信
    InetAddress(unsigned short port);
    InetAddress(const string &ip, unsigned short port);
    // 用于初始化自己的数据成员
    InetAddress(const struct sockaddr_in &addr);

    string ip() const;
    unsigned short port() const;
    struct sockaddr_in *getInetAddressPtr()
    {
        return &_addr;
    }

private:
    struct sockaddr_in _addr;

};

} // end of namespace wd

#endif

