// =============================================================================
// C++20 预处理器与宏演示程序
// 演示预处理器指令和宏的各种特性，包括宏定义、条件编译、宏函数等
// =============================================================================

#include <iostream>
#include <string>
#include <vector>
#include <type_traits>

// 中文显示配置（Windows）
#ifdef _WIN32
#include <windows.h>
#endif

// =============================================================================
// 1. 基本宏定义
// =============================================================================

// 简单宏定义
#define MACRO_PI 3.14159
#define COMPANY_NAME "CppTech"
#define VERSION_MAJOR 2
#define VERSION_MINOR 0
#define VERSION_PATCH 1

// 带参数的宏（宏函数）
#define ADD(a, b) ((a) + (b))
#define MUL(a, b) ((a) * (b))
#define SQUARE(x) ((x) * (x))

// 多语句宏
#define SWAP(a, b) do { auto temp = (a); (a) = (b); (b) = temp; } while(0)

// =============================================================================
// 2. 预定义宏
// =============================================================================

void predefinedMacrosDemo() {
    std::cout << "=== 预定义宏演示 ===" << std::endl;
    
    std::cout << "__FILE__: " << __FILE__ << std::endl;
    std::cout << "__LINE__: " << __LINE__ << std::endl;
    std::cout << "__FUNCTION__: " << __FUNCTION__ << std::endl;
    std::cout << "__DATE__: " << __DATE__ << std::endl;
    std::cout << "__TIME__: " << __TIME__ << std::endl;
    std::cout << "__cplusplus: " << __cplusplus << std::endl;
    std::cout << "__STDC_HOSTED__: " << __STDC_HOSTED__ << std::endl;
    std::cout << "__STDCPP_DEFAULT_NEW_ALIGNMENT__: " << __STDCPP_DEFAULT_NEW_ALIGNMENT__ << std::endl;
    
    // C++20 预定义宏
#ifdef __cpp_lib_concepts
    std::cout << "__cpp_lib_concepts: " << __cpp_lib_concepts << std::endl;
#endif
    
#ifdef __cpp_constexpr
    std::cout << "__cpp_constexpr: " << __cpp_constexpr << std::endl;
#endif
    
    std::cout << std::endl;
}

// =============================================================================
// 3. 条件编译
// =============================================================================

// 简单条件编译
#ifdef DEBUG
#define LOG(msg) std::cout << "[DEBUG] " << msg << std::endl
#else
#define LOG(msg) // 空宏，不执行任何操作
#endif

// 多条件编译
#if defined(_WIN32)
#define PLATFORM "Windows"
#elif defined(__linux__)
#define PLATFORM "Linux"
#elif defined(__APPLE__)
#define PLATFORM "macOS"
#else
#define PLATFORM "Unknown"
#endif

// 版本号比较
#define VERSION_CHECK(major, minor, patch) \
    ((major * 1000000) + (minor * 1000) + patch)

void conditionalCompilationDemo() {
    std::cout << "=== 条件编译演示 ===" << std::endl;
    
    std::cout << "当前平台: " << PLATFORM << std::endl;
    
    // 调试日志
    LOG("这是一条调试日志");
    
    // 版本号比较
    int currentVersion = VERSION_CHECK(VERSION_MAJOR, VERSION_MINOR, VERSION_PATCH);
    std::cout << "当前版本号 (整数): " << currentVersion << std::endl;
    
    // 条件编译块
#if VERSION_MAJOR >= 2
    std::cout << "这是2.0及以上版本的特性" << std::endl;
#else
    std::cout << "这是旧版本的特性" << std::endl;
#endif
    
    // 使用defined操作符
#if defined(MACRO_PI)
    std::cout << "MACRO_PI宏已定义: " << MACRO_PI << std::endl;
#endif
    
    // #ifndef - 如果未定义
#ifndef UNDEFINED_MACRO
    std::cout << "UNDEFINED_MACRO 未定义" << std::endl;
#endif
    
    // #elseif
#if VERSION_MINOR > 0
    std::cout << "次要版本大于0" << std::endl;
#elif VERSION_PATCH > 0
    std::cout << "补丁版本大于0" << std::endl;
#else
    std::cout << "初始版本" << std::endl;
#endif
    
    std::cout << std::endl;
}

// =============================================================================
// 4. 宏函数进阶
// =============================================================================

// 带可变参数的宏
#define PRINT_ARGS(...) printf(__VA_ARGS__)
#define LOG_INFO(fmt, ...) printf("[INFO] " fmt "\n", __VA_ARGS__)

// 字符串化操作符 #
#define STRINGIZE(x) #x
#define TO_STRING(x) STRINGIZE(x)

// 连接操作符 ##
#define CONCAT(a, b) a##b
#define MAKE_VAR(name, value) int CONCAT(var_, name) = (value)

// C++版本的类型识别（使用模板元编程替代_Generic）
template <typename T>
constexpr const char* getTypeName() {
    if constexpr (std::is_same_v<T, int>) return "int";
    else if constexpr (std::is_same_v<T, long>) return "long";
    else if constexpr (std::is_same_v<T, float>) return "float";
    else if constexpr (std::is_same_v<T, double>) return "double";
    else if constexpr (std::is_same_v<T, char*>) return "char*";
    else if constexpr (std::is_same_v<T, const char*>) return "const char*";
    else return "unknown";
}

