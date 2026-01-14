// C++20 安全编程示例
// 演示常见安全漏洞、安全编程实践和系统安全机制等知识点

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
#include <fstream>
#include <sstream>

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
#include <pwd.h>
#include <grp.h>
// #include <sys/capability.h>  // 注释掉，避免依赖libcap-dev
#include <sys/prctl.h>
#include <sys/stat.h>

// 命名空间
using namespace std;
using namespace std::chrono;
using namespace std::filesystem;

// 函数声明
void demo_common_vulnerabilities();
void demo_secure_programming_practices();
void demo_system_security_mechanisms();

// ==================== 常见安全漏洞示例 ====================

// 1. 缓冲区溢出示例
void buffer_overflow_example() {
    cout << "=== 缓冲区溢出漏洞示例 ===\n\n";
    
    cout << "1. 经典缓冲区溢出\n";
    cout << "   漏洞代码示例:\n";
    cout << "   void vulnerable_function(char* input) {\n";
    cout << "       char buffer[16];\n";
    cout << "       strcpy(buffer, input); // 危险：没有检查输入长度\n";
    cout << "   }\n\n";
    
    cout << "   攻击场景: 输入超过16字节的数据，覆盖返回地址\n";
    cout << "   修复方法: 使用安全的字符串函数\n";
    
    // 安全的实现示例
    cout << "\n   安全实现:\n";
    cout << "   void secure_function(const char* input) {\n";
    cout << "       char buffer[16];\n";
    cout << "       strncpy(buffer, input, sizeof(buffer)-1);\n";
    cout << "       buffer[sizeof(buffer)-1] = '\\0'; // 确保字符串终止\n";
    cout << "   }\n\n";
    
    // C++安全实现
    cout << "   C++安全实现:\n";
    cout << "   void cpp_secure_function(const string& input) {\n";
    cout << "       // string自动管理内存，不会溢出\n";
    cout << "       string buffer = input.substr(0, 15); // 限制长度\n";
    cout << "   }\n\n";
    
    // 实际演示
    cout << "2. 实际演示\n";
    
    // 危险的缓冲区操作
    char dangerous_buffer[16] = {0};
    const char* long_input = "This is a very long input that will cause buffer overflow!";
    
    cout << "   输入数据: \"" << long_input << "\"\n";
    cout << "   缓冲区大小: " << sizeof(dangerous_buffer) << " 字节\n";
    cout << "   输入长度: " << strlen(long_input) << " 字节\n\n";
    
    // 安全的操作
    strncpy(dangerous_buffer, long_input, sizeof(dangerous_buffer) - 1);
    dangerous_buffer[sizeof(dangerous_buffer) - 1] = '\0';
    
    cout << "   安全复制后缓冲区内容: \"" << dangerous_buffer << "\"\n";
    cout << "   长度: " << strlen(dangerous_buffer) << " 字节\n\n";
    
    cout << "3. 栈溢出防护机制\n";
    cout << "   - GCC: -fstack-protector, -fstack-protector-all\n";
    cout << "   - Address Space Layout Randomization (ASLR)\n";
    cout << "   - Non-Executable Stack (NX)\n\n";
}

