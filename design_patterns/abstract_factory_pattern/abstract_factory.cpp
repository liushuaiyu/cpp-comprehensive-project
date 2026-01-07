/*
 * 抽象工厂模式（Abstract Factory Pattern）
 * 
 * 定义：
 * 抽象工厂模式是一种创建型设计模式，它提供了一个接口，用于创建相关或依赖对象的家族，
 * 而无需指定它们具体的类。抽象工厂模式是工厂方法模式的延伸，它处理的是对象家族的创建。
 * 
 * 核心角色：
 * 1. 抽象工厂（Abstract Factory）：声明创建一系列相关或相互依赖对象的接口
 * 2. 具体工厂（Concrete Factory）：实现抽象工厂的接口，负责创建具体产品对象
 * 3. 抽象产品（Abstract Product）：为每种产品声明接口
 * 4. 具体产品（Concrete Product）：实现抽象产品接口的具体类，由具体工厂创建
 * 5. 客户端（Client）：只使用抽象工厂和抽象产品提供的接口，不直接使用具体类
 * 
 * 优点：
 * - 封装了产品的创建过程，客户端不需要知道具体产品的创建细节
 * - 保证产品家族的一致性：同一工厂创建的产品可以相互配合使用
 * - 符合开闭原则：添加新的产品家族时，无需修改现有代码
 * - 符合单一职责原则：每个具体工厂只负责创建特定家族的产品
 * 
 * 与工厂方法模式的区别：
 * - 工厂方法模式处理单一产品的创建，抽象工厂模式处理产品家族的创建
 * - 工厂方法模式使用继承，抽象工厂模式使用组合
 * - 工厂方法模式一个工厂创建一种产品，抽象工厂模式一个工厂创建多种相关产品
 * 
 * 应用场景：
 * - 当需要创建的对象是一系列相互关联或相互依赖的产品家族时
 * - 当系统需要独立于产品的创建、组合和表示时
 * - 当系统中有多个产品系列，而每次只使用其中某一系列产品时
 * - 当需要提供一个产品类库，而只想显示它们的接口而不是实现时
 * 
 * C++20 特性应用：
 * - 智能指针：使用 std::unique_ptr 管理对象生命周期
 * - 协变返回类型：允许子类工厂方法返回更具体的产品类型
 * - 结构化绑定：简化变量赋值
 * - 现代 C++ 语法：使用 override、default 等关键字
 */

#include <iostream>
#include <memory>
#include <string>
#include <vector>
#include <windows.h>

// 设置控制台输出为UTF-8编码
void setupConsole() {
    SetConsoleOutputCP(CP_UTF8);
}

// 抽象产品 1：按钮
class Button {
public:
    virtual ~Button() = default;
    
    // 按钮的绘制方法
    virtual void paint() const = 0;
    
    // 获取按钮类型
    virtual std::string getType() const = 0;
};

// 具体产品 1A：Windows 按钮
class WindowsButton : public Button {
public:
    void paint() const override {
        std::cout << "绘制 Windows 风格按钮" << std::endl;
    }
    
    std::string getType() const override {
        return "Windows 按钮";
    }
};

// 具体产品 1B：Mac 按钮
class MacButton : public Button {
public:
    void paint() const override {
        std::cout << "绘制 Mac 风格按钮" << std::endl;
    }
    
    std::string getType() const override {
        return "Mac 按钮";
    }
};

// 抽象产品 2：复选框
class Checkbox {
public:
    virtual ~Checkbox() = default;
    
    // 复选框的绘制方法
    virtual void paint() const = 0;
    
    // 获取复选框类型
    virtual std::string getType() const = 0;
    
    // 设置选中状态
    virtual void setChecked(bool checked) = 0;
    
    // 获取选中状态
    virtual bool isChecked() const = 0;
};

// 具体产品 2A：Windows 复选框
class WindowsCheckbox : public Checkbox {
private:
    bool checked = false;
    
public:
    void paint() const override {
        std::cout << "绘制 Windows 风格复选框";
        if (checked) {
            std::cout << " [已选中]";
        }
        std::cout << std::endl;
    }
    
    std::string getType() const override {
        return "Windows 复选框";
    }
    
    void setChecked(bool checked) override {
        this->checked = checked;
    }
    
    bool isChecked() const override {
        return checked;
    }
};

// 具体产品 2B：Mac 复选框
class MacCheckbox : public Checkbox {
private:
    bool checked = false;
    
public:
    void paint() const override {
        std::cout << "绘制 Mac 风格复选框";
        if (checked) {
            std::cout << " [已选中]";
        }
        std::cout << std::endl;
    }
    
