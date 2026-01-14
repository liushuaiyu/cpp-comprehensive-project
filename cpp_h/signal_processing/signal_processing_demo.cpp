// C++20 信号处理示例
// 演示信号基础、信号处理函数、信号屏蔽与阻塞、实时信号、信号与线程等知识点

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
#include <atomic>
#include <csignal>
#include <functional>
#include <sstream>

// 系统头文件
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <signal.h>
#include <errno.h>

// 命名空间
using namespace std;
using namespace std::chrono;

// 全局原子变量，用于信号处理中的状态管理
std::atomic<bool> g_terminate = false;
std::atomic<int> g_signal_count = 0;
std::atomic<time_t> g_last_signal_time = 0;

// 函数声明
void demo_signal_basics();
void demo_signal_functions();
void demo_signal_masking();
void demo_realtime_signals();
void demo_signals_and_threads();

// 信号处理函数示例（使用signal函数）
void simple_signal_handler(int signum) {
    cout << "简单信号处理函数: 收到信号 " << signum << "\n";
    g_signal_count++;
    g_last_signal_time = time(nullptr);
    
    // 注意：信号处理函数中应尽量使用异步信号安全函数
    // cout虽然常用，但不是严格的异步信号安全函数
    // 在实际生产环境中应避免在信号处理函数中使用非安全函数
}

// 信号处理函数示例（使用sigaction）
void advanced_signal_handler(int signum, siginfo_t* info, [[maybe_unused]] void* context) {
    ostringstream oss;
    oss << "高级信号处理函数: 收到信号 " << signum << "\n";
    
    if (info) {
        oss << "  信号来源: ";
        if (info->si_code == SI_USER) {
            oss << "用户发送 (kill/raise)\n";
        } else if (info->si_code == SI_QUEUE) {
            oss << "队列发送 (sigqueue)\n";
        } else if (info->si_code == SI_TIMER) {
            oss << "定时器发送\n";
        } else {
            oss << "其他来源\n";
        }
        
        oss << "  发送进程ID: " << info->si_pid << "\n";
        oss << "  发送者UID: " << info->si_uid << "\n";
        oss << "  信号值: " << info->si_value.sival_int << "\n";
    }
    
    cout << oss.str();
    g_signal_count++;
    
    // 处理SIGTERM信号，设置终止标志
    if (signum == SIGTERM) {
        g_terminate = true;
    }
}

// 实时信号处理函数
void realtime_signal_handler(int signum, siginfo_t* info, [[maybe_unused]] void* context) {
    cout << "实时信号处理函数: 收到信号 " << signum;
    if (info) {
        cout << "，值: " << info->si_value.sival_int;
    }
    cout << endl;
    g_signal_count++;
}

// 演示信号基础
void demo_signal_basics() {
    cout << "=== 信号基础演示 ===\n\n";
    
    cout << "1. 信号类型列表（常见）:\n";
    cout << "   SIGINT (2): 中断信号（Ctrl+C）\n";
    cout << "   SIGTERM (15): 终止信号\n";
    cout << "   SIGKILL (9): 强制终止信号（不可捕获）\n";
    cout << "   SIGSEGV (11): 段错误\n";
    cout << "   SIGALRM (14): 闹钟信号\n";
    cout << "   SIGUSR1 (10), SIGUSR2 (12): 用户自定义信号\n\n";
    
    cout << "2. 信号产生方式:\n";
    cout << "   - 键盘事件（Ctrl+C生成SIGINT）\n";
    cout << "   - 系统调用（kill, raise, abort）\n";
    cout << "   - 硬件异常（段错误生成SIGSEGV）\n";
    cout << "   - 软件条件（闹钟超时生成SIGALRM）\n\n";
    
    cout << "3. 信号默认处理行为:\n";
    cout << "   - Term: 终止进程\n";
    cout << "   - Ign: 忽略信号\n";
    cout << "   - Core: 终止进程并生成core文件\n";
    cout << "   - Stop: 停止进程\n";
    cout << "   - Cont: 继续已停止的进程\n\n";
}

