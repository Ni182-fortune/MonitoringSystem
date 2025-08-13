#include <iostream>
#include <string>
#include <cstring>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>

// 定义与客户端相同的TLV结构
struct TLV {
    int type;        // 数据类型
    int length;      // 数据长度
    char data[1000]; // 数据内容
};

int main() {
    // 1. 创建服务器套接字
    int server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd == -1) {
        perror("socket creation failed");
        return 1;
    }

    // 2. 设置套接字选项(允许地址重用)
    int opt = 1;
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("setsockopt failed");
        close(server_fd);
        return 1;
    }

    // 3. 绑定服务器地址和端口
    struct sockaddr_in serveraddr;
    memset(&serveraddr, 0, sizeof(serveraddr));
    serveraddr.sin_family = AF_INET;
    serveraddr.sin_addr.s_addr = INADDR_ANY;
    serveraddr.sin_port = htons(8080);

    if (bind(server_fd, (struct sockaddr*)&serveraddr, sizeof(serveraddr)) == -1) {
        perror("bind failed");
        close(server_fd);
        return 1;
    }

    // 4. 开始监听连接
    if (listen(server_fd, 5) == -1) {
        perror("listen failed");
        close(server_fd);
        return 1;
    }

    std::cout << "Server started, waiting for connections on port 8080..." << std::endl;

    // 5. 接受客户端连接
    struct sockaddr_in client_addr;
    socklen_t client_len = sizeof(client_addr);
    int client_fd = accept(server_fd, (struct sockaddr*)&client_addr, &client_len);
    if (client_fd == -1) {
        perror("accept failed");
        close(server_fd);
        return 1;
    }

    char client_ip[INET_ADDRSTRLEN];
    inet_ntop(AF_INET, &client_addr.sin_addr, client_ip, INET_ADDRSTRLEN);
    std::cout << "Client connected from: " << client_ip << ":" << ntohs(client_addr.sin_port) << std::endl;

    // 6. 处理客户端请求
    while (true) {
        // 接收TLV格式数据
        TLV received_tlv = {0};
        
        // 接收类型
        int bytes_received = recv(client_fd, &received_tlv.type, sizeof(received_tlv.type), 0);
        if (bytes_received <= 0) {
            if (bytes_received == 0) {
                std::cout << "Client disconnected" << std::endl;
            } else {
                perror("recv type failed");
            }
            break;
        }

        // 接收长度
        bytes_received = recv(client_fd, &received_tlv.length, sizeof(received_tlv.length), 0);
        if (bytes_received <= 0) {
            perror("recv length failed");
            break;
        }

        // 接收数据
        bytes_received = recv(client_fd, received_tlv.data, received_tlv.length, 0);
        if (bytes_received <= 0) {
            perror("recv data failed");
            break;
        }
        received_tlv.data[bytes_received] = '\0'; // 确保字符串终止

        std::cout << "Received TLV message from client:" << std::endl;
        std::cout << "Type: " << received_tlv.type << std::endl;
        std::cout << "Length: " << received_tlv.length << std::endl;
        std::cout << "Data: " << received_tlv.data << std::endl;

        // 准备响应数据
        TLV response_tlv;
        response_tlv.type = 2; // 响应类型设为2
        /* std::string response_msg = "Server received: " + std::string(received_tlv.data); */
        /* response_tlv.length = response_msg.length(); */
        /* strncpy(response_tlv.data, response_msg.c_str(), sizeof(response_tlv.data)); */

        /// 服务器代码修正// 只发送原始数据，不添加调试信息
        std::string response_msg = "Server received: " + std::string(received_tlv.data);
        response_tlv.length = response_msg.length(); // 纯数据长度（如18）
        send(client_fd, &response_tlv.type, 4, 0);
        send(client_fd, &response_tlv.length, 4, 0); 
        send(client_fd, response_msg.c_str(), response_tlv.length, 0);
        /* response_tlv.length = response_msg.length(); // 不包含 ", len:xx" */
        /* send(client_fd, &response_tlv.type, 4, 0); */
        /* send(client_fd, &response_tlv.length, 4, 0); */
        /* send(client_fd, response_msg.c_str(), response_tlv.length, 0); // 不发送额外的 ", len:xx"/ 发送响应 */
        /* send(client_fd, &response_tlv.type, sizeof(response_tlv.type), 0); */
        /* send(client_fd, &response_tlv.length, sizeof(response_tlv.length), 0); */
        /* send(client_fd, response_tlv.data, response_tlv.length, 0); */

        std::cout << "Sent response to client" << std::endl;
    }

    // 7. 关闭连接
    close(client_fd);
    close(server_fd);
    return 0;
}
