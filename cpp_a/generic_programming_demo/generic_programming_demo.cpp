#include <iostream>
#include <string>
#include <vector>
#include <array>
#include <type_traits>
#include <concepts>
#include <utility>
#include <tuple>
#include <algorithm>
#include <memory>

// ========== 1. 概念定义 (C++20) ==========
// 数值类型概念
template <typename T>
concept Numeric = std::integral<T> || std::floating_point<T>;

// 可打印类型概念
template <typename T>
concept Printable = requires(T t) {
    { std::cout << t } -> std::same_as<std::ostream&>;
};

// 比较类型概念
template <typename T>
concept Comparable = requires(T a, T b) {
    { a < b } -> std::same_as<bool>;
    { a > b } -> std::same_as<bool>;
    { a == b } -> std::same_as<bool>;
};

// 迭代器概念
template <typename I>
concept Iterator = requires(I i) {
    { *i };
    { ++i } -> std::same_as<I&>;
    { i++ };
    { i != i } -> std::same_as<bool>;
};

// ========== 2. 模板函数演示 ==========
// 2.1 基本模板函数
template <typename T>
T maxValue(T a, T b) {
    return (a > b) ? a : b;
}

// 2.2 约束模板函数 (C++20)
template <Comparable T>
T constrainedMax(T a, T b) {
    return (a > b) ? a : b;
}

// 2.3 模板函数重载
template <typename T>
void print(const T& value) {
    std::cout << "通用模板: " << value << std::endl;
}

// 模板函数重载 - 针对字符串类型
void print(const std::string& str) {
    std::cout << "字符串特化: " << str << std::endl;
}

// 模板函数重载 - 针对指针类型
template <typename T>
void print(const T* ptr) {
    if (ptr) {
        std::cout << "指针特化: " << *ptr << std::endl;
    } else {
        std::cout << "指针特化: nullptr" << std::endl;
    }
}

// 2.4 带默认模板参数的函数
template <typename T = int>
T defaultValue() {
    return T{};
}

// 2.5 模板函数与requires子句
template <typename T>
requires Numeric<T>
double square(T value) {
    return static_cast<double>(value) * static_cast<double>(value);
}

// ========== 3. 模板类演示 ==========
// 3.1 基本模板类
template <typename T, size_t Capacity = 100>
class StaticArray {
private:
    T elements[Capacity];
    size_t size;

public:
    // 构造函数
    StaticArray() : size(0) {
        std::cout << "[StaticArray] 构造函数调用，容量: " << Capacity << std::endl;
    }

    // 添加元素
    void push_back(const T& value) {
        if (size < Capacity) {
            elements[size++] = value;
        }
    }

    // 获取元素
    T& operator[](size_t index) {
        return elements[index];
    }

    // 获取元素 (const版本)
    const T& operator[](size_t index) const {
        return elements[index];
    }

    // 获取大小
    size_t getSize() const {
        return size;
    }

    // 获取容量
    static constexpr size_t getCapacity() {
        return Capacity;
    }
};

// 3.2 模板类特化 - 针对bool类型
template <size_t Capacity>
class StaticArray<bool, Capacity> {
private:
    std::array<uint8_t, (Capacity + 7) / 8> elements;
    size_t size;

public:
    StaticArray() : size(0) {
        elements.fill(0);
        std::cout << "[StaticArray<bool>] 特化构造函数调用，容量: " << Capacity << std::endl;
    }

    void push_back(bool value) {
        if (size < Capacity) {
            size_t byteIndex = size / 8;
            size_t bitIndex = size % 8;
            if (value) {
                elements[byteIndex] |= (1 << bitIndex);
            } else {
                elements[byteIndex] &= ~(1 << bitIndex);
            }
            size++;
        }
    }

    bool operator[](size_t index) const {
        size_t byteIndex = index / 8;
        size_t bitIndex = index % 8;
        return (elements[byteIndex] & (1 << bitIndex)) != 0;
    }

    size_t getSize() const {
        return size;
    }

    static constexpr size_t getCapacity() {
        return Capacity;
    }
};

// 3.3 类模板的成员模板
template <typename T>
class Wrapper {
private:
    T value;

public:
    explicit Wrapper(T value) : value(std::move(value)) {}

    // 成员模板
    template <typename U>
    Wrapper<U> convertTo() const {
        return Wrapper<U>(static_cast<U>(value));
    }

    T getValue() const {
        return value;
    }
};

// ========== 4. 可变参数模板 ==========
// 4.1 可变参数模板函数 (递归)
template <typename T>
void variadicPrint(const T& first) {
    std::cout << first << std::endl;
}

template <typename T, typename... Args>
void variadicPrint(const T& first, const Args&... args) {
    std::cout << first << ", ";
    variadicPrint(args...);
}

