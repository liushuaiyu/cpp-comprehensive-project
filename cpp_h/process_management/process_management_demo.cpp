// C++20 Linux进程管理示例
// 演示进程创建与控制、进程间通信和守护进程的实现

#include <iostream>
#include <string>
#include <vector>
#include <array>
#include <thread>
#include <chrono>
#include <filesystem>
#include <fstream>
#include <stdexcept>
#include <cstdlib>
#include <cstring>
#include <csignal>
#include <atomic>

// 系统头文件
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/ipc.h>
#include <sys/sem.h>
#include <sys/shm.h>
#include <sys/msg.h>
#include <sys/socket.h>
#include <sys/un.h>
#include <fcntl.h>
#include <signal.h>
#include <semaphore.h>
#include <linux/limits.h>

namespace fs = std::filesystem;

// 全局变量用于信号处理
std::atomic<bool> g_running(true);

// 消息队列结构体
struct Message {
    long mtype;         // 消息类型
    char mtext[256];    // 消息内容
};

// 共享内存数据结构
struct SharedData {
    int counter;
    char message[256];
};

// 函数声明
void demo_process_ids();
void demo_fork_process();
void demo_wait_functions();
void demo_zombie_orphan();
void demo_pipe_communication();
void demo_named_pipe();
void demo_systemv_semaphore();
void demo_posix_semaphore();
void demo_systemv_message_queue();
void demo_systemv_shared_memory();
void demo_local_socket();
void demo_daemon_process();
void signal_handler(int sig);

// 清理函数
template<typename T> void cleanup_resource(T resource, const std::string& type);

int main() {
    std::cout << "=== Linux进程管理演示 (C++20) ===\n\n";
    
    try {
        // 1. 演示进程ID获取
        demo_process_ids();
        std::cout << "\n";
        
        // 2. 演示进程创建与控制
        demo_fork_process();
        std::cout << "\n";
        
        // 3. 演示进程等待函数
        demo_wait_functions();
        std::cout << "\n";
        
        // 4. 演示僵尸进程与孤儿进程
        demo_zombie_orphan();
        std::cout << "\n";
        
        // 5. 演示匿名管道通信
        demo_pipe_communication();
        std::cout << "\n";
        
        // 6. 演示System V信号量
        demo_systemv_semaphore();
        std::cout << "\n";
        
        // 7. 演示System V消息队列
        demo_systemv_message_queue();
        std::cout << "\n";
        
        // 8. 演示System V共享内存
        demo_systemv_shared_memory();
        std::cout << "\n";
        
        // 9. 演示本地套接字通信
        demo_local_socket();
        std::cout << "\n";
        
        std::cout << "=== 进程管理演示完成 ===\n";
        return EXIT_SUCCESS;
    } catch (const std::exception& e) {
        std::cerr << "错误: " << e.what() << std::endl;
        return EXIT_FAILURE;
    }
}

// 演示进程ID获取
void demo_process_ids() {
    std::cout << "1. 进程ID与父进程ID演示\n";
    std::cout << "-----------------------------------\n";
    
    pid_t pid = getpid();
    pid_t ppid = getppid();
    
    std::cout << "当前进程ID (PID): " << pid << std::endl;
    std::cout << "父进程ID (PPID): " << ppid << std::endl;
    
    // 获取用户ID和组ID
    uid_t uid = getuid();
    gid_t gid = getgid();
    
    std::cout << "用户ID (UID): " << uid << std::endl;
    std::cout << "组ID (GID): " << gid << std::endl;
}