// 简化类型获取的宏
#define GENERIC_TYPE(x) getTypeName<decltype(x)>()

void advancedMacroFunctionsDemo() {
    std::cout << "=== 宏函数进阶演示 ===" << std::endl;
    
    // 带可变参数的宏
    PRINT_ARGS("Hello, %s!\n", "World");
    LOG_INFO("数值: %d, 字符串: %s, 浮点数: %.2f", 42, "test", 3.14);
    
    // 字符串化操作符
    int num = 100;
    std::cout << "STRINGIZE(num): " << STRINGIZE(num) << std::endl;
    std::cout << "TO_STRING(VERSION_MAJOR): " << TO_STRING(VERSION_MAJOR) << std::endl;
    
    // 连接操作符
    MAKE_VAR(1, 42);
    MAKE_VAR(2, 100);
    std::cout << "var_1: " << var_1 << ", var_2: " << var_2 << std::endl;
    
    // 宏嵌套
    std::cout << "ADD(5, 3): " << ADD(5, 3) << std::endl;
    std::cout << "ADD(ADD(2, 3), 4): " << ADD(ADD(2, 3), 4) << std::endl;
    
    // 泛型选择
    int i = 10;
    double d = 3.14;
    const char* str = "test";
    
    std::cout << "GENERIC_TYPE(i): " << GENERIC_TYPE(i) << std::endl;
    std::cout << "GENERIC_TYPE(d): " << GENERIC_TYPE(d) << std::endl;
    std::cout << "GENERIC_TYPE(str): " << GENERIC_TYPE(str) << std::endl;
    
    std::cout << std::endl;
}

// =============================================================================
// 5. 宏的作用域和#undef
// =============================================================================

void macroScopeDemo() {
    std::cout << "=== 宏的作用域和#undef演示 ===" << std::endl;
    
    #define TEMP_MACRO 500
    std::cout << "TEMP_MACRO: " << TEMP_MACRO << std::endl;
    
    // 取消宏定义
    #undef TEMP_MACRO
    
    // TEMP_MACRO 现在已未定义，以下行将编译错误
    // std::cout << "TEMP_MACRO after undef: " << TEMP_MACRO << std::endl;
    
    // 重新定义宏
    #define TEMP_MACRO 1000
    std::cout << "TEMP_MACRO after redefine: " << TEMP_MACRO << std::endl;
    
    #undef TEMP_MACRO
    
    // 演示宏的作用域
    std::cout << "宏只在定义后的代码中有效" << std::endl;
    
    std::cout << std::endl;
}

// =============================================================================
// 6. #line 和 #error
// =============================================================================

void lineErrorDemo() {
    std::cout << "=== #line 和 #error 演示 ===" << std::endl;
    
    // 注意：在C++20中，#line指令会影响后续所有代码的行号计算
    // 为避免影响其他部分，这里仅演示概念，不实际修改行号
    std::cout << "#line 指令可以更改当前行号和文件名，例如: #line 1000 \"custom_file.cpp\"" << std::endl;
    std::cout << "当前实际行号: " << __LINE__ << ", 文件名: " << __FILE__ << std::endl;
    
    // #error 指令用于生成编译错误
    // 以下行被注释，否则会导致编译失败
    // #error "这是一个编译错误演示"
    
    std::cout << "#error 可用于在特定条件下生成编译错误" << std::endl;
    std::cout << "例如：#error \"必须使用C++20标准\"" << std::endl;
    
    std::cout << std::endl;
}

// =============================================================================
// 7. 宏与类型安全
// =============================================================================

// 类型安全的宏（使用C++模板替代）
template <typename T>
constexpr T safeSquare(T x) {
    return x * x;
}

// 宏与模板对比
void macroTypeSafetyDemo() {
    std::cout << "=== 宏与类型安全演示 ===" << std::endl;
    
    // 宏的类型不安全示例
    int i = 5;
    double d = 3.14;
    
    std::cout << "SQUARE(i): " << SQUARE(i) << std::endl;
    std::cout << "SQUARE(d): " << SQUARE(d) << std::endl;
    
    // 宏的副作用问题
    int a = 5;
    std::cout << "SQUARE(a++): " << SQUARE(a++) << std::endl; // 注意：a被递增了两次！
    std::cout << "a after SQUARE(a++): " << a << std::endl;
    
    // 类型安全的模板函数
    a = 5;
    std::cout << "safeSquare(a++): " << safeSquare(a++) << std::endl; // a只递增一次
    std::cout << "a after safeSquare(a++): " << a << std::endl;
    
    std::cout << "模板函数提供更好的类型安全和无副作用" << std::endl;
    
    std::cout << std::endl;
}

// =============================================================================
// 8. C++20 特性与宏
// =============================================================================

// C++20 概念与宏结合
#ifdef __cpp_lib_concepts
#include <concepts>

