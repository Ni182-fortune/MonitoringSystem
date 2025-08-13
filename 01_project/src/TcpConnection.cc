#include "TcpConnection.hpp"
#include "InetAddress.hpp"
#include "EventLoop.hpp"
#include "Message.hpp"

#include <errno.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <sstream> // 用于字符串流操作stringstream

namespace wd
{

TcpConnection::TcpConnection(int fd, EventLoop *p)
:_sock(fd)
,_sockIO(fd)
,_localAddr(getLocalAddr(fd))
,_peerAddr(getPeerAddr(fd))
,_isShutdownWrite(false)
,_ploop(p)
{}

TcpConnection::~TcpConnection()
{
    if(!_isShutdownWrite)
    {
        shutdown();
    }
}

string TcpConnection::receive()
{
    char buf[65536] = {0};
    _sockIO.readline(buf, sizeof(buf));
    return string(buf);
}

int TcpConnection::readPacket(Packet &packet)
{
    return _sockIO.readPacket(packet);
}

void TcpConnection::send(const string &msg)
{
    _sockIO.writen(msg.c_str(), msg.size());
}

void TcpConnection::sendInLoop(const string &msg)
{
    if(_ploop)
    {
        _ploop->runInLoop(std::bind(&TcpConnection::send, this, msg));
    }
}

void TcpConnection::sendInLoop(const TLV &data)
{
    int tlv_len = 8 + data.length;
    string msg;
    // 拷贝内容
    msg.assign((const char*)&data, tlv_len);
    sendInLoop(msg);
}


void TcpConnection::shutdown()
{
    if(!_isShutdownWrite)
    {
        _isShutdownWrite = true;
        _sock.shutdownWrite();
    }
}


void TcpConnection::handleConnectionCallback()
{
    if(_onConnection)
    {
        _onConnection(shared_from_this());
    }
}

void TcpConnection::handleMessageCallback()
{
    if(_onMessage)
    {
        _onMessage(shared_from_this());
    }
}

void TcpConnection::handleCloseCallback()
{
    if(_onClose)
    {
        _onClose(shared_from_this());
    }
}

string TcpConnection::toString() const
{
    std::ostringstream oss;
    oss << "tcp " << _localAddr.ip() << ":" << _localAddr.port() << " --> "
        << _peerAddr.ip() << ":" << _peerAddr.port();
    return oss.str();
}

bool TcpConnection::isClosed() const
{
    char buf[20] = {0};
    return _sockIO.recvPeek(buf, sizeof(buf)) == 0;
}

InetAddress TcpConnection::getLocalAddr(int fd)
{
    struct sockaddr_in addr;
    socklen_t len = sizeof(struct sockaddr);
    int ret = getsockname(_sock.fd(), (struct sockaddr*)&addr, &len);
    if( ret == -1)
    {
        perror("getsockname");
    }
    return InetAddress(addr);
}


InetAddress TcpConnection::getPeerAddr(int fd)
{
    struct sockaddr_in addr;
    socklen_t len = sizeof(struct sockaddr);
    int ret = getpeername(_sock.fd(), (struct sockaddr*)&addr, &len);
    if(ret == -1)
    {
        perror("getpeername");
    }
    return InetAddress(addr);

}

} // end of namespace wd
