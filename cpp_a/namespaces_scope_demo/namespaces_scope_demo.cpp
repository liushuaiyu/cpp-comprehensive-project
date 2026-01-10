// =============================================================================
// C++20 命名空间与作用域演示程序
// 演示命名空间的各种特性，包括命名空间定义、嵌套、别名、using指令等
// 以及作用域规则和作用域解析
// =============================================================================

#include <iostream>
#include <string>
#include <vector>

// 中文显示配置（Windows）
#ifdef _WIN32
#include <windows.h>
#endif

// =============================================================================
// 1. 基本命名空间定义与使用
// =============================================================================

// 定义一个简单的命名空间
namespace Math {
    // 常量
    constexpr double PI = 3.141592653589793;
    constexpr double E = 2.718281828459045;
    
    // 函数
    double add(double a, double b) {
        return a + b;
    }
    
    double multiply(double a, double b) {
        return a * b;
    }
    
    // 模板函数
    template <typename T>
    T square(T value) {
        return value * value;
    }
}

// 定义另一个命名空间
namespace Geometry {
    // 使用其他命名空间的内容
    using Math::PI;
    
    // 类
    class Circle {
    private:
        double radius;
    
    public:
        explicit Circle(double r) : radius(r) {}
        
        double getArea() const {
            return PI * radius * radius;
        }
        
        double getCircumference() const {
            return 2 * PI * radius;
        }
    };
    
    class Rectangle {
    private:
        double width;
        double height;
    
    public:
        Rectangle(double w, double h) : width(w), height(h) {}
        
        double getArea() const {
            return width * height;
        }
        
        double getPerimeter() const {
            return 2 * (width + height);
        }
    };
}

// =============================================================================
// 2. 命名空间嵌套
// =============================================================================

namespace Advanced {
    // 嵌套命名空间（C++17之前的写法）
    namespace Algorithms {
        template <typename T>
        T max(T a, T b) {
            return (a > b) ? a : b;
        }
        
        template <typename T>
        T min(T a, T b) {
            return (a < b) ? a : b;
        }
    }
    
    // C++17 嵌套命名空间的新写法
    namespace DataStructures::Linear {
        template <typename T>
        class Stack {
        private:
            std::vector<T> elements;
        
        public:
            void push(const T& value) {
                elements.push_back(value);
            }
            
            void pop() {
                if (!elements.empty()) {
                    elements.pop_back();
                }
            }
            
            T& top() {
                return elements.back();
            }
            
            bool empty() const {
                return elements.empty();
            }
        };
    }
}

// =============================================================================
// 3. 命名空间别名
// =============================================================================

// 为长命名空间创建别名
namespace AdvAlgo = Advanced::Algorithms;
namespace DS = Advanced::DataStructures::Linear;

// =============================================================================
// 4. 匿名命名空间
// =============================================================================

// 匿名命名空间 - 仅在当前文件可见
namespace {
    // 这个函数只能在当前文件中使用
    void helperFunction() {
        std::cout << "这是一个匿名命名空间中的辅助函数" << std::endl;
    }
    
    // 这个常量只能在当前文件中使用
    const int ANONYMOUS_CONSTANT = 42;
}

// =============================================================================
// 5. 内联命名空间（C++11+）
// =============================================================================

// 内联命名空间 - 内容自动可用
inline namespace V2 {
    void version() {
        std::cout << "使用版本 2.0" << std::endl;
    }
    
    int getVersionNumber() {
        return 2;
    }
}

// 非内联命名空间
namespace V1 {
    void version() {
        std::cout << "使用版本 1.0" << std::endl;
    }
    
    int getVersionNumber() {
        return 1;
    }
}

// =============================================================================
// 6. 作用域演示
// =============================================================================

// 全局变量
int globalVar = 100;

