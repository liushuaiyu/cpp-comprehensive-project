// C++20 高级特性与优化示例
// 演示性能优化、编译器特性、动态链接与静态链接、多进程架构设计等知识点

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
#include <functional>
#include <algorithm>
#include <numeric>
#include <future>
#include <mutex>
#include <condition_variable>
#include <queue>
#include <filesystem>

// 系统头文件
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/mman.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/sem.h>
#include <fcntl.h>
#include <dlfcn.h>
#include <errno.h>

// 命名空间
using namespace std;
using namespace std::chrono;
using namespace std::filesystem;

// 全局原子变量，用于多进程通信
std::atomic<int> g_process_count = 0;
std::atomic<bool> g_shutdown = false;

// 函数声明
void demo_performance_optimization();
void demo_compiler_features();
void demo_linking();
void demo_multiprocess_architecture();

// ==================== 性能优化示例 ====================

// 1. 代码优化技巧示例
void code_optimization_example() {
    cout << "=== 代码优化技巧示例 ===\n\n";
    
    // 示例1: 循环展开
    cout << "1. 循环展开优化\n";
    vector<int> data(1000000, 1);
    long long sum = 0;
    
    auto start = high_resolution_clock::now();
    
    // 普通循环
    for (size_t i = 0; i < data.size(); ++i) {
        sum += data[i];
    }
    
    auto end = high_resolution_clock::now();
    auto duration = duration_cast<microseconds>(end - start);
    cout << "   普通循环: 结果 = " << sum << ", 耗时 = " << duration.count() << " 微秒\n";
    
    sum = 0;
    start = high_resolution_clock::now();
    
    // 循环展开 (手动展开4次)
    size_t i = 0;
    for (; i < data.size() - 3; i += 4) {
        sum += data[i] + data[i+1] + data[i+2] + data[i+3];
    }
    // 处理剩余元素
    for (; i < data.size(); ++i) {
        sum += data[i];
    }
    
    end = high_resolution_clock::now();
    duration = duration_cast<microseconds>(end - start);
    cout << "   循环展开: 结果 = " << sum << ", 耗时 = " << duration.count() << " 微秒\n\n";
    
    // 示例2: 预计算与缓存
    cout << "2. 预计算与缓存优化\n";
    
    // 计算斐波那契数列，使用缓存
    vector<long long> fib_cache(50, -1);
    
    function<long long(int)> fib = [&](int n) {
        if (n <= 1) return static_cast<long long>(n);
        if (fib_cache[n] != -1) return fib_cache[n];
        return fib_cache[n] = fib(n-1) + fib(n-2);
    };
    
    start = high_resolution_clock::now();
    long long fib_result = fib(45);
    end = high_resolution_clock::now();
    duration = duration_cast<microseconds>(end - start);
    cout << "   斐波那契(45) = " << fib_result << ", 耗时 = " << duration.count() << " 微秒\n\n";
}

// 2. 内存访问优化示例
void memory_access_optimization() {
    cout << "=== 内存访问优化示例 ===\n\n";
    
    // 示例1: 缓存友好访问（行优先 vs 列优先）
    cout << "1. 缓存友好访问模式\n";
    
    const int SIZE = 2000;
    vector<vector<int>> matrix(SIZE, vector<int>(SIZE, 1));
    long long sum = 0;
    
    auto start = high_resolution_clock::now();
    
    // 行优先访问（缓存友好）
    for (int i = 0; i < SIZE; ++i) {
        for (int j = 0; j < SIZE; ++j) {
            sum += matrix[i][j];
        }
    }
    
    auto end = high_resolution_clock::now();
    auto duration = duration_cast<microseconds>(end - start);
    cout << "   行优先访问: 结果 = " << sum << ", 耗时 = " << duration.count() << " 微秒\n";
    
    sum = 0;
    start = high_resolution_clock::now();
    
    // 列优先访问（缓存不友好）
    for (int j = 0; j < SIZE; ++j) {
        for (int i = 0; i < SIZE; ++i) {
            sum += matrix[i][j];
        }
    }
    
    end = high_resolution_clock::now();
    duration = duration_cast<microseconds>(end - start);
    cout << "   列优先访问: 结果 = " << sum << ", 耗时 = " << duration.count() << " 微秒\n\n";
    
    // 示例2: 内存对齐
    cout << "2. 内存对齐优化\n";
    
    // 未对齐结构体
    struct alignas(1) UnalignedStruct {
        char c;
        int i;
        double d;
    };
    
    // 对齐结构体
    struct alignas(64) AlignedStruct {
        double d;
        int i;
        char c;
    };
    
    cout << "   未对齐结构体大小: " << sizeof(UnalignedStruct) << " 字节\n";
    cout << "   对齐结构体大小: " << sizeof(AlignedStruct) << " 字节\n";
    cout << "   未对齐结构体对齐: " << alignof(UnalignedStruct) << " 字节\n";
    cout << "   对齐结构体对齐: " << alignof(AlignedStruct) << " 字节\n\n";
}

