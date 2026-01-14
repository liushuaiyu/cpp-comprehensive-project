// C++20 网络编程示例
// 演示TCP/IP协议基础、套接字编程、高级网络编程和现代C++网络库

#include <iostream>
#include <string>
#include <vector>
#include <array>
#include <memory>
#include <stdexcept>
#include <cstdlib>
#include <cstring>
#include <chrono>
#include <thread>
#include <iomanip>
#include <functional>
#include <algorithm>
#include <future>
#include <atomic>
#include <list>
#include <map>

// 系统头文件
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <fcntl.h>
#include <sys/select.h>
#include <sys/poll.h>
#include <sys/epoll.h>

// 命名空间
using namespace std;
using namespace std::chrono;

// 全局常量
constexpr int BUFFER_SIZE = 1024;
constexpr int PORT = 8888;
constexpr int MAX_EPOLL_EVENTS = 10;

// 函数声明
void demo_tcp_server();
void demo_tcp_client();
void demo_udp_server();
void demo_udp_client();
void demo_select_server();
void demo_poll_server();
void demo_epoll_server();
void demo_address_conversion();
void demo_socket_options();
void demo_async_network();

// TCP服务器类
class TCPServer {
public:
    TCPServer(int port) : port_(port), server_fd_(-1) {}
    
    ~TCPServer() {
        if (server_fd_ != -1) {
            close(server_fd_);
        }
    }
    
    void start() {
        // 创建套接字
        server_fd_ = socket(AF_INET, SOCK_STREAM, 0);
        if (server_fd_ == -1) {
            throw runtime_error("socket 创建失败: " + string(strerror(errno)));
        }
        
        // 设置套接字选项 - 允许地址重用
        int opt = 1;
        if (setsockopt(server_fd_, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) == -1) {
            close(server_fd_);
            throw runtime_error("setsockopt 失败: " + string(strerror(errno)));
        }
        
        // 绑定地址
        sockaddr_in address;
        address.sin_family = AF_INET;
        address.sin_addr.s_addr = INADDR_ANY; // 监听所有网络接口
        address.sin_port = htons(port_);
        
        if (bind(server_fd_, (struct sockaddr*)&address, sizeof(address)) == -1) {
            close(server_fd_);
            throw runtime_error("bind 失败: " + string(strerror(errno)));
        }
        
        // 开始监听，最大连接队列长度为5
        if (listen(server_fd_, 5) == -1) {
            close(server_fd_);
            throw runtime_error("listen 失败: " + string(strerror(errno)));
        }
        
        cout << "TCP服务器: 监听端口 " << port_ << "...\n";
    }
    
    void accept_and_handle() {
        sockaddr_in client_addr;
        socklen_t client_addr_len = sizeof(client_addr);
        
        // 接受连接
        int client_fd = accept(server_fd_, (struct sockaddr*)&client_addr, &client_addr_len);
        if (client_fd == -1) {
            throw runtime_error("accept 失败: " + string(strerror(errno)));
        }
        
        char client_ip[INET_ADDRSTRLEN];
        inet_ntop(AF_INET, &client_addr.sin_addr, client_ip, INET_ADDRSTRLEN);
        cout << "TCP服务器: 接受连接来自 " << client_ip << ":" << ntohs(client_addr.sin_port) << "\n";
        
        // 处理客户端连接
        handle_client(client_fd);
        
        close(client_fd);
        cout << "TCP服务器: 连接关闭\n";
    }
    
private:
    void handle_client(int client_fd) {
        char buffer[BUFFER_SIZE];
        ssize_t bytes_read;
        
        // 读取客户端数据
        while ((bytes_read = read(client_fd, buffer, sizeof(buffer))) > 0) {
            buffer[bytes_read] = '\0';
            cout << "TCP服务器: 收到数据: '" << buffer << "'\n";
            
            // 发送响应
            string response = "服务器已收到: " + string(buffer);
            if (send(client_fd, response.c_str(), response.size(), 0) == -1) {
                cerr << "TCP服务器: 发送失败: " << strerror(errno) << endl;
                break;
            }
        }
        
        if (bytes_read == -1) {
            cerr << "TCP服务器: 读取失败: " << strerror(errno) << endl;
        }
    }
    
