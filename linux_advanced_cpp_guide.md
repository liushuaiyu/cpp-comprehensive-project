# Linux高级C++编程知识点指南

## 1. Linux系统编程基础

### 1.1 系统调用与库函数
- 系统调用的概念与工作原理
- 库函数与系统调用的区别
- 常用系统调用介绍 (fork, exec, open, read, write, close等)
- 系统调用错误处理 (errno, perror, strerror)

### 1.2 进程环境
- 程序启动与终止 (main函数, exit, _exit, atexit)
- 环境变量 (getenv, setenv, unsetenv)
- 命令行参数处理
- 进程资源限制 (getrlimit, setrlimit)

### 1.3 文件I/O基础
- 文件描述符与文件指针
- 标准输入输出 (stdin, stdout, stderr)
- 基本文件操作 (open, close, read, write, lseek)
- 文件状态查询 (stat, fstat, lstat)
- 文件权限管理

## 2. 进程管理

### 2.1 进程创建与控制
- 进程ID与父进程ID (getpid, getppid)
- 进程创建 (fork, vfork, clone)
- 进程执行 (exec系列函数)
- 进程等待与回收 (wait, waitpid, waitid)
- 僵尸进程与孤儿进程处理

### 2.2 进程间通信 (IPC)
- 管道通信 (匿名管道, 命名管道)
- 信号量 (System V信号量, POSIX信号量)
- 消息队列 (System V消息队列, POSIX消息队列)
- 共享内存 (System V共享内存, POSIX共享内存)
- 套接字通信 (本地套接字)

### 2.3 守护进程
- 守护进程的概念与特点
- 守护进程的创建步骤
- 守护进程的日志管理
- 守护进程的信号处理

## 3. 线程与并发编程

### 3.1 线程基础
- 线程的概念与特点
- 线程与进程的区别
- 线程创建与管理 (pthread_create, pthread_join, pthread_detach)
- 线程属性设置
- 线程本地存储 (TLS)

### 3.2 线程同步机制
- 互斥锁 (pthread_mutex_*)
- 读写锁 (pthread_rwlock_*)
- 条件变量 (pthread_cond_*)
- 自旋锁
- 屏障 (pthread_barrier_*)

### 3.3 线程安全
- 线程安全的概念
- 线程安全的实现方法
- 线程不安全函数的处理
- 可重入函数

### 3.4 现代C++并发库
- std::thread
- std::mutex, std::recursive_mutex
- std::shared_mutex
- std::condition_variable
- std::future, std::promise, std::async
- std::atomic
- std::thread_local

## 4. 内存管理

### 4.1 内存布局
- 进程地址空间布局
- 代码段, 数据段, BSS段, 堆, 栈
- 内存页与页表
- 虚拟内存与物理内存

### 4.2 动态内存分配
- 堆内存管理 (malloc, free, calloc, realloc)
- 内存分配策略与优化
- 内存泄漏检测与避免
- 内存碎片问题

### 4.3 高级内存管理
- mmap与munmap (内存映射)
- brk与sbrk系统调用
- 内存池设计与实现
- 智能指针在Linux编程中的应用

## 5. 文件系统与I/O

### 5.1 高级文件操作
- 非阻塞I/O
- 异步I/O (AIO)
- 直接I/O
- 分散/聚集I/O (readv, writev)

### 5.2 文件系统操作
- 目录操作 (opendir, readdir, closedir, mkdir, rmdir)
- 文件属性修改 (chmod, chown, utime)
- 链接与符号链接 (link, unlink, symlink, readlink)
- 文件系统类型与挂载信息查询

### 5.3 标准库文件系统
- C++17文件系统库 (std::filesystem)
- 路径操作
- 文件状态查询与修改
- 目录遍历
- 文件系统操作异常处理

## 6. 网络编程

### 6.1 TCP/IP协议基础
- TCP/IP协议栈
- IP地址与端口号
- TCP与UDP的区别
- 套接字概念

### 6.2 套接字编程
- 套接字类型 (SOCK_STREAM, SOCK_DGRAM, SOCK_RAW)
- TCP服务器与客户端实现
- UDP服务器与客户端实现
- 套接字选项设置 (setsockopt, getsockopt)
- 地址转换函数 (inet_ntop, inet_pton)