// 演示进程创建（fork）
void demo_fork_process() {
    std::cout << "2. 进程创建（fork）演示\n";
    std::cout << "-----------------------------------\n";
    
    std::cout << "父进程 (PID: " << getpid() << ") 开始执行\n";
    
    pid_t pid = fork();
    
    if (pid == -1) {
        throw std::runtime_error("fork() 失败: " + std::string(strerror(errno)));
    } else if (pid == 0) {
        // 子进程
        std::cout << "子进程 (PID: " << getpid() << ", 父PID: " << getppid() << ") 执行\n";
        
        // 子进程执行一些简单操作
        std::cout << "子进程正在执行...\n";
        std::this_thread::sleep_for(std::chrono::seconds(1));
        
        // 使用exec系列函数执行新程序
        std::cout << "子进程将执行 'echo Hello from exec' 命令\n";
        execlp("echo", "echo", "Hello from exec", nullptr);
        
        // 如果exec成功，下面的代码不会执行
        std::cerr << "execlp() 失败: " << strerror(errno) << std::endl;
        _exit(EXIT_FAILURE);
    } else {
        // 父进程
        std::cout << "父进程 (PID: " << getpid() << ") 创建了子进程 (PID: " << pid << ")\n";
        std::cout << "父进程继续执行...\n";
        
        // 等待子进程结束
        int status;
        waitpid(pid, &status, 0);
        
        std::cout << "父进程等待到子进程结束\n";
    }
}

// 演示进程等待函数
void demo_wait_functions() {
    std::cout << "3. 进程等待函数演示\n";
    std::cout << "-----------------------------------\n";
    
    const int num_children = 3;
    std::vector<pid_t> child_pids;
    
    // 创建多个子进程
    for (int i = 0; i < num_children; ++i) {
        pid_t pid = fork();
        
        if (pid == -1) {
            throw std::runtime_error("fork() 失败: " + std::string(strerror(errno)));
        } else if (pid == 0) {
            // 子进程
            std::cout << "子进程 " << i+1 << " (PID: " << getpid() << ") 开始执行，将睡眠 " << (i+1) << " 秒\n";
            std::this_thread::sleep_for(std::chrono::seconds(i+1));
            std::cout << "子进程 " << i+1 << " 结束，退出码: " << i+1 << "\n";
            _exit(i+1);
        } else {
            // 父进程
            child_pids.push_back(pid);
        }
    }
    
    // 使用waitpid等待特定子进程
    std::cout << "父进程将等待子进程 " << child_pids[1] << "\n";
    int status;
    waitpid(child_pids[1], &status, 0);
    
    if (WIFEXITED(status)) {
        std::cout << "waitpid: 子进程退出，退出码: " << WEXITSTATUS(status) << std::endl;
    }
    
    // 使用wait等待任意子进程
    std::cout << "父进程使用wait等待任意子进程\n";
    pid_t waited_pid = wait(&status);
    if (WIFEXITED(status)) {
        std::cout << "wait: 子进程 " << waited_pid << " 退出，退出码: " << WEXITSTATUS(status) << std::endl;
    }
    
    // 使用waitid等待剩余子进程
    std::cout << "父进程使用waitid等待剩余子进程\n";
    siginfo_t info;
    while (waitid(P_ALL, 0, &info, WEXITED | WNOHANG) == 0) {
        if (info.si_pid != 0) {
            std::cout << "waitid: 子进程 " << info.si_pid << " 退出，退出码: " << info.si_status << std::endl;
        } else {
            break;
        }
    }
}