// 函数作用域演示
void scopeDemo() {
    // 局部变量
    int localVar = 200;
    
    std::cout << "全局变量 globalVar: " << globalVar << std::endl;
    std::cout << "局部变量 localVar: " << localVar << std::endl;
    
    // 块作用域
    if (true) {
        int blockVar = 300;
        std::cout << "块变量 blockVar: " << blockVar << std::endl;
        
        // 可以访问外部作用域的变量
        std::cout << "在块内访问 localVar: " << localVar << std::endl;
        
        // 变量隐藏（shadowing）
        int globalVar = 500;
        std::cout << "块内隐藏的 globalVar: " << globalVar << std::endl;
        std::cout << "块内访问真正的全局 globalVar: " << ::globalVar << std::endl;
    }
    
    // 无法访问blockVar，超出作用域
    // std::cout << blockVar << std::endl; // 编译错误
    
    // 循环作用域
    for (int i = 0; i < 3; i++) {
        std::cout << "循环变量 i: " << i << std::endl;
    }
    
    // 无法访问i，超出作用域
    // std::cout << i << std::endl; // 编译错误
}

// =============================================================================
// 7. using 指令与 using 声明
// =============================================================================

void usingDemo() {
    std::cout << "\n=== using 指令与 using 声明演示 ===" << std::endl;
    
    // 使用using声明 - 导入单个名称
    using Math::add;
    std::cout << "add(5.5, 3.3): " << add(5.5, 3.3) << std::endl;
    
    // 使用using指令 - 导入整个命名空间
    using namespace Math;
    std::cout << "PI: " << PI << std::endl;
    std::cout << "E: " << E << std::endl;
    std::cout << "multiply(4, 5): " << multiply(4, 5) << std::endl;
    std::cout << "square(7): " << square(7) << std::endl;
    std::cout << "square(3.5): " << square(3.5) << std::endl;
    
    // 使用命名空间别名
    using namespace AdvAlgo;
    std::cout << "AdvAlgo::max(10, 20): " << max(10, 20) << std::endl;
    std::cout << "AdvAlgo::min(10, 20): " << min(10, 20) << std::endl;
}

// =============================================================================
// 8. 命名空间与作用域的实际应用
// =============================================================================

// 模拟不同库的命名空间
namespace MyLibrary {
    // 库的版本信息
    constexpr const char* VERSION = "1.0.0";
    
    // 核心功能
    namespace Core {
        class Engine {
        public:
            void start() {
                std::cout << "引擎启动" << std::endl;
            }
            
            void stop() {
                std::cout << "引擎停止" << std::endl;
            }
        };
    }
    
    // 工具功能
    namespace Utils {
        template <typename T>
        void printArray(const T* arr, size_t size) {
            for (size_t i = 0; i < size; i++) {
                std::cout << arr[i] << " ";
            }
            std::cout << std::endl;
        }
    }
}

// =============================================================================
// 9. 命名空间的ADL（Argument-Dependent Lookup）
// =============================================================================

// 定义一个命名空间和一个类型
namespace ADLTest {
    class MyType {
    public:
        int value = 42;
    };
    
    // 为MyType定义一个函数
    void print(const MyType& obj) {
        std::cout << "ADLTest::print: " << obj.value << std::endl;
    }
}

// ADL演示函数
void adlDemo() {
    std::cout << "\n=== ADL（参数依赖查找）演示 ===" << std::endl;
    
    ADLTest::MyType obj;
    print(obj); // ADL会自动查找ADLTest命名空间中的print函数
    
    // 显式调用
    ADLTest::print(obj);
}

// =============================================================================
// 10. 作用域与对象生命周期
// =============================================================================

class LifeCycleDemo {
private:
    std::string name;
    
public:
    explicit LifeCycleDemo(const std::string& n) : name(n) {
        std::cout << "构造对象: " << name << std::endl;
    }
    
    ~LifeCycleDemo() {
        std::cout << "析构对象: " << name << std::endl;
    }
    
    void show() const {
        std::cout << "当前对象: " << name << std::endl;
    }
};

