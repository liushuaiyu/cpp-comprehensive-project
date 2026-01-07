#include <iostream>          // 基本输入输出流
#include <string>            // 字符串类
#include <vector>            // 动态数组容器
#include <algorithm>         // 算法库
#include <functional>        // 函数对象和标准库
#include <concepts>          // C++20概念
#include <type_traits>       // 类型特征
#include <cmath>             // 数学函数
#include <cstring>           // C字符串函数
#include <memory>            // 智能指针
#include <stdexcept>         // 异常类

// ========== C++20概念定义 ==========

// 数值类型概念
template <typename T>
concept Numeric = std::integral<T> || std::floating_point<T>;

// 可比较大小的概念
template <typename T>
concept Comparable = requires(T a, T b) {
    { a < b } -> std::convertible_to<bool>;
    { a > b } -> std::convertible_to<bool>;
    { a == b } -> std::convertible_to<bool>;
};

// 可打印的概念
template <typename T>
concept Printable = requires(T t) {
    { std::cout << t } -> std::convertible_to<std::ostream&>;
};

// ========== 函数对象类 (Functor) ==========

// 比较函数对象
template <typename T>
class GreaterThan {
private:
    T threshold;
public:
    explicit GreaterThan(T value) : threshold(value) {}
    
    // 函数调用运算符
    bool operator()(T value) const {
        return value > threshold;
    }
    
    // 修改阈值
    void setThreshold(T value) {
        threshold = value;
    }
    
    T getThreshold() const {
        return threshold;
    }
};

// 数学运算函数对象
class MathOperations {
public:
    // 加法运算
    static int add(int a, int b) {
        return a + b;
    }
    
    // 乘法运算
    static double multiply(double a, double b) {
        return a * b;
    }
    
    // 自定义函数调用运算符
    int operator()(int a, int b, char op) {
        switch (op) {
            case '+': return a + b;
            case '-': return a - b;
            case '*': return a * b;
            case '/': return (b != 0) ? a / b : 0;
            default: return 0;
        }
    }
};

class FunctionsDemo {
private:
    std::vector<int> numbers = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    
public:
    // ========== 1. 基础函数演示 ==========
    
    // 无参数无返回值的函数
    void greet() {
        std::cout << "Hello! Welcome to C++ Functions Demo!" << std::endl;
    }
    
    // 有参数有返回值的函数
    int add(int a, int b) {
        return a + b;
    }
    
    // 函数重载：不同参数类型的同名函数
    double add(double a, double b) {
        return a + b;
    }
    
    // 默认参数函数
    std::string formatMessage(const std::string& message, const std::string& prefix = "[INFO]") {
        return prefix + " " + message;
    }
    
    // 引用参数函数：修改原始值
    void swap(int& a, int& b) {
        int temp = a;
        a = b;
        b = temp;
        std::cout << "交换后: a=" << a << ", b=" << b << std::endl;
    }
    
    // 常量引用参数：只读不修改
    void printVector(const std::vector<int>& vec) {
        std::cout << "向量内容: ";
        for (const auto& num : vec) {
            std::cout << num << " ";
        }
        std::cout << std::endl;
    }
    
    // ========== 2. 模板函数演示 ==========
    
    // 基本函数模板
    template <typename T>
    T maximum(T a, T b) {
        return (a > b) ? a : b;
    }
    
    // 多类型函数模板
    template <typename T1, typename T2>
    auto sum(T1 a, T2 b) -> decltype(a + b) {
        return a + b;
    }
    
    // C++20概念约束的函数模板
    template <Numeric T>
    T power(T base, int exponent) {
        if (exponent == 0) return T(1);
        if (exponent < 0) return T(1) / power(base, -exponent);
        
        T result = T(1);
        for (int i = 0; i < exponent; ++i) {
            result *= base;
        }
        return result;
    }
    
