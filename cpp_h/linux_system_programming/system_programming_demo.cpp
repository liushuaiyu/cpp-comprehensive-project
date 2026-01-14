// C++20 Linux系统编程基础示例
// 演示系统调用、进程环境和文件I/O的基本使用

#include <iostream>
#include <string>
#include <vector>
#include <filesystem>
#include <fstream>
#include <stdexcept>
#include <cstdlib>
#include <cstring>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <pwd.h>
#include <grp.h>
#include <linux/limits.h>

namespace fs = std::filesystem;

// 函数声明
void demo_process_environment();
void demo_file_io();
void demo_process_creation();
void print_file_status(const std::string& filename);

int main() {
    std::cout << "=== Linux系统编程基础演示 (C++20) ===\n\n";
    
    try {
        // 演示进程环境
        demo_process_environment();
        std::cout << "\n";
        
        // 演示文件I/O操作
        demo_file_io();
        std::cout << "\n";
        
        // 演示进程创建与控制
        demo_process_creation();
        std::cout << "\n";
        
        std::cout << "=== 演示完成 ===\n";
        return EXIT_SUCCESS;
    } catch (const std::exception& e) {
        std::cerr << "错误: " << e.what() << std::endl;
        return EXIT_FAILURE;
    }
}

// 演示进程环境相关系统调用
void demo_process_environment() {
    std::cout << "1. 进程环境演示\n";
    std::cout << "-----------------------------------\n";
    
    // 获取进程ID和父进程ID
    pid_t pid = getpid();
    pid_t ppid = getppid();
    std::cout << "进程ID: " << pid << std::endl;
    std::cout << "父进程ID: " << ppid << std::endl;
    
    // 获取用户ID和组ID
    uid_t uid = getuid();
    uid_t euid = geteuid();
    gid_t gid = getgid();
    gid_t egid = getegid();
    
    std::cout << "用户ID: " << uid << ", 有效用户ID: " << euid << std::endl;
    std::cout << "组ID: " << gid << ", 有效组ID: " << egid << std::endl;
    
    // 获取当前工作目录
    char current_dir[PATH_MAX];
    if (getcwd(current_dir, sizeof(current_dir)) != nullptr) {
        std::cout << "当前工作目录: " << current_dir << std::endl;
    } else {
        throw std::runtime_error("getcwd() 失败: " + std::string(strerror(errno)));
    }
    
    // 演示环境变量访问
    std::cout << "环境变量示例: " << std::endl;
    const char* home = getenv("HOME");
    const char* path = getenv("PATH");
    const char* username = getenv("USER");
    
    if (home) std::cout << "  HOME: " << home << std::endl;
    if (username) std::cout << "  USER: " << username << std::endl;
    if (path) {
        std::cout << "  PATH: " << std::string(path).substr(0, 50) << "..." << std::endl;
    }
    
    // 使用C++17的filesystem库获取当前路径
    std::cout << "C++17 filesystem 当前路径: " << fs::current_path() << std::endl;
}

// 演示文件I/O操作
void demo_file_io() {
    std::cout << "2. 文件I/O演示\n";
    std::cout << "-----------------------------------\n";
    
    const std::string filename = "test_file.txt";
    const std::string content = "Hello, Linux系统编程!\n这是一个C++20示例文件。\n";
    
    // 1. 使用C++标准库进行文件写入
    std::cout << "使用C++标准库写入文件: " << filename << std::endl;
    std::ofstream outfile(filename);
    if (!outfile) {
        throw std::runtime_error("无法打开文件进行写入: " + filename);
    }
    outfile << content;
    outfile.close();
    std::cout << "文件写入成功\n";
    
    // 2. 使用系统调用open/write进行文件写入
    std::cout << "使用系统调用写入文件: " << filename << ".syscall" << std::endl;
    const std::string sys_filename = filename + ".syscall";
    int fd = open(sys_filename.c_str(), O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd == -1) {
        throw std::runtime_error("open() 失败: " + std::string(strerror(errno)));
    }
    
    ssize_t written = write(fd, content.c_str(), content.size());
    if (written == -1) {
        close(fd);
        throw std::runtime_error("write() 失败: " + std::string(strerror(errno)));
    }
    std::cout << "系统调用写入 " << written << " 字节\n";
    close(fd);
    
    // 3. 读取文件内容
    std::cout << "读取文件内容: " << filename << std::endl;
    std::ifstream infile(filename);
    if (!infile) {
        throw std::runtime_error("无法打开文件进行读取: " + filename);
    }
    
    std::string line;
    while (std::getline(infile, line)) {
        std::cout << "  " << line << std::endl;
    }
    infile.close();
    
    // 4. 打印文件状态信息
    print_file_status(filename);
    
    // 5. 演示文件权限修改
    std::cout << "修改文件权限为 0600" << std::endl;
    if (chmod(filename.c_str(), 0600) == -1) {
        throw std::runtime_error("chmod() 失败: " + std::string(strerror(errno)));
    }
    print_file_status(filename);
    
    // 恢复权限以便后续删除
    chmod(filename.c_str(), 0644);
}

