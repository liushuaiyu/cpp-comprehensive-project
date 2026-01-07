#include <iostream>
#include <vector>
#include <string>
#include <memory>
#include <string_view>
#include <algorithm>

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
 * @brief 观察者模式（Observer Pattern）
 * 
 * 观察者模式是一种行为设计模式，它定义了对象之间的一对多依赖关系，当一个对象的状态发生变化时，
 * 所有依赖于它的对象都会自动得到通知并更新。这种模式也被称为发布-订阅（Publish-Subscribe）模式。
 * 
 * 主要角色：
 * 1. Subject（主题/被观察者）：维护一组观察者对象，提供添加、删除和通知观察者的方法。
 * 2. Observer（观察者）：定义了一个更新接口，当主题状态变化时，观察者会被通知并更新。
 * 3. ConcreteSubject（具体主题）：实现主题接口，维护状态，当状态变化时通知观察者。
 * 4. ConcreteObserver（具体观察者）：实现观察者接口，存储与主题相关的状态，当收到通知时更新自身状态。
 * 
 * 优点：
 * - 实现了对象之间的松散耦合，主题和观察者之间不直接依赖。
 * - 支持广播通信，主题的状态变化可以通知所有观察者。
 * - 符合开闭原则，新增观察者不需要修改主题代码。
 * 
 * 缺点：
 * - 如果观察者数量过多，通知可能会花费较多时间。
 * - 观察者和主题之间可能存在循环依赖，导致系统崩溃。
 * - 观察者无法知道主题状态变化的具体细节，只能知道状态已经变化。
 * 
 * 适用场景：
 * - 当一个对象的改变需要同时改变其他对象时。
 * - 当一个对象必须通知其他对象，而又不希望这些对象与它紧密耦合时。
 * - 当需要实现广播通信时。
 */

/**
 * @brief 观察者接口（Observer）
 * 定义了更新方法，当主题状态变化时会被调用
 */
class Observer {
public:
    /**
     * @brief 更新方法
     * @param news 最新的新闻内容
     */
    virtual void update(std::string_view news) = 0;
    
    /**
     * @brief 获取观察者名称
     * @return 观察者名称
     */
    [[nodiscard]] virtual std::string getName() const = 0;
    
    /**
     * @brief 虚析构函数
     */
    virtual ~Observer() = default;
};

/**
 * @brief 主题接口（Subject）
 * 定义了管理观察者的方法
 */
class Subject {
public:
    /**
     * @brief 注册观察者
     * @param observer 要注册的观察者
     */
    virtual void registerObserver(std::shared_ptr<Observer> observer) = 0;
    
    /**
     * @brief 移除观察者
     * @param observer 要移除的观察者
     */
    virtual void removeObserver(std::shared_ptr<Observer> observer) = 0;
    
    /**
     * @brief 通知所有观察者
     */
    virtual void notifyObservers() = 0;
    
    /**
     * @brief 虚析构函数
     */
    virtual ~Subject() = default;
};

/**
 * @brief 具体主题类（ConcreteSubject）
 * 实现新闻发布功能
 */
class NewsAgency : public Subject {
private:
    std::vector<std::shared_ptr<Observer>> observers_;  // 观察者列表
    std::string latestNews_;  // 最新新闻
    
public:
    /**
     * @brief 注册观察者
     * @param observer 要注册的观察者
     */
    void registerObserver(std::shared_ptr<Observer> observer) override {
        observers_.push_back(std::move(observer));
    }
    
    /**
     * @brief 移除观察者
     * @param observer 要移除的观察者
     */
    void removeObserver(std::shared_ptr<Observer> observer) override {
        auto it = std::remove_if(observers_.begin(), observers_.end(), 
            [&observer](const std::shared_ptr<Observer>& o) {
                return o->getName() == observer->getName();
            });
        
        if (it != observers_.end()) {
            observers_.erase(it, observers_.end());
        }
    }
    
    /**
     * @brief 通知所有观察者
     */
    void notifyObservers() override {
        for (const auto& observer : observers_) {
            observer->update(latestNews_);
        }
    }
    
    /**
     * @brief 发布新闻
     * @param news 新闻内容
     */
    void publishNews(std::string_view news) {
        latestNews_ = news;
        std::cout << "新闻 agency 发布新闻: " << latestNews_ << std::endl;
        notifyObservers();  // 通知所有观察者
    }
};

/**
 * @brief 具体观察者类（ConcreteObserver）
 * 实现新闻订阅者功能
 */
class NewsSubscriber : public Observer {
private:
    std::string name_;  // 订阅者名称
    std::string latestNews_;  // 收到的最新新闻
    
public:
    /**
     * @brief 构造函数
     * @param name 订阅者名称
     */
    explicit NewsSubscriber(std::string name) : name_(std::move(name)) {}
    
    /**
     * @brief 更新方法
     * @param news 最新的新闻内容
     */
    void update(std::string_view news) override {
        latestNews_ = news;
        std::cout << name_ << " 收到新闻: " << latestNews_ << std::endl;
    }
    
    /**
     * @brief 获取观察者名称
     * @return 观察者名称
     */
    [[nodiscard]] std::string getName() const override {
        return name_;
    }
    
    /**
     * @brief 获取最新新闻
     * @return 最新新闻
     */
    [[nodiscard]] std::string getLatestNews() const {
        return latestNews_;
    }
};

/**
 * @brief 主函数
 * 演示观察者模式的使用
 */
int main() {
    // 设置控制台为UTF-8编码
    setupConsole();
    
    std::cout << "观察者模式演示 - 新闻订阅系统\n";
    std::cout << "======================================\n\n";
    
    // 创建主题（新闻 agency）
    auto newsAgency = std::make_shared<NewsAgency>();
    
    // 创建观察者（新闻订阅者）
    auto subscriber1 = std::make_shared<NewsSubscriber>("张三");
    auto subscriber2 = std::make_shared<NewsSubscriber>("李四");
    auto subscriber3 = std::make_shared<NewsSubscriber>("王五");
    
    // 注册观察者
    newsAgency->registerObserver(subscriber1);
    newsAgency->registerObserver(subscriber2);
    newsAgency->registerObserver(subscriber3);
    
    // 发布新闻
    newsAgency->publishNews("今天天气晴朗，适合户外活动！");
    std::cout << "\n";
    
    newsAgency->publishNews("最新科技：人工智能取得重大突破！");
    std::cout << "\n";
    
    // 移除一个观察者
    std::cout << "=== 李四取消订阅新闻 ===\n";
    newsAgency->removeObserver(subscriber2);
    std::cout << "\n";
    
    // 再次发布新闻
    newsAgency->publishNews("紧急通知：明天将有强降雨，请做好防范！");
    std::cout << "\n";
    
    // 注册新的观察者
    auto subscriber4 = std::make_shared<NewsSubscriber>("赵六");
    newsAgency->registerObserver(subscriber4);
    std::cout << "\n";
    
    // 再次发布新闻
    newsAgency->publishNews("体育新闻：中国队在国际比赛中获得金牌！");
    std::cout << "\n";
    
    std::cout << "观察者模式演示结束\n";
    return 0;
}