### 6.3 高级网络编程
- I/O多路复用 (select, poll, epoll)
- 事件驱动编程模型
- 高性能服务器设计模式 (Reactor, Proactor)
- 网络编程中的并发处理
- 超时处理机制

### 6.4 现代C++网络库
- Boost.Asio
- libuv
- 异步网络编程模型

## 7. 信号处理

### 7.1 信号基础
- 信号的概念与类型
- 信号的产生与传递
- 信号的默认处理行为

### 7.2 信号处理函数
- signal函数
- sigaction函数
- 信号处理的安全性问题
- 可重入函数与异步信号安全函数

### 7.3 信号处理高级话题
- 信号屏蔽与阻塞 (sigprocmask, sigpending)
- 信号集操作 (sigemptyset, sigfillset, sigaddset, sigdelset)
- 实时信号
- 信号与线程

## 8. 高级特性与优化

### 8.1 性能优化
- 代码优化技巧
- 内存访问优化
- 缓存优化
- 编译优化选项

### 8.2 编译器特性
- GCC扩展特性
- 内联汇编
- 属性声明 (__attribute__)
- 编译时优化

### 8.3 动态链接与静态链接
- 链接过程原理
- 动态链接库 (so文件) 的创建与使用
- 静态链接库 (a文件) 的创建与使用
- 符号解析与重定位
- LD_LIBRARY_PATH与动态链接器

### 8.4 多进程架构设计
- 父子进程通信
- 进程池设计
- 守护进程模型
- 服务进程管理

## 9. 调试与性能分析

### 9.1 调试工具
- GDB调试器使用
- 核心转储文件分析 (core dump)
- 内存调试工具 (Valgrind, AddressSanitizer)
- 线程调试工具 (ThreadSanitizer)

### 9.2 性能分析
- 性能分析工具 (gprof, perf)
- 热点函数定位
- 内存使用分析
- 并发性能分析

### 9.3 日志系统
- 日志级别设计
- 日志格式规范
- 日志写入策略 (同步/异步)
- 日志轮转机制

## 10. 安全编程

### 10.1 常见安全漏洞
- 缓冲区溢出
- 格式化字符串漏洞
- 竞态条件
- 权限提升漏洞

### 10.2 安全编程实践
- 输入验证
- 安全的内存操作
- 最小权限原则
- 安全的进程间通信
- 加密与解密基础

### 10.3 系统安全机制
- Linux安全模块 (SELinux, AppArmor)
- 命名空间与容器
-  capabilities机制
- 安全上下文

## 11. 现代C++在Linux中的应用

### 11.1 C++11及以上特性应用
- 智能指针与资源管理
- 移动语义与完美转发
- lambda表达式
- 线程库
- 原子操作
- 并行算法

### 11.2 设计模式在Linux编程中的应用
- 单例模式在配置管理中的应用
- 工厂模式在对象创建中的应用
- 观察者模式在事件处理中的应用
- 策略模式在算法选择中的应用

### 11.3 跨平台开发
- 条件编译与平台宏
- 抽象层设计
- 跨平台库的使用 (Boost, Qt等)

## 12. 实际项目案例

### 12.1 网络服务器实现
- 基于epoll的高性能服务器
- HTTP服务器实现
- 聊天室服务器设计

### 12.2 系统工具开发
- 命令行工具设计
- 系统监控工具
- 日志分析工具

### 12.3 数据库客户端
- 数据库连接池设计
- SQL解析与执行
- 事务处理

## 学习资源推荐

### 12.1 经典书籍
- 《UNIX环境高级编程》(APUE)
- 《UNIX网络编程》(UNP)
- 《Linux系统编程》
- 《现代操作系统》

### 12.2 在线资源
- Linux手册页 (man pages)
- GNU C库文档
- Linux内核源码
- GitHub上的优秀开源项目

### 12.3 实践建议
- 编写小型工具程序
- 参与开源项目
- 阅读优秀代码
- 解决实际问题

---

**享受Linux高级C++编程的学习过程！** 🚀