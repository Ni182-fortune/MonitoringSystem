### 01_Project

基于 C++ 的**TCP 服务器框架**，主要用于处理客户端连接和业务逻辑（如用户登录流程），采用了线程池、IO 多路复用（epoll）等技术，整体架构清晰，模块化程度高。以下是对代码的详细讲解，按功能模块划分：

### **一、核心模块概览**

整个代码可分为**网络通信层**、**线程池与任务调度**、**业务逻辑层**、**辅助工具类**四大模块，各模块通过类封装实现低耦合。

### **二、网络通信层（TCP 服务器核心）**

负责建立 TCP 连接、监听客户端请求、处理数据收发，核心类包括`Acceptor`、`TcpConnection`、`EventLoop`、`Socket`等。

#### 1. `Socket`与`InetAddress`：底层网络接口封装

- **`Socket`类**（`Socket.hpp`/`Socket.cc`）：
  封装了 Linux 系统调用`socket()`、`shutdown()`、`close()`，管理套接字文件描述符（`_fd`）。
  - 构造函数创建套接字（`AF_INET`协议族，`SOCK_STREAM`流式套接字，即 TCP）。
  - `shutdownWrite()`：关闭套接字的写端（半关闭），用于告知客户端不再发送数据。
- **`InetAddress`类**（`InetAddress.hpp`/`InetAddress.cc`）：
  封装 IP 地址和端口号，基于`struct sockaddr_in`（IPv4 地址结构）。
  - 构造函数支持通过 “端口号” 或 “IP + 端口号” 初始化，自动转换主机字节序到网络字节序（`htons()`、`inet_addr()`）。
  - 提供`ip()`和`port()`方法，将网络字节序转换为主机字节序供上层使用。

#### 2. `Acceptor`：服务器监听与连接建立

- **功能**：负责绑定端口、监听连接请求，并接收新客户端的连接。
- **核心方法**（Acceptor.hpp/Acceptor.cc）：
  - 构造函数：初始化监听地址（`_addr`）和监听套接字（`_listenSock`）。
  - ready()：初始化流程的封装，依次调用setReuseAddr()、setReusePort()、bind()、listen()。
    - `setReuseAddr()`/`setReusePort()`：通过`setsockopt()`设置套接字选项，允许端口复用（解决服务器重启时的 “地址已被使用” 问题）。
    - `bind()`：将监听套接字与指定 IP 和端口绑定（调用系统`::bind()`）。
    - `listen()`：将套接字设为监听状态，最大等待队列长度为 128（调用系统`::listen()`）。
  - `accept()`：调用系统`::accept()`接收新客户端连接，返回通信套接字描述符（`peerfd`）。

#### 3. `EventLoop`：IO 事件循环与调度

- **功能**：基于`epoll`实现 IO 多路复用，监听套接字事件（新连接、数据到达、连接关闭），并调度对应的处理函数。
- **核心属性**（`EventLoop.hpp`/`EventLoop.cc`）：
  - `_epfd`：`epoll`实例的文件描述符（通过`epoll_create1()`创建）。
  - `_eventfd`：用于线程间唤醒的文件描述符（`eventfd`，解决 IO 线程阻塞在`epoll_wait`时的唤醒问题）。
  - `_eventArr`：存储`epoll`返回的就绪事件（`struct epoll_event`数组）。
  - `_conns`：映射已建立的连接（`fd` -> `TcpConnection`对象指针）。
- **核心流程**：
  1. `loop()`：启动事件循环，循环调用`waitEpollFd()`等待事件。
  2. waitEpollFd()：调用epoll_wait()阻塞等待事件，处理 3 类事件：
     - **新连接事件**（监听套接字`_acceptor.fd()`就绪）：调用`handleNewConnection()`，接收连接并创建`TcpConnection`对象，添加到`_conns`。
     - **唤醒事件**（`_eventfd`就绪）：调用`handleRead()`读取唤醒信号，再调用`doPendingFunctors()`执行待处理任务（如计算线程提交的发送数据任务）。
     - **数据事件**（已连接套接字就绪）：调用`handleMessage(fd)`，处理客户端发送的数据或连接关闭。

#### 4. `TcpConnection`：客户端连接管理

- **功能**：封装单个 TCP 连接的生命周期，负责数据收发和回调管理。
- **核心属性**（`TcpConnection.hpp`/`TcpConnection.cc`）：
  - `_sock`：通信套接字（`Socket`对象）。
  - `_sockIO`：数据读写工具（`SocketIO`对象）。
  - `_localAddr`/`_peerAddr`：本地地址和客户端地址（`InetAddress`对象）。
  - `_onConnection`/`_onMessage`/`_onClose`：连接建立、消息到达、连接关闭的回调函数。
- **核心方法**：
  - `readPacket()`：通过`SocketIO`读取`Packet`（自定义数据包结构，包含`type`、`length`、`msg`）。
  - `send()`/`sendInLoop()`：发送数据，`sendInLoop()`会将任务提交到 IO 线程的待处理队列（通过`EventLoop::runInLoop()`），避免多线程直接操作套接字。
  - `shutdown()`：关闭写端，触发客户端的连接关闭事件。

#### 5. `SocketIO`：数据读写工具

- **功能**：封装套接字的读写操作，支持固定长度读取、按行读取、TLV 格式数据包读取。
- 核心方法（SocketIO.hpp/SocketIO.cc）：
  - `readn()`：读取指定字节数（`len`），循环调用`recv()`直到读完或出错（处理中断信号`EINTR`）。
  - `readline()`：读取一行数据（以`\n`为结束符），通过`recvPeek()`预读内核缓冲区，找到`\n`后再实际读取。
  - `readPacket()`：读取`Packet`结构（先读`type`和`length`，再读`msg`内容）。
  - `writen()`：发送指定字节数，循环调用`send()`确保数据发送完整。

