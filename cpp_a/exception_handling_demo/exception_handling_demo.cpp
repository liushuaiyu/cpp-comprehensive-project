// =============================================================================
// C++20 异常处理演示程序
// 演示异常处理的各种特性，包括标准异常、自定义异常、noexcept等
// =============================================================================

#include <iostream>
#include <string>
#include <stdexcept>
#include <vector>
#include <memory>
#include <sstream>

// 中文显示配置（Windows）
#ifdef _WIN32
#include <windows.h>
#endif

// =============================================================================
// 1. 自定义异常类
// =============================================================================

// 基础自定义异常类，继承自std::exception
class BaseException : public std::exception {
private:
    std::string message;

public:
    // 构造函数
    explicit BaseException(const std::string& msg)
        : message(msg) {}

    // 覆盖what()方法
    const char* what() const noexcept override {
        return message.c_str();
    }
};

// 派生自定义异常类 - 范围异常
class RangeException : public BaseException {
private:
    int value;
    int minValue;
    int maxValue;

public:
    RangeException(const std::string& msg,
                  int val,
                  int min,
                  int max)
        : BaseException(msg), value(val), minValue(min), maxValue(max) {}

    // 获取异常相关数据
    std::string getDetails() const {
        std::stringstream ss;
        ss << "值 " << value << " 超出范围 [" << minValue << ", " << maxValue << "]";
        return ss.str();
    }
};

// 派生自定义异常类 - 资源异常
class ResourceException : public BaseException {
private:
    std::string resourceName;

public:
    ResourceException(const std::string& msg,
                     const std::string& resName)
        : BaseException(msg), resourceName(resName) {}

    // 获取资源名称
    const std::string& getResourceName() const {
        return resourceName;
    }
};

// =============================================================================
// 2. 演示函数 - 抛出各种异常
// =============================================================================

// 演示抛出标准异常
void demoStandardExceptions() {
    std::cout << "=== 标准异常演示 ===\n";
    
    try {
        // 抛出std::runtime_error
        throw std::runtime_error("运行时错误演示");
    } catch (const std::runtime_error& e) {
        std::cout << "捕获到 std::runtime_error: " << e.what() << "\n";
    }
    
    try {
        // 抛出std::out_of_range
        std::vector<int> vec = {1, 2, 3};
        std::cout << "访问vec[5]: ";
        vec.at(5); // 抛出out_of_range
    } catch (const std::out_of_range& e) {
        std::cout << "捕获到 std::out_of_range: " << e.what() << "\n";
    }
    
    try {
        // 抛出std::invalid_argument
        throw std::invalid_argument("无效参数演示");
    } catch (const std::invalid_argument& e) {
        std::cout << "捕获到 std::invalid_argument: " << e.what() << "\n";
    }
    
    try {
        // 抛出std::bad_alloc
        std::cout << "尝试分配超大内存: ";
        std::unique_ptr<char[]> ptr = std::make_unique<char[]>(1024 * 1024 * 1024 * 1024);
    } catch (const std::bad_alloc& e) {
        std::cout << "捕获到 std::bad_alloc: " << e.what() << "\n";
    }
}

// 演示抛出自定义异常
void demoCustomExceptions() {
    std::cout << "\n=== 自定义异常演示 ===\n";
    
    try {
        // 抛出RangeException
        int value = 101;
        int min = 0;
        int max = 100;
        if (value < min || value > max) {
            throw RangeException("值超出范围", value, min, max);
        }
    } catch (const RangeException& e) {
        std::cout << "捕获到 RangeException: " << e.what() << "\n";
        std::cout << "  详细信息: " << e.getDetails() << "\n";
    }
    
    try {
        // 抛出ResourceException
        std::string resource = "database.db";
        throw ResourceException("无法打开资源文件", resource);
    } catch (const ResourceException& e) {
        std::cout << "捕获到 ResourceException: " << e.what() << "\n";
        std::cout << "  资源名称: " << e.getResourceName() << "\n";
    }
    
    // 基类捕获所有派生异常
    try {
        throw RangeException("基类捕获演示", 150, 0, 100);
    } catch (const BaseException& e) {
        std::cout << "基类捕获到异常: " << e.what() << "\n";
    }
}

// =============================================================================
// 3. 演示noexcept特性
// =============================================================================

// 可能抛出异常的函数
void potentiallyThrow() {
    throw std::runtime_error("这个函数可能抛出异常");
}

// 声明为noexcept的函数（不会抛出异常）
void neverThrow() noexcept {
    std::cout << "这个函数声明为noexcept，不会抛出异常\n";
}

// 条件noexcept（根据模板类型决定是否可能抛出）
template <typename T>
void conditionalNoexceptFunc(T value) noexcept(noexcept(std::is_nothrow_copy_constructible_v<T>)) {
    T copy = value; // 如果T的拷贝构造函数是noexcept，那么这个函数也是noexcept
    std::cout << "条件noexcept函数执行完成\n";
}