// 2. 格式化字符串漏洞示例
void format_string_vulnerability_example() {
    cout << "=== 格式化字符串漏洞示例 ===\n\n";
    
    cout << "1. 格式化字符串漏洞\n";
    cout << "   漏洞代码示例:\n";
    cout << "   void vulnerable_printf(char* format) {\n";
    cout << "       printf(format); // 危险：直接使用用户输入作为格式字符串\n";
    cout << "   }\n\n";
    
    cout << "   攻击场景:\n";
    cout << "   - 泄露内存: vulnerable_printf(\"%x %x %x\");\n";
    cout << "   - 写内存: vulnerable_printf(\"%n\", &some_variable);\n\n";
    
    // 安全的实现示例
    cout << "   安全实现:\n";
    cout << "   void secure_printf(const char* format, ...) {\n";
    cout << "       // 始终使用固定格式字符串\n";
    cout << "       va_list args;\n";
    cout << "       va_start(args, format);\n";
    cout << "       vprintf(\"固定格式: %s\", args);\n";
    cout << "       va_end(args);\n";
    cout << "   }\n\n";
    
    // 实际演示
    cout << "2. 实际演示\n";
    
    // 安全的格式化输出
    const char* user_input = "%x %x %x";
    cout << "   用户输入: \"" << user_input << "\"\n";
    cout << "   危险输出: ";
    // printf(user_input); // 这是危险的，会导致格式化字符串漏洞
    cout << "[已禁用危险输出]\n";
    
    // 安全输出
    cout << "   安全输出: \"" << user_input << "\"\n";
    printf("   使用安全格式: %s\n", user_input);
    
    // C++安全实现
    cout << "   C++安全输出: " << user_input << endl;
    cout << endl;
}

// 3. 竞态条件示例
void race_condition_example() {
    cout << "=== 竞态条件漏洞示例 ===\n\n";
    
    cout << "1. 竞态条件原理\n";
    cout << "   定义: 多个进程/线程同时访问共享资源，结果依赖于执行顺序\n";
    cout << "   常见场景: 文件访问、权限检查、共享内存\n\n";
    
    cout << "2. TOCTOU (Time of Check to Time of Use)漏洞\n";
    cout << "   漏洞代码示例:\n";
    cout << "   void vulnerable_file_access(const char* filename) {\n";
    cout << "       // 检查文件权限\n";
    cout << "       if (access(filename, R_OK) == 0) {\n";
    cout << "           // 检查和使用之间存在时间窗口\n";
    cout << "           int fd = open(filename, O_RDONLY);\n";
    cout << "           // 使用文件...\n";
    cout << "       }\n";
    cout << "   }\n\n";
    
    cout << "   攻击场景: 在access()和open()之间替换文件为敏感文件\n\n";
    
    cout << "3. 修复方法\n";
    cout << "   - 使用原子操作\n";
    cout << "   - 最小化临界区\n";
    cout << "   - 使用文件描述符而非文件名\n";
    cout << "   - 使用O_NOFOLLOW标志防止符号链接攻击\n\n";
    
    cout << "   安全实现:\n";
    cout << "   void secure_file_access(const char* filename) {\n";
    cout << "       // 直接打开文件，检查返回值\n";
    cout << "       int fd = open(filename, O_RDONLY | O_NOFOLLOW);\n";
    cout << "       if (fd != -1) {\n";
    cout << "           // 使用文件...\n";
    cout << "           close(fd);\n";
    cout << "       }\n";
    cout << "   }\n\n";
}

// 4. 权限提升漏洞示例
void privilege_escalation_example() {
    cout << "=== 权限提升漏洞示例 ===\n\n";
    
    cout << "1. SetUID程序漏洞\n";
    cout << "   场景: 以root权限运行的程序存在漏洞\n";
    cout << "   攻击: 利用漏洞执行任意命令\n\n";
    
    cout << "2. 错误的权限检查\n";
    cout << "   漏洞代码示例:\n";
    cout << "   void check_admin() {\n";
    cout << "       // 危险：依赖环境变量\n";
    cout << "       if (getenv(\"ADMIN\") != nullptr) {\n";
    cout << "           grant_admin_privileges();\n";
    cout << "       }\n";
    cout << "   }\n\n";
    
    cout << "3. 修复方法\n";
    cout << "   - 最小权限原则\n";
    cout << "   - 正确的权限检查\n";
    cout << "   - 及时放弃特权\n";
    cout << "   - 使用最小必要权限\n\n";
    
    cout << "4. 示例：安全的权限管理\n";
    cout << "   - 检查实际UID而非环境变量\n";
    cout << "   - 使用getuid()和geteuid()区分真实和有效UID\n";
    cout << "   - 及时调用seteuid(getuid())放弃特权\n\n";
}

