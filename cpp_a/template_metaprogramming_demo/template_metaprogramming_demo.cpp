// =============================================================================
// C++20 模板元编程基础演示程序
// 演示模板特化、类型特征、编译时计算
// =============================================================================

#include <iostream>
#include <type_traits>
#include <concepts>
#include <string>
#include <vector>

// 中文显示配置（Windows）
#ifdef _WIN32
#include <windows.h>
#endif

// =============================================================================
// 1. 模板特化演示
// =============================================================================

// 基本模板
template <typename T>
struct TypeInfo {
    static constexpr bool is_integral = false;
    static constexpr bool is_floating = false;
    static constexpr const char* name = "Unknown";
};

// 模板特化：int类型
template <> struct TypeInfo<int> {
    static constexpr bool is_integral = true;
    static constexpr bool is_floating = false;
    static constexpr const char* name = "int";
};

// 模板特化：double类型
template <> struct TypeInfo<double> {
    static constexpr bool is_integral = false;
    static constexpr bool is_floating = true;
    static constexpr const char* name = "double";
};

// 模板特化：std::string类型
template <> struct TypeInfo<std::string> {
    static constexpr bool is_integral = false;
    static constexpr bool is_floating = false;
    static constexpr const char* name = "std::string";
};

// 模板特化：const T类型
template <typename T> struct TypeInfo<const T> {
    static constexpr bool is_integral = TypeInfo<T>::is_integral;
    static constexpr bool is_floating = TypeInfo<T>::is_floating;
    static constexpr const char* name = "const ";
    static constexpr const char* full_name = "const ";
};

// 演示模板特化的使用
void typeInfoDemo() {
    std::cout << "=== 1. 模板特化演示 ===" << std::endl;
    
    std::cout << "TypeInfo<int>::name: " << TypeInfo<int>::name << std::endl;
    std::cout << "TypeInfo<int>::is_integral: " << TypeInfo<int>::is_integral << std::endl;
    
    std::cout << "TypeInfo<double>::name: " << TypeInfo<double>::name << std::endl;
    std::cout << "TypeInfo<double>::is_floating: " << TypeInfo<double>::is_floating << std::endl;
    
    std::cout << "TypeInfo<std::string>::name: " << TypeInfo<std::string>::name << std::endl;
    
    std::cout << std::endl;
}

// =============================================================================
// 2. 类型特征(Type Traits)演示
// =============================================================================

// 自定义类型特征：检查是否为指针类型
template <typename T> struct IsPointer {
    static constexpr bool value = false;
};

template <typename T> struct IsPointer<T*> {
    static constexpr bool value = true;
};

// 使用C++20概念简化类型约束
template <typename T>
concept Integral = std::is_integral_v<T>;

template <typename T>
concept FloatingPoint = std::is_floating_point_v<T>;

template <typename T>
concept Arithmetic = Integral<T> || FloatingPoint<T>;

// 使用类型特征的函数模板
template <typename T>
constexpr auto addValues(T a, T b) {
    static_assert(Arithmetic<T>, "类型必须是算术类型");
    return a + b;
}

// 使用enable_if进行条件编译
template <typename T>
std::enable_if_t<std::is_integral_v<T>, T> multiplyByTwo(T value) {
    return value * 2;
}

template <typename T>
std::enable_if_t<std::is_floating_point_v<T>, T> multiplyByTwo(T value) {
    return value * 2.0;
}

// 类型特征演示
void typeTraitsDemo() {
    std::cout << "=== 2. 类型特征(Type Traits)演示 ===" << std::endl;
    
    // 自定义类型特征
    std::cout << "IsPointer<int>::value: " << IsPointer<int>::value << std::endl;
    std::cout << "IsPointer<int*>::value: " << IsPointer<int*>::value << std::endl;
    std::cout << "IsPointer<const double*>::value: " << IsPointer<const double*>::value << std::endl;
    
    // C++标准库类型特征
    std::cout << "std::is_integral_v<int>: " << std::is_integral_v<int> << std::endl;
    std::cout << "std::is_floating_point_v<double>: " << std::is_floating_point_v<double> << std::endl;
    std::cout << "std::is_pointer_v<char*>: " << std::is_pointer_v<char*> << std::endl;
    std::cout << "std::is_const_v<const int>: " << std::is_const_v<const int> << std::endl;
    std::cout << "std::is_reference_v<int&>: " << std::is_reference_v<int&> << std::endl;
    
    // 使用enable_if的函数
    std::cout << "multiplyByTwo(10): " << multiplyByTwo(10) << std::endl;
    std::cout << "multiplyByTwo(3.14): " << multiplyByTwo(3.14) << std::endl;
    
    // 编译时检查类型
    static_assert(std::is_integral_v<int>, "int必须是整数类型");
    static_assert(std::is_floating_point_v<float>, "float必须是浮点类型");
    
    std::cout << std::endl;
}