    // 可比较概念的函数模板
    template <Comparable T>
    bool isBetween(T value, T min, T max) {
        return value >= min && value <= max;
    }
    
    // ========== 3. Lambda表达式演示 ==========
    
    // 基本lambda表达式 (使用std::function)
    std::function<int(int)> basicLambda = [](int x) { return x * 2; };
    
    // 带参数的lambda
    std::function<int(int, int)> addLambda = [](int a, int b) { return a + b; };
    
    // 捕获外部变量的lambda
    void lambdaWithCapture() {
        int multiplier = 10;
        
        // 捕获外部变量
        auto capturedLambda = [multiplier](int x) {
            return x * multiplier;
        };
        
        // 捕获所有外部变量
        auto allCaptureLambda = [&, multiplier](int x) {
            return x * multiplier;
        };
        
        // 按引用捕获所有
        auto refCaptureLambda = [&](int x) {
            multiplier += 1;  // 修改外部变量
            return x * multiplier;
        };
        
        std::cout << "原始乘数: " << multiplier << std::endl;
        std::cout << "基本lambda结果: " << capturedLambda(5) << std::endl;
        std::cout << "修改后的乘数: " << multiplier << std::endl;
    }
    
    // ========== 4. 递归函数演示 ==========
    
    // 阶乘递归
    long long factorial(int n) {
        if (n <= 1) return 1;
        return n * factorial(n - 1);
    }
    
    // 斐波那契数列递归
    long long fibonacci(int n) {
        if (n <= 1) return n;
        return fibonacci(n - 1) + fibonacci(n - 2);
    }
    
    // 快速幂递归
    double powerRecursive(double base, int exponent) {
        if (exponent == 0) return 1.0;
        if (exponent < 0) return 1.0 / powerRecursive(base, -exponent);
        if (exponent % 2 == 0) {
            double half = powerRecursive(base, exponent / 2);
            return half * half;
        } else {
            return base * powerRecursive(base, exponent - 1);
        }
    }
    
    // ========== 5. constexpr函数演示 ==========
    
    // 编译时常量函数
    constexpr int constexprSquare(int x) {
        return x * x;
    }
    
    constexpr double constexprPI() {
        return 3.14159265358979323846;
    }
    
    // 编译时计算数组大小
    template <size_t N>
    constexpr int arraySum(const int (&arr)[N]) {
        int sum = 0;
        for (size_t i = 0; i < N; ++i) {
            sum += arr[i];
        }
        return sum;
    }
    
    // ========== 6. 内联函数演示 ==========
    
    // 内联函数：建议编译器在调用点展开函数体
    inline int fastMultiply(int a, int b) {
        return a * b;
    }
    
    // ========== 7. 函数指针演示 ==========
    
    // 数学运算函数
    int mathOperation(int a, int b, int (*operation)(int, int)) {
        return operation(a, b);
    }
    
    // 静态数学函数
    static int multiply(int a, int b) { return a * b; }
    static int divide(int a, int b) { 
        if (b == 0) {
            throw std::invalid_argument("除数不能为零");
        }
        return a / b; 
    }
    static int modulo(int a, int b) { 
        if (b == 0) {
            throw std::invalid_argument("除数不能为零");
        }
        return a % b; 
    }
    
    // ========== 8. C++20新特性演示 ==========
    
    // requires子句约束
    template <typename T>
    requires Numeric<T>
    T safeDivide(T a, T b) {
        if (b == T(0)) {
            throw std::runtime_error("除零错误");
        }
        return a / b;
    }
    
    // 同名lambda (C++20)
    void namedLambdas() {
        auto print = [](const auto& message) {
            std::cout << "Message: " << message << std::endl;
        };
        
        auto calculate = [](int x, int y) -> int {
            return x + y * 2;
        };
        
        print("C++20同名lambda");
        print("计算结果: " + std::to_string(calculate(3, 4)));
    }
    
    // ========== 9. 变参函数模板演示 ==========
    
