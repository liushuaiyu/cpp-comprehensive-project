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
 * @brief 状态模式（State Pattern）
 * 
 * 状态模式是一种行为设计模式，它允许对象在内部状态改变时改变它的行为。
 * 对象看起来好像修改了它的类。状态模式主要解决的是当控制一个对象状态的条件表达式过于复杂时的情况。
 * 通过将状态的判断逻辑转移到表示不同状态的一系列类中，可以把复杂的判断逻辑简化。
 * 
 * 主要角色：
 * 1. Context（上下文）：维护一个指向当前状态对象的引用，并且允许状态的切换。
 * 2. State（状态接口）：定义了一个接口，用于封装与上下文的一个特定状态相关的行为。
 * 3. ConcreteState（具体状态）：实现了状态接口，对应上下文的一个具体状态，
 *    并实现了该状态下的具体行为和状态转换逻辑。
 * 
 * 优点：
 * - 将状态的判断逻辑分散到各个状态类中，符合单一职责原则。
 * - 避免了使用大量的条件语句来控制状态转换。
 * - 提高了代码的可维护性和可扩展性，新增状态只需添加新的状态类。
 * - 状态转换更加清晰，每个状态类只负责自己的转换逻辑。
 * 
 * 缺点：
 * - 可能会增加类的数量，每个状态都需要一个对应的类。
 * - 状态类之间可能会相互依赖，增加系统的复杂度。
 * 
 * 适用场景：
 * - 当一个对象的行为取决于它的状态，并且它必须在运行时根据状态改变它的行为时。
 * - 当一个操作中含有庞大的多分支条件语句，并且这些分支依赖于该对象的状态时。
 */

// 前向声明
class TrafficLightContext;

/**
 * @brief 状态接口（State）
 * 定义了交通信号灯状态的接口
 */
class TrafficLightState {
public:
    /**
     * @brief 处理当前状态
     * @param context 上下文对象
     */
    virtual void handle(TrafficLightContext& context) = 0;
    
    /**
     * @brief 获取状态名称
     * @return 状态名称
     */
    [[nodiscard]] virtual std::string getStateName() const = 0;
    
    /**
     * @brief 虚析构函数
     */
    virtual ~TrafficLightState() = default;
};

/**
 * @brief 上下文类（Context）
 * 维护交通信号灯的当前状态
 */
class TrafficLightContext {
private:
    std::shared_ptr<TrafficLightState> currentState_;  // 当前状态
    int cycleCount_;  // 循环计数
    
public:
    /**
     * @brief 构造函数
     * @param initialState 初始状态
     */
    explicit TrafficLightContext(std::shared_ptr<TrafficLightState> initialState)
        : currentState_(std::move(initialState)), cycleCount_(0) {}
    
    /**
     * @brief 设置当前状态
     * @param state 新的状态
     */
    void setState(std::shared_ptr<TrafficLightState> state) {
        currentState_ = std::move(state);
    }
    
    /**
     * @brief 获取当前状态
     * @return 当前状态
     */
    [[nodiscard]] const std::shared_ptr<TrafficLightState>& getState() const {
        return currentState_;
    }
    
    /**
     * @brief 运行当前状态的处理逻辑
     */
    void request() {
        currentState_->handle(*this);
        cycleCount_++;
    }
    
    /**
     * @brief 获取循环计数
     * @return 循环计数
     */
    [[nodiscard]] int getCycleCount() const {
        return cycleCount_;
    }
};

/**
 * @brief 绿灯状态（ConcreteState）
 */
class GreenState : public TrafficLightState {
public:
    /**
     * @brief 处理绿灯状态
     * @param context 上下文对象
     */
    void handle(TrafficLightContext& context) override;
    
    /**
     * @brief 获取状态名称
     * @return 状态名称
     */
    [[nodiscard]] std::string getStateName() const override {
        return "绿灯";
    }
};

/**
 * @brief 黄灯状态（ConcreteState）
 */
class YellowState : public TrafficLightState {
public:
    /**
     * @brief 处理黄灯状态
     * @param context 上下文对象
     */
    void handle(TrafficLightContext& context) override;
    
    /**
     * @brief 获取状态名称
     * @return 状态名称
     */
    [[nodiscard]] std::string getStateName() const override {
        return "黄灯";
    }
};

/**
 * @brief 红灯状态（ConcreteState）
 */
class RedState : public TrafficLightState {
public:
    /**
     * @brief 处理红灯状态
     * @param context 上下文对象
     */
    void handle(TrafficLightContext& context) override;
    
    /**
     * @brief 获取状态名称
     * @return 状态名称
     */
    [[nodiscard]] std::string getStateName() const override {
        return "红灯";
    }
};

// 实现各个状态类的handle方法
void RedState::handle(TrafficLightContext& context) {
    std::cout << "\n[红灯] 停止！" << std::endl;
    std::cout << "红灯持续时间：30秒" << std::endl;
    
    // 模拟红灯持续时间
    std::cout << "...3秒后切换状态..." << std::endl;
    
    // 切换到绿灯状态
    context.setState(std::make_shared<GreenState>());
}

void GreenState::handle(TrafficLightContext& context) {
    std::cout << "\n[绿灯] 通行！" << std::endl;
    std::cout << "绿灯持续时间：45秒" << std::endl;
    
    // 模拟绿灯持续时间
    std::cout << "...3秒后切换状态..." << std::endl;
    
    // 切换到黄灯状态
    context.setState(std::make_shared<YellowState>());
}

void YellowState::handle(TrafficLightContext& context) {
    std::cout << "\n[黄灯] 注意！即将变灯" << std::endl;
    std::cout << "黄灯持续时间：3秒" << std::endl;
    
    // 模拟黄灯持续时间
    std::cout << "...1秒后切换状态..." << std::endl;
    
    // 切换到红灯状态
    context.setState(std::make_shared<RedState>());
}

/**
 * @brief 主函数
 * 演示状态模式的使用
 */
int main() {
    // 设置控制台为UTF-8编码
    setupConsole();
    
    std::cout << "状态模式演示 - 交通信号灯系统\n";
    std::cout << "====================================\n\n";
    
    // 创建初始状态（红灯）
    auto redState = std::make_shared<RedState>();
    
    // 创建上下文（交通信号灯）
    TrafficLightContext trafficLight(redState);
    
    // 运行交通信号灯系统，模拟几个完整的循环
    std::cout << "交通信号灯开始工作...\n";
    std::cout << "初始状态：" << trafficLight.getState()->getStateName() << std::endl;
    
    // 模拟10个状态转换
    for (int i = 0; i < 10; ++i) {
        std::cout << "\n--- 第" << (i + 1) << "次状态转换 ---" << std::endl;
        trafficLight.request();
    }
    
    std::cout << "\n交通信号灯系统工作结束，共完成" << trafficLight.getCycleCount() << "次状态转换\n";
    
    std::cout << "\n状态模式演示结束\n";
    return 0;
}