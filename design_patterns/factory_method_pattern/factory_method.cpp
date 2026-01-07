/*
 * 工厂方法模式（Factory Method Pattern）
 * 
 * 定义：
 * 工厂方法模式是一种创建型设计模式，它定义了一个创建对象的接口（即工厂接口），
 * 但将实际创建工作推迟到子类中。工厂方法使类的实例化延迟到其子类。
 * 
 * 核心角色：
 * 1. 抽象产品（Abstract Product）：定义产品的接口
 * 2. 具体产品（Concrete Product）：实现抽象产品接口的具体类
 * 3. 抽象工厂（Abstract Factory）：声明工厂方法，返回一个产品类型的对象
 * 4. 具体工厂（Concrete Factory）：实现抽象工厂的工厂方法，创建并返回具体产品实例
 * 
 * 优点：
 * - 遵循开闭原则：添加新产品时无需修改现有代码，只需添加新的具体产品和对应的具体工厂
 * - 解耦：客户端代码与具体产品类解耦，只依赖于抽象接口
 * - 提高扩展性：可以轻松扩展产品家族
 * - 单一职责原则：每个具体工厂只负责创建一种具体产品
 * 
 * 应用场景：
 * - 当一个类不知道它所必须创建的对象的类时
 * - 当一个类希望由其子类来指定它所创建的对象时
 * - 当类将创建对象的职责委托给多个帮助子类中的某一个，并且希望将哪一个帮助子类是代理者这一信息局部化时
 * 
 * C++20 特性应用：
 * - 概念（Concepts）：约束模板参数类型
 * - 协变返回类型：允许子类工厂方法返回更具体的产品类型
 * - 智能指针：使用 std::unique_ptr 管理对象生命周期
 */

#include <iostream>
#include <memory>
#include <string>
#include <concepts>

// 抽象产品：日志记录器
class Logger {
public:
    virtual ~Logger() = default;
    
    // 纯虚方法，定义日志记录的接口
    virtual void log(const std::string& message) const = 0;
    
    // 获取日志记录器类型
    virtual std::string getType() const = 0;
};

// 具体产品：控制台日志记录器
class ConsoleLogger : public Logger {
public:
    void log(const std::string& message) const override {
        std::cout << "[Console] " << message << std::endl;
    }
    
    std::string getType() const override {
        return "Console Logger";
    }
};

// 具体产品：文件日志记录器
class FileLogger : public Logger {
private:
    std::string filename;
    
public:
    explicit FileLogger(std::string file) : filename(std::move(file)) {
        std::cout << "FileLogger initialized with file: " << filename << std::endl;
    }
    
    void log(const std::string& message) const override {
        // 实际应用中这里会写入文件
        std::cout << "[File] " << filename << ": " << message << std::endl;
    }
    
    std::string getType() const override {
        return "File Logger";
    }
};

// 具体产品：数据库日志记录器
class DatabaseLogger : public Logger {
private:
    std::string connectionString;
    
public:
    explicit DatabaseLogger(std::string conn) : connectionString(std::move(conn)) {
        std::cout << "DatabaseLogger initialized with connection: " << connectionString << std::endl;
    }
    
    void log(const std::string& message) const override {
        // 实际应用中这里会写入数据库
        std::cout << "[Database] " << connectionString << ": " << message << std::endl;
    }
    
    std::string getType() const override {
        return "Database Logger";
    }
};

// 抽象工厂：日志记录器工厂
class LoggerFactory {
public:
    virtual ~LoggerFactory() = default;
    
    // 工厂方法：创建日志记录器
    virtual std::unique_ptr<Logger> createLogger() const = 0;
    
    // 获取工厂类型
    virtual std::string getFactoryType() const = 0;
};

// 具体工厂：控制台日志记录器工厂
class ConsoleLoggerFactory : public LoggerFactory {
public:
    std::unique_ptr<Logger> createLogger() const override {
        return std::make_unique<ConsoleLogger>();
    }
    
    std::string getFactoryType() const override {
        return "Console LoggerFactory";
    }
};

// 具体工厂：文件日志记录器工厂
class FileLoggerFactory : public LoggerFactory {
private:
    std::string filename;
    
public:
    explicit FileLoggerFactory(std::string file) : filename(std::move(file)) {}
    
    std::unique_ptr<Logger> createLogger() const override {
        return std::make_unique<FileLogger>(filename);
    }
    
    std::string getFactoryType() const override {
        return "File LoggerFactory";
    }
};

// 具体工厂：数据库日志记录器工厂
class DatabaseLoggerFactory : public LoggerFactory {
private:
    std::string connectionString;
    
public:
    explicit DatabaseLoggerFactory(std::string conn) : connectionString(std::move(conn)) {}
    
    std::unique_ptr<Logger> createLogger() const override {
        return std::make_unique<DatabaseLogger>(connectionString);
    }
    
    std::string getFactoryType() const override {
        return "Database LoggerFactory";
    }
};

// C++20 概念：约束必须是 LoggerFactory 类型
// template<typename T>
// concept LoggerFactoryType = std::derived_from<T, LoggerFactory>;

// 客户端代码：使用工厂方法创建和使用日志记录器
void useLogger(const LoggerFactory& factory) {
    std::cout << "\nUsing factory: " << factory.getFactoryType() << std::endl;
    
    // 通过工厂方法创建日志记录器
    auto logger = factory.createLogger();
    
    std::cout << "Created logger: " << logger->getType() << std::endl;
    
    // 使用日志记录器
    logger->log("This is a test message");
    logger->log("Another important message");
}

int main() {
    std::cout << "=== Factory Method Pattern Demo (C++20) ===" << std::endl;
    
    // 创建不同的日志记录器工厂
    ConsoleLoggerFactory consoleFactory;
    FileLoggerFactory fileFactory("app.log");
    DatabaseLoggerFactory dbFactory("localhost:3306/logs");
    
    // 客户端使用不同的工厂创建和使用日志记录器
    useLogger(consoleFactory);
    useLogger(fileFactory);
    useLogger(dbFactory);
    
    // 演示动态创建工厂
    std::cout << "\n=== Dynamic Factory Creation ===" << std::endl;
    
    // 使用智能指针管理工厂
    std::unique_ptr<LoggerFactory> dynamicFactory = std::make_unique<FileLoggerFactory>("dynamic.log");
    useLogger(*dynamicFactory);
    
    // 切换到控制台日志记录器
    dynamicFactory = std::make_unique<ConsoleLoggerFactory>();
    useLogger(*dynamicFactory);
    
    std::cout << "\n=== Demo Completed ===" << std::endl;
    
    return 0;
}