#include <iostream>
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
 * @brief 模板方法模式（Template Method Pattern）
 * 
 * 模板方法模式是一种行为设计模式，它定义了一个算法的骨架，而将一些步骤延迟到子类中。
 * 模板方法使得子类可以不改变一个算法的结构即可重定义该算法的某些特定步骤。
 * 
 * 主要角色：
 * 1. AbstractClass（抽象类）：定义了一个模板方法，这个方法包含了一个算法的骨架，
 *    由一系列的基本操作组成。同时，它还声明了这些基本操作的接口，
 *    这些接口可以是抽象的，也可以是具体的。
 * 2. ConcreteClass（具体类）：实现了抽象类中声明的抽象基本操作，
 *    以完成算法中与特定子类相关的步骤。
 * 
 * 钩子方法（Hook）：
 * 钩子是一种在抽象类中声明但默认不做任何事的方法。
 * 子类可以视情况决定是否重写钩子方法。
 * 钩子方法为子类提供了扩展点，同时不强制子类实现所有方法。
 * 
 * 优点：
 * - 封装了不变部分，扩展可变部分
 * - 提取了公共代码，便于维护
 * - 行为由父类控制，子类实现
 * - 符合开闭原则，新增具体实现只需继承抽象类
 * 
 * 缺点：
 * - 每一个不同的实现都需要一个子类，导致类的数量增加
 * - 父类中的抽象方法由子类实现，子类执行的结果会影响父类的结果，
 *   这在一定程度上增加了代码的阅读难度
 * 
 * 适用场景：
 * - 当需要完成在某个过程的各个步骤，但其个别步骤的实现可能不同时
 * - 当多个子类存在公共行为，可将其提取到父类中以避免代码重复时
 * - 当需要控制子类的扩展时，模板方法只在特定点调用钩子方法，
 *   这样就只允许在这些点进行扩展
 */

/**
 * @brief 饮料抽象类（AbstractClass）
 * 定义了制作饮料的模板方法和基本操作
 */
class Beverage {
public:
    /**
     * @brief 模板方法
     * 定义了制作饮料的算法骨架
     */
    void prepareRecipe() {
        boilWater();      // 煮水
        brew();           // 冲泡
        pourInCup();      // 倒入杯子
        
        // 钩子方法：如果顾客想要调料，则添加调料
        if (customerWantsCondiments()) {
            addCondiments();  // 添加调料
        }
        
        std::cout << "饮料制作完成！" << std::endl;
        std::cout << "------------------------" << std::endl;
    }
    
    /**
     * @brief 冲泡方法（抽象操作）
     * 由子类实现具体的冲泡方式
     */
    virtual void brew() = 0;
    
    /**
     * @brief 添加调料方法（抽象操作）
     * 由子类实现具体的添加调料方式
     */
    virtual void addCondiments() = 0;
    
    /**
     * @brief 获取饮料名称（抽象操作）
     * @return 饮料名称
     */
    [[nodiscard]] virtual std::string getBeverageName() const = 0;
    
    /**
     * @brief 虚析构函数
     */
    virtual ~Beverage() = default;
    
protected:
    /**
     * @brief 煮水方法（具体操作）
     * 所有饮料都使用相同的煮水方式
     */
    void boilWater() {
        std::cout << "煮水..." << std::endl;
    }
    
    /**
     * @brief 倒入杯子方法（具体操作）
     * 所有饮料都使用相同的倒入杯子方式
     */
    void pourInCup() {
        std::cout << "倒入杯子..." << std::endl;
    }
    
    /**
     * @brief 钩子方法：顾客是否想要调料
     * 默认返回true，可以被子类覆盖
     * @return 是否想要调料
     */
    [[nodiscard]] virtual bool customerWantsCondiments() const {
        return true;
    }
};

/**
 * @brief 咖啡类（ConcreteClass）
 * 实现了制作咖啡的具体步骤
 */
class Coffee : public Beverage {
public:
    /**
     * @brief 冲泡咖啡
     */
    void brew() override {
        std::cout << "用沸水冲泡咖啡粉..." << std::endl;
    }
    
    /**
     * @brief 添加咖啡调料
     */
    void addCondiments() override {
        std::cout << "添加糖和牛奶..." << std::endl;
    }
    
    /**
     * @brief 获取饮料名称
     * @return 饮料名称
     */
    [[nodiscard]] std::string getBeverageName() const override {
        return "咖啡";
    }
    
新建一个文件夹，写一个cpp程序，cpp20标准，演示设计模式的 模板方法模式 ，并在源码头部讲解这个模式，增加必要的中文注释    /**
     * @brief 钩子方法：顾客想要糖和牛奶（自动模式）
     * @return 是否想要调料
     */
    [[nodiscard]] bool customerWantsCondiments() const override {
        std::cout << "自动选择：添加糖和牛奶..." << std::endl;
        return true;
    }
};

/**
 * @brief 茶类（ConcreteClass）
 * 实现了制作茶的具体步骤
 */
class Tea : public Beverage {
public:
    /**
     * @brief 冲泡茶
     */
    void brew() override {
        std::cout << "用沸水浸泡茶叶..." << std::endl;
    }
    
    /**
     * @brief 添加茶调料
     */
    void addCondiments() override {
        std::cout << "添加柠檬..." << std::endl;
    }
    
    /**
     * @brief 获取饮料名称
     * @return 饮料名称
     */
    [[nodiscard]] std::string getBeverageName() const override {
        return "茶";
    }
};

/**
 * @brief 绿茶类（ConcreteClass）
 * 实现了制作绿茶的具体步骤
 */
class GreenTea : public Beverage {
public:
    /**
     * @brief 冲泡绿茶
     */
    void brew() override {
        std::cout << "用温水冲泡绿茶..." << std::endl;
    }
    
    /**
     * @brief 添加绿茶调料
     */
    void addCondiments() override {
        std::cout << "添加蜂蜜..." << std::endl;
    }
    
    /**
     * @brief 获取饮料名称
     * @return 饮料名称
     */
    [[nodiscard]] std::string getBeverageName() const override {
        return "绿茶";
    }
    
    /**
     * @brief 钩子方法：绿茶通常不需要调料
     * @return 是否想要调料
     */
    [[nodiscard]] bool customerWantsCondiments() const override {
        return false;
    }
};

/**
 * @brief 主函数
 * 演示模板方法模式的使用
 */
int main() {
    // 设置控制台为UTF-8编码
    setupConsole();
    
    std::cout << "模板方法模式演示 - 制作饮料系统\n";
    std::cout << "====================================\n\n";
    
    // 创建不同种类的饮料
    std::unique_ptr<Beverage> coffee = std::make_unique<Coffee>();
    std::unique_ptr<Beverage> tea = std::make_unique<Tea>();
    std::unique_ptr<Beverage> greenTea = std::make_unique<GreenTea>();
    
    // 制作咖啡
    std::cout << "制作" << coffee->getBeverageName() << ":" << std::endl;
    std::cout << "------------------------" << std::endl;
    coffee->prepareRecipe();
    
    // 制作茶
    std::cout << "制作" << tea->getBeverageName() << ":" << std::endl;
    std::cout << "------------------------" << std::endl;
    tea->prepareRecipe();
    
    // 制作绿茶
    std::cout << "制作" << greenTea->getBeverageName() << ":" << std::endl;
    std::cout << "------------------------" << std::endl;
    greenTea->prepareRecipe();
    
    std::cout << "\n模板方法模式演示结束\n";
    return 0;
}