// 演示僵尸进程与孤儿进程
void demo_zombie_orphan() {
    std::cout << "4. 僵尸进程与孤儿进程演示\n";
    std::cout << "-----------------------------------\n";
    
    // 演示僵尸进程
    std::cout << "演示僵尸进程...\n";
    pid_t zombie_pid = fork();
    
    if (zombie_pid == 0) {
        // 子进程立即退出，成为僵尸进程
        std::cout << "僵尸子进程 (PID: " << getpid() << ") 立即退出\n";
        _exit(EXIT_SUCCESS);
    } else {
        // 父进程睡眠2秒，让子进程成为僵尸进程
        std::cout << "父进程将睡眠2秒，子进程 (PID: " << zombie_pid << ") 成为僵尸进程\n";
        std::cout << "可以使用 'ps aux | grep Z' 查看僵尸进程\n";
        std::this_thread::sleep_for(std::chrono::seconds(2));
        
        // 父进程等待子进程，清理僵尸进程
        waitpid(zombie_pid, nullptr, 0);
        std::cout << "父进程清理了僵尸进程\n";
    }
    
    std::cout << "\n演示孤儿进程...\n";
    pid_t orphan_pid = fork();
    
    if (orphan_pid == 0) {
        // 子进程
        std::cout << "子进程 (PID: " << getpid() << ", 父PID: " << getppid() << ") 开始执行\n";
        std::cout << "子进程将睡眠5秒，期间父进程会退出，使其成为孤儿进程\n";
        
        // 子进程睡眠，等待父进程退出
        std::this_thread::sleep_for(std::chrono::seconds(3));
        
        // 检查父进程ID，应该变为1（init/systemd进程）
        std::cout << "子进程现在的父PID: " << getppid() << " (孤儿进程被init/systemd收养)\n";
        std::this_thread::sleep_for(std::chrono::seconds(2));
        
        std::cout << "孤儿进程结束\n";
        _exit(EXIT_SUCCESS);
    } else {
        // 父进程
        std::cout << "父进程 (PID: " << getpid() << ") 创建了子进程 (PID: " << orphan_pid << ")\n";
        std::cout << "父进程将在1秒后退出\n";
        std::this_thread::sleep_for(std::chrono::seconds(1));
        std::cout << "父进程退出\n";
    }
    
    // 给孤儿进程足够的时间完成演示
    std::this_thread::sleep_for(std::chrono::seconds(6));
}

// 演示匿名管道通信
void demo_pipe_communication() {
    std::cout << "5. 匿名管道通信演示\n";
    std::cout << "-----------------------------------\n";
    
    int pipefd[2];
    
    // 创建匿名管道
    if (pipe(pipefd) == -1) {
        throw std::runtime_error("pipe() 失败: " + std::string(strerror(errno)));
    }
    
    pid_t pid = fork();
    
    if (pid == -1) {
        throw std::runtime_error("fork() 失败: " + std::string(strerror(errno)));
    } else if (pid == 0) {
        // 子进程：读取管道数据
        close(pipefd[1]);  // 关闭写端
        
        std::array<char, 128> buffer;
        ssize_t bytes_read = read(pipefd[0], buffer.data(), buffer.size());
        
        if (bytes_read > 0) {
            std::cout << "子进程从管道读取到: " << std::string(buffer.data(), bytes_read) << std::endl;
        }
        
        close(pipefd[0]);  // 关闭读端
        _exit(EXIT_SUCCESS);
    } else {
        // 父进程：写入管道数据
        close(pipefd[0]);  // 关闭读端
        
        const std::string message = "Hello from parent via pipe!";
        write(pipefd[1], message.c_str(), message.size());
        
        std::cout << "父进程向管道写入: " << message << std::endl;
        
        close(pipefd[1]);  // 关闭写端
        waitpid(pid, nullptr, 0);  // 等待子进程结束
    }
}