#define REQUIRES_INTEGRAL typename = std::enable_if_t<std::is_integral_v<T>>

// 概念版本
#define REQUIRES_INTEGRAL_CONCEPT std::integral<T>

template <typename T> requires std::integral<T>
T safeAdd(T a, T b) {
    return a + b;
}

// 使用宏简化概念
#define CONCEPT_INTEGRAL std::integral
#define CONCEPT_FLOATING std::floating_point

template <typename T> requires CONCEPT_INTEGRAL<T>
void printIntegral(T value) {
    std::cout << "Integral value: " << value << std::endl;
}

#endif

// constexpr 函数与宏对比（移到外部）
constexpr double circleArea(double r) {
    return MACRO_PI * r * r;
}

void cpp20MacroDemo() {
    std::cout << "=== C++20 特性与宏结合演示 ===" << std::endl;
    
#ifdef __cpp_lib_concepts
    // 使用概念和宏
    printIntegral(42);
    printIntegral(100);
    
    std::cout << "safeAdd(5, 3): " << safeAdd(5, 3) << std::endl;
    
    // 静态断言与宏
    static_assert(VERSION_MAJOR >= 2, "需要版本2.0及以上");
    static_assert(VERSION_MINOR >= 0, "次要版本必须为非负");
    
    std::cout << "C++20 概念可以与宏结合使用，提高代码可读性" << std::endl;
#endif
    
    constexpr double area = circleArea(5.0);
    std::cout << "constexpr circleArea(5.0): " << area << std::endl;
    
    std::cout << "constexpr 函数提供编译时计算，且类型安全" << std::endl;
    
    std::cout << std::endl;
}

// =============================================================================
// 9. 宏的最佳实践
// =============================================================================

// 演示宏的最佳实践
// 5. 使用命名空间避免宏冲突（移到外部）
namespace Constants {
    constexpr double PI = 3.14159;
}

void macroBestPractices() {
    std::cout << "=== 宏的最佳实践演示 ===" << std::endl;
    
    // 1. 用括号包裹所有宏参数和整个宏体
    int x = 5, y = 3;
    std::cout << "ADD(x, y): " << ADD(x, y) << std::endl;
    std::cout << "ADD(x, y) with complex expression: " << ADD(x + 1, y + 2) << std::endl;
    
    // 2. 使用do-while(0)包装多语句宏
    int a = 10, b = 20;
    std::cout << "Before swap: a = " << a << ", b = " << b << std::endl;
    SWAP(a, b);
    std::cout << "After swap: a = " << a << ", b = " << b << std::endl;
    
    // 3. 避免宏的副作用
    int count = 0;
    // ADD(count++, count++) 会导致未定义行为
    
    // 4. 优先使用constexpr、enum或模板替代宏
    constexpr double PI_CONSTEXPR = 3.141592653589793;
    std::cout << "PI_CONSTEXPR: " << PI_CONSTEXPR << std::endl;
    
    enum class Color {
        RED, GREEN, BLUE
    };
    
    std::cout << "Constants::PI: " << Constants::PI << std::endl;
    
    std::cout << std::endl;
}

// =============================================================================
// 10. 包含守卫概念演示
// =============================================================================

// 注意：包含守卫通常只在头文件中使用，防止头文件被多次包含
// 在源文件中使用包含守卫没有实际意义

// 包含守卫的基本形式：
// #ifndef HEADER_FILE_NAME_H
// #define HEADER_FILE_NAME_H
// 
// // 头文件内容
// 
// #endif // HEADER_FILE_NAME_H

// 包含守卫可以防止头文件内容被多次包含，避免重定义错误
// C++20 还支持 #pragma once 指令，但它不是标准的一部分

// =============================================================================
// 主函数
// =============================================================================
int main() {
    // 配置Windows控制台为UTF-8编码，确保中文正常显示
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif
    
    std::cout << "=======================================================\n";
    std::cout << "            C++20 预处理器与宏完整演示程序\n";
    std::cout << "=======================================================\n";
    
    std::cout << "=== 基本宏定义演示 ===" << std::endl;
    std::cout << "MACRO_PI: " << MACRO_PI << std::endl;
    std::cout << "COMPANY_NAME: " << COMPANY_NAME << std::endl;
    std::cout << "VERSION: " << VERSION_MAJOR << "." << VERSION_MINOR << "." << VERSION_PATCH << std::endl;
    std::cout << "ADD(5, 3): " << ADD(5, 3) << std::endl;
    std::cout << "MUL(4, 6): " << MUL(4, 6) << std::endl;
    std::cout << "SQUARE(7): " << SQUARE(7) << std::endl;
    std::cout << std::endl;
    
    predefinedMacrosDemo();
    conditionalCompilationDemo();
    advancedMacroFunctionsDemo();
    macroScopeDemo();
    lineErrorDemo();
    macroTypeSafetyDemo();
    cpp20MacroDemo();
    macroBestPractices();
    
    std::cout << "=======================================================\n";
    std::cout << "               预处理器与宏演示程序结束！\n";
    std::cout << "=======================================================\n";
    
    return 0;
}