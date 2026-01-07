/*
 * 装饰器模式（Decorator Pattern）
 * 
 * 定义：
 * 装饰器模式是一种结构型设计模式，它允许向一个现有的对象添加新的功能，
 * 同时又不改变其结构。这种模式创建了一个装饰类，用来包装原有的类，
 * 并在保持类方法签名完整性的前提下，提供了额外的功能。
 * 
 * 核心角色：
 * 1. 组件（Component）：定义对象的接口，可以给这些对象动态地添加职责
 * 2. 具体组件（ConcreteComponent）：实现组件接口的具体对象，是被装饰的对象
 * 3. 装饰器（Decorator）：持有一个组件对象的引用，并定义了与组件接口一致的接口
 * 4. 具体装饰器（ConcreteDecorator）：具体的装饰器，向组件添加新的职责
 * 
 * 优点：
 * - 比继承更灵活：通过组合而非继承来扩展对象的功能
 * - 可以动态地添加或删除功能
 * - 可以组合多个装饰器，实现复杂的功能组合
 * - 遵循开闭原则：不修改原有代码即可扩展功能
 * 
 * 缺点：
 * - 可能会导致设计中出现许多小对象
 * - 装饰器的组合可能会导致代码复杂度增加
 * 
 * 应用场景：
 * - 当需要动态地给一个对象添加功能，且这些功能可以动态地被撤销时
 * - 当不能采用继承的方式对系统进行扩展或者采用继承不利于系统扩展和维护时
 * - 当需要为一批兄弟类添加功能时
 * 
 * 典型例子：
 * - Java I/O流：如BufferedInputStream、DataInputStream等
 * - GUI组件：如JButton的各种装饰
 * - 咖啡店的订单系统：咖啡可以添加各种调料
 * 
 * C++20 特性应用：
 * - 智能指针：使用 std::unique_ptr 管理对象生命周期
 * - 移动语义：提高性能
 * - 现代 C++ 语法：使用 override、default 等关键字
 * - UTF-8 控制台配置：解决中文输出乱码问题
 */

#include <iostream>
#include <memory>
#include <string>
#include <windows.h>

// 设置控制台输出为UTF-8编码
void setupConsole() {
    SetConsoleOutputCP(CP_UTF8);
}

// 组件（Component）：咖啡接口
class Coffee {
public:
    virtual ~Coffee() = default;
    
    // 获取咖啡描述
    virtual std::string getDescription() const = 0;
    
    // 获取咖啡价格
    virtual double getPrice() const = 0;
};

// 具体组件（ConcreteComponent）：基础咖啡
class BasicCoffee : public Coffee {
public:
    std::string getDescription() const override {
        return "基础咖啡";
    }
    
    double getPrice() const override {
        return 15.0;
    }
};

// 装饰器（Decorator）：咖啡装饰器抽象类
class CoffeeDecorator : public Coffee {
protected:
    std::unique_ptr<Coffee> coffee; // 持有咖啡对象的引用
    
public:
    explicit CoffeeDecorator(std::unique_ptr<Coffee> coffee) 
        : coffee(std::move(coffee)) {}
};

// 具体装饰器（ConcreteDecorator）：牛奶装饰器
class MilkDecorator : public CoffeeDecorator {
public:
    using CoffeeDecorator::CoffeeDecorator;
    
    std::string getDescription() const override {
        return coffee->getDescription() + ", 牛奶";
    }
    
    double getPrice() const override {
        return coffee->getPrice() + 2.0;
    }
};

// 具体装饰器（ConcreteDecorator）：糖装饰器
class SugarDecorator : public CoffeeDecorator {
public:
    using CoffeeDecorator::CoffeeDecorator;
    
    std::string getDescription() const override {
        return coffee->getDescription() + ", 糖";
    }
    
    double getPrice() const override {
        return coffee->getPrice() + 1.0;
    }
};

// 具体装饰器（ConcreteDecorator）：巧克力装饰器
class ChocolateDecorator : public CoffeeDecorator {
public:
    using CoffeeDecorator::CoffeeDecorator;
    
    std::string getDescription() const override {
        return coffee->getDescription() + ", 巧克力";
    }
    
    double getPrice() const override {
        return coffee->getPrice() + 3.0;
    }
};

// 具体装饰器（ConcreteDecorator）：奶泡装饰器
class FoamDecorator : public CoffeeDecorator {
public:
    using CoffeeDecorator::CoffeeDecorator;
    
    std::string getDescription() const override {
        return coffee->getDescription() + ", 奶泡";
    }
    
    double getPrice() const override {
        return coffee->getPrice() + 1.5;
    }
};

// 客户端代码
int main() {
    // 设置控制台输出为UTF-8编码
    setupConsole();
    
    std::cout << "=== 装饰器模式演示（C++20）===\n" << std::endl;
    
    // 创建基础咖啡
    std::cout << "--- 基础咖啡 ---" << std::endl;
    auto basicCoffee = std::make_unique<BasicCoffee>();
    std::cout << "描述: " << basicCoffee->getDescription() << std::endl;
    std::cout << "价格: " << basicCoffee->getPrice() << "元" << std::endl;
    
    // 装饰咖啡：添加牛奶
    std::cout << "\n--- 添加牛奶 ---" << std::endl;
    auto milkCoffee = std::make_unique<MilkDecorator>(std::move(basicCoffee));
    std::cout << "描述: " << milkCoffee->getDescription() << std::endl;
    std::cout << "价格: " << milkCoffee->getPrice() << "元" << std::endl;
    
    // 继续装饰：添加糖
    std::cout << "\n--- 添加糖 ---" << std::endl;
    auto milkSugarCoffee = std::make_unique<SugarDecorator>(std::move(milkCoffee));
    std::cout << "描述: " << milkSugarCoffee->getDescription() << std::endl;
    std::cout << "价格: " << milkSugarCoffee->getPrice() << "元" << std::endl;
    
    // 创建另一种组合：基础咖啡 + 巧克力 + 奶泡
    std::cout << "\n--- 巧克力奶泡咖啡 ---" << std::endl;
    auto chocolateFoamCoffee = std::make_unique<FoamDecorator>(
        std::make_unique<ChocolateDecorator>(
            std::make_unique<BasicCoffee>()
        )
    );
    std::cout << "描述: " << chocolateFoamCoffee->getDescription() << std::endl;
    std::cout << "价格: " << chocolateFoamCoffee->getPrice() << "元" << std::endl;
    
    // 创建更复杂的组合：基础咖啡 + 牛奶 + 糖 + 巧克力 + 奶泡
    std::cout << "\n--- 超级豪华咖啡 ---" << std::endl;
    auto superLuxuryCoffee = std::make_unique<FoamDecorator>(
        std::make_unique<ChocolateDecorator>(
            std::make_unique<SugarDecorator>(
                std::make_unique<MilkDecorator>(
                    std::make_unique<BasicCoffee>()
                )
            )
        )
    );
    std::cout << "描述: " << superLuxuryCoffee->getDescription() << std::endl;
    std::cout << "价格: " << superLuxuryCoffee->getPrice() << "元" << std::endl;
    
    std::cout << "\n=== 演示完成 ===" << std::endl;
    
    return 0;
}