### **三、线程池与任务调度**

通过线程池处理耗时的业务逻辑，避免阻塞 IO 线程，核心类包括`ThreadPool`、`TaskQueue`、`Thread`。

#### 1. `Task`与`TaskQueue`：任务与任务队列

- **`Task`**（`Task.hpp`）：定义任务类型为`std::function<void()>`，可封装任意无参函数或 lambda 表达式。

- `TaskQueue`（TaskQueue.hpp/TaskQueue.cc）：线程安全的任务队列，使用互斥锁（MutexLock）和条件变量（

  Condition）实现生产者 - 消费者模型。

  - `push()`：生产者（如 IO 线程）添加任务，若队列满则等待`_notFull`条件。
  - `pop()`：消费者（如线程池工作线程）获取任务，若队列为空则等待`_notEmpty`条件。
  - `wakeup()`：唤醒所有等待的消费者线程（用于线程池停止时）。

#### 2. `Thread`与`ThreadPool`：线程与线程池

- **`Thread`**（`Thread.hpp`/`Thread.cc`）：封装线程的创建与回收，通过`pthread_create()`创建线程，`start_routine()`为线程入口函数（调用任务回调）。
- `ThreadPool`（ThreadPool.hpp/ThreadPool.cc）：管理多个工作线程，从任务队列获取任务并执行。
  - 构造函数：指定线程数（`_threadNum`）和任务队列大小（`_queSize`）。
  - `start()`：创建并启动所有工作线程，每个线程循环调用`doTask()`从队列取任务执行。
  - `addTask()`：向任务队列添加任务（供 IO 线程提交业务逻辑）。
  - `stop()`：等待所有任务执行完毕，唤醒所有线程并回收资源。

### **四、业务逻辑层（用户登录流程）**

通过`BusinessService`处理具体业务，目前实现了用户登录的两个阶段（`UserLoginSection1`/`UserLoginSection2`）。

#### 1. `Message`：数据结构定义

- **`TaskType`**：枚举登录相关的消息类型（如`TASK_TYPE_LOGIN_SECTION1`表示登录第一阶段请求）。
- **`TLV`**：Type-Length-Value 结构，用于网络传输（`type`：消息类型，`length`：数据长度，`data`：数据内容）。
- **`Packet`**：与`TLV`对应，用于内存中的数据存储（`msg`为字符串形式的内容）。

#### 2. `UserLoginSection1`：登录第一阶段

- **功能**：处理客户端发送的用户名，从系统`/etc/shadow`文件中查询用户密文，并提取盐值返回给客户端。
- 核心流程（BusinessService.cc）：
  1. 从`_packet`中获取用户名（`username`）。
  2. 调用`getspnam()`（系统函数）查询`/etc/shadow`中的用户信息（`struct spwd`）。
  3. 若用户不存在：返回`TASK_TYPE_LOGIN_SECTION1_RESP_ERROR`。
  4. 若用户存在：调用`getSetting()`提取密文中的盐值（`setting`），返回`TASK_TYPE_LOGIN_SECTION1_RESP_OK`及盐值。

#### 3. `UserLoginSection2`：登录第二阶段（待实现）

- 预留类，用于处理客户端发送的加密密码（结合第一阶段返回的盐值），验证密码正确性。

### **五、辅助工具类**

- **`Noncopyable`**（`Noncopyable.hpp`）：禁用拷贝构造和赋值运算符，通过私有继承确保对象不可复制（如`Socket`、`MutexLock`）。
- `MutexLock`与`Condition`：封装互斥锁（pthread_mutex_t）和条件变量（pthread_cond_t），提供线程同步机制。
  - `MutexLockGuard`：RAII 模式的锁管理，构造时加锁，析构时解锁，避免死锁。
- **`Configuration`**：单例模式的配置文件管理器，读取`server.conf`并存储配置项（如线程数、端口号）。
- **`Mylogger`**：基于`log4cpp`的日志工具，支持输出到控制台和文件，按级别（DEBUG/INFO/WARN/ERROR）记录日志。

### **六、服务器启动与运行流程**

以`TestServer.cc`为例，完整启动流程如下：

1. 初始化配置（`Configuration`）：读取`server.conf`，获取线程数、任务队列大小、端口号。
2. 创建`SmartHomeMonitorServer`：初始化线程池（`_threadpool`）和 TCP 服务器（`_server`）。
3. 设置回调函数：`onConnection`（连接建立）、`onMessage`（消息到达）、`onClose`（连接关闭）。
4. 启动服务器：线程池启动工作线程，TCP 服务器启动`EventLoop`进入事件循环。
5. 处理客户端请求：
   - 客户端连接时，`Acceptor`接收连接，`EventLoop`创建`TcpConnection`并触发`onConnection`。
   - 客户端发送数据时，`EventLoop`调用`onMessage`，解析`Packet`并提交对应的业务任务（如`UserLoginSection1::process`）到线程池。
   - 线程池执行任务后，通过`TcpConnection::sendInLoop()`向客户端发送响应。

### **总结**

该代码是一个**高并发 TCP 服务器框架**，通过模块化设计实现了网络通信、线程调度、业务逻辑的分离，核心技术点包括：

- IO 多路复用（epoll）实现高效 IO 事件监听；
- 线程池避免频繁创建线程的开销；
- 生产者 - 消费者模型（任务队列）实现线程间通信；
- 封装系统调用（如`socket`、`pthread`）简化开发。

可基于此框架扩展更多业务（如数据传输、命令执行等），只需在`onMessage`中添加新的任务类型和处理逻辑即可。