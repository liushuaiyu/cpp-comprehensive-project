#include <iostream>
#include <memory>
#include <mutex>
#include <thread>

// C++20 单例模式演示

// 1. 饿汉式单例（线程安全，但可能导致启动延迟）
class EagerSingleton {
private:
    // 私有构造函数防止外部实例化
    EagerSingleton() {
        std::cout << "EagerSingleton constructor called!" << std::endl;
    }
    
    // 禁用拷贝和移动
    EagerSingleton(const EagerSingleton&) = delete;
    EagerSingleton& operator=(const EagerSingleton&) = delete;
    EagerSingleton(EagerSingleton&&) = delete;
    EagerSingleton& operator=(EagerSingleton&&) = delete;
    
public:
    // 全局访问点
    static EagerSingleton& getInstance() {
        return instance;
    }
    
    void doSomething() {
        std::cout << "EagerSingleton: Doing something..." << std::endl;
    }
private:
    // 类外初始化的静态成员变量 - 饿汉式
    static EagerSingleton instance;
};

// 类外初始化静态成员变量
EagerSingleton EagerSingleton::instance;

// 2. 懒汉式单例（C++11+ 线程安全的局部静态变量方式）
class LazySingleton {
private:
    // 私有构造函数
    LazySingleton() {
        std::cout << "LazySingleton constructor called!" << std::endl;
    }
    
    // 禁用拷贝和移动
    LazySingleton(const LazySingleton&) = delete;
    LazySingleton& operator=(const LazySingleton&) = delete;
    LazySingleton(LazySingleton&&) = delete;
    LazySingleton& operator=(LazySingleton&&) = delete;
    
public:
    // C++11 标准保证：局部静态变量的初始化是线程安全的
    static LazySingleton& getInstance() {
        static LazySingleton instance;
        return instance;
    }
    
    void doSomething() {
        std::cout << "LazySingleton: Doing something..." << std::endl;
    }
};

// 3. 线程安全的懒汉式单例（使用 std::once_flag）
class ThreadSafeSingleton {
private:
    std::unique_ptr<ThreadSafeSingleton> instance;
    static std::once_flag initFlag;
    
    // 私有构造函数
    ThreadSafeSingleton() {
        std::cout << "ThreadSafeSingleton constructor called!" << std::endl;
    }
    
    // 禁用拷贝和移动
    ThreadSafeSingleton(const ThreadSafeSingleton&) = delete;
    ThreadSafeSingleton& operator=(const ThreadSafeSingleton&) = delete;
    ThreadSafeSingleton(ThreadSafeSingleton&&) = delete;
    ThreadSafeSingleton& operator=(ThreadSafeSingleton&&) = delete;
    
public:
    // 获取实例
    static ThreadSafeSingleton& getInstance() {
        static ThreadSafeSingleton* instance;
        std::call_once(initFlag, []() {
            instance = new ThreadSafeSingleton();
        });
        return *instance;
    }
    
    void doSomething() {
        std::cout << "ThreadSafeSingleton: Doing something..." << std::endl;
    }
};

// 初始化静态成员
std::once_flag ThreadSafeSingleton::initFlag;

// 测试函数，用于多线程环境
void testSingleton() {
    LazySingleton& lazy = LazySingleton::getInstance();
    lazy.doSomething();
}

int main() {
    std::cout << "=== Singleton Pattern Demo (C++20) ===" << std::endl;
    
    std::cout << "\n1. Eager Singleton:" << std::endl;
    EagerSingleton& eager1 = EagerSingleton::getInstance();
    EagerSingleton& eager2 = EagerSingleton::getInstance();
    std::cout << "Are eager1 and eager2 the same instance? " 
              << (&eager1 == &eager2 ? "Yes" : "No") << std::endl;
    eager1.doSomething();
    
    std::cout << "\n2. Lazy Singleton:" << std::endl;
    LazySingleton& lazy1 = LazySingleton::getInstance();
    LazySingleton& lazy2 = LazySingleton::getInstance();
    std::cout << "Are lazy1 and lazy2 the same instance? " 
              << (&lazy1 == &lazy2 ? "Yes" : "No") << std::endl;
    lazy1.doSomething();
    
    std::cout << "\n3. Thread Safe Singleton:" << std::endl;
    ThreadSafeSingleton& threadSafe1 = ThreadSafeSingleton::getInstance();
    ThreadSafeSingleton& threadSafe2 = ThreadSafeSingleton::getInstance();
    std::cout << "Are threadSafe1 and threadSafe2 the same instance? " 
              << (&threadSafe1 == &threadSafe2 ? "Yes" : "No") << std::endl;
    threadSafe1.doSomething();
    
    std::cout << "\n4. Multi-thread Test for Lazy Singleton:" << std::endl;
    std::thread t1(testSingleton);
    std::thread t2(testSingleton);
    std::thread t3(testSingleton);
    
    t1.join();
    t2.join();
    t3.join();
    
    std::cout << "\n=== Demo Completed ===" << std::endl;
    
    return 0;
}