// 4.2 折叠表达式 (C++17)
template <typename... Args>
void foldPrint(const Args&... args) {
    (std::cout << ... << args) << std::endl;
}

template <typename... Args>
void foldPrintWithSeparator(const Args&... args) {
    (std::cout << ... << (std::cout << ", " << args)) << std::endl;
}

// 4.3 可变参数模板类
template <typename... Ts>
class TuplePrinter {
public:
    static void print(const std::tuple<Ts...>& tup) {
        printHelper(tup, std::index_sequence_for<Ts...>{});
    }

private:
    // 辅助函数
    template <typename Tuple, size_t... Is>
    static void printHelper(const Tuple& tup, std::index_sequence<Is...>) {
        ((std::cout << (Is == 0 ? "" : ", ") << std::get<Is>(tup)), ...);
        std::cout << std::endl;
    }
};

// ========== 5. 模板元编程 ==========
// 5.1 编译时计算 - 阶乘
template <size_t N>
struct Factorial {
    static constexpr size_t value = N * Factorial<N - 1>::value;
};

// 特化 - 基础情况
template <>
struct Factorial<0> {
    static constexpr size_t value = 1;
};

// 5.2 类型转换元函数
template <typename T>
struct RemoveReference {
    using type = T;
};

template <typename T>
struct RemoveReference<T&> {
    using type = T;
};

template <typename T>
struct RemoveReference<T&&> {
    using type = T;
};

// 类型转换元函数的别名模板
template <typename T>
using RemoveReference_t = typename RemoveReference<T>::type;

// 5.3 条件类型选择
template <bool B, typename T, typename U>
struct Conditional {
    using type = T;
};

template <typename T, typename U>
struct Conditional<false, T, U> {
    using type = U;
};

template <bool B, typename T, typename U>
using Conditional_t = typename Conditional<B, T, U>::type;

// ========== 6. 泛型Lambda (C++14) ==========
void genericLambdaDemo() {
    std::cout << "\n========== 泛型Lambda 演示 ==========" << std::endl;
    
    // 基本泛型Lambda
    auto identity = [](auto x) {
        return x;
    };
    
    std::cout << "identity(42): " << identity(42) << std::endl;
    std::cout << "identity(3.14): " << identity(3.14) << std::endl;
    std::cout << "identity(\"Hello\"): " << identity("Hello") << std::endl;
    
    // 约束泛型Lambda (C++20)
    auto constrainedLambda = [](Numeric auto x, Numeric auto y) {
        return x + y;
    };
    
    std::cout << "constrainedLambda(10, 20): " << constrainedLambda(10, 20) << std::endl;
    std::cout << "constrainedLambda(3.14, 2.71): " << constrainedLambda(3.14, 2.71) << std::endl;
    
    // 可变泛型Lambda
    auto variadicLambda = [](auto... args) {
        return (args + ...);
    };
    
    std::cout << "variadicLambda(1, 2, 3, 4, 5): " << variadicLambda(1, 2, 3, 4, 5) << std::endl;
}

// ========== 7. 模板别名 ==========
// 模板别名 - 简化类型定义
template <typename T>
using VectorPtr = std::vector<std::shared_ptr<T>>;

// 模板别名 - 简化函数指针
template <typename T, typename R, typename... Args>
using FunctionPtr = R (*)(Args...);

// ========== 8. 约束和概念的高级用法 ==========
// 可加类型概念
template <typename T>
concept Addable = requires(T a, T b) {
    { a + b } -> std::convertible_to<T>;
};

// 可减类型概念
template <typename T>
concept Subtractable = requires(T a, T b) {
    { a - b } -> std::convertible_to<T>;
};

// 算术类型概念
template <typename T>
concept Arithmetic = Addable<T> && Subtractable<T> && Numeric<T>;

// 约束模板函数
template <Arithmetic T>
T calculateSum(const std::vector<T>& vec) {
    T sum = T{};
    for (const auto& elem : vec) {
        sum += elem;
    }
    return sum;
}

// ========== 9. 编译时测试 ==========
static_assert(Factorial<5>::value == 120, "5! 应该等于 120");
static_assert(Factorial<10>::value == 3628800, "10! 应该等于 3628800");
static_assert(std::is_same_v<Conditional_t<true, int, double>, int>, "条件类型选择错误");
static_assert(std::is_same_v<Conditional_t<false, int, double>, double>, "条件类型选择错误");