// =============================================================================
// 3. 编译时计算演示
// =============================================================================

// 编译时阶乘计算（模板递归）
template <unsigned int N>
struct Factorial {
    static constexpr unsigned int value = N * Factorial<N - 1>::value;
};

// 模板特化：终止条件
template <>
struct Factorial<0> {
    static constexpr unsigned int value = 1;
};

// 编译时斐波那契数列
template <unsigned int N>
struct Fibonacci {
    static constexpr unsigned int value = Fibonacci<N - 1>::value + Fibonacci<N - 2>::value;
};

// 模板特化：终止条件
template <>
struct Fibonacci<0> {
    static constexpr unsigned int value = 0;
};

template <>
struct Fibonacci<1> {
    static constexpr unsigned int value = 1;
};

// C++20 constexpr函数：编译时计算
constexpr unsigned int factorial_constexpr(unsigned int n) {
    return n == 0 ? 1 : n * factorial_constexpr(n - 1);
}

// C++20 编译时循环（使用constexpr和条件表达式）
constexpr unsigned int sum_from_1_to_n(unsigned int n) {
    unsigned int result = 0;
    for (unsigned int i = 1; i <= n; ++i) {
        result += i;
    }
    return result;
}

// 编译时类型列表
template <typename... Ts> struct TypeList {};

// 计算类型列表大小
template <typename... Ts> struct TypeListSize {
    static constexpr size_t value = sizeof...(Ts);
};

// 编译时计算演示
void compileTimeCalculationDemo() {
    std::cout << "=== 3. 编译时计算演示 ===" << std::endl;
    
    // 模板递归阶乘
    constexpr unsigned int fact5 = Factorial<5>::value;
    std::cout << "Factorial<5>::value: " << fact5 << std::endl;
    
    // 模板递归斐波那契
    constexpr unsigned int fib10 = Fibonacci<10>::value;
    std::cout << "Fibonacci<10>::value: " << fib10 << std::endl;
    
    // constexpr函数阶乘
    constexpr unsigned int fact6 = factorial_constexpr(6);
    std::cout << "factorial_constexpr(6): " << fact6 << std::endl;
    
    // 编译时循环求和
    constexpr unsigned int sum10 = sum_from_1_to_n(10);
    std::cout << "sum_from_1_to_n(10): " << sum10 << std::endl;
    
    // 类型列表大小
    std::cout << "TypeListSize<int, double, std::string>::value: " << TypeListSize<int, double, std::string>::value << std::endl;
    
    // 编译时验证
    static_assert(Factorial<5>::value == 120, "5! 应该等于120");
    static_assert(factorial_constexpr(5) == 120, "5! 应该等于120");
    static_assert(sum_from_1_to_n(10) == 55, "1到10的和应该等于55");
    
    std::cout << std::endl;
}

// =============================================================================
// 4. C++20 概念与模板元编程结合
// =============================================================================

// 自定义概念：可打印类型
template <typename T>
concept Printable = requires(std::ostream& os, const T& t) {
    { os << t } -> std::same_as<std::ostream&>;
};

// 受限模板函数
template <Printable T>
void printValue(const T& value) {
    std::cout << "Printable value: " << value << std::endl;
}

// 概念与类型特征结合
template <typename T>
concept Container = requires(T t) {
    typename T::value_type;
    { t.begin() } -> std::input_iterator;
    { t.end() } -> std::input_iterator;
    { t.size() } -> std::convertible_to<size_t>;
};

