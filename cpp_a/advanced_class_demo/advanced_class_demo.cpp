// =============================================================================
// C++20 类的高级特性演示程序
// 演示拷贝构造函数、移动构造函数、赋值运算符重载、析构函数、三/五规则
// =============================================================================

#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <utility>

// 中文显示配置（Windows）
#ifdef _WIN32
#include <windows.h>
#endif

// =============================================================================
// 演示类：ResourceManager
// 实现三/五规则，展示类的完整生命周期管理
// =============================================================================

class ResourceManager {
private:
    std::string name;      // 资源名称
    int* data;             // 动态分配的内存资源
    size_t size;           // 数据大小
    std::vector<int> vec;  // 测试STL容器的移动语义

public:
    // 1. 默认构造函数
    ResourceManager() : name("Unnamed"), data(nullptr), size(0) {
        std::cout << "[Default Constructor] " << name << std::endl;
    }

    // 2. 带参数的构造函数
    explicit ResourceManager(const std::string& _name, size_t _size) 
        : name(_name), size(_size), vec(_size, 0) {
        data = new int[size];
        for (size_t i = 0; i < size; ++i) {
            data[i] = static_cast<int>(i);
        }
        std::cout << "[Constructor] " << name << ", Size: " << size << std::endl;
    }

    // 3. 拷贝构造函数（三规则之一）
    ResourceManager(const ResourceManager& other) 
        : name(other.name + "_copy"), size(other.size), vec(other.vec) {
        // 深拷贝：分配新的内存并复制数据
        data = new int[size];
        for (size_t i = 0; i < size; ++i) {
            data[i] = other.data[i];
        }
        std::cout << "[Copy Constructor] " << name << " from " << other.name << std::endl;
    }

    // 4. 移动构造函数（五规则之一）
    ResourceManager(ResourceManager&& other) noexcept 
        : name(std::move(other.name) + "_moved"), 
          data(other.data), 
          size(other.size),
          vec(std::move(other.vec)) {
        // 浅拷贝并将原对象置为空，避免析构时重复释放
        other.data = nullptr;
        other.size = 0;
        std::cout << "[Move Constructor] " << name << " from " << other.name.substr(0, other.name.find("_moved")) << std::endl;
    }

    // 5. 拷贝赋值运算符（三规则之一）
    ResourceManager& operator=(const ResourceManager& other) {
        // 自赋值检查
        if (this != &other) {
            // 释放现有资源
            delete[] data;
            
            // 深拷贝
            name = other.name + "_assigned";
            size = other.size;
            vec = other.vec;
            
            data = new int[size];
            for (size_t i = 0; i < size; ++i) {
                data[i] = other.data[i];
            }
            
            std::cout << "[Copy Assignment] " << name << " from " << other.name << std::endl;
        }
        return *this;
    }

    // 6. 移动赋值运算符（五规则之一）
    ResourceManager& operator=(ResourceManager&& other) noexcept {
        // 自赋值检查
        if (this != &other) {
            // 释放现有资源
            delete[] data;
            
            // 移动语义：接管资源并将原对象置为空
            name = std::move(other.name) + "_move_assigned";
            data = other.data;
            size = other.size;
            vec = std::move(other.vec);
            
            other.data = nullptr;
            other.size = 0;
            
            std::cout << "[Move Assignment] " << name << " from " << other.name.substr(0, other.name.find("_moved")) << std::endl;
        }
        return *this;
    }

    // 7. 析构函数（三规则之一）
    ~ResourceManager() {
        delete[] data;
        std::cout << "[Destructor] " << name << std::endl;
    }

    // 辅助方法：打印资源信息
    void printInfo() const {
        std::cout << "Resource: " << name << ", Size: " << size << ", Vec Size: " << vec.size() << std::endl;
        if (data) {
            std::cout << "  Data: [";
            for (size_t i = 0; i < std::min(size, static_cast<size_t>(5)); ++i) {
                std::cout << data[i] << (i < std::min(size, static_cast<size_t>(5)) - 1 ? ", " : "");
            }
            if (size > 5) std::cout << ", ...";
            std::cout << "]" << std::endl;
        } else {
            std::cout << "  Data: nullptr" << std::endl;
        }
    }

    // 辅助方法：添加数据到vector
    void addData(int value) {
        vec.push_back(value);
    }

    // 获取名称
    const std::string& getName() const { return name; }
};

// =============================================================================
// C++11 移动语义辅助函数
// =============================================================================

// 返回局部对象，触发移动语义
ResourceManager createResource(const std::string& name, size_t size) {
    ResourceManager res(name, size);
    res.addData(42);
    res.addData(100);
    return res; // RVO (Return Value Optimization) 或移动构造
}

// =============================================================================
// C++20 三向比较运算符演示
// =============================================================================

class ComparableClass {
private:
    int value;
    std::string name;

public:
    ComparableClass(int v, std::string n) : value(v), name(std::move(n)) {}

    // C++20 三路比较运算符（<=>）
    // 自动生成所有比较运算符（==, !=, <, <=, >, >=）
    auto operator<=>(const ComparableClass& other) const = default;

    // 友元函数：打印对象
    friend std::ostream& operator<<(std::ostream& os, const ComparableClass& obj) {
        return os << "{value: " << obj.value << ", name: '" << obj.name << "'}";
    }
};

// =============================================================================
// 演示类：NonCopyableClass
// 禁止拷贝，只允许移动
// =============================================================================

class NonCopyableClass {
private:
    std::unique_ptr<int> data;

public:
    explicit NonCopyableClass(int value) : data(std::make_unique<int>(value)) {
        std::cout << "[NonCopyableClass Constructor]" << std::endl;
    }