// 常见安全漏洞演示主函数
void demo_common_vulnerabilities() {
    cout << "=== 常见安全漏洞演示 ===\n\n";
    
    buffer_overflow_example();
    format_string_vulnerability_example();
    race_condition_example();
    privilege_escalation_example();
    
    cout << "=== 常见安全漏洞演示完成 ===\n\n";
}

// ==================== 安全编程实践示例 ====================

// 1. 输入验证示例
void input_validation_example() {
    cout << "=== 输入验证实践示例 ===\n\n";
    
    cout << "1. 基本输入验证\n";
    cout << "   - 检查输入长度\n";
    cout << "   - 检查输入格式\n";
    cout << "   - 检查输入范围\n\n";
    
    // 示例：验证整数输入
    cout << "2. 整数输入验证示例\n";
    string user_input = "123";
    
    try {
        // 安全的整数转换
        int value = stoi(user_input);
        cout << "   输入: \"" << user_input << "\"，转换结果: " << value << "\n";
    } catch (const invalid_argument& e) {
        cout << "   无效输入: " << e.what() << "\n";
    } catch (const out_of_range& e) {
        cout << "   输入超出范围: " << e.what() << "\n";
    }
    
    // 恶意输入示例
    user_input = "123abc";
    try {
        int value = stoi(user_input);
        cout << "   输入: \"" << user_input << "\"，转换结果: " << value << "\n";
    } catch (const exception& e) {
        cout << "   输入 \"" << user_input << "\" 验证失败: " << e.what() << "\n";
    }
    
    cout << "\n3. 正则表达式验证\n";
    cout << "   - 使用正则表达式验证邮箱、电话号码等格式\n";
    cout << "   - C++11及以上支持regex库\n\n";
    
    cout << "4. 命令注入防护\n";
    cout << "   - 避免使用system()函数执行用户输入\n";
    cout << "   - 使用exec系列函数，分离命令和参数\n";
    cout << "   - 验证所有输入参数\n\n";
}

// 2. 安全的内存操作示例
void secure_memory_operations() {
    cout << "=== 安全的内存操作示例 ===\n\n";
    
    cout << "1. 使用智能指针\n";
    cout << "   - unique_ptr: 独占所有权\n";
    cout << "   - shared_ptr: 共享所有权\n";
    cout << "   - weak_ptr: 不增加引用计数\n\n";
    
    // 示例：智能指针使用
    unique_ptr<int> safe_ptr = make_unique<int>(42);
    cout << "   unique_ptr示例: *safe_ptr = " << *safe_ptr << "\n";
    
    shared_ptr<string> shared_str = make_shared<string>("安全的字符串");
    cout << "   shared_ptr示例: *shared_str = \"" << *shared_str << "\"\n\n";
    
    cout << "2. 安全的数组操作\n";
    cout << "   - 使用vector而非原始数组\n";
    cout << "   - vector自动管理内存，防止溢出\n\n";
    
    vector<int> safe_vector = {1, 2, 3, 4, 5};
    cout << "   vector示例: 大小 = " << safe_vector.size() << "\n";
    cout << "   访问元素: safe_vector[2] = " << safe_vector[2] << "\n";
    
    // 安全的边界检查
    try {
        int value = safe_vector.at(10); // 会抛出异常，而非越界访问
        cout << "   at()访问: " << value << "\n";
    } catch (const out_of_range& e) {
        cout << "   at()访问越界: " << e.what() << "\n";
    }
    
    cout << "\n3. 安全的内存分配\n";
    cout << "   - 使用new/delete而非malloc/free\n";
    cout << "   - new抛出异常而非返回NULL\n";
    cout << "   - 使用nothrow版本处理分配失败\n\n";
    
    // 使用nothrow版本
    int* nothrow_ptr = new(nothrow) int[1000000000];
    if (nothrow_ptr) {
        cout << "   大内存分配成功\n";
        delete[] nothrow_ptr;
    } else {
        cout << "   大内存分配失败（预期行为）\n";
    }
    
    cout << "\n4. 内存清零\n";
    cout << "   - 使用memset_s()而非memset()\n";
    cout << "   - 处理敏感数据后及时清零\n";
    cout << "   - 使用explicit_bzero()确保清零不被优化\n\n";
}