// 演示System V信号量
void demo_systemv_semaphore() {
    std::cout << "6. System V信号量演示\n";
    std::cout << "-----------------------------------\n";
    
    // 创建信号量键
    key_t key = ftok(".", 's');
    if (key == -1) {
        throw std::runtime_error("ftok() 失败: " + std::string(strerror(errno)));
    }
    
    // 创建信号量集，包含1个信号量
    int semid = semget(key, 1, IPC_CREAT | 0666);
    if (semid == -1) {
        throw std::runtime_error("semget() 失败: " + std::string(strerror(errno)));
    }
    
    // 初始化信号量值为1（二元信号量/互斥锁）
    union semun {
        int val;
        struct semid_ds *buf;
        unsigned short *array;
    } sem_union;
    sem_union.val = 1;
    
    if (semctl(semid, 0, SETVAL, sem_union) == -1) {
        cleanup_resource(semid, "semaphore");
        throw std::runtime_error("semctl() 失败: " + std::string(strerror(errno)));
    }
    
    std::cout << "System V信号量创建并初始化成功\n";
    
    pid_t pid = fork();
    
    if (pid == -1) {
        cleanup_resource(semid, "semaphore");
        throw std::runtime_error("fork() 失败: " + std::string(strerror(errno)));
    } else if (pid == 0) {
        // 子进程：使用信号量
        struct sembuf sb;
        sb.sem_num = 0;
        sb.sem_op = -1;  // P操作（等待）
        sb.sem_flg = SEM_UNDO;
        
        std::cout << "子进程尝试获取信号量...\n";
        semop(semid, &sb, 1);
        std::cout << "子进程成功获取信号量\n";
        
        // 临界区：模拟一些工作
        std::cout << "子进程在临界区执行...\n";
        std::this_thread::sleep_for(std::chrono::seconds(2));
        
        // 释放信号量
        sb.sem_op = 1;  // V操作（释放）
        semop(semid, &sb, 1);
        std::cout << "子进程释放了信号量\n";
        
        _exit(EXIT_SUCCESS);
    } else {
        // 父进程：使用信号量
        struct sembuf sb;
        sb.sem_num = 0;
        sb.sem_op = -1;  // P操作（等待）
        sb.sem_flg = SEM_UNDO;
        
        std::cout << "父进程尝试获取信号量...\n";
        semop(semid, &sb, 1);
        std::cout << "父进程成功获取信号量\n";
        
        // 临界区：模拟一些工作
        std::cout << "父进程在临界区执行...\n";
        std::this_thread::sleep_for(std::chrono::seconds(1));
        
        // 释放信号量
        sb.sem_op = 1;  // V操作（释放）
        semop(semid, &sb, 1);
        std::cout << "父进程释放了信号量\n";
        
        // 等待子进程结束
        waitpid(pid, nullptr, 0);
        
        // 清理信号量
        cleanup_resource(semid, "semaphore");
    }
}

// 演示System V消息队列
void demo_systemv_message_queue() {
    std::cout << "7. System V消息队列演示\n";
    std::cout << "-----------------------------------\n";
    
    // 创建消息队列键
    key_t key = ftok(".", 'q');
    if (key == -1) {
        throw std::runtime_error("ftok() 失败: " + std::string(strerror(errno)));
    }
    
    // 创建消息队列
    int msgid = msgget(key, IPC_CREAT | 0666);
    if (msgid == -1) {
        throw std::runtime_error("msgget() 失败: " + std::string(strerror(errno)));
    }
    
    std::cout << "System V消息队列创建成功\n";
    
    pid_t pid = fork();
    
    if (pid == -1) {
        cleanup_resource(msgid, "message_queue");
        throw std::runtime_error("fork() 失败: " + std::string(strerror(errno)));
    } else if (pid == 0) {
        // 子进程：接收消息
        Message msg;
        
        std::cout << "子进程等待接收消息...\n";
        msgrcv(msgid, &msg, sizeof(msg.mtext), 1, 0);  // 接收类型为1的消息
        std::cout << "子进程收到消息: " << msg.mtext << std::endl;
        
        // 发送回复消息
        strcpy(msg.mtext, "Hello from child!");
        msg.mtype = 2;  // 消息类型为2
        msgsnd(msgid, &msg, sizeof(msg.mtext), 0);
        std::cout << "子进程发送了回复消息\n";
        
        _exit(EXIT_SUCCESS);
    } else {
        // 父进程：发送消息
        Message msg;
        msg.mtype = 1;  // 消息类型为1
        strcpy(msg.mtext, "Hello from parent!");
        
        std::cout << "父进程发送消息: " << msg.mtext << std::endl;
        msgsnd(msgid, &msg, sizeof(msg.mtext), 0);
        
        // 接收回复消息
        std::cout << "父进程等待接收回复...\n";
        msgrcv(msgid, &msg, sizeof(msg.mtext), 2, 0);  // 接收类型为2的消息
        std::cout << "父进程收到回复: " << msg.mtext << std::endl;
        
        // 等待子进程结束
        waitpid(pid, nullptr, 0);
        
        // 清理消息队列
        cleanup_resource(msgid, "message_queue");
    }
}