    int port_;
    int server_fd_;
};

// TCP客户端类
class TCPClient {
public:
    TCPClient() : client_fd_(-1) {}
    
    ~TCPClient() {
        if (client_fd_ != -1) {
            close(client_fd_);
        }
    }
    
    void connect_to_server(const string& server_ip, int port) {
        // 创建套接字
        client_fd_ = socket(AF_INET, SOCK_STREAM, 0);
        if (client_fd_ == -1) {
            throw runtime_error("socket 创建失败: " + string(strerror(errno)));
        }
        
        // 设置服务器地址
        sockaddr_in server_addr;
        server_addr.sin_family = AF_INET;
        server_addr.sin_port = htons(port);
        
        // 将IP地址转换为网络字节序
        if (inet_pton(AF_INET, server_ip.c_str(), &server_addr.sin_addr) <= 0) {
            close(client_fd_);
            throw runtime_error("无效的服务器地址: " + server_ip);
        }
        
        // 连接服务器
        if (connect(client_fd_, (struct sockaddr*)&server_addr, sizeof(server_addr)) == -1) {
            close(client_fd_);
            throw runtime_error("连接失败: " + string(strerror(errno)));
        }
        
        cout << "TCP客户端: 已连接到服务器 " << server_ip << ":" << port << "\n";
    }
    
    void send_data(const string& data) {
        if (send(client_fd_, data.c_str(), data.size(), 0) == -1) {
            throw runtime_error("发送失败: " + string(strerror(errno)));
        }
        
        // 接收响应
        char buffer[BUFFER_SIZE];
        ssize_t bytes_read = read(client_fd_, buffer, sizeof(buffer));
        if (bytes_read > 0) {
            buffer[bytes_read] = '\0';
            cout << "TCP客户端: 收到响应: '" << buffer << "'\n";
        } else if (bytes_read == -1) {
            throw runtime_error("接收失败: " + string(strerror(errno)));
        }
    }
    
private:
    int client_fd_;
};

// UDP服务器类
class UDPServer {
public:
    UDPServer(int port) : port_(port), server_fd_(-1) {}
    
    ~UDPServer() {
        if (server_fd_ != -1) {
            close(server_fd_);
        }
    }
    
    void start() {
        // 创建UDP套接字
        server_fd_ = socket(AF_INET, SOCK_DGRAM, 0);
        if (server_fd_ == -1) {
            throw runtime_error("socket 创建失败: " + string(strerror(errno)));
        }
        
        // 绑定地址
        sockaddr_in address;
        address.sin_family = AF_INET;
        address.sin_addr.s_addr = INADDR_ANY;
        address.sin_port = htons(port_);
        
        if (bind(server_fd_, (struct sockaddr*)&address, sizeof(address)) == -1) {
            close(server_fd_);
            throw runtime_error("bind 失败: " + string(strerror(errno)));
        }
        
        cout << "UDP服务器: 监听端口 " << port_ << "...\n";
        
        // 处理客户端数据
        handle_clients();
    }
    
private:
    void handle_clients() {
        char buffer[BUFFER_SIZE];
        sockaddr_in client_addr;
        socklen_t client_addr_len = sizeof(client_addr);
        
        while (true) {
            // 接收数据
            ssize_t bytes_read = recvfrom(server_fd_, buffer, sizeof(buffer), 0, 
                                        (struct sockaddr*)&client_addr, &client_addr_len);
            
            if (bytes_read == -1) {
                cerr << "UDP服务器: 接收失败: " << strerror(errno) << endl;
                continue;
            }
            
            buffer[bytes_read] = '\0';
            
            // 获取客户端地址信息
            char client_ip[INET_ADDRSTRLEN];
            inet_ntop(AF_INET, &client_addr.sin_addr, client_ip, INET_ADDRSTRLEN);
            int client_port = ntohs(client_addr.sin_port);
            
            cout << "UDP服务器: 收到来自 " << client_ip << ":" << client_port << " 的数据: '" << buffer << "'\n";
            
            // 发送响应
            string response = "UDP服务器已收到: " + string(buffer);
            sendto(server_fd_, response.c_str(), response.size(), 0, 
                  (struct sockaddr*)&client_addr, client_addr_len);
        }
    }
    