// 3. 最小权限原则示例
void least_privilege_example() {
    cout << "=== 最小权限原则示例 ===\n\n";
    
    cout << "1. 基本概念\n";
    cout << "   - 只授予完成任务所需的最小权限\n";
    cout << "   - 避免以root权限运行程序\n";
    cout << "   - 及时放弃不必要的权限\n\n";
    
    cout << "2. 文件权限示例\n";
    cout << "   - 避免使用777权限\n";
    cout << "   - 使用最小必要权限\n\n";
    
    // 示例：安全的文件权限
    cout << "   安全的文件权限:\n";
    cout << "   - 数据文件: 644 (rw-r--r--)\n";
    cout << "   - 执行文件: 755 (rwxr-xr-x)\n";
    cout << "   - 配置文件: 600 (rw-------)\n\n";
    
    cout << "3. 进程权限管理\n";
    cout << "   - 检查当前进程权限\n";
    cout << "   - 示例：获取当前UID和GID\n\n";
    
    // 实际演示：获取当前权限
    uid_t real_uid = getuid();
    uid_t effective_uid = geteuid();
    gid_t real_gid = getgid();
    gid_t effective_gid = getegid();
    
    cout << "   真实UID: " << real_uid << "，有效UID: " << effective_uid << "\n";
    cout << "   真实GID: " << real_gid << "，有效GID: " << effective_gid << "\n\n";
    
    cout << "4. 示例：放弃root权限\n";
    cout << "   if (geteuid() == 0) {\n";
    cout << "       seteuid(getuid()); // 切换到真实UID\n";
    cout << "   }\n\n";
}

// 4. 安全的进程间通信示例
void secure_ipc_example() {
    cout << "=== 安全的进程间通信示例 ===\n\n";
    
    cout << "1. 管道安全\n";
    cout << "   - 使用匿名管道而非命名管道\n";
    cout << "   - 确保管道两端正确关闭\n\n";
    
    cout << "2. 共享内存安全\n";
    cout << "   - 正确设置权限（0600）\n";
    cout << "   - 使用信号量进行同步\n";
    cout << "   - 及时删除共享内存\n\n";
    
    cout << "3. 消息队列安全\n";
    cout << "   - 设置正确的权限\n";
    cout << "   - 验证消息来源\n";
    cout << "   - 限制消息大小\n\n";
    
    cout << "4. 套接字安全\n";
    cout << "   - 使用UNIX域套接字而非TCP套接字\n";
    cout << "   - 设置正确的文件权限\n";
    cout << "   - 验证连接来源\n\n";
    
    cout << "5. 示例：安全的套接字权限\n";
    cout << "   - 使用socket()创建套接字\n";
    cout << "   - 使用bind()绑定地址\n";
    cout << "   - 使用chmod()设置正确权限\n\n";
}

// 5. 加密与解密基础示例
void encryption_basics_example() {
    cout << "=== 加密与解密基础示例 ===\n\n";
    
    cout << "1. 基本概念\n";
    cout << "   - 对称加密: 同一密钥用于加密和解密\n";
    cout << "   - 非对称加密: 公钥加密，私钥解密\n";
    cout << "   - 哈希函数: 单向转换，用于完整性验证\n\n";
    
    cout << "2. 安全哈希示例\n";
    cout << "   - 使用SHA-256而非MD5\n";
    cout << "   - 示例：密码存储\n\n";
    
    cout << "   不安全: 直接存储密码\n";
    cout << "   安全: 存储密码的哈希值\n";
    cout << "   更安全: 哈希值 + 盐值\n\n";
    
    cout << "3. C++加密库\n";
    cout << "   - OpenSSL\n";
    cout << "   - Crypto++\n";
    cout << "   - Botan\n\n";
    
    cout << "4. 示例：安全的密码处理\n";
    cout << "   string hash_password(const string& password, const string& salt) {\n";
    cout << "       // 使用安全哈希算法\n";
    cout << "       // 返回哈希值\n";
    cout << "   }\n\n";
    
    cout << "5. 注意事项\n";
    cout << "   - 不要自己实现加密算法\n";
    cout << "   - 使用经过验证的库\n";
    cout << "   - 定期更新密钥\n";
    cout << "   - 保护密钥安全\n\n";
}

