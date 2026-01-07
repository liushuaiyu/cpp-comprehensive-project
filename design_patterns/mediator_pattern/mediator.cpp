#include <iostream>
#include <vector>
#include <string>
#include <memory>
#include <string_view>

// Windows 环境下设置控制台为UTF-8编码
#ifdef _WIN32
#include <windows.h>
void setupConsole() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
}
#else
void setupConsole() {}
#endif

/**
 * @brief 中介者模式（Mediator Pattern）
 * 
 * 中介者模式是一种行为设计模式，它定义了一个对象，该对象封装了一系列对象之间的交互方式。
 * 中介者使各对象不需要显式地相互引用，从而使其耦合松散，而且可以独立地改变它们之间的交互。
 * 
 * 主要角色：
 * 1. Mediator（中介者接口）：定义了同事对象之间通信的方法。
 * 2. ConcreteMediator（具体中介者）：实现中介者接口，协调各个同事对象的交互。
 * 3. Colleague（同事接口）：定义了与中介者通信的接口。
 * 4. ConcreteColleague（具体同事）：实现同事接口，通过中介者与其他同事对象通信。
 * 
 * 优点：
 * - 减少了对象之间的耦合，使得系统更容易维护和扩展。
 * - 将对象之间的交互集中到一个地方，便于管理和修改。
 * - 简化了对象之间的通信，避免了复杂的多对多关系。
 * 
 * 缺点：
 * - 中介者可能会变得复杂，承担太多责任。
 * - 当同事对象过多时，中介者的实现可能会变得非常复杂。
 * 
 * 适用场景：
 * - 当系统中的对象之间存在复杂的多对多关系时。
 * - 当需要集中管理对象之间的交互时。
 * - 当希望减少对象之间的耦合，提高系统的可维护性和可扩展性时。
 */

// 前向声明
class Mediator;

/**
 * @brief 同事接口（Colleague）
 * 定义了与中介者通信的接口
 */
class Colleague {
protected:
    std::shared_ptr<Mediator> mediator_; // 中介者引用
    std::string name_;                   // 同事名称

public:
    /**
     * @brief 构造函数
     * @param mediator 中介者对象
     * @param name 同事名称
     */
    Colleague(std::shared_ptr<Mediator> mediator, std::string_view name)
        : mediator_(std::move(mediator)), name_(name) {}

    /**
     * @brief 获取同事名称
     * @return 同事名称
     */
    [[nodiscard]] const std::string& getName() const noexcept {
        return name_;
    }

    /**
     * @brief 发送消息
     * @param message 消息内容
     */
    virtual void sendMessage(std::string_view message) = 0;

    /**
     * @brief 接收消息
     * @param message 消息内容
     */
    virtual void receiveMessage(std::string_view message) = 0;

    /**
     * @brief 虚析构函数
     */
    virtual ~Colleague() = default;
};

/**
 * @brief 中介者接口（Mediator）
 * 定义了同事对象之间通信的方法
 */
class Mediator {
public:
    /**
     * @brief 注册同事对象
     * @param colleague 同事对象
     */
    virtual void registerColleague(std::shared_ptr<Colleague> colleague) = 0;

    /**
     * @brief 发送消息
     * @param message 消息内容
     * @param sender 发送者
     */
    virtual void sendMessage(std::string_view message, const Colleague* sender) = 0;

    /**
     * @brief 虚析构函数
     */
    virtual ~Mediator() = default;
};

/**
 * @brief 具体同事类（ConcreteColleague）
 * 实现同事接口，通过中介者与其他同事对象通信
 */
class User : public Colleague {
public:
    /**
     * @brief 构造函数
     * @param mediator 中介者对象
     * @param name 用户名称
     */
    User(std::shared_ptr<Mediator> mediator, std::string_view name)
        : Colleague(std::move(mediator), name) {}

    /**
     * @brief 发送消息
     * @param message 消息内容
     */
    void sendMessage(std::string_view message) override {
        std::cout << name_ << " 发送消息: " << message << "\n";
        mediator_->sendMessage(message, this);
    }

    /**
     * @brief 接收消息
     * @param message 消息内容
     */
    void receiveMessage(std::string_view message) override {
        std::cout << name_ << " 接收消息: " << message << "\n";
    }
};

/**
 * @brief 具体中介者类（ConcreteMediator）
 * 实现中介者接口，协调各个同事对象的交互
 */
class ChatRoom : public Mediator {
private:
    std::vector<std::shared_ptr<Colleague>> colleagues_; // 同事列表

public:
    /**
     * @brief 注册同事对象
     * @param colleague 同事对象
     */
    void registerColleague(std::shared_ptr<Colleague> colleague) override {
        colleagues_.push_back(std::move(colleague));
    }

    /**
     * @brief 发送消息
     * @param message 消息内容
     * @param sender 发送者
     */
    void sendMessage(std::string_view message, const Colleague* sender) override {
        // 将消息转发给除发送者之外的所有同事
        for (const auto& colleague : colleagues_) {
            if (colleague.get() != sender) {
                colleague->receiveMessage(message);
            }
        }
    }
};

/**
 * @brief 主函数
 * 演示中介者模式的使用
 */
int main() {
    // 设置控制台为UTF-8编码
    setupConsole();

    std::cout << "中介者模式演示 - 聊天室系统\n";
    std::cout << "================================\n\n";

    // 创建中介者（聊天室）
    auto chatRoom = std::make_shared<ChatRoom>();

    // 创建同事（用户）
    auto alice = std::make_shared<User>(chatRoom, "Alice");
    auto bob = std::make_shared<User>(chatRoom, "Bob");
    auto charlie = std::make_shared<User>(chatRoom, "Charlie");
    auto dave = std::make_shared<User>(chatRoom, "Dave");

    // 注册用户到聊天室
    chatRoom->registerColleague(alice);
    chatRoom->registerColleague(bob);
    chatRoom->registerColleague(charlie);
    chatRoom->registerColleague(dave);

    // 发送消息
    alice->sendMessage("大家好！我是Alice。");
    std::cout << "\n";

    bob->sendMessage("你好Alice！我是Bob。");
    std::cout << "\n";

    charlie->sendMessage("大家好！我是Charlie。");
    std::cout << "\n";

    dave->sendMessage("很高兴认识大家！");
    std::cout << "\n";

    // 单独回复
    alice->sendMessage("Dave，你好！很高兴认识你。");
    std::cout << "\n";

    std::cout << "中介者模式演示结束\n";
    return 0;
}