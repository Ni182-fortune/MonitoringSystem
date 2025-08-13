#ifndef __Acceptor_H__
#define __Acceptor_H__
#include "InetAddress.hpp"
#include "Socket.hpp"

namespace wd
{

class Acceptor
{
public:
    Acceptor(unsigned short port, const string &ip = "0.0.0.0");
    // 对setReuseAddr、setReusePort、bind和listen的封装
    void ready();

    int fd() const 
    {
        // 获取通信的套接字
        return _listenSock.fd();
    }

    int accept();

private:
    void setReuseAddr(bool on);
    void setReusePort(bool on);
    void bind();
    void listen();

private:
    InetAddress _addr;
    Socket _listenSock;

};




} // end of namespace wd

#endif