    int port_;
    int server_fd_;
};

// UDP客户端类
class UDPClient {
public:
    UDPClient() : client_fd_(-1) {}
    
    ~UDPClient() {
        if (client_fd_ != -1) {
            close(client_fd_);
        }
    }
    
    void init() {
        client_fd_ = socket(AF_INET, SOCK_DGRAM, 0);
        if (client_fd_ == -1) {
            throw runtime_error("socket 创建失败: " + string(strerror(errno)));
        }
    }
    
    void send_to_server(const string& server_ip, int port, const string& data) {
        sockaddr_in server_addr;
        server_addr.sin_family = AF_INET;
        server_addr.sin_port = htons(port);
        
        if (inet_pton(AF_INET, server_ip.c_str(), &server_addr.sin_addr) <= 0) {
            throw runtime_error("无效的服务器地址: " + server_ip);
        }
        
        // 发送数据
        if (sendto(client_fd_, data.c_str(), data.size(), 0, 
                  (struct sockaddr*)&server_addr, sizeof(server_addr)) == -1) {
            throw runtime_error("发送失败: " + string(strerror(errno)));
        }
        
        cout << "UDP客户端: 发送数据: '" << data << "' 到 " << server_ip << ":" << port << "\n";
        
        // 接收响应
        char buffer[BUFFER_SIZE];
        socklen_t addr_len = sizeof(server_addr);
        ssize_t bytes_received = recvfrom(client_fd_, buffer, sizeof(buffer), 0, 
                                        (struct sockaddr*)&server_addr, &addr_len);
        
        if (bytes_received == -1) {
            throw runtime_error("接收失败: " + string(strerror(errno)));
        }
        
        buffer[bytes_received] = '\0';
        cout << "UDP客户端: 收到响应: '" << buffer << "'\n";
    }
    
private:
    int client_fd_;
};

// select服务器（处理多个客户端）
void select_server() {
    int server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd == -1) {
        cerr << "select服务器: socket 创建失败: " << strerror(errno) << endl;
        return;
    }
    
    // 设置地址重用
    int opt = 1;
    setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));
    
    // 绑定地址
    sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(PORT);
    
    if (bind(server_fd, (struct sockaddr*)&addr, sizeof(addr)) == -1) {
        cerr << "select服务器: bind 失败: " << strerror(errno) << endl;
        close(server_fd);
        return;
    }
    
    if (listen(server_fd, 5) == -1) {
        cerr << "select服务器: listen 失败: " << strerror(errno) << endl;
        close(server_fd);
        return;
    }
    
    cout << "select服务器: 监听端口 " << PORT << "...\n";
    
    fd_set read_fds;
    int max_fd = server_fd;
    
    while (true) {
        FD_ZERO(&read_fds);
        FD_SET(server_fd, &read_fds);
        
        // 等待事件
        int activity = select(max_fd + 1, &read_fds, nullptr, nullptr, nullptr);
        
        if (activity == -1) {
            cerr << "select服务器: select 错误: " << strerror(errno) << endl;
            continue;
        }
        
        // 检查是否有新连接
        if (FD_ISSET(server_fd, &read_fds)) {
            sockaddr_in client_addr;
            socklen_t client_len = sizeof(client_addr);
            int client_fd = accept(server_fd, (struct sockaddr*)&client_addr, &client_len);
            
            if (client_fd == -1) {
                cerr << "select服务器: accept 失败: " << strerror(errno) << endl;
                continue;
            }
            
            cout << "select服务器: 新连接\n";
            
            // 读取客户端数据
            char buffer[BUFFER_SIZE];
            ssize_t bytes_read = read(client_fd, buffer, BUFFER_SIZE);
            if (bytes_read > 0) {
                buffer[bytes_read] = '\0';
                cout << "select服务器: 收到数据: '" << buffer << "'\n";
            }
            
            close(client_fd);
        }
    }
    
    close(server_fd);
}