    // 删除拷贝构造函数和拷贝赋值运算符
    NonCopyableClass(const NonCopyableClass&) = delete;
    NonCopyableClass& operator=(const NonCopyableClass&) = delete;

    // 允许移动构造和移动赋值
    NonCopyableClass(NonCopyableClass&&) noexcept = default;
    NonCopyableClass& operator=(NonCopyableClass&&) noexcept = default;

    ~NonCopyableClass() {
        std::cout << "[NonCopyableClass Destructor]" << std::endl;
    }

    int getValue() const { return *data; }
};

// =============================================================================
// 主函数
// =============================================================================
int main() {
    // 配置Windows控制台为UTF-8编码，确保中文正常显示
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif

    std::cout << "=======================================================" << std::endl;
    std::cout << "            C++20 类的高级特性完整演示程序" << std::endl;
    std::cout << "=======================================================" << std::endl;

    // =========================================================================
    // 1. 默认构造函数演示
    // =========================================================================
    std::cout << "\n=== 1. 默认构造函数演示 ===" << std::endl;
    ResourceManager defaultRes;
    defaultRes.printInfo();

    // =========================================================================
    // 2. 带参数的构造函数演示
    // =========================================================================
    std::cout << "\n=== 2. 带参数的构造函数演示 ===" << std::endl;
    ResourceManager res1("Resource1", 10);
    res1.printInfo();

    // =========================================================================
    // 3. 拷贝构造函数演示
    // =========================================================================
    std::cout << "\n=== 3. 拷贝构造函数演示 ===" << std::endl;
    ResourceManager res2 = res1; // 拷贝构造
    res2.printInfo();

    // =========================================================================
    // 4. 移动构造函数演示
    // =========================================================================
    std::cout << "\n=== 4. 移动构造函数演示 ===" << std::endl;
    ResourceManager res3 = createResource("TempResource", 5); // 移动构造
    res3.printInfo();

    // 直接使用std::move触发移动构造
    ResourceManager res4 = std::move(res3); // 移动构造
    res4.printInfo();
    res3.printInfo(); // 原对象已被移动，资源为空

    // =========================================================================
    // 5. 拷贝赋值运算符演示
    // =========================================================================
    std::cout << "\n=== 5. 拷贝赋值运算符演示 ===" << std::endl;
    ResourceManager res5;
    res5 = res1; // 拷贝赋值
    res5.printInfo();

    // =========================================================================
    // 6. 移动赋值运算符演示
    // =========================================================================
    std::cout << "\n=== 6. 移动赋值运算符演示 ===" << std::endl;
    ResourceManager res6;
    res6 = createResource("AnotherTemp", 3); // 移动赋值
    res6.printInfo();

    // 直接使用std::move触发移动赋值
    ResourceManager res7;
    res7 = std::move(res6); // 移动赋值
    res7.printInfo();
    res6.printInfo(); // 原对象已被移动，资源为空

    // =========================================================================
    // 7. C++20 三路比较运算符演示
    // =========================================================================
    std::cout << "\n=== 7. C++20 三路比较运算符演示 ===" << std::endl;
    ComparableClass comp1(42, "test1");
    ComparableClass comp2(42, "test2");
    ComparableClass comp3(100, "test3");

    std::cout << "comp1: " << comp1 << std::endl;
    std::cout << "comp2: " << comp2 << std::endl;
    std::cout << "comp3: " << comp3 << std::endl;

    std::cout << "comp1 == comp2: " << (comp1 == comp2) << std::endl;
    std::cout << "comp1 != comp3: " << (comp1 != comp3) << std::endl;
    std::cout << "comp1 < comp3: " << (comp1 < comp3) << std::endl;
    std::cout << "comp3 > comp2: " << (comp3 > comp2) << std::endl;
    std::cout << "comp1 <= comp2: " << (comp1 <= comp2) << std::endl;
    std::cout << "comp3 >= comp1: " << (comp3 >= comp1) << std::endl;

    // =========================================================================
    // 8. 禁止拷贝，只允许移动的类演示
    // =========================================================================
    std::cout << "\n=== 8. 禁止拷贝，只允许移动的类演示 ===" << std::endl;
    NonCopyableClass nonCopy1(42);
    std::cout << "nonCopy1 value: " << nonCopy1.getValue() << std::endl;

    // NonCopyableClass nonCopy2 = nonCopy1; // 编译错误：拷贝构造已删除
    NonCopyableClass nonCopy3 = std::move(nonCopy1); // 移动构造
    std::cout << "nonCopy3 value: " << nonCopy3.getValue() << std::endl;

    // =========================================================================
    // 9. 智能指针与自定义类
    // =========================================================================
    std::cout << "\n=== 9. 智能指针与自定义类 ===" << std::endl;
    std::unique_ptr<ResourceManager> uniquePtr = std::make_unique<ResourceManager>("UniqueResource", 7);
    uniquePtr->printInfo();

    std::shared_ptr<ResourceManager> sharedPtr1 = std::make_shared<ResourceManager>("SharedResource", 4);
    std::shared_ptr<ResourceManager> sharedPtr2 = sharedPtr1;
    std::cout << "sharedPtr1 use_count: " << sharedPtr1.use_count() << std::endl;
    std::cout << "sharedPtr2 use_count: " << sharedPtr2.use_count() << std::endl;

    // =========================================================================
    // 10. 类的生命周期演示
    // =========================================================================
    std::cout << "\n=== 10. 类的生命周期演示 ===" << std::endl;
    {
        ResourceManager tempRes("LocalResource", 2);
        tempRes.printInfo();
        std::cout << "  --> 离开作用域，tempRes将被析构" << std::endl;
    }

    std::cout << "\n=======================================================" << std::endl;
    std::cout << "              演示程序结束，对象将被析构" << std::endl;
    std::cout << "=======================================================" << std::endl;

    return 0;
}