// 演示System V共享内存
void demo_systemv_shared_memory() {
    std::cout << "8. System V共享内存演示\n";
    std::cout << "-----------------------------------\n";
    
    // 创建共享内存键
    key_t key = ftok(".", 'm');
    if (key == -1) {
        throw std::runtime_error("ftok() 失败: " + std::string(strerror(errno)));
    }
    
    // 创建共享内存段
    int shmid = shmget(key, sizeof(SharedData), IPC_CREAT | 0666);
    if (shmid == -1) {
        throw std::runtime_error("shmget() 失败: " + std::string(strerror(errno)));
    }
    
    // 父进程附加共享内存
    SharedData *shared_data = static_cast<SharedData*>(shmat(shmid, nullptr, 0));
    if (shared_data == reinterpret_cast<SharedData*>(-1)) {
        cleanup_resource(shmid, "shared_memory");
        throw std::runtime_error("shmat() 失败: " + std::string(strerror(errno)));
    }
    
    // 初始化共享内存
    shared_data->counter = 0;
    strcpy(shared_data->message, "Initial message");
    
    std::cout << "System V共享内存创建并初始化成功\n";
    
    pid_t pid = fork();
    
    if (pid == -1) {
        shmdt(shared_data);
        cleanup_resource(shmid, "shared_memory");
        throw std::runtime_error("fork() 失败: " + std::string(strerror(errno)));
    } else if (pid == 0) {
        // 子进程：访问共享内存
        SharedData *child_shared = static_cast<SharedData*>(shmat(shmid, nullptr, 0));
        if (child_shared == reinterpret_cast<SharedData*>(-1)) {
            std::cerr << "shmat() 失败: " << strerror(errno) << std::endl;
            _exit(EXIT_FAILURE);
        }
        
        std::cout << "子进程读取共享内存: counter = " << child_shared->counter << ", message = '" << child_shared->message << "'\n";
        
        // 修改共享内存
        child_shared->counter = 42;
        strcpy(child_shared->message, "Modified by child");
        
        std::cout << "子进程修改了共享内存: counter = " << child_shared->counter << ", message = '" << child_shared->message << "'\n";
        
        // 分离共享内存
        shmdt(child_shared);
        
        _exit(EXIT_SUCCESS);
    } else {
        // 父进程：访问共享内存
        waitpid(pid, nullptr, 0);  // 等待子进程结束
        
        std::cout << "父进程读取共享内存: counter = " << shared_data->counter << ", message = '" << shared_data->message << "'\n";
        
        // 分离共享内存
        shmdt(shared_data);
        
        // 清理共享内存
        cleanup_resource(shmid, "shared_memory");
    }
}

