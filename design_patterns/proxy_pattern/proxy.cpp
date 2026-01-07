/*
 * C++20 代理模式（Proxy Pattern）演示程序
 * 
 * 代理模式讲解：
 * 代理模式是一种结构型设计模式，它为其他对象提供一种代理以控制对这个对象的访问。
 * 代理模式的核心思想是通过引入一个中间层（代理）来间接访问目标对象，从而在不改变
 * 目标对象接口的情况下，为其提供额外的功能或控制访问。
 * 
 * 代理模式的主要角色：
 * - Subject（抽象主题）：定义了RealSubject和Proxy的共同接口，使得在任何使用RealSubject的地方都可以使用Proxy。
 * - RealSubject（真实主题）：定义了Proxy所代表的真实对象，是业务逻辑的实际执行者。
 * - Proxy（代理）：保存一个引用使得代理可以访问RealSubject，并提供与Subject相同的接口，
 *   这样代理可以替代RealSubject。代理可以在调用RealSubject的方法前后添加额外的功能。
 * 
 * 代理模式的常见类型：
 * 1. 远程代理（Remote Proxy）：为一个对象在不同的地址空间提供局部代表，隐藏了对象存在于不同地址空间的事实。
 * 2. 虚拟代理（Virtual Proxy）：根据需要创建开销很大的对象，延迟加载，直到真正需要时才创建。
 * 3. 保护代理（Protection Proxy）：控制对原始对象的访问，检查调用者是否有足够的权限。
 * 4. 智能引用（Smart Reference）：在访问对象时执行一些附加操作，如计数引用、检查对象是否已被删除等。
 * 
 * 代理模式的应用场景：
 * - 需要控制对对象的访问权限
 * - 需要延迟加载大型对象以提高性能
 * - 需要在访问对象时添加额外的功能（如日志记录、事务处理）
 * - 需要隐藏对象的真实位置（如分布式系统中的远程对象）
 * 
 * 代理模式的优点：
 * - 可以在不改变目标对象接口的情况下，为其添加额外的功能
 * - 可以控制对目标对象的访问，实现权限控制
 * - 可以实现延迟加载，提高系统性能
 * - 可以隐藏目标对象的具体实现细节
 * 
 * 代理模式的缺点：
 * - 增加了系统的复杂度，需要额外的代理类
 * - 可能会导致请求处理速度变慢
 * - 实现代理模式需要对原系统有一定的了解
 * 
 * 以下程序演示了保护代理的示例，模拟一个文件系统的访问控制。
 */

#include <iostream>
#include <string>
#include <memory>
#include <stdexcept>

// 设置控制台输出为UTF-8编码，确保中文正常显示
#ifdef _WIN32
#include <windows.h>
void setupConsole() {
    SetConsoleOutputCP(CP_UTF8);
}
#else
void setupConsole() {
    // 在非Windows系统上，通常默认支持UTF-8
}
#endif

// 抽象主题：文件服务接口
class FileService {
public:
    virtual ~FileService() = default;

    // 读取文件内容
    virtual std::string readFile(const std::string& fileName) const = 0;

    // 写入文件内容
    virtual bool writeFile(const std::string& fileName, const std::string& content) = 0;
};

// 真实主题：实际的文件服务实现
class RealFileService : public FileService {
public:
    // 读取文件内容的实际实现
    std::string readFile(const std::string& fileName) const override {
        // 模拟文件读取操作
        std::cout << "[RealFileService] 实际读取文件: " << fileName << std::endl;
        // 返回模拟的文件内容
        return "文件内容: " + fileName;
    }

    // 写入文件内容的实际实现
    bool writeFile(const std::string& fileName, const std::string& content) override {
        // 模拟文件写入操作
        std::cout << "[RealFileService] 实际写入文件: " << fileName << std::endl;
        std::cout << "[RealFileService] 写入内容: " << content << std::endl;
        return true;
    }
};

// 用户认证类
class UserAuth {
private:
    bool isLoggedIn;
    std::string currentUser;
    std::string currentPassword;

public:
    UserAuth() : isLoggedIn(false), currentUser(""), currentPassword("") {}