void demoNoexcept() {
    std::cout << "\n=== noexcept特性演示 ===\n";
    
    // 测试neverThrow（不会抛出异常）
    neverThrow();
    
    // 测试potentiallyThrow（可能抛出异常）
    try {
        potentiallyThrow();
    } catch (const std::exception& e) {
        std::cout << "捕获到异常: " << e.what() << "\n";
    }
    
    // 测试条件noexcept
    int x = 42;
    conditionalNoexceptFunc(x); // int的拷贝构造函数是noexcept
    
    std::string str = "test";
    conditionalNoexceptFunc(str); // string的拷贝构造函数不是noexcept
}

// =============================================================================
// 4. 演示异常规范与C++20的异常处理
// =============================================================================

// 使用noexcept运算符检查函数是否会抛出异常
void demoNoexceptOperator() {
    std::cout << "\n=== noexcept运算符演示 ===\n";
    
    std::cout << "potentiallyThrow 可能抛出异常: " << std::boolalpha << !noexcept(potentiallyThrow()) << "\n";
    std::cout << "neverThrow 可能抛出异常: " << std::boolalpha << !noexcept(neverThrow()) << "\n";
    std::cout << "std::vector::push_back 可能抛出异常: " << std::boolalpha << !noexcept(std::vector<int>().push_back(42)) << "\n";
    std::cout << "std::vector::size 可能抛出异常: " << std::boolalpha << !noexcept(std::vector<int>().size()) << "\n";
}

// =============================================================================
// 5. 演示嵌套异常与异常重新抛出
// =============================================================================

void innerFunction() {
    try {
        throw std::runtime_error("内层函数异常");
    } catch (...) {
        std::cout << "内层函数捕获异常，重新抛出...\n";
        throw; // 重新抛出当前异常
    }
}

void outerFunction() {
    try {
        innerFunction();
    } catch (const std::exception& e) {
        std::cout << "外层函数捕获异常: " << e.what() << "\n";
    }
}

void demoNestedExceptions() {
    std::cout << "\n=== 嵌套异常与重新抛出演示 ===\n";
    outerFunction();
}

// =============================================================================
// 6. 演示异常安全与RAII
// =============================================================================

class ResourceGuard {
private:
    std::string resourceName;
    bool acquired = false;

public:
    explicit ResourceGuard(const std::string& name) : resourceName(name) {
        std::cout << "获取资源: " << resourceName << "\n";
        acquired = true;
    }

    ~ResourceGuard() {
        if (acquired) {
            std::cout << "释放资源: " << resourceName << "\n";
        }
    }

    // 禁止拷贝
    ResourceGuard(const ResourceGuard&) = delete;
    ResourceGuard& operator=(const ResourceGuard&) = delete;

    // 允许移动
    ResourceGuard(ResourceGuard&& other) noexcept : 
        resourceName(std::move(other.resourceName)), 
        acquired(other.acquired) {
        other.acquired = false;
    }

    ResourceGuard& operator=(ResourceGuard&& other) noexcept {
        if (this != &other) {
            if (acquired) {
                std::cout << "释放资源: " << resourceName << "\n";
            }
            resourceName = std::move(other.resourceName);
            acquired = other.acquired;
            other.acquired = false;
        }
        return *this;
    }
};

void demoExceptionSafety() {
    std::cout << "\n=== 异常安全与RAII演示 ===\n";
    
    try {
        ResourceGuard guard1("资源1");
        ResourceGuard guard2("资源2");
        
        std::cout << "在获取资源后抛出异常...\n";
        throw std::runtime_error("演示资源安全");
        
        ResourceGuard guard3("资源3"); // 不会执行到这里
    } catch (const std::exception& e) {
        std::cout << "捕获到异常: " << e.what() << "\n";
    }
    // 离开作用域时，所有已获取的资源都会被RAII机制自动释放
}

// =============================================================================
// 7. 演示异常消息构造
// =============================================================================

void demoExceptionMessages() {
    std::cout << "\n=== 异常消息构造演示 ===\n";
    
    try {
        int age = -5;
        if (age < 0) {
            // 使用stringstream构造异常消息
            std::stringstream ss;
            ss << "无效的年龄值: " << age;
            throw std::invalid_argument(ss.str());
        }
    } catch (const std::exception& e) {
        std::cout << "捕获到异常: " << e.what() << "\n";
    }
}

// =============================================================================
// 主函数
// =============================================================================
int main() {
    // 配置Windows控制台为UTF-8编码，确保中文正常显示
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif
    
    std::cout << "=======================================================\n";
    std::cout << "            C++20 异常处理完整演示程序\n";
    std::cout << "=======================================================\n";
    
    try {
        // 运行各个演示函数
        demoStandardExceptions();
        demoCustomExceptions();
        demoNoexcept();
        demoNoexceptOperator();
        demoNestedExceptions();
        demoExceptionSafety();
        demoExceptionMessages();
        
        std::cout << "\n=======================================================\n";
        std::cout << "               异常处理演示程序结束！\n";
        std::cout << "=======================================================\n";
    } catch (const std::exception& e) {
        std::cout << "\n致命错误: 捕获到未处理的异常: " << e.what() << "\n";
        return 1;
    } catch (...) {
        std::cout << "\n致命错误: 捕获到未知类型的异常\n";
        return 1;
    }
    
    return 0;
}