    // 可变参数模板函数
    template <typename... Args>
    auto sumAll(Args... args) {
        return (... + args);  // C++17折叠表达式
    }
    
    // 可变参数模板函数 - 递归实现
    template <typename T>
    void printVariadic(T value) {
        std::cout << value << " ";
    }
    
    template <typename T, typename... Args>
    void printVariadic(T first, Args... rest) {
        std::cout << first << " ";
        printVariadic(rest...);
    }
    
    // ========== 演示函数 ==========
    
    void demonstrateBasicFunctions() {
        std::cout << "\n========== 基础函数演示 ==========" << std::endl;
        
        // 基本函数调用
        greet();
        
        // 函数重载
        std::cout << "整数加法: " << add(5, 3) << std::endl;
        std::cout << "浮点加法: " << add(3.14, 2.86) << std::endl;
        
        // 默认参数
        std::cout << formatMessage("系统启动成功") << std::endl;
        std::cout << formatMessage("错误发生", "[ERROR]") << std::endl;
        
        // 引用参数
        int x = 10, y = 20;
        std::cout << "交换前: a=" << x << ", b=" << y << std::endl;
        swap(x, y);
        
        // 常量引用参数
        std::vector<int> vec = {1, 2, 3, 4, 5};
        printVector(vec);
    }
    
    void demonstrateTemplateFunctions() {
        std::cout << "\n========== 模板函数演示 ==========" << std::endl;
        
        // 基本函数模板
        std::cout << "最大值(10, 20): " << maximum(10, 20) << std::endl;
        std::cout << "最大值(3.14, 2.86): " << maximum(3.14, 2.86) << std::endl;
        
        // 多类型模板
        std::cout << "整数+浮点: " << sum(5, 3.14) << std::endl;
        
        // 概念约束
        std::cout << "2^10 = " << power(2, 10) << std::endl;
        std::cout << "3.5^3 = " << power(3.5, 3) << std::endl;
        
        // 可比较概念
        std::cout << "5是否在1-10之间: " << std::boolalpha << isBetween(5, 1, 10) << std::endl;
    }
    
    void demonstrateLambdaExpressions() {
        std::cout << "\n========== Lambda表达式演示 ==========" << std::endl;
        
        // 基本lambda
        std::cout << "基本lambda (5 * 2): " << basicLambda(5) << std::endl;
        std::cout << "加法lambda (3 + 7): " << addLambda(3, 7) << std::endl;
        
        // 捕获外部变量
        lambdaWithCapture();
        
        // 算法中使用lambda
        std::vector<int> evens;
        std::copy_if(numbers.begin(), numbers.end(), std::back_inserter(evens),
                     [](int x) { return x % 2 == 0; });
        
        std::cout << "偶数: ";
        std::for_each(evens.begin(), evens.end(),
                      [](int x) { std::cout << x << " "; });
        std::cout << std::endl;
    }
    
    void demonstrateRecursiveFunctions() {
        std::cout << "\n========== 递归函数演示 ==========" << std::endl;
        
        // 阶乘
        std::cout << "5! = " << factorial(5) << std::endl;
        
        // 斐波那契
        std::cout << "斐波那契数列前6项: ";
        for (int i = 0; i < 6; i++) {
            std::cout << fibonacci(i) << " ";
        }
        std::cout << std::endl;
        
        // 快速幂
        std::cout << "2^10 = " << powerRecursive(2, 10) << std::endl;
        std::cout << "3^4 = " << powerRecursive(3, 4) << std::endl;
    }
    
    void demonstrateConstexprFunctions() {
        std::cout << "\n========== constexpr函数演示 ==========" << std::endl;
        
        // 编译时计算
        std::cout << "5^2 (编译时计算) = " << constexprSquare(5) << std::endl;
        
        std::cout << "PI (编译时计算) = " << constexprPI() << std::endl;
        
        // 编译时数组求和 - 改为运行计算
        int arr[] = {1, 2, 3, 4, 5};
        int arrSum = arraySum(arr);
        std::cout << "数组求和 = " << arrSum << std::endl;
    }
    