    std::string getType() const override {
        return "Mac 复选框";
    }
    
    void setChecked(bool checked) override {
        this->checked = checked;
    }
    
    bool isChecked() const override {
        return checked;
    }
};

// 抽象工厂：GUI 工厂
class GUIFactory {
public:
    virtual ~GUIFactory() = default;
    
    // 创建按钮的工厂方法
    virtual std::unique_ptr<Button> createButton() const = 0;
    
    // 创建复选框的工厂方法
    virtual std::unique_ptr<Checkbox> createCheckbox() const = 0;
    
    // 获取工厂类型
    virtual std::string getFactoryType() const = 0;
};

// 具体工厂 A：Windows GUI 工厂
class WindowsFactory : public GUIFactory {
public:
    std::unique_ptr<Button> createButton() const override {
        return std::make_unique<WindowsButton>();
    }
    
    std::unique_ptr<Checkbox> createCheckbox() const override {
        return std::make_unique<WindowsCheckbox>();
    }
    
    std::string getFactoryType() const override {
        return "Windows GUI 工厂";
    }
};

// 具体工厂 B：Mac GUI 工厂
class MacFactory : public GUIFactory {
public:
    std::unique_ptr<Button> createButton() const override {
        return std::make_unique<MacButton>();
    }
    
    std::unique_ptr<Checkbox> createCheckbox() const override {
        return std::make_unique<MacCheckbox>();
    }
    
    std::string getFactoryType() const override {
        return "Mac GUI 工厂";
    }
};

// 客户端代码：使用 GUI 工厂创建和使用界面组件
void clientCode(const GUIFactory& factory) {
    std::cout << "\n=== 使用工厂：" << factory.getFactoryType() << " ===" << std::endl;
    
    // 创建按钮
    auto button = factory.createButton();
    std::cout << "创建了：" << button->getType() << std::endl;
    button->paint();
    
    // 创建复选框
    auto checkbox = factory.createCheckbox();
    std::cout << "创建了：" << checkbox->getType() << std::endl;
    checkbox->paint();
    
    // 使用复选框
    checkbox->setChecked(true);
    checkbox->paint();
    std::cout << "复选框当前状态：" << (checkbox->isChecked() ? "已选中" : "未选中") << std::endl;
}

// 扩展：添加新的产品家族（Linux）

// 具体产品 1C：Linux 按钮
class LinuxButton : public Button {
public:
    void paint() const override {
        std::cout << "绘制 Linux 风格按钮" << std::endl;
    }
    
    std::string getType() const override {
        return "Linux 按钮";
    }
};

// 具体产品 2C：Linux 复选框
class LinuxCheckbox : public Checkbox {
private:
    bool checked = false;
    
public:
    void paint() const override {
        std::cout << "绘制 Linux 风格复选框";
        if (checked) {
            std::cout << " [已选中]";
        }
        std::cout << std::endl;
    }
    
    std::string getType() const override {
        return "Linux 复选框";
    }
    
    void setChecked(bool checked) override {
        this->checked = checked;
    }
    
    bool isChecked() const override {
        return checked;
    }
};

// 具体工厂 C：Linux GUI 工厂
class LinuxFactory : public GUIFactory {
public:
    std::unique_ptr<Button> createButton() const override {
        return std::make_unique<LinuxButton>();
    }
    
    std::unique_ptr<Checkbox> createCheckbox() const override {
        return std::make_unique<LinuxCheckbox>();
    }
    
    std::string getFactoryType() const override {
        return "Linux GUI 工厂";
    }
};

int main() {
    // 设置控制台输出为UTF-8编码
    setupConsole();
    
    std::cout << "=== 抽象工厂模式演示（C++20）===" << std::endl;
    
    // 创建不同的 GUI 工厂
    WindowsFactory windowsFactory;
    MacFactory macFactory;
    LinuxFactory linuxFactory;
    
    // 客户端使用不同的工厂创建 GUI 组件
    clientCode(windowsFactory);
    clientCode(macFactory);
    clientCode(linuxFactory);
    
    // 演示动态切换工厂
    std::cout << "\n=== 动态切换工厂 ===" << std::endl;
    
    // 使用智能指针管理工厂
    std::unique_ptr<GUIFactory> dynamicFactory = std::make_unique<WindowsFactory>();
    clientCode(*dynamicFactory);
    
    dynamicFactory = std::make_unique<LinuxFactory>();
    clientCode(*dynamicFactory);
    
    dynamicFactory = std::make_unique<MacFactory>();
    clientCode(*dynamicFactory);
    
    std::cout << "\n=== 演示完成 ===" << std::endl;
    
    return 0;
}