/*
 * 建造者模式（Builder Pattern）
 * 
 * 定义：
 * 建造者模式是一种创建型设计模式，它允许通过一步一步的方式构建复杂对象。
 * 该模式将对象的构建过程与其表示分离，使得同样的构建过程可以创建不同的表示。
 * 
 * 核心角色：
 * 1. 产品（Product）：要构建的复杂对象
 * 2. 抽象建造者（Abstract Builder）：定义构建产品的接口，包含创建产品各个部分的方法
 * 3. 具体建造者（Concrete Builder）：实现抽象建造者接口，具体实现产品的构建方法
 * 4. 指挥者（Director）：使用建造者接口来构建产品，控制构建过程的顺序
 * 
 * 优点：
 * - 分离复杂对象的构建和表示，客户端不需要知道产品内部组成的细节
 * - 允许相同的构建过程创建不同的产品表示
 * - 增加新的具体建造者无需修改现有代码，符合开闭原则
 * - 精确控制对象的构建过程
 * 
 * 与工厂模式的区别：
 * - 工厂模式关注于创建整个产品，而建造者模式关注于逐步构建产品
 * - 工厂模式返回完整的产品，而建造者模式允许在构建过程中进行更精细的控制
 * - 工厂模式适用于产品种类较少的情况，建造者模式适用于产品结构复杂的情况
 * 
 * 应用场景：
 * - 当创建复杂对象的算法应该独立于该对象的组成部分以及它们的装配方式时
 * - 当复杂对象的构建需要多个步骤，并且这些步骤的顺序可能需要调整时
 * - 当需要创建不同配置的对象，而这些配置的组合方式较为复杂时
 * 
 * C++20 特性应用：
 * - 智能指针：使用 std::unique_ptr 管理对象生命周期
 * - 移动语义：提高性能
 * - 协变返回类型：允许子类建造者返回更具体的产品类型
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

// 产品：电脑
class Computer {
private:
    std::string cpu;        // CPU
    std::string memory;     // 内存
    std::string storage;    // 存储
    std::string gpu;        // 显卡
    std::string motherboard;// 主板
    std::string powerSupply;// 电源
    std::string caseType;   // 机箱
    std::vector<std::string> peripherals; // 外设

public:
    // 构造函数
    Computer() {
        std::cout << "正在创建一台新电脑..." << std::endl;
    }

    // 设置组件的方法
    void setCPU(const std::string& cpu) {
        this->cpu = cpu;
        std::cout << "  - 安装 CPU: " << cpu << std::endl;
    }

    void setMemory(const std::string& memory) {
        this->memory = memory;
        std::cout << "  - 安装 内存: " << memory << std::endl;
    }

    void setStorage(const std::string& storage) {
        this->storage = storage;
        std::cout << "  - 安装 存储: " << storage << std::endl;
    }

    void setGPU(const std::string& gpu) {
        this->gpu = gpu;
        std::cout << "  - 安装 显卡: " << gpu << std::endl;
    }

    void setMotherboard(const std::string& motherboard) {
        this->motherboard = motherboard;
        std::cout << "  - 安装 主板: " << motherboard << std::endl;
    }

    void setPowerSupply(const std::string& powerSupply) {
        this->powerSupply = powerSupply;
        std::cout << "  - 安装 电源: " << powerSupply << std::endl;
    }

    void setCase(const std::string& caseType) {
        this->caseType = caseType;
        std::cout << "  - 安装 机箱: " << caseType << std::endl;
    }

    void addPeripheral(const std::string& peripheral) {
        peripherals.push_back(peripheral);
        std::cout << "  - 添加 外设: " << peripheral << std::endl;
    }

    // 显示电脑配置
    void showConfiguration() const {
        std::cout << "\n=== 电脑配置信息 ===" << std::endl;
        std::cout << "CPU: " << cpu << std::endl;
        std::cout << "内存: " << memory << std::endl;
        std::cout << "存储: " << storage << std::endl;
        std::cout << "显卡: " << gpu << std::endl;
        std::cout << "主板: " << motherboard << std::endl;
        std::cout << "电源: " << powerSupply << std::endl;
        std::cout << "机箱: " << caseType << std::endl;
        
        if (!peripherals.empty()) {
            std::cout << "外设: " << std::endl;
            for (const auto& peripheral : peripherals) {
                std::cout << "  - " << peripheral << std::endl;
            }
        }
    }

    // 启动电脑
    void start() const {
        std::cout << "\n启动电脑..." << std::endl;
        std::cout << "正在加载操作系统..." << std::endl;
        std::cout << "电脑已成功启动！" << std::endl;
    }
};

// 抽象建造者：电脑建造者
class ComputerBuilder {
public:
    virtual ~ComputerBuilder() = default;

    // 重置建造过程
    virtual void reset() = 0;
    
    // 构建核心组件
    virtual void buildCPU() = 0;
    virtual void buildMemory() = 0;
    virtual void buildStorage() = 0;
    virtual void buildGPU() = 0;
    virtual void buildMotherboard() = 0;
    virtual void buildPowerSupply() = 0;
    virtual void buildCase() = 0;
    
    // 构建外设（可选）
    virtual void buildPeripherals() = 0;
    
    // 获取构建完成的电脑
    virtual std::unique_ptr<Computer> getResult() = 0;
};

// 具体建造者：游戏电脑建造者
class GamingComputerBuilder : public ComputerBuilder {
private:
    std::unique_ptr<Computer> computer;

public:
    GamingComputerBuilder() {
        reset();
    }

    void reset() override {
        computer = std::make_unique<Computer>();
    }

    void buildCPU() override {
        computer->setCPU("Intel Core i9-13900K");
    }

    void buildMemory() override {
        computer->setMemory("32GB DDR5 6000MHz");
    }

    void buildStorage() override {
        computer->setStorage("2TB NVMe SSD + 4TB HDD");
    }

    void buildGPU() override {
        computer->setGPU("NVIDIA GeForce RTX 4090");
    }

    void buildMotherboard() override {
        computer->setMotherboard("ASUS ROG Maximus Z790 Hero");
    }

    void buildPowerSupply() override {
        computer->setPowerSupply("1200W 80+ Platinum");
    }

    void buildCase() override {
        computer->setCase("NZXT H7 Flow");
    }

    void buildPeripherals() override {
        computer->addPeripheral("机械键盘");
        computer->addPeripheral("游戏鼠标");
        computer->addPeripheral("27英寸4K显示器");
        computer->addPeripheral("游戏耳机");
    }

    std::unique_ptr<Computer> getResult() override {
        return std::move(computer);
    }
};

// 具体建造者：办公电脑建造者
class OfficeComputerBuilder : public ComputerBuilder {
private:
    std::unique_ptr<Computer> computer;

public:
    OfficeComputerBuilder() {
        reset();
    }

    void reset() override {
        computer = std::make_unique<Computer>();
    }

    void buildCPU() override {
        computer->setCPU("Intel Core i5-13400");
    }

    void buildMemory() override {
        computer->setMemory("16GB DDR5 5200MHz");
    }

    void buildStorage() override {
        computer->setStorage("1TB NVMe SSD");
    }

    void buildGPU() override {
        computer->setGPU("集成显卡");
    }

    void buildMotherboard() override {
        computer->setMotherboard("MSI PRO B760M-A");
    }

    void buildPowerSupply() override {
        computer->setPowerSupply("500W 80+ Bronze");
    }

    void buildCase() override {
        computer->setCase("Dell OptiPlex Tower");
    }

    void buildPeripherals() override {
        computer->addPeripheral("薄膜键盘");
        computer->addPeripheral("办公鼠标");
        computer->addPeripheral("23.8英寸显示器");
    }

    std::unique_ptr<Computer> getResult() override {
        return std::move(computer);
    }
};

// 指挥者：电脑组装专家
class ComputerDirector {
public:
    // 组装基本电脑
    void buildBasicComputer(ComputerBuilder& builder) {
        std::cout << "\n--- 开始组装基本电脑 ---" << std::endl;
        builder.reset();
        builder.buildCPU();
        builder.buildMemory();
        builder.buildStorage();
        builder.buildMotherboard();
        builder.buildPowerSupply();
        builder.buildCase();
    }

    // 组装完整电脑（包含所有组件和外设）
    void buildCompleteComputer(ComputerBuilder& builder) {
        std::cout << "\n--- 开始组装完整电脑 ---" << std::endl;
        buildBasicComputer(builder);
        builder.buildGPU();
        builder.buildPeripherals();
    }

    // 组装高性能电脑（注重性能组件）
    void buildHighPerformanceComputer(ComputerBuilder& builder) {
        std::cout << "\n--- 开始组装高性能电脑 ---" << std::endl;
        builder.reset();
        builder.buildCPU();
        builder.buildMemory();
        builder.buildStorage();
        builder.buildGPU();
        builder.buildMotherboard();
        builder.buildPowerSupply();
        builder.buildCase();
    }
};

// 客户端代码
int main() {
    // 设置控制台输出为UTF-8编码
    setupConsole();

    std::cout << "=== 建造者模式演示（C++20）===" << std::endl;

    // 创建指挥者
    ComputerDirector director;

    // 创建游戏电脑建造者
    GamingComputerBuilder gamingBuilder;
    
    // 组装完整的游戏电脑
    director.buildCompleteComputer(gamingBuilder);
    auto gamingComputer = gamingBuilder.getResult();
    gamingComputer->showConfiguration();
    gamingComputer->start();

    // 创建办公电脑建造者
    OfficeComputerBuilder officeBuilder;
    
    // 组装完整的办公电脑
    director.buildCompleteComputer(officeBuilder);
    auto officeComputer = officeBuilder.getResult();
    officeComputer->showConfiguration();
    officeComputer->start();

    // 演示不同的组装方式
    std::cout << "\n=== 演示不同的组装方式 ===" << std::endl;
    
    // 仅组装办公电脑的基本组件
    director.buildBasicComputer(officeBuilder);
    auto basicOfficeComputer = officeBuilder.getResult();
    basicOfficeComputer->showConfiguration();
    
    // 组装高性能游戏电脑
    director.buildHighPerformanceComputer(gamingBuilder);
    auto highPerfGamingComputer = gamingBuilder.getResult();
    highPerfGamingComputer->showConfiguration();

    std::cout << "\n=== 演示完成 ===" << std::endl;
    
    return 0;
}