// epoll服务器（高性能事件驱动）
void epoll_server() {
    int server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd == -1) {
        cerr << "epoll服务器: socket 创建失败: " << strerror(errno) << endl;
        return;
    }
    
    // 设置地址重用
    int opt = 1;
    setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));
    
    // 绑定
    sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(PORT + 1);
    
    if (bind(server_fd, (struct sockaddr*)&addr, sizeof(addr)) == -1) {
        cerr << "epoll_server: bind failed: " << strerror(errno) << endl;
        close(server_fd);
        return;
    }
    
    if (listen(server_fd, 5) == -1) {
        cerr << "epoll_server: listen failed: " << strerror(errno) << endl;
        close(server_fd);
        return;
    }
    
    // 创建epoll实例
    int epoll_fd = epoll_create1(0);
    if (epoll_fd == -1) {
        cerr << "epoll_create1 failed: " << strerror(errno) << endl;
        close(server_fd);
        return;
    }
    
    // 添加服务器套接字到epoll
    epoll_event ev;
    ev.events = EPOLLIN | EPOLLET;
    ev.data.fd = server_fd;
    if (epoll_ctl(epoll_fd, EPOLL_CTL_ADD, server_fd, &ev) == -1) {
        cerr << "epoll_ctl failed: " << strerror(errno) << endl;
        close(server_fd);
        close(epoll_fd);
        return;
    }
    
    epoll_event events[MAX_EPOLL_EVENTS];
    
    while (true) {
        int n = epoll_wait(epoll_fd, events, MAX_EPOLL_EVENTS, -1);
        if (n == -1) {
            cerr << "epoll_wait failed: " << strerror(errno) << endl;
            continue;
        }
        
        for (int i = 0; i < n; ++i) {
            int fd = events[i].data.fd;
            if (fd == server_fd) {
                // 新连接
                sockaddr_in client_addr;
                socklen_t client_len = sizeof(client_addr);
                int client_fd = accept(server_fd, (struct sockaddr*)&client_addr, &client_len);
                if (client_fd == -1) {
                    cerr << "epoll_server: accept failed: " << strerror(errno) << endl;
                    continue;
                }
                
                // 处理数据
                char buffer[BUFFER_SIZE];
                ssize_t bytes_read = read(client_fd, buffer, BUFFER_SIZE);
                
                if (bytes_read > 0) {
                    buffer[bytes_read] = '\0';
                    cout << "epoll_server: received: '" << buffer << "'\n";
                }
                
                // 关闭客户端
                close(client_fd);
            }
        }
    }
}

// 演示地址转换
void demo_address_conversion() {
    cout << "\n地址转换演示:\n";
    
    // 字符串转网络字节序
    const char* ip_str = "192.168.1.1";
    in_addr_t net_addr = inet_addr(ip_str);
    cout << "inet_addr: '" << ip_str << "' -> 网络字节序: " << hex << net_addr << dec << endl;
    
    // 网络字节序转字符串
    in_addr addr;
    addr.s_addr = net_addr;
    char buf[INET_ADDRSTRLEN];
    const char* result = inet_ntop(AF_INET, &addr, buf, INET_ADDRSTRLEN);
    cout << "inet_ntop: 网络字节序 " << hex << net_addr << " -> '" << result << "'" << dec << endl;
    
    // IPv6 演示
    cout << "\nIPv6 地址转换:\n";
    const char* ipv6_str = "2001:0db8:85a3:0000:0000:8a2e:0370:7334";
    in6_addr ipv6_addr;
    if (inet_pton(AF_INET6, ipv6_str, &ipv6_addr) > 0) {
        char ipv6_buf[INET6_ADDRSTRLEN];
        inet_ntop(AF_INET6, &ipv6_addr, ipv6_buf, INET6_ADDRSTRLEN);
        cout << "IPv6: '" << ipv6_str << "' -> 网络字节序 -> '" << ipv6_buf << "'\n";
    }
}