// 演示signal和sigaction函数
void demo_signal_functions() {
    cout << "=== 信号处理函数演示 ===\n\n";
    
    // 1. 使用signal函数安装信号处理程序
    cout << "1. 使用signal函数安装SIGUSR1处理程序\n";
    signal(SIGUSR1, simple_signal_handler);
    
    // 发送信号给自己
    cout << "   发送SIGUSR1信号给自己...\n";
    raise(SIGUSR1);
    this_thread::sleep_for(milliseconds(100)); // 等待信号处理完成
    
    // 2. 使用sigaction函数安装信号处理程序（推荐方式）
    cout << "\n2. 使用sigaction函数安装SIGUSR2处理程序\n";
    struct sigaction sa;
    memset(&sa, 0, sizeof(sa));
    
    // 设置信号处理函数
    sa.sa_sigaction = advanced_signal_handler;
    // 设置SA_SIGINFO标志，以便获取更多信号信息
    sa.sa_flags = SA_SIGINFO;
    
    // 初始化信号集并添加要阻塞的信号
    sigemptyset(&sa.sa_mask);
    sigaddset(&sa.sa_mask, SIGINT); // 在处理SIGUSR2时阻塞SIGINT
    
    // 安装信号处理程序
    if (sigaction(SIGUSR2, &sa, nullptr) == -1) {
        cerr << "sigaction安装失败: " << strerror(errno) << endl;
        return;
    }
    
    // 使用sigqueue发送信号并附带值
    cout << "   使用sigqueue发送SIGUSR2信号（带值123）...\n";
    union sigval sv;
    sv.sival_int = 123;
    if (sigqueue(getpid(), SIGUSR2, sv) == -1) {
        cerr << "sigqueue发送失败: " << strerror(errno) << endl;
        return;
    }
    this_thread::sleep_for(milliseconds(100)); // 等待信号处理完成
    
    // 3. 演示信号处理的安全性
    cout << "\n3. 信号处理的安全性问题:\n";
    cout << "   - 信号处理函数应尽量简单\n";
    cout << "   - 避免使用非异步信号安全函数\n";
    cout << "   - 避免访问全局数据结构，除非使用原子操作\n";
    cout << "   - 推荐使用sigaction而非signal\n";
}

// 演示信号屏蔽与阻塞
void demo_signal_masking() {
    cout << "=== 信号屏蔽与阻塞演示 ===\n\n";
    
    // 1. 信号集操作
    cout << "1. 信号集操作\n";
    sigset_t sigset;
    
    // 初始化空信号集
    sigemptyset(&sigset);
    cout << "   初始化空信号集\n";
    
    // 添加信号到信号集
    sigaddset(&sigset, SIGINT);
    sigaddset(&sigset, SIGUSR1);
    sigaddset(&sigset, SIGUSR2);
    cout << "   添加SIGINT、SIGUSR1、SIGUSR2到信号集\n";
    
    // 检查信号是否在集合中
    int is_member = sigismember(&sigset, SIGINT);
    cout << "   SIGINT是否在信号集中: " << (is_member ? "是" : "否") << endl;
    
    // 从信号集中删除信号
    sigdelset(&sigset, SIGUSR1);
    cout << "   从信号集中删除SIGUSR1\n";
    
    is_member = sigismember(&sigset, SIGUSR1);
    cout << "   SIGUSR1是否在信号集中: " << (is_member ? "是" : "否") << endl;
    
    // 2. 信号屏蔽
    cout << "\n2. 信号屏蔽与阻塞\n";
    
    // 保存当前信号屏蔽字
    sigset_t old_mask;
    if (sigprocmask(SIG_BLOCK, &sigset, &old_mask) == -1) {
        cerr << "sigprocmask失败: " << strerror(errno) << endl;
        return;
    }
    cout << "   屏蔽SIGINT和SIGUSR2信号\n";
    
    // 发送被屏蔽的SIGUSR2信号
    cout << "   发送被屏蔽的SIGUSR2信号...\n";
    union sigval sv;
    sv.sival_int = 456;
    sigqueue(getpid(), SIGUSR2, sv);
    
    // 检查未决信号
    sigset_t pending_sigs;
    if (sigpending(&pending_sigs) == -1) {
        cerr << "sigpending失败: " << strerror(errno) << endl;
        return;
    }
    
    cout << "   检查未决信号:\n";
    for (int sig = 1; sig < NSIG; ++sig) {
        if (sigismember(&pending_sigs, sig)) {
            cout << "     信号 " << sig << " 处于未决状态\n";
        }
    }
    
    // 恢复原始信号屏蔽字
    if (sigprocmask(SIG_SETMASK, &old_mask, nullptr) == -1) {
        cerr << "sigprocmask恢复失败: " << strerror(errno) << endl;
        return;
    }
    cout << "   恢复原始信号屏蔽字，未决信号将被处理\n";
    this_thread::sleep_for(milliseconds(100)); // 等待信号处理完成
}

