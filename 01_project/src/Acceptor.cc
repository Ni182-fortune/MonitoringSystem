#include "Acceptor.hpp"
#include <sys/types.h>
#include <sys/socket.h>

namespace wd
{

Acceptor::Acceptor(unsigned short port, const string &ip)
:_addr(ip, port)
,_listenSock()
{}

void Acceptor::ready()
{
    setReuseAddr(true);
    setReusePort(true);
    bind();
    listen();
}

void Acceptor::setReuseAddr(bool on)
{
    int one = on;
    int ret = setsockopt(_listenSock.fd(), 
                         SOL_SOCKET,
                         SO_REUSEADDR,
                         &one,
                         sizeof(one));
    if(ret < 0)
    {
        perror("setsockopt");
    }
}

void Acceptor::setReusePort(bool on)
{
    int one = on;
    int ret = setsockopt(_listenSock.fd(),
                         SOL_SOCKET,
                         SO_REUSEPORT,
                         &one,
                         sizeof(one));
    if(ret < 0)
    {
        perror("setsockopt");
    }

}

void Acceptor::bind()
{
    int ret = ::bind(_listenSock.fd(),
                     (struct sockaddr *)_addr.getInetAddressPtr(),
                     sizeof(struct sockaddr));
    if(-1 == ret)
    {
        perror("bind");
    }
}

void Acceptor::listen()
{
    int ret = ::listen(_listenSock.fd(), 128);
    if(-1 == ret)
    {
        perror("listen");
    }

}

int Acceptor::accept()
{
    // 获取通信fd
    int peerfd = ::accept(_listenSock.fd(), NULL, NULL);
    if(peerfd == -1)
    {
        perror("accept");
    }
    return peerfd;
}


} // end of namespace wd