// ========== 10. 主演示函数 ==========
int main() {
    std::cout << "========================================================" << std::endl;
    std::cout << "            C++20 泛型编程完整演示程序" << std::endl;
    std::cout << "========================================================" << std::endl;
    
    // ========== 模板函数演示 ==========
    std::cout << "\n========== 模板函数演示 ==========" << std::endl;
    
    // 基本模板函数
    std::cout << "maxValue(10, 20): " << maxValue(10, 20) << std::endl;
    std::cout << "maxValue(3.14, 2.71): " << maxValue(3.14, 2.71) << std::endl;
    std::cout << "maxValue(\"apple\", \"banana\"): " << maxValue(std::string("apple"), std::string("banana")) << std::endl;
    
    // 约束模板函数
    std::cout << "constrainedMax(100, 200): " << constrainedMax(100, 200) << std::endl;
    
    // 模板函数重载
    print(42);
    print("Hello, World!");
    int x = 100;
    print(&x);
    print(nullptr);
    
    // 默认模板参数
    std::cout << "defaultValue<int>(): " << defaultValue<int>() << std::endl;
    std::cout << "defaultValue<double>(): " << defaultValue<double>() << std::endl;
    std::cout << "defaultValue<>(): " << defaultValue<>() << std::endl;
    
    // requires子句
    std::cout << "square(5): " << square(5) << std::endl;
    std::cout << "square(3.14): " << square(3.14) << std::endl;
    
    // ========== 模板类演示 ==========
    std::cout << "\n========== 模板类演示 ==========" << std::endl;
    
    // 基本模板类
    StaticArray<int, 5> intArray;
    intArray.push_back(1);
    intArray.push_back(2);
    intArray.push_back(3);
    
    std::cout << "intArray 内容: ";
    for (size_t i = 0; i < intArray.getSize(); i++) {
        std::cout << intArray[i] << " ";
    }
    std::cout << std::endl;
    
    // 模板类特化
    StaticArray<bool, 10> boolArray;
    boolArray.push_back(true);
    boolArray.push_back(false);
    boolArray.push_back(true);
    
    std::cout << "boolArray 内容: ";
    for (size_t i = 0; i < boolArray.getSize(); i++) {
        std::cout << (boolArray[i] ? "true" : "false") << " ";
    }
    std::cout << std::endl;
    
    // 成员模板
    Wrapper<int> intWrapper(42);
    auto doubleWrapper = intWrapper.convertTo<double>();
    std::cout << "intWrapper: " << intWrapper.getValue() << std::endl;
    std::cout << "doubleWrapper: " << doubleWrapper.getValue() << std::endl;
    
    // ========== 可变参数模板演示 ==========
    std::cout << "\n========== 可变参数模板演示 ==========" << std::endl;
    
    // 递归可变参数模板函数
    variadicPrint(1, 2, 3, "Hello", 3.14);
    
    // 折叠表达式
    foldPrint("Hello", " ", "World", "!", " ", 2024);
    
    // 元组打印
    auto tup = std::make_tuple(1, "apple", 3.14, true);
    std::cout << "元组内容: ";
    TuplePrinter<int, std::string, double, bool>::print(tup);
    
    // ========== 模板元编程演示 ==========
    std::cout << "\n========== 模板元编程演示 ==========" << std::endl;
    
    // 编译时阶乘
    std::cout << "编译时计算 5! = " << Factorial<5>::value << std::endl;
    std::cout << "编译时计算 10! = " << Factorial<10>::value << std::endl;
    
    // 类型转换元函数
    std::cout << "RemoveReference_t<int>: " << typeid(RemoveReference_t<int>).name() << std::endl;
    std::cout << "RemoveReference_t<int&>: " << typeid(RemoveReference_t<int&>).name() << std::endl;
    std::cout << "RemoveReference_t<int&&>: " << typeid(RemoveReference_t<int&&>).name() << std::endl;
    
    // ========== 泛型Lambda演示 ==========
    genericLambdaDemo();
    
    // ========== 模板别名演示 ==========
    std::cout << "\n========== 模板别名演示 ==========" << std::endl;
    
    // 向量指针别名
    VectorPtr<int> vecPtr;
    vecPtr.push_back(std::make_shared<int>(42));
    vecPtr.push_back(std::make_shared<int>(100));
    
    std::cout << "vecPtr 内容: ";
    for (const auto& ptr : vecPtr) {
        std::cout << *ptr << " ";
    }
    std::cout << std::endl;
    
    // ========== 约束和概念的高级用法 ==========
    std::cout << "\n========== 约束和概念的高级用法 ==========" << std::endl;
    
    std::vector<int> intVec = {1, 2, 3, 4, 5};
    std::vector<double> doubleVec = {1.1, 2.2, 3.3, 4.4, 5.5};
    
    std::cout << "intVec 总和: " << calculateSum(intVec) << std::endl;
    std::cout << "doubleVec 总和: " << calculateSum(doubleVec) << std::endl;
    
    // ========== 结束 ==========
    std::cout << "\n========================================================" << std::endl;
    std::cout << "               泛型编程演示程序结束！" << std::endl;
    std::cout << "========================================================" << std::endl;
    
    return 0;
}