    // 用户登录
    bool login(const std::string& username, const std::string& password) {
        // 模拟简单的用户名密码验证
        if (username == "admin" && password == "password123") {
            isLoggedIn = true;
            currentUser = username;
            currentPassword = password;
            std::cout << "[UserAuth] 用户登录成功: " << username << std::endl;
            return true;
        } else {
            std::cout << "[UserAuth] 用户登录失败: " << username << std::endl;
            return false;
        }
    }

    // 用户登出
    void logout() {
        isLoggedIn = false;
        currentUser = "";
        currentPassword = "";
        std::cout << "[UserAuth] 用户已登出" << std::endl;
    }

    // 检查用户是否已登录
    bool isAuthenticated() const {
        return isLoggedIn;
    }

    // 获取当前登录用户
    std::string getCurrentUser() const {
        return currentUser;
    }
};

// 代理：文件服务代理，实现访问控制
class FileServiceProxy : public FileService {
private:
    std::unique_ptr<RealFileService> realFileService; // 真实的文件服务
    std::unique_ptr<UserAuth> userAuth; // 用户认证对象

public:
    FileServiceProxy() {
        realFileService = std::make_unique<RealFileService>();
        userAuth = std::make_unique<UserAuth>();
    }

    // 提供登录方法
    bool login(const std::string& username, const std::string& password) {
        return userAuth->login(username, password);
    }

    // 提供登出方法
    void logout() {
        userAuth->logout();
    }

    // 代理的读取文件方法
    std::string readFile(const std::string& fileName) const override {
        // 检查用户是否已登录
        if (!userAuth->isAuthenticated()) {
            throw std::runtime_error("错误：用户未登录，无法读取文件");
        }

        std::cout << "[FileServiceProxy] 用户 " << userAuth->getCurrentUser() 
                  << " 请求读取文件: " << fileName << std::endl;

        // 调用真实文件服务的读取方法
        return realFileService->readFile(fileName);
    }

    // 代理的写入文件方法
    bool writeFile(const std::string& fileName, const std::string& content) override {
        // 检查用户是否已登录
        if (!userAuth->isAuthenticated()) {
            throw std::runtime_error("错误：用户未登录，无法写入文件");
        }

        std::cout << "[FileServiceProxy] 用户 " << userAuth->getCurrentUser() 
                  << " 请求写入文件: " << fileName << std::endl;

        // 调用真实文件服务的写入方法
        return realFileService->writeFile(fileName, content);
    }
};

int main() {
    setupConsole();

    std::cout << "=== C++20 代理模式演示（文件系统访问控制）===\n" << std::endl;

    // 创建文件服务代理
    auto fileService = std::make_unique<FileServiceProxy>();

    try {
        std::cout << "1. 未登录状态下尝试读取文件：\n";
        // 未登录时尝试读取文件，应该抛出异常
        fileService->readFile("document.txt");
    } catch (const std::exception& e) {
        std::cout << "异常：" << e.what() << "\n" << std::endl;
    }

    // 用户登录
    std::cout << "2. 用户登录：\n";
    fileService->login("admin", "password123");
    std::cout << std::endl;

    // 登录后读取文件
    std::cout << "3. 登录后读取文件：\n";
    try {
        std::string content = fileService->readFile("document.txt");
        std::cout << "文件内容: " << content << "\n" << std::endl;
    } catch (const std::exception& e) {
        std::cout << "异常：" << e.what() << "\n" << std::endl;
    }

    // 登录后写入文件
    std::cout << "4. 登录后写入文件：\n";
    try {
        bool success = fileService->writeFile("report.txt", "这是一份报告内容");
        if (success) {
            std::cout << "文件写入成功！\n" << std::endl;
        }
    } catch (const std::exception& e) {
        std::cout << "异常：" << e.what() << "\n" << std::endl;
    }

    // 用户登出
    std::cout << "5. 用户登出：\n";
    fileService->logout();
    std::cout << std::endl;

    try {
        std::cout << "6. 登出后尝试写入文件：\n";
        // 登出后尝试写入文件，应该抛出异常
        fileService->writeFile("report.txt", "这是一份报告内容");
    } catch (const std::exception& e) {
        std::cout << "异常：" << e.what() << "\n" << std::endl;
    }

    std::cout << "=== 演示结束 ===\n";

    return 0;
}