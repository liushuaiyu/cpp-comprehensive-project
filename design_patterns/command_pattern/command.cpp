// ==========================================================================
// 设计模式：命令模式（Command Pattern）
// 语言：C++20
// 环境：VS Code + MinGW
// 作者：TraeAI
// 日期：2025-12-21
//
// 【模式讲解】
// 命令模式是一种行为型设计模式，它将请求封装为一个对象，从而使您可以用不同的请求对客户端进行参数化，
// 将请求排队或记录请求日志，以及支持可撤销的操作。
//
// 核心角色：
// 1. 命令（Command）：声明执行操作的接口，通常包含execute()和undo()方法。
// 2. 具体命令（Concrete Command）：将一个接收者对象绑定于一个动作，调用接收者相应的操作，
//    以实现execute()和undo()方法。
// 3. 接收者（Receiver）：执行与请求相关的操作，是实际业务逻辑的处理者。
// 4. 调用者（Invoker）：要求命令执行请求，通常持有命令对象。
// 5. 客户端（Client）：创建具体命令对象并设置其接收者。
//
// 【设计原则体现】
// - 单一职责原则：每个命令类只负责一个请求的封装和执行。
// - 开闭原则：可以通过添加新的命令类来扩展功能，而无需修改现有代码。
// - 封装变化：将请求的发送者与接收者解耦，使两者可以独立变化。
//
// 【应用场景】
// - 需要将请求发送者与接收者解耦的场景。
// - 需要支持请求的排队、记录、撤销和重放功能的场景。
// - 需要支持事务操作的场景（通过命令的组合和撤销实现）。
// - 图形用户界面中的菜单命令、按钮点击等。
// ==========================================================================

#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <windows.h>  // 用于设置控制台编码

// 函数声明：设置控制台为UTF-8编码，解决中文乱码问题
void setupConsole();

// --------------------------------------------------------------------------
// 接收者（Receiver）：各种电子设备的抽象接口
// --------------------------------------------------------------------------
class Device {
public:
    virtual ~Device() = default;
    virtual void turnOn() = 0;
    virtual void turnOff() = 0;
    virtual std::string getName() const = 0;
};

// 具体接收者：电视
class TV : public Device {
public:
    void turnOn() override {
        std::cout << "电视已打开" << std::endl;
        isOn_ = true;
    }

    void turnOff() override {
        std::cout << "电视已关闭" << std::endl;
        isOn_ = false;
    }

    std::string getName() const override {
        return "电视";
    }

private:
    bool isOn_ = false;
};

// 具体接收者：音响
class Stereo : public Device {
public:
    void turnOn() override {
        std::cout << "音响已打开" << std::endl;
        isOn_ = true;
    }

    void turnOff() override {
        std::cout << "音响已关闭" << std::endl;
        isOn_ = false;
    }

    std::string getName() const override {
        return "音响";
    }

private:
    bool isOn_ = false;
};

// 具体接收者：空调
class AirConditioner : public Device {
public:
    void turnOn() override {
        std::cout << "空调已打开" << std::endl;
        isOn_ = true;
    }

    void turnOff() override {
        std::cout << "空调已关闭" << std::endl;
        isOn_ = false;
    }

    std::string getName() const override {
        return "空调";
    }

private:
    bool isOn_ = false;
};

// --------------------------------------------------------------------------
// 命令（Command）：抽象命令接口
// --------------------------------------------------------------------------
class Command {
public:
    virtual ~Command() = default;
    virtual void execute() = 0;
    virtual void undo() = 0;
    virtual std::string getDescription() const = 0;
};

// --------------------------------------------------------------------------
// 具体命令（Concrete Command）
// --------------------------------------------------------------------------

// 打开设备命令
class TurnOnCommand : public Command {
public:
    explicit TurnOnCommand(std::shared_ptr<Device> device)
        : device_(std::move(device)) {}

    void execute() override {
        device_->turnOn();
    }

    void undo() override {
        device_->turnOff();
    }

    std::string getDescription() const override {
        return "打开" + device_->getName();
    }

private:
    std::shared_ptr<Device> device_;
};

// 关闭设备命令
class TurnOffCommand : public Command {
public:
    explicit TurnOffCommand(std::shared_ptr<Device> device)
        : device_(std::move(device)) {}

    void execute() override {
        device_->turnOff();
    }

    void undo() override {
        device_->turnOn();
    }

    std::string getDescription() const override {
        return "关闭" + device_->getName();
    }

private:
    std::shared_ptr<Device> device_;
};

// --------------------------------------------------------------------------
// 调用者（Invoker）：遥控器
// --------------------------------------------------------------------------
class RemoteControl {
public:
    // 设置命令到指定插槽
    void setCommand(int slot, std::shared_ptr<Command> command) {
        if (slot >= 0 && slot < MAX_SLOTS) {
            slots_[slot] = std::move(command);
        }
    }

    // 按下执行按钮
    void pressExecuteButton(int slot) {
        if (slot >= 0 && slot < MAX_SLOTS && slots_[slot]) {
            std::cout << "按下执行按钮，执行：" << slots_[slot]->getDescription() << std::endl;
            slots_[slot]->execute();
            // 记录命令以便撤销
            lastCommand_ = slots_[slot];
        }
    }

    // 按下撤销按钮
    void pressUndoButton() {
        if (lastCommand_) {
            std::cout << "按下撤销按钮，撤销：" << lastCommand_->getDescription() << std::endl;
            lastCommand_->undo();
            lastCommand_.reset();
        }
    }

private:
    static constexpr int MAX_SLOTS = 5;  // 遥控器的按钮数量
    std::shared_ptr<Command> slots_[MAX_SLOTS]{};  // 命令插槽
    std::shared_ptr<Command> lastCommand_;  // 记录最后执行的命令，用于撤销
};

// --------------------------------------------------------------------------
// 客户端（Client）：主函数
// --------------------------------------------------------------------------
int main() {
    // 设置控制台为UTF-8编码，解决中文乱码问题
    setupConsole();

    std::cout << "=== 命令模式演示 ===\n" << std::endl;

    // 创建接收者（设备）
    auto tv = std::make_shared<TV>();
    auto stereo = std::make_shared<Stereo>();
    auto ac = std::make_shared<AirConditioner>();

    // 创建命令
    auto turnOnTV = std::make_shared<TurnOnCommand>(tv);
    auto turnOffTV = std::make_shared<TurnOffCommand>(tv);
    auto turnOnStereo = std::make_shared<TurnOnCommand>(stereo);
    auto turnOffStereo = std::make_shared<TurnOffCommand>(stereo);
    auto turnOnAC = std::make_shared<TurnOnCommand>(ac);

    // 创建调用者（遥控器）
    RemoteControl remote;

    // 设置命令到遥控器的不同插槽
    remote.setCommand(0, turnOnTV);
    remote.setCommand(1, turnOffTV);
    remote.setCommand(2, turnOnStereo);
    remote.setCommand(3, turnOffStereo);
    remote.setCommand(4, turnOnAC);

    // 执行命令
    remote.pressExecuteButton(0);  // 打开电视
    remote.pressExecuteButton(2);  // 打开音响
    remote.pressExecuteButton(4);  // 打开空调
    std::cout << "\n";

    // 执行撤销操作
    remote.pressUndoButton();  // 撤销打开空调
    std::cout << "\n";

    // 继续执行其他命令
    remote.pressExecuteButton(1);  // 关闭电视
    remote.pressExecuteButton(3);  // 关闭音响

    std::cout << "\n=== 演示结束 ===" << std::endl;

    return 0;
}

// 设置控制台为UTF-8编码
void setupConsole() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
}