// 容器元素求和（编译时验证）
template <Container C>
requires Arithmetic<typename C::value_type>
auto sumContainer(const C& container) {
    typename C::value_type sum = typename C::value_type();
    for (const auto& element : container) {
        sum += element;
    }
    return sum;
}

// C++20概念演示
void cpp20ConceptsDemo() {
    std::cout << "=== 4. C++20 概念与模板元编程结合演示 ===" << std::endl;
    
    // 可打印类型示例
    printValue(42);
    printValue(3.14);
    printValue(std::string("Hello C++20"));
    
    // 容器求和示例
    std::vector<int> vec = {1, 2, 3, 4, 5};
    auto sum = sumContainer(vec);
    std::cout << "sumContainer(vec): " << sum << std::endl;
    
    std::vector<double> vec_double = {1.1, 2.2, 3.3};
    auto sum_double = sumContainer(vec_double);
    std::cout << "sumContainer(vec_double): " << sum_double << std::endl;
    
    std::cout << std::endl;
}

// =============================================================================
// 5. 高级模板元编程：SFINAE（替换失败不是错误）
// =============================================================================

// 使用SFINAE检查类型是否有size()成员函数
template <typename T>
auto checkHasSize(T&& t) -> decltype(t.size(), std::true_type{}) {
    return std::true_type{};
}

std::false_type checkHasSize(...) {
    return std::false_type{};
}

// SFINAE演示
void sfinaeDemo() {
    std::cout << "=== 5. SFINAE演示 ===" << std::endl;
    
    std::vector<int> vec = {1, 2, 3};
    std::cout << "vec has size(): " << checkHasSize(vec).value << std::endl;
    
    int arr[] = {1, 2, 3, 4};
    std::cout << "array has size(): " << checkHasSize(arr).value << std::endl;
    
    int value = 42;
    std::cout << "int has size(): " << checkHasSize(value).value << std::endl;
    
    std::cout << std::endl;
}

// =============================================================================
// 6. 编译时字符串处理
// =============================================================================

// 编译时字符串长度计算
constexpr size_t strLength(const char* str) {
    return *str ? 1 + strLength(str + 1) : 0;
}

// 编译时字符串复制
constexpr void strCopy(char* dest, const char* src) {
    if (*src) {
        *dest = *src;
        strCopy(dest + 1, src + 1);
    } else {
        *dest = '\0';
    }
}

// 编译时字符串比较
constexpr bool strEqual(const char* str1, const char* str2) {
    return (*str1 == *str2) && (*str1 == '\0' || strEqual(str1 + 1, str2 + 1));
}

// 编译时字符串处理演示
void compileTimeStringDemo() {
    std::cout << "=== 6. 编译时字符串处理演示 ===" << std::endl;
    
    constexpr const char* hello = "Hello";
    constexpr const char* world = "World";
    
    constexpr size_t len_hello = strLength(hello);
    std::cout << "strLength(\"Hello\"): " << len_hello << std::endl;
    
    constexpr bool equal = strEqual(hello, world);
    std::cout << "strEqual(\"Hello\", \"World\"): " << equal << std::endl;
    
    constexpr bool equal_same = strEqual(hello, "Hello");
    std::cout << "strEqual(\"Hello\", \"Hello\"): " << equal_same << std::endl;
    
    // 编译时验证
    static_assert(strLength("Test") == 4, "\"Test\"长度应该为4");
    static_assert(strEqual("abc", "abc"), "相同字符串应该相等");
    
    std::cout << std::endl;
}

// =============================================================================
// 主函数
// =============================================================================
int main() {
    // 配置Windows控制台为UTF-8编码，确保中文正常显示
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif

    std::cout << "=======================================================" << std::endl;
    std::cout << "            C++20 模板元编程基础演示程序" << std::endl;
    std::cout << "=======================================================" << std::endl;
    
    typeInfoDemo();
    typeTraitsDemo();
    compileTimeCalculationDemo();
    cpp20ConceptsDemo();
    sfinaeDemo();
    compileTimeStringDemo();
    
    std::cout << "=======================================================" << std::endl;
    std::cout << "              模板元编程基础演示程序结束" << std::endl;
    std::cout << "=======================================================" << std::endl;
    
    return 0;
}