// 打印文件状态信息
void print_file_status(const std::string& filename) {
    struct stat statbuf;
    if (stat(filename.c_str(), &statbuf) == -1) {
        throw std::runtime_error("stat() 失败: " + std::string(strerror(errno)));
    }
    
    std::cout << "文件状态信息 - " << filename << std::endl;
    std::cout << "  大小: " << statbuf.st_size << " 字节" << std::endl;
    std::cout << "  权限: 0" << std::oct << statbuf.st_mode << std::dec << std::endl;
    std::cout << "  硬链接数: " << statbuf.st_nlink << std::endl;
    std::cout << "  用户ID: " << statbuf.st_uid << ", 组ID: " << statbuf.st_gid << std::endl;
    std::cout << "  最后访问时间: " << statbuf.st_atime << std::endl;
    std::cout << "  最后修改时间: " << statbuf.st_mtime << std::endl;
    std::cout << "  最后状态改变时间: " << statbuf.st_ctime << std::endl;
    
    // 打印文件类型
    std::cout << "  文件类型: ";
    if (S_ISREG(statbuf.st_mode)) std::cout << "普通文件";
    else if (S_ISDIR(statbuf.st_mode)) std::cout << "目录";
    else if (S_ISCHR(statbuf.st_mode)) std::cout << "字符设备";
    else if (S_ISBLK(statbuf.st_mode)) std::cout << "块设备";
    else if (S_ISFIFO(statbuf.st_mode)) std::cout << "FIFO";
    else if (S_ISLNK(statbuf.st_mode)) std::cout << "符号链接";
    else if (S_ISSOCK(statbuf.st_mode)) std::cout << "套接字";
    std::cout << std::endl;
}

// 演示进程创建与控制
void demo_process_creation() {
    std::cout << "3. 进程创建与控制演示\n";
    std::cout << "-----------------------------------\n";
    
    std::cout << "父进程 (PID: " << getpid() << ") 开始执行\n";
    
    pid_t pid = fork();
    
    if (pid == -1) {
        // fork失败
        throw std::runtime_error("fork() 失败: " + std::string(strerror(errno)));
    } else if (pid == 0) {
        // 子进程
        std::cout << "子进程 (PID: " << getpid() << ", 父PID: " << getppid() << ") 执行\n";
        
        // 演示exec系统调用
        std::cout << "子进程将执行 'ls -la' 命令\n";
        
        // 使用execlp执行命令
        execlp("ls", "ls", "-la", nullptr);
        
        // 如果execlp成功，下面的代码不会执行
        std::cerr << "execlp() 失败: " << strerror(errno) << std::endl;
        _exit(EXIT_FAILURE);
    } else {
        // 父进程
        std::cout << "父进程 (PID: " << getpid() << ") 创建了子进程 (PID: " << pid << ")\n";
        
        // 等待子进程结束
        int status;
        pid_t waited_pid = wait(&status);
        
        if (waited_pid == -1) {
            throw std::runtime_error("wait() 失败: " + std::string(strerror(errno)));
        }
        
        std::cout << "父进程等待到子进程 (PID: " << waited_pid << ") 结束\n";
        
        // 检查子进程的退出状态
        if (WIFEXITED(status)) {
            std::cout << "子进程正常退出，退出码: " << WEXITSTATUS(status) << std::endl;
        } else if (WIFSIGNALED(status)) {
            std::cout << "子进程被信号终止，信号编号: " << WTERMSIG(status) << std::endl;
        } else if (WIFSTOPPED(status)) {
            std::cout << "子进程被停止，信号编号: " << WSTOPSIG(status) << std::endl;
        }
    }
    
    std::cout << "父进程 (PID: " << getpid() << ") 执行完毕\n";
}