    void demonstrateFunctionPointers() {
        std::cout << "\n========== 函数指针演示 ==========" << std::endl;
        
        // 使用lambda函数数组
        auto operations = std::vector<std::function<int(int, int)>>{
            [](int a, int b) { return a + b; },
            [](int a, int b) { return a * b; },
            [](int a, int b) { return (b != 0) ? a / b : 0; },
            [](int a, int b) { return (b != 0) ? a % b : 0; }
        };
        
        int a = 20, b = 6;
        std::cout << "基本运算 (20, 6):" << std::endl;
        std::cout << "加法: " << operations[0](a, b) << std::endl;
        std::cout << "乘法: " << operations[1](a, b) << std::endl;
        std::cout << "除法: " << operations[2](a, b) << std::endl;
        std::cout << "取模: " << operations[3](a, b) << std::endl;
    }
    
    void demonstrateCpp20Features() {
        std::cout << "\n========== C++20新特性演示 ==========" << std::endl;
        
        // requires子句
        try {
            std::cout << "安全除法 10/2 = " << safeDivide(10, 2) << std::endl;
            std::cout << "安全除法 10/0: ";
            std::cout << safeDivide(10, 0) << std::endl;
        } catch (const std::exception& e) {
            std::cout << "捕获异常: " << e.what() << std::endl;
        }
        
        // 同名lambda
        namedLambdas();
        
        // 变参模板
        std::cout << "变参求和: " << sumAll(1, 2, 3, 4, 5) << std::endl;
        std::cout << "变参求和: " << sumAll(1.1, 2.2, 3.3) << std::endl;
        
        std::cout << "变参打印: ";
        printVariadic("Hello", 42, 3.14, 'A');
        std::cout << std::endl;
    }
    
    void demonstrateFunctionObjects() {
        std::cout << "\n========== 函数对象演示 ==========" << std::endl;
        
        // 使用函数对象类
        GreaterThan<int> gt5(5);
        std::cout << "大于5的数: ";
        for (const auto& num : numbers) {
            if (gt5(num)) {
                std::cout << num << " ";
            }
        }
        std::cout << std::endl;
        
        // 修改阈值
        gt5.setThreshold(7);
        std::cout << "修改阈值为7，大于7的数: ";
        for (const auto& num : numbers) {
            if (gt5(num)) {
                std::cout << num << " ";
            }
        }
        std::cout << std::endl;
        
        // 使用MathOperations函数对象
        MathOperations mathOp;
        std::cout << "函数对象运算: 10 + 5 = " << mathOp(10, 5, '+') << std::endl;
        std::cout << "函数对象运算: 10 * 5 = " << mathOp(10, 5, '*') << std::endl;
        std::cout << "函数对象运算: 10 / 5 = " << mathOp(10, 5, '/') << std::endl;
    }
    
    // ========== 主运行函数 ==========
    void runAllDemos() {
        std::cout << "========================================================" << std::endl;
        std::cout << "            C++20 函数完整演示程序" << std::endl;
        std::cout << "========================================================" << std::endl;
        
        demonstrateBasicFunctions();
        demonstrateTemplateFunctions();
        demonstrateLambdaExpressions();
        demonstrateRecursiveFunctions();
        demonstrateConstexprFunctions();
        demonstrateFunctionPointers();
        demonstrateCpp20Features();
        demonstrateFunctionObjects();
        
        std::cout << "\n========================================================" << std::endl;
        std::cout << "               演示完成！" << std::endl;
        std::cout << "========================================================" << std::endl;
    }
};

// 主函数
int main() {
    FunctionsDemo demo;
    demo.runAllDemos();
    
    return 0;
}