// 安全编程实践演示主函数
void demo_secure_programming_practices() {
    cout << "=== 安全编程实践演示 ===\n\n";
    
    input_validation_example();
    secure_memory_operations();
    least_privilege_example();
    secure_ipc_example();
    encryption_basics_example();
    
    cout << "=== 安全编程实践演示完成 ===\n\n";
}

// ==================== 系统安全机制示例 ====================

// 1. Linux安全模块示例
void linux_security_modules_example() {
    cout << "=== Linux安全模块示例 ===\n\n";
    
    cout << "1. SELinux (Security-Enhanced Linux)\n";
    cout << "   - 强制访问控制(MAC)\n";
    cout << "   - 基于策略的访问控制\n";
    cout << "   - 上下文: 用户:角色:类型:级别\n\n";
    
    cout << "2. AppArmor\n";
    cout << "   - 基于路径的访问控制\n";
    cout << "   - 配置文件定义允许的操作\n";
    cout << "   - 学习模式自动生成策略\n\n";
    
    cout << "3. 检查当前安全模块\n";
    cout << "   - 命令: sestatus (SELinux状态)\n";
    cout << "   - 命令: aa-status (AppArmor状态)\n\n";
    
    cout << "4. 安全上下文示例\n";
    cout << "   - 文件上下文: ls -Z filename\n";
    cout << "   - 进程上下文: ps -Z\n\n";
    
    cout << "5. 示例：查看当前进程上下文\n";
    cout << "   注意: 由于缺少SELinux相关库，实际演示已禁用\n";
    cout << "   代码示例:\n";
    cout << "   #include <selinux/selinux.h>\n";
    cout << "   \n";
    cout << "   char context[1024];\n";
    cout << "   if (getexeccon(context, nullptr) == 0) {\n";
    cout << "       cout << \"当前进程安全上下文: \" << context << endl;\n";
    cout << "   } else {\n";
    cout << "       cout << \"无法获取安全上下文: \" << strerror(errno) << endl;\n";
    cout << "   }\n\n";
}

// 2. 命名空间与容器示例
void namespaces_containers_example() {
    cout << "=== 命名空间与容器示例 ===\n\n";
    
    cout << "1. Linux命名空间类型\n";
    cout << "   - PID命名空间: 隔离进程ID\n";
    cout << "   - Network命名空间: 隔离网络栈\n";
    cout << "   - Mount命名空间: 隔离文件系统挂载点\n";
    cout << "   - UTS命名空间: 隔离主机名和域名\n";
    cout << "   - IPC命名空间: 隔离进程间通信\n";
    cout << "   - User命名空间: 隔离用户ID映射\n\n";
    
    cout << "2. 容器基础\n";
    cout << "   - 容器 = 命名空间 + cgroups + 镜像\n";
    cout << "   - Docker是最流行的容器实现\n\n";
    
    cout << "3. 安全优势\n";
    cout << "   - 进程隔离\n";
    cout << "   - 资源限制\n";
    cout << "   - 最小攻击面\n";
    cout << "   - 快速部署和回滚\n\n";
    
    cout << "4. 示例：使用clone()创建命名空间\n";
    cout << "   int child_pid = clone(child_func, stack, CLONE_NEWPID | SIGCHLD, nullptr);\n\n";
    
    cout << "5. 注意事项\n";
    cout << "   - 容器不是虚拟机，共享内核\n";
    cout << "   - 定期更新容器镜像\n";
    cout << "   - 使用最小基础镜像\n\n";
}