// 演示本地套接字通信
void demo_local_socket() {
    std::cout << "9. 本地套接字通信演示\n";
    std::cout << "-----------------------------------\n";
    
    const std::string socket_path = "/tmp/local_socket_demo";
    
    // 删除已存在的套接字文件
    if (fs::exists(socket_path)) {
        fs::remove(socket_path);
    }
    
    pid_t pid = fork();
    
    if (pid == -1) {
        throw std::runtime_error("fork() 失败: " + std::string(strerror(errno)));
    } else if (pid == 0) {
        // 子进程：服务器端
        int server_fd = socket(AF_UNIX, SOCK_STREAM, 0);
        if (server_fd == -1) {
            std::cerr << "socket() 失败: " << strerror(errno) << std::endl;
            _exit(EXIT_FAILURE);
        }
        
        // 绑定套接字地址
        struct sockaddr_un server_addr;
        memset(&server_addr, 0, sizeof(server_addr));
        server_addr.sun_family = AF_UNIX;
        strncpy(server_addr.sun_path, socket_path.c_str(), sizeof(server_addr.sun_path) - 1);
        
        if (bind(server_fd, reinterpret_cast<struct sockaddr*>(&server_addr), sizeof(server_addr)) == -1) {
            std::cerr << "bind() 失败: " << strerror(errno) << std::endl;
            close(server_fd);
            _exit(EXIT_FAILURE);
        }
        
        // 监听连接
        if (listen(server_fd, 5) == -1) {
            std::cerr << "listen() 失败: " << strerror(errno) << std::endl;
            close(server_fd);
            _exit(EXIT_FAILURE);
        }
        
        std::cout << "本地套接字服务器已启动，等待连接...\n";
        
        // 接受连接
        int client_fd = accept(server_fd, nullptr, nullptr);
        if (client_fd == -1) {
            std::cerr << "accept() 失败: " << strerror(errno) << std::endl;
            close(server_fd);
            _exit(EXIT_FAILURE);
        }
        
        std::cout << "客户端已连接\n";
        
        // 接收数据
        char buffer[256];
        ssize_t bytes_read = read(client_fd, buffer, sizeof(buffer) - 1);
        if (bytes_read > 0) {
            buffer[bytes_read] = '\0';
            std::cout << "服务器收到: " << buffer << std::endl;
        }
        
        // 发送响应
        const char* response = "Hello from server!";
        write(client_fd, response, strlen(response));
        
        // 关闭连接
        close(client_fd);
        close(server_fd);
        
        _exit(EXIT_SUCCESS);
    } else {
        // 父进程：客户端
        std::this_thread::sleep_for(std::chrono::seconds(1));  // 等待服务器启动
        
        int client_fd = socket(AF_UNIX, SOCK_STREAM, 0);
        if (client_fd == -1) {
            throw std::runtime_error("socket() 失败: " + std::string(strerror(errno)));
        }
        
        // 连接到服务器
        struct sockaddr_un client_addr;
        memset(&client_addr, 0, sizeof(client_addr));
        client_addr.sun_family = AF_UNIX;
        strncpy(client_addr.sun_path, socket_path.c_str(), sizeof(client_addr.sun_path) - 1);
        
        if (connect(client_fd, reinterpret_cast<struct sockaddr*>(&client_addr), sizeof(client_addr)) == -1) {
            close(client_fd);
            throw std::runtime_error("connect() 失败: " + std::string(strerror(errno)));
        }
        
        std::cout << "客户端已连接到服务器\n";
        
        // 发送数据
        const char* message = "Hello from client!";
        write(client_fd, message, strlen(message));
        std::cout << "客户端发送: " << message << std::endl;
        
        // 接收响应
        char buffer[256];
        ssize_t bytes_read = read(client_fd, buffer, sizeof(buffer) - 1);
        if (bytes_read > 0) {
            buffer[bytes_read] = '\0';
            std::cout << "客户端收到: " << buffer << std::endl;
        }
        
        // 关闭连接
        close(client_fd);
        
        // 等待子进程结束
        waitpid(pid, nullptr, 0);
        
        // 删除套接字文件
        if (fs::exists(socket_path)) {
            fs::remove(socket_path);
        }
    }
}

// 信号处理函数
void signal_handler(int sig) {
    if (sig == SIGINT || sig == SIGTERM) {
        std::cout << "\n收到信号 " << sig << ", 程序将退出\n";
        g_running = false;
    }
}

// 资源清理函数
template<typename T> void cleanup_resource(T resource, const std::string& type) {
    if (type == "semaphore") {
        semctl(resource, 0, IPC_RMID);
    } else if (type == "message_queue") {
        msgctl(resource, IPC_RMID, nullptr);
    } else if (type == "shared_memory") {
        shmctl(resource, IPC_RMID, nullptr);
    }
}