// 3. 编译优化选项演示
void compile_optimization_demo() {
    cout << "=== 编译优化选项演示 ===\n\n";
    
    cout << "常用编译优化选项 (GCC):\n";
    cout << "   -O0: 无优化（默认，用于调试）\n";
    cout << "   -O1: 基本优化，平衡编译时间和性能\n";
    cout << "   -O2: 更高优化，启用几乎所有优化选项\n";
    cout << "   -O3: 最大优化，包括循环展开和向量优化\n";
    cout << "   -Os: 优化代码大小\n";
    cout << "   -Ofast: 启用O3优化并忽略严格标准\n";
    cout << "\n";
    
    cout << "优化相关的其他选项:\n";
    cout << "   -march=native: 针对当前CPU架构优化\n";
    cout << "   -mtune=native: 针对当前CPU调优\n";
    cout << "   -fvectorize: 启用自动向量化\n";
    cout << "   -funroll-loops: 启用循环展开\n";
    cout << "   -flto: 启用链接时优化\n\n";
}

// 性能优化演示主函数
void demo_performance_optimization() {
    cout << "=== 性能优化演示 ===\n\n";
    
    code_optimization_example();
    memory_access_optimization();
    compile_optimization_demo();
    
    cout << "=== 性能优化演示完成 ===\n\n";
}

// ==================== 编译器特性示例 ====================

// 1. GCC扩展特性示例
void gcc_extensions_example() {
    cout << "=== GCC扩展特性示例 ===\n\n";
    
    // 示例1: 语句表达式
    cout << "1. 语句表达式\n";
    int x = 10;
    int y = 20;
    int max_val = ({ 
        int a = x; 
        int b = y; 
        a > b ? a : b; 
    });
    cout << "   max(" << x << ", " << y << ") = " << max_val << "\n\n";
    
    // 示例2: 可变参数宏
    cout << "2. 可变参数宏\n";
    #define DEBUG_PRINT(fmt, ...) printf("[DEBUG] " fmt "\n", ##__VA_ARGS__)
    DEBUG_PRINT("This is a debug message");
    DEBUG_PRINT("Value: %d, String: %s", 42, "hello");
    cout << "\n";
    
    // 示例3: 标签作为值
    cout << "3. 标签作为值\n";
    void* jump_table[] = {
        &&label1, &&label2, &&label3
    };
    
    int choice = 1;
    goto *jump_table[choice];
    
    label1:
    cout << "   Jumped to label1\n";
    goto end;
    
    label2:
    cout << "   Jumped to label2\n";
    goto end;
    
    label3:
    cout << "   Jumped to label3\n";
    
    end:
    cout << "\n";
}

// 2. 内联汇编示例
void inline_assembly_example() {
    cout << "=== 内联汇编示例 ===\n\n";
    
    // 示例1: 基本内联汇编
    cout << "1. 基本内联汇编\n";
    int a = 10, b = 20, result = 0;
    
    // 使用内联汇编计算a + b
    asm ("addl %1, %2; movl %2, %0" 
         : "=r"(result)      // 输出操作数
         : "r"(a), "r"(b)    // 输入操作数
         : "cc", "memory"    // 受影响的寄存器和内存
    );
    
    cout << "   内联汇编计算: " << a << " + " << b << " = " << result << "\n\n";
    
    // 示例2: 扩展内联汇编（计算a * b）
    cout << "2. 扩展内联汇编\n";
    result = 0;
    asm volatile (
        "imull %[input1], %[input2];"
        "movl %[input2], %[output];"
        : [output] "=r"(result)
        : [input1] "r"(a), [input2] "r"(b)
        : "cc", "memory"
    );
    
    cout << "   内联汇编计算: " << a << " * " << b << " = " << result << "\n\n";
}

// noreturn属性示例函数
[[noreturn]] void fatal_error(const char* msg) {
    cerr << "致命错误: " << msg << endl;
    exit(EXIT_FAILURE);
}