// 3. Capabilities机制示例
void capabilities_example() {
    cout << "=== Capabilities机制示例 ===\n\n";
    
    cout << "1. 基本概念\n";
    cout << "   - 将root权限分解为多个独立的capability\n";
    cout << "   - 进程可以拥有特定capability，而非完整root权限\n\n";
    
    cout << "2. 常用Capabilities\n";
    cout << "   - CAP_NET_ADMIN: 网络管理权限\n";
    cout << "   - CAP_SYS_ADMIN: 系统管理权限\n";
    cout << "   - CAP_DAC_OVERRIDE: 忽略文件权限检查\n";
    cout << "   - CAP_KILL: 发送信号给任意进程\n";
    cout << "   - CAP_SETUID: 修改进程UID\n\n";
    
    cout << "3. 查看和修改Capabilities\n";
    cout << "   - 命令: getcap filename\n";
    cout << "   - 命令: setcap cap_net_admin+ep filename\n\n";
    
    cout << "4. 示例：获取当前进程Capabilities\n";
    cout << "   注意: 由于缺少libcap-dev库，实际演示已禁用\n";
    cout << "   代码示例:\n";
    cout << "   #include <sys/capability.h>\n";
    cout << "   \n";
    cout << "   cap_t caps = cap_get_proc();\n";
    cout << "   if (caps) {\n";
    cout << "       char* caps_str = cap_to_text(caps, nullptr);\n";
    cout << "       if (caps_str) {\n";
    cout << "           cout << \"Capabilities: \" << caps_str << endl;\n";
    cout << "           cap_free(caps_str);\n";
    cout << "       }\n";
    cout << "       cap_free(caps);\n";
    cout << "   }\n\n";
    
    cout << "5. 安全优势\n";
    cout << "   - 最小权限原则的实现\n";
    cout << "   - 减少攻击面\n";
    cout << "   - 更细粒度的权限控制\n\n";
}

// 4. 安全上下文示例
void security_context_example() {
    cout << "=== 安全上下文示例 ===\n\n";
    
    cout << "1. 基本概念\n";
    cout << "   - 安全上下文 = 用户:角色:类型:级别\n";
    cout << "   - SELinux使用安全上下文进行访问控制\n\n";
    
    cout << "2. 文件安全上下文\n";
    cout << "   - 每个文件都有安全上下文\n";
    cout << "   - 使用chcon命令修改\n\n";
    
    cout << "3. 进程安全上下文\n";
    cout << "   - 每个进程都有安全上下文\n";
    cout << "   - 继承自父进程或可执行文件\n\n";
    
    cout << "4. 示例：设置进程安全上下文\n";
    cout << "   - 使用setexeccon()设置执行上下文\n";
    cout << "   - 使用setfscreatecon()设置文件创建上下文\n\n";
    
    cout << "5. 安全上下文匹配规则\n";
    cout << "   - 主体（进程）上下文与客体（资源）上下文匹配\n";
    cout << "   - 基于策略决定是否允许访问\n\n";
}

// 系统安全机制演示主函数
void demo_system_security_mechanisms() {
    cout << "=== 系统安全机制演示 ===\n\n";
    
    linux_security_modules_example();
    namespaces_containers_example();
    capabilities_example();
    security_context_example();
    
    cout << "=== 系统安全机制演示完成 ===\n\n";
}

// ==================== 主函数 ====================

int main() {
    cout << "=== C++20 安全编程演示 ===\n\n";
    
    // 演示常见安全漏洞
    demo_common_vulnerabilities();
    
    // 演示安全编程实践
    demo_secure_programming_practices();
    
    // 演示系统安全机制
    demo_system_security_mechanisms();
    
    cout << "=== 安全编程演示完成 ===\n\n";
    
    return 0;
}