// 演示套接字选项
void demo_socket_options() {
    cout << "\n套接字选项演示:\n";
    
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        cerr << "socket 创建失败: " << strerror(errno) << endl;
        return;
    }
    
    // 获取套接字发送缓冲区大小
    int send_buf;
    socklen_t opt_len = sizeof(send_buf);
    getsockopt(sock, SOL_SOCKET, SO_SNDBUF, &send_buf, &opt_len);
    cout << "默认发送缓冲区大小: " << send_buf << " 字节\n";
    
    // 设置套接字缓冲区大小
    send_buf = 65536;
    setsockopt(sock, SOL_SOCKET, SO_SNDBUF, &send_buf, sizeof(send_buf));
    
    // 验证设置
    getsockopt(sock, SOL_SOCKET, SO_SNDBUF, &send_buf, &opt_len);
    cout << "修改后发送缓冲区大小: " << send_buf << " 字节\n";
    
    // 获取套接字接收缓冲区大小
    int recv_buf;
    getsockopt(sock, SOL_SOCKET, SO_RCVBUF, &recv_buf, &opt_len);
    cout << "接收缓冲区大小: " << recv_buf << " 字节\n";
    
    // 检查地址重用选项
    int reuse_addr = 1;
    setsockopt(sock, SOL_SOCKET, SO_REUSEADDR, &reuse_addr, sizeof(reuse_addr));
    getsockopt(sock, SOL_SOCKET, SO_REUSEADDR, &reuse_addr, &opt_len);
    cout << "SO_REUSEADDR 设置: " << (reuse_addr ? "启用" : "禁用") << endl;
    
    close(sock);
}

// 演示异步网络操作
void demo_async_network() {
    cout << "\n异步网络操作演示:\n";
    
    // 使用future和async
    auto future_result = async(launch::async, []() -> string {
        // 模拟网络请求
        this_thread::sleep_for(seconds(1));
        return "异步网络操作结果";
    });
    
    cout << "等待异步操作完成...\n";
    
    // 获取结果
    string result = future_result.get();
    cout << "异步操作结果: " << result << endl;
    
    // 使用promise和future
    promise<string> net_promise;
    auto net_future = net_promise.get_future();
    
    thread([&net_promise]() {
        this_thread::sleep_for(seconds(1));
        net_promise.set_value("Promise完成");
    }).detach();
    
    net_future.wait();
    cout << "promise结果: " << net_future.get() << endl;
}

int main() {
    cout << "=== C++20 网络编程演示 ===\n\n";
    
    // 演示地址转换
    demo_address_conversion();
    
    // 演示套接字选项
    demo_socket_options();
    
    // 演示异步网络
    demo_async_network();
    
    // TCP客户端服务器演示
    cout << "\n=== TCP客户端服务器演示 ===\n";
    thread tcp_server_thread([] {
        try {
            TCPServer server(PORT);
            server.start();
            server.accept_and_handle();
        } catch (const exception& e) {
            cerr << "TCP服务器错误: " << e.what() << endl;
        }
    });
    
    thread tcp_client_thread([] {
        this_thread::sleep_for(milliseconds(500));
        try {
            TCPClient client;
            client.connect_to_server("127.0.0.1", PORT);
            client.send_data("Hello TCP!");
        } catch (const exception& e) {
            cerr << "TCP客户端错误: " << e.what() << endl;
        }
    });
    
    tcp_server_thread.join();
    tcp_client_thread.join();
    
    // UDP演示
    cout << "\n=== UDP客户端服务器演示 ===\n";
    thread udp_server_thread([] {
        try {
            UDPServer server(PORT + 1);
            server.start();
        } catch (const exception& e) {
            cerr << "UDP服务器错误: " << e.what() << endl;
        }
    });
    
    thread udp_client_thread([] {
        this_thread::sleep_for(milliseconds(500));
        try {
            UDPClient client;
            client.init();
            client.send_to_server("127.0.0.1", PORT + 1, "Hello UDP!");
        } catch (const exception& e) {
            cerr << "UDP客户端错误: " << e.what() << endl;
        }
    });
    
    udp_server_thread.detach();
    udp_client_thread.join();
    
    cout << "\n=== 演示完成 ===\n";
    return 0;
}