// gnu::warn_unused_result属性示例函数
[[gnu::warn_unused_result]] int compute_value() {
    return 42;
}

// 3. 属性声明示例
void attribute_declaration_example() {
    cout << "=== 属性声明示例 ===\n\n";
    
    // 示例1: noreturn属性
    cout << "1. noreturn属性\n";
    cout << "   noreturn函数声明: [[noreturn]] void fatal_error(const char* msg)\n\n";
    
    // 示例2: likely/unlikely属性
    cout << "2. likely/unlikely属性\n";
    int value = 42;
    
    auto start = high_resolution_clock::now();
    for (int i = 0; i < 1000000; ++i) {
        if (value > 0) [[likely]] {
            // 大概率执行的路径
            value++; 
        } else {
            // 小概率执行的路径
            value--;
        }
    }
    auto end = high_resolution_clock::now();
    auto duration = duration_cast<microseconds>(end - start);
    cout << "   使用likely属性的循环耗时: " << duration.count() << " 微秒\n\n";
    
    // 示例3: aligned属性
    cout << "3. aligned属性\n";
    // 使用alignas关键字代替aligned属性
    alignas(64) char aligned_buffer[256];
    cout << "   对齐缓冲区地址: " << static_cast<void*>(aligned_buffer) << "\n";
    cout << "   对齐缓冲区对齐值: " << alignof(decltype(aligned_buffer)) << " 字节\n\n";
    
    // 示例4: GCC __attribute__扩展
    cout << "4. GCC __attribute__扩展\n";
    cout << "   gnu::warn_unused_result函数: int compute_value()\n";
    
    // 调用示例
    int result = compute_value();
    cout << "   调用结果: " << result << "\n\n";
    
    // 变量属性示例
    cout << "   变量属性示例: 使用__attribute__((zero_init))\n";
    cout << "   注意: 某些属性可能被编译器忽略\n\n";
}

// 编译器特性演示主函数
void demo_compiler_features() {
    cout << "=== 编译器特性演示 ===\n\n";
    
    gcc_extensions_example();
    inline_assembly_example();
    attribute_declaration_example();
    
    cout << "=== 编译器特性演示完成 ===\n\n";
}

// ==================== 动态链接与静态链接示例 ====================

// 动态链接示例
void dynamic_linking_example() {
    cout << "=== 动态链接示例 ===\n\n";
    
    cout << "动态链接库操作步骤:\n";
    cout << "1. 打开动态链接库\n";
    cout << "2. 获取符号地址\n";
    cout << "3. 调用动态函数\n";
    cout << "4. 关闭动态链接库\n\n";
    
    // 注意: 此示例需要实际的动态链接库才能运行
    // 这里仅展示API的使用方式
    cout << "动态链接API示例代码:\n";
    cout << "   void* handle = dlopen(\"libexample.so\", RTLD_LAZY);\n";
    cout << "   if (handle) {\n";
    cout << "       // 获取函数地址\n";
    cout << "       typedef int (*add_func)(int, int);\n";
    cout << "       add_func add = (add_func)dlsym(handle, \"add\");\n";
    cout << "       if (add) {\n";
    cout << "           int result = add(10, 20);\n";
    cout << "           cout << \"10 + 20 = \" << result << endl;\n";
    cout << "       }\n";
    cout << "       dlclose(handle);\n";
    cout << "   }\n\n";
    
    cout << "动态链接库搜索路径:\n";
    cout << "   - LD_LIBRARY_PATH 环境变量\n";
    cout << "   - /etc/ld.so.cache 缓存文件\n";
    cout << "   - /lib, /usr/lib 标准目录\n";
    cout << "   - 使用 -rpath 编译选项指定运行时搜索路径\n\n";
}

// 静态链接示例
void static_linking_example() {
    cout << "=== 静态链接示例 ===\n\n";
    
    cout << "静态链接库创建步骤:\n";
    cout << "1. 编译源文件生成目标文件: g++ -c -o file1.o file1.cpp\n";
    cout << "2. 创建静态库: ar rcs libexample.a file1.o file2.o\n";
    cout << "3. 链接静态库: g++ -o program main.o -L. -lexample\n\n";
    
    cout << "静态链接与动态链接对比:\n";
    cout << "   静态链接: 可执行文件包含所有依赖，体积大，加载快，部署简单\n";
    cout << "   动态链接: 可执行文件体积小，依赖外部库，支持共享库更新，内存占用小\n\n";
    
    cout << "符号解析与重定位:\n";
    cout << "   - 编译时: 符号解析，生成重定位表\n";
    cout << "   - 链接时: 符号重定位，解决外部引用\n";
    cout << "   - 运行时: 动态链接库的符号解析与重定位\n\n";
}