// 演示实时信号
void demo_realtime_signals() {
    cout << "=== 实时信号演示 ===\n\n";
    
    cout << "1. 实时信号特点:\n";
    cout << "   - 信号编号 >= SIGRTMIN（34）且 <= SIGRTMAX（64）\n";
    cout << "   - 支持队列化，不会丢失\n";
    cout << "   - 支持附带数据\n";
    cout << "   - 按优先级传递（编号越大优先级越高）\n\n";
    
    // 安装实时信号处理程序
    struct sigaction sa;
    memset(&sa, 0, sizeof(sa));
    sa.sa_sigaction = realtime_signal_handler;
    sa.sa_flags = SA_SIGINFO | SA_RESTART;
    sigemptyset(&sa.sa_mask);
    
    int realtime_sig = SIGRTMIN + 2;
    if (sigaction(realtime_sig, &sa, nullptr) == -1) {
        cerr << "sigaction安装实时信号处理程序失败: " << strerror(errno) << endl;
        return;
    }
    
    cout << "2. 发送多个实时信号\n";
    cout << "   发送3个实时信号（" << realtime_sig << "）...\n";
    
    for (int i = 1; i <= 3; ++i) {
        union sigval sv;
        sv.sival_int = i * 100;
        if (sigqueue(getpid(), realtime_sig, sv) == -1) {
            cerr << "sigqueue发送实时信号失败: " << strerror(errno) << endl;
            break;
        }
        this_thread::sleep_for(milliseconds(50));
    }
    
    this_thread::sleep_for(milliseconds(100)); // 等待信号处理完成
    
    cout << "   实时信号处理完成，共处理 " << g_signal_count << " 个信号\n";
}

// 线程函数，演示信号与线程
void thread_function(int thread_id) {
    cout << "线程 " << thread_id << ": 启动\n";
    
    // 线程1：演示信号处理
    if (thread_id == 1) {
        cout << "线程 " << thread_id << ": 演示信号处理...\n";
        for (int i = 0; i < 3; ++i) {
            cout << "线程 " << thread_id << ": 运行中...\n";
            this_thread::sleep_for(milliseconds(300));
        }
    }
    // 线程2：短时间运行
    else if (thread_id == 2) {
        for (int i = 0; i < 3; ++i) {
            cout << "线程 " << thread_id << ": 运行中...\n";
            this_thread::sleep_for(milliseconds(200));
        }
    }
    
    cout << "线程 " << thread_id << ": 结束\n";
}

// 演示信号与线程
void demo_signals_and_threads() {
    cout << "=== 信号与线程演示 ===\n\n";
    
    cout << "1. 线程与信号的关系:\n";
    cout << "   - 信号可以发送给进程或特定线程\n";
    cout << "   - 每个线程有自己的信号屏蔽字\n";
    cout << "   - 进程共享信号处理程序\n";
    cout << "   - 可以使用pthread_sigmask设置线程信号屏蔽\n\n";
    
    // 创建两个线程
    thread t1(thread_function, 1);
    thread t2(thread_function, 2);
    
    // 等待线程启动
    this_thread::sleep_for(milliseconds(300));
    
    // 发送SIGUSR2信号给进程（使用已有的信号处理程序）
    cout << "\n2. 发送SIGUSR2信号给进程\n";
    cout << "   发送SIGUSR2信号，由已安装的信号处理程序处理...\n";
    union sigval sv;
    sv.sival_int = 999;
    sigqueue(getpid(), SIGUSR2, sv);
    
    // 等待线程结束
    t1.join();
    t2.join();
    
    cout << "\n3. 总结:\n";
    cout << "   - 线程可以独立设置信号屏蔽\n";
    cout << "   - 信号处理程序是进程共享的\n";
    cout << "   - 所有线程都可能收到发送给进程的信号\n";
    cout << "   - 使用sigaction可以安装可靠的信号处理程序\n";
}

// 主函数
int main() {
    cout << "=== C++20 信号处理演示 ===\n\n";
    
    // 演示信号基础
    demo_signal_basics();
    
    // 演示信号处理函数
    demo_signal_functions();
    
    // 演示信号屏蔽与阻塞
    demo_signal_masking();
    
    // 演示实时信号
    demo_realtime_signals();
    
    // 演示信号与线程
    demo_signals_and_threads();
    
    cout << "\n=== 信号处理演示完成 ===\n";
    cout << "总共有 " << g_signal_count << " 个信号被处理\n";
    
    return 0;
}