void lifeCycleDemo() {
    std::cout << "\n=== 作用域与对象生命周期演示 ===" << std::endl;
    
    // 全局作用域对象会在程序结束时析构
    static LifeCycleDemo globalObj("全局对象");
    
    LifeCycleDemo localObj("局部对象");
    
    {
        LifeCycleDemo blockObj("块对象");
        blockObj.show();
    } // blockObj 在这里析构
    
    localObj.show();
} // localObj 在这里析构，globalObj 会在程序结束时析构

// =============================================================================
// 主函数
// =============================================================================
int main() {
    // 配置Windows控制台为UTF-8编码，确保中文正常显示
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif
    
    std::cout << "=======================================================\n";
    std::cout << "            C++20 命名空间与作用域完整演示程序\n";
    std::cout << "=======================================================\n";
    
    // 1. 基本命名空间使用
    std::cout << "=== 基本命名空间使用 ===" << std::endl;
    std::cout << "Math::PI: " << Math::PI << std::endl;
    std::cout << "Math::add(3, 4): " << Math::add(3, 4) << std::endl;
    std::cout << "Math::square(5): " << Math::square(5) << std::endl;
    
    Geometry::Circle circle(5.0);
    std::cout << "Circle 面积: " << circle.getArea() << std::endl;
    std::cout << "Circle 周长: " << circle.getCircumference() << std::endl;
    
    Geometry::Rectangle rect(4.0, 6.0);
    std::cout << "Rectangle 面积: " << rect.getArea() << std::endl;
    std::cout << "Rectangle 周长: " << rect.getPerimeter() << std::endl;
    
    // 2. 嵌套命名空间使用
    std::cout << "\n=== 嵌套命名空间使用 ===" << std::endl;
    std::cout << "Advanced::Algorithms::max(100, 200): " << Advanced::Algorithms::max(100, 200) << std::endl;
    std::cout << "Advanced::Algorithms::min(100, 200): " << Advanced::Algorithms::min(100, 200) << std::endl;
    
    DS::Stack<int> stack;
    stack.push(10);
    stack.push(20);
    stack.push(30);
    std::cout << "Stack top: " << stack.top() << std::endl;
    stack.pop();
    std::cout << "Stack top after pop: " << stack.top() << std::endl;
    
    // 3. 命名空间别名使用
    std::cout << "\n=== 命名空间别名使用 ===" << std::endl;
    std::cout << "AdvAlgo::max(5, 15): " << AdvAlgo::max(5, 15) << std::endl;
    
    // 4. 作用域演示
    std::cout << "\n=== 作用域演示 ===" << std::endl;
    scopeDemo();
    
    // 5. using 演示
    usingDemo();
    
    // 6. 匿名命名空间使用
    std::cout << "\n=== 匿名命名空间使用 ===" << std::endl;
    helperFunction();
    std::cout << "ANONYMOUS_CONSTANT: " << ANONYMOUS_CONSTANT << std::endl;
    
    // 7. 内联命名空间使用
    std::cout << "\n=== 内联命名空间使用 ===" << std::endl;
    version(); // 自动使用内联命名空间V2的version()
    std::cout << "版本号: " << getVersionNumber() << std::endl;
    
    // 显式使用V1版本
    V1::version();
    std::cout << "V1版本号: " << V1::getVersionNumber() << std::endl;
    
    // 8. 实际应用演示
    std::cout << "\n=== 实际应用演示 ===" << std::endl;
    std::cout << "MyLibrary 版本: " << MyLibrary::VERSION << std::endl;
    
    MyLibrary::Core::Engine engine;
    engine.start();
    engine.stop();
    
    int arr[] = {1, 2, 3, 4, 5};
    MyLibrary::Utils::printArray(arr, 5);
    
    // 9. ADL演示
    adlDemo();
    
    // 10. 生命周期演示
    lifeCycleDemo();
    
    std::cout << "\n=======================================================\n";
    std::cout << "               命名空间与作用域演示程序结束！\n";
    std::cout << "=======================================================\n";
    
    return 0;
}