// 链接演示主函数
void demo_linking() {
    cout << "=== 动态链接与静态链接演示 ===\n\n";
    
    dynamic_linking_example();
    static_linking_example();
    
    cout << "=== 动态链接与静态链接演示完成 ===\n\n";
}

// ==================== 多进程架构设计示例 ====================

// 1. 父子进程通信示例
void parent_child_communication() {
    cout << "=== 父子进程通信示例 ===\n\n";
    
    // 示例1: 管道通信
    cout << "1. 管道通信示例\n";
    int pipe_fd[2];
    
    if (pipe(pipe_fd) == -1) {
        cerr << "管道创建失败: " << strerror(errno) << endl;
        return;
    }
    
    pid_t pid = fork();
    if (pid == -1) {
        cerr << "fork失败: " << strerror(errno) << endl;
        close(pipe_fd[0]);
        close(pipe_fd[1]);
        return;
    }
    
    if (pid == 0) {
        // 子进程: 写入数据
        close(pipe_fd[0]); // 关闭读端
        const char* msg = "Hello from child process!";
        ssize_t bytes_written = write(pipe_fd[1], msg, strlen(msg) + 1);
        if (bytes_written == -1) {
            cerr << "写入管道失败: " << strerror(errno) << endl;
        }
        close(pipe_fd[1]);
        exit(EXIT_SUCCESS);
    } else {
        // 父进程: 读取数据
        close(pipe_fd[1]); // 关闭写端
        char buffer[256];
        ssize_t bytes_read = read(pipe_fd[0], buffer, sizeof(buffer));
        if (bytes_read > 0) {
            cout << "   父进程收到消息: " << buffer << "\n";
        }
        close(pipe_fd[0]);
        waitpid(pid, nullptr, 0); // 等待子进程结束
    }
    
    cout << "\n2. 共享内存通信示例\n";
    // 示例2: 共享内存通信
    key_t key = ftok("shm_example", 'A');
    if (key == -1) {
        cerr << "ftok失败: " << strerror(errno) << endl;
        return;
    }
    
    int shm_id = shmget(key, sizeof(int), IPC_CREAT | 0666);
    if (shm_id == -1) {
        cerr << "shmget失败: " << strerror(errno) << endl;
        return;
    }
    
    pid = fork();
    if (pid == -1) {
        cerr << "fork失败: " << strerror(errno) << endl;
        shmctl(shm_id, IPC_RMID, nullptr);
        return;
    }
    
    if (pid == 0) {
        // 子进程: 写入共享内存
        int* shared_data = static_cast<int*>(shmat(shm_id, nullptr, 0));
        if (shared_data == reinterpret_cast<int*>(-1)) {
            cerr << "shmat失败: " << strerror(errno) << endl;
            exit(EXIT_FAILURE);
        }
        *shared_data = 42;
        cout << "   子进程写入共享内存: " << *shared_data << "\n";
        shmdt(shared_data);
        exit(EXIT_SUCCESS);
    } else {
        // 父进程: 读取共享内存
        waitpid(pid, nullptr, 0); // 等待子进程写入
        int* shared_data = static_cast<int*>(shmat(shm_id, nullptr, 0));
        if (shared_data == reinterpret_cast<int*>(-1)) {
            cerr << "shmat失败: " << strerror(errno) << endl;
            shmctl(shm_id, IPC_RMID, nullptr);
            return;
        }
        cout << "   父进程读取共享内存: " << *shared_data << "\n";
        shmdt(shared_data);
        shmctl(shm_id, IPC_RMID, nullptr); // 删除共享内存
    }
    
    cout << "\n";
}

// 2. 进程池设计示例
class ProcessPool {
public:
    ProcessPool(size_t pool_size) : pool_size_(pool_size) {
        cout << "创建进程池，大小: " << pool_size_ << "\n";
    }
    
    ~ProcessPool() {
        shutdown();
    }
    
