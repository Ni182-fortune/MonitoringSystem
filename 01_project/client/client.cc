#include <my_header.h>
#include <iostream>
#include <string>

using std::cout;
using std::endl;
using std::string;
using std::cin;

// 定义一种结构化数据编码模式TLV
struct TLV
{
    int type;        // 数据类型
    int length;      // 数据长度
    char data[1000]; // 数据的内容
};

int main()
{
    // 1.客户端创建套接字
    int client_fd = socket(AF_INET, SOCK_STREAM, 0);
    ERROR_CHECK(client_fd, -1, "socket");

    // 2.客户端连接服务器
    struct sockaddr_in serveraddr;
    memset(&serveraddr, 0, sizeof(serveraddr));
    serveraddr.sin_family = AF_INET;
    serveraddr.sin_port = htons(8080);
    serveraddr.sin_addr.s_addr = inet_addr("127.0.0.1");

    int ret = connect(client_fd, (const struct sockaddr *)&serveraddr, sizeof(serveraddr));
    ERROR_CHECK(ret, -1, "connect");
    cout << "The connection has been established.\n";
    
    // 3.客户端与服务器端之间的交互
    while(1)
    {
        // 客户端发送信息
        cout << ">> input:";
        string line;
        cin >> line;
        int id = 1;
        int len = line.length(); // std::string类的length()和size()成员函数功能完全相同
                                 // 都用于返回字符串的字符数（字节数，对于普通字符串）
        // 测试:发用户名
        send(client_fd, &id, 4, 0);
        send(client_fd, &len, 4, 0);
        send(client_fd, line.c_str(), line.size(), 0);
        cout << "send " << 8 + len << " bytes." << endl;

        // 对数字编码模式初始化一下
        TLV tlv = {0};
        recv(client_fd, &tlv.type, 4, 0);
        recv(client_fd, &tlv.length, 4, 0);
        recv(client_fd, &tlv.data, tlv.length, 0); 
        cout << ">> recv from server:\n" << tlv.data << ", len:" << tlv.length << endl;

    }
    close(client_fd);
    return 0;

}