    void start() {
        for (size_t i = 0; i < pool_size_; ++i) {
            pid_t pid = fork();
            if (pid == -1) {
                cerr << "fork失败: " << strerror(errno) << endl;
                break;
            }
            
            if (pid == 0) {
                // 子进程: 执行任务
                worker_process(i);
                exit(EXIT_SUCCESS);
            } else {
                // 父进程: 保存子进程ID
                child_pids_.push_back(pid);
            }
        }
    }
    
    void shutdown() {
        g_shutdown = true;
        
        // 等待所有子进程结束
        for (pid_t pid : child_pids_) {
            waitpid(pid, nullptr, 0);
        }
        
        cout << "进程池已关闭\n";
    }
    
private:
    void worker_process(size_t worker_id) {
        cout << "   工作进程 " << worker_id << " 启动，PID: " << getpid() << "\n";
        
        // 模拟工作任务
        for (int i = 0; i < 3 && !g_shutdown; ++i) {
            cout << "   工作进程 " << worker_id << " 执行任务 " << i+1 << "\n";
            this_thread::sleep_for(milliseconds(500));
        }
        
        cout << "   工作进程 " << worker_id << " 结束\n";
    }
    
    size_t pool_size_;
    vector<pid_t> child_pids_;
};

void process_pool_example() {
    cout << "=== 进程池设计示例 ===\n\n";
    
    ProcessPool pool(3);
    pool.start();
    
    // 主进程等待一段时间
    this_thread::sleep_for(seconds(2));
    
    cout << "\n";
}

// 3. 守护进程模型示例
void daemon_process_example() {
    cout << "=== 守护进程模型示例 ===\n\n";
    
    cout << "守护进程创建步骤:\n";
    cout << "1. 调用fork()创建子进程，父进程退出\n";
    cout << "2. 子进程调用setsid()创建新会话\n";
    cout << "3. 再次fork()，避免成为会话首进程\n";
    cout << "4. 关闭不必要的文件描述符\n";
    cout << "5. 改变当前工作目录到根目录\n";
    cout << "6. 重设文件创建掩码\n";
    cout << "7. 处理SIGCHLD信号\n\n";
    
    cout << "守护进程代码示例:\n";
    cout << "void create_daemon() {\n";
    cout << "    // 1. 创建子进程，父进程退出\n";
    cout << "    pid_t pid = fork();\n";
    cout << "    if (pid > 0) exit(EXIT_SUCCESS);\n";
    cout << "    if (pid < 0) exit(EXIT_FAILURE);\n\n";
    
    cout << "    // 2. 创建新会话\n";
    cout << "    if (setsid() < 0) exit(EXIT_FAILURE);\n\n";
    
    cout << "    // 3. 再次fork，避免成为会话首进程\n";
    cout << "    pid = fork();\n";
    cout << "    if (pid > 0) exit(EXIT_SUCCESS);\n";
    cout << "    if (pid < 0) exit(EXIT_FAILURE);\n\n";
    
    cout << "    // 4. 关闭文件描述符\n";
    cout << "    for (int i = 0; i < getdtablesize(); ++i) {\n";
    cout << "        close(i);\n";
    cout << "    }\n\n";
    
    cout << "    // 5. 重定向标准流到/dev/null\n";
    cout << "    open(\"/dev/null\", O_RDONLY);\n";
    cout << "    open(\"/dev/null\", O_WRONLY);\n";
    cout << "    open(\"/dev/null\", O_WRONLY);\n\n";
    
    cout << "    // 6. 改变工作目录\n";
    cout << "    chdir(\"/\");\n\n";
    
    cout << "    // 7. 重设文件掩码\n";
    cout << "    umask(0);\n\n";
    
    cout << "    // 8. 处理SIGCHLD信号\n";
    cout << "    signal(SIGCHLD, SIG_IGN);\n";
    cout << "}\n\n";
}

// 多进程架构设计演示主函数
void demo_multiprocess_architecture() {
    cout << "=== 多进程架构设计演示 ===\n\n";
    
    parent_child_communication();
    process_pool_example();
    daemon_process_example();
    
    cout << "=== 多进程架构设计演示完成 ===\n\n";
}

// ==================== 主函数 ====================

int main() {
    cout << "=== C++20 高级特性与优化演示 ===\n\n";
    
    // 演示性能优化
    demo_performance_optimization();
    
    // 演示编译器特性
    demo_compiler_features();
    
    // 演示动态链接与静态链接
    demo_linking();
    
    // 演示多进程架构设计
    demo_multiprocess_architecture();
    
    cout << "=== 高级特性与优化演示完成 ===\n\n";
    
    return 0;
}