#include <iostream>
#include <vector>
#include <string>
#include <array>
#include <list>
#include <map>
#include <set>
#include <algorithm>
#include <numeric>
#include <type_traits>
#include <concepts>
#include <format>
#include <optional>
#include <span>
#include <ranges>
#include <utility>
#include <memory>
#include <tuple>

// 演示泛型编程的命名空间
namespace generic_programming {

// 1. 基础模板编程 (Basic Template Programming)
// 简单的泛型函数
template <typename T>
T max_value(T a, T b) {
    return a > b ? a : b;
}

// 简单的泛型类
template <typename T>
class Box {
private:
    T value;
public:
    Box(T val) : value(std::move(val)) {}
    T get() const { return value; }
    void set(T val) { value = std::move(val); }
    
    // 泛型成员函数
    template <typename U>
    Box<U> convert() const {
        return Box<U>(static_cast<U>(value));
    }
};

void demo_basic_templates() {
    std::cout << "\n1. Basic Template Programming\n";
    std::cout << "-----------------------------\n";
    
    // 泛型函数
    std::cout << "max_value(1, 2): " << max_value(1, 2) << std::endl;
    std::cout << "max_value(3.14, 2.71): " << max_value(3.14, 2.71) << std::endl;
    std::cout << "max_value(\"apple\", \"banana\"): " << max_value(std::string("apple"), std::string("banana")) << std::endl;
    
    // 泛型类
    Box<int> int_box(42);
    std::cout << "int_box.get(): " << int_box.get() << std::endl;
    
    Box<double> double_box = int_box.convert<double>();
    std::cout << "double_box.get(): " << double_box.get() << std::endl;
    
    // 泛型类的显式实例化
    Box<std::vector<int>> vec_box(std::vector<int>{1, 2, 3});
    std::cout << "vec_box size: " << vec_box.get().size() << std::endl;
}

// 2. 概念 (Concepts) - C++20新特性
// 定义一个简单的概念：可打印类型
template <typename T>
concept Printable = requires(T t) {
    { std::cout << t } -> std::same_as<std::ostream&>;
};

// 定义算术类型概念
template <typename T>
concept Arithmetic = std::is_arithmetic_v<T>;

// 定义容器概念
template <typename T>
concept Container = requires(T t) {
    { t.begin() } -> std::input_or_output_iterator;
    { t.end() } -> std::input_or_output_iterator;
    { t.size() } -> std::convertible_to<std::size_t>;
};

// 定义可比较类型概念
template <typename T>
concept Comparable = requires(T a, T b) {
    { a < b } -> std::convertible_to<bool>;
    { a > b } -> std::convertible_to<bool>;
    { a == b } -> std::convertible_to<bool>;
};

// 使用概念约束的泛型函数
template <Printable T>
void print(const T& value) {
    std::cout << value << std::endl;
}

template <Arithmetic T>
T add(T a, T b) {
    return a + b;
}

template <Container T>
void print_container(const T& container) {
    std::cout << "Container elements: ";
    for (const auto& elem : container) {
        std::cout << elem << " ";
    }
    std::cout << std::endl;
    std::cout << "Container size: " << container.size() << std::endl;
}

template <Comparable T>
T find_max(const std::vector<T>& vec) {
    if (vec.empty()) {
        throw std::runtime_error("Empty vector");
    }
    return *std::max_element(vec.begin(), vec.end());
}

void demo_concepts() {
    std::cout << "\n2. Concepts (C++20)\n";
    std::cout << "-----------------------\n";
    
    // 可打印类型
    std::cout << "Printable types: " << std::endl;
    print(42);
    print(3.14);
    print(std::string("Hello, Concepts!"));
    // print(std::make_unique<int>(100)); // 编译错误，unique_ptr不可打印
    
    // 算术类型
    std::cout << "\nArithmetic types: " << std::endl;
    std::cout << "add(1, 2): " << add(1, 2) << std::endl;
    std::cout << "add(3.14, 2.71): " << add(3.14, 2.71) << std::endl;
    // add("1", "2"); // 编译错误，字符串不是算术类型
    
    // 容器类型
    std::cout << "\nContainer types: " << std::endl;
    std::vector<int> vec = {1, 2, 3, 4, 5};
    std::array<double, 3> arr = {1.1, 2.2, 3.3};
    std::list<std::string> list = {"apple", "banana", "cherry"};
    std::map<std::string, int> map = {{"one", 1}, {"two", 2}};
    
    print_container(vec);
    print_container(arr);
    print_container(list);
    // print_container(map); // 编译错误，map的value_type是pair，需要特殊处理
    
    // 可比较类型
    std::cout << "\nComparable types: " << std::endl;
    std::cout << "max element in vec: " << find_max(vec) << std::endl;
    
    // 标准库概念
    std::cout << "\nStandard library concepts: " << std::endl;
    static_assert(std::integral<int>);
    static_assert(std::floating_point<double>);
    static_assert(std::default_initializable<std::vector<int>>);
    static_assert(std::movable<std::string>);
    std::cout << "All static_asserts passed!" << std::endl;
}

// 3. Requires表达式 (Requires Expressions)
// 使用requires表达式的泛型函数
template <typename T>
void process(T value) {
    // 在函数体内使用requires
    if constexpr (requires { value.print(); }) {
        value.print();
    } else if constexpr (requires { std::cout << value; }) {
        std::cout << value << std::endl;
    } else {
        std::cout << "Cannot process this type" << std::endl;
    }
}

// 带有打印方法的类
class PrintableClass {
public:
    void print() const {
        std::cout << "PrintableClass::print() called" << std::endl;
    }
};

// 使用requires约束模板参数
template <typename T>
requires requires(T t) { t.begin(); t.end(); }
auto sum_elements(const T& container) {
    using value_type = typename T::value_type;
    return std::accumulate(container.begin(), container.end(), value_type{});
}

// 更复杂的requires表达式
template <typename T>
concept ComplexConcept = requires(T a, T b) {
    // 基本操作
    { a + b } -> std::same_as<T>;
    { a - b } -> std::same_as<T>;
    { a * b } -> std::same_as<T>;
    { a / b } -> std::same_as<T>;
    
    // 比较操作
    { a < b } -> std::convertible_to<bool>;
    { a > b } -> std::convertible_to<bool>;
    { a == b } -> std::convertible_to<bool>;
    
    // 默认构造和拷贝构造
    T{};
    T(a);
    
    // 赋值操作
    a = b;
};

template <ComplexConcept T>
T compute(T a, T b) {
    return (a + b) * (a - b);
}

void demo_requires_expressions() {
    std::cout << "\n3. Requires Expressions (C++20)\n";
    std::cout << "------------------------------\n";
    
    // 函数体内的requires
    std::cout << "Function body requires: " << std::endl;
    process(42);
    process("Hello");
    process(std::string("World"));
    process(PrintableClass{});
    
    // requires约束的函数
    std::cout << "\nRequires-constrained function: " << std::endl;
    std::vector<int> vec = {1, 2, 3, 4, 5};
    std::array<double, 3> arr = {1.1, 2.2, 3.3};
    std::cout << "sum_elements(vec): " << sum_elements(vec) << std::endl;
    std::cout << "sum_elements(arr): " << sum_elements(arr) << std::endl;
    
    // ComplexConcept
    std::cout << "\nComplexConcept: " << std::endl;
    std::cout << "compute(10, 5): " << compute(10, 5) << std::endl;
    std::cout << "compute(3.14, 2.71): " << compute(3.14, 2.71) << std::endl;
    // compute(std::string("a"), std::string("b")); // 编译错误，字符串不支持减法
}

// 4. 可变参数模板 (Variadic Templates)
// 基本的可变参数函数模板
template <typename T>
T sum(T first) {
    return first;
}

template <typename T, typename... Args>
T sum(T first, Args... args) {
    return first + sum(args...);
}

// 使用折叠表达式的可变参数函数 (C++17/C++20)
template <typename... Args>
auto sum_fold(Args... args) {
    return (... + args);
}

// 可变参数类模板
template <typename... Args>
class Tuple {
private:
    std::tuple<Args...> data;
public:
    Tuple(Args... args) : data(std::make_tuple(args...)) {}
    
    template <std::size_t I>
    auto get() const {
        return std::get<I>(data);
    }
    
    std::size_t size() const {
        return sizeof...(Args);
    }
};

// 可变参数模板特化
template <typename T>
void print_args(T arg) {
    std::cout << arg << std::endl;
}

template <typename T, typename... Args>
void print_args(T arg, Args... args) {
    std::cout << arg << ", ";
    print_args(args...);
}

void demo_variadic_templates() {
    std::cout << "\n4. Variadic Templates\n";
    std::cout << "----------------------\n";
    
    // 可变参数函数
    std::cout << "Variadic sum function: " << std::endl;
    std::cout << "sum(1, 2, 3, 4, 5): " << sum(1, 2, 3, 4, 5) << std::endl;
    std::cout << "sum(1.5, 2.5, 3.5): " << sum(1.5, 2.5, 3.5) << std::endl;
    
    // 折叠表达式
    std::cout << "\nFold expressions (C++17): " << std::endl;
    std::cout << "sum_fold(1, 2, 3, 4, 5): " << sum_fold(1, 2, 3, 4, 5) << std::endl;
    std::cout << "sum_fold(1.5, 2.5, 3.5): " << sum_fold(1.5, 2.5, 3.5) << std::endl;
    
    // 可变参数类
    std::cout << "\nVariadic class: " << std::endl;
    Tuple<int, std::string, double> tuple(42, "Hello", 3.14);
    std::cout << "tuple size: " << tuple.size() << std::endl;
    std::cout << "tuple.get<0>(): " << tuple.get<0>() << std::endl;
    std::cout << "tuple.get<1>(): " << tuple.get<1>() << std::endl;
    std::cout << "tuple.get<2>(): " << tuple.get<2>() << std::endl;
    
    // 可变参数打印
    std::cout << "\nPrinting multiple arguments: " << std::endl;
    print_args(1, 2, 3, "four", 5.5);
}

// 5. 模板特化和偏特化 (Template Specialization)
// 主模板
template <typename T>
struct TypeInfo {
    static constexpr bool is_integral = false;
    static constexpr bool is_floating = false;
    static constexpr bool is_string = false;
    static const char* name() { return "unknown"; }
};

// 特化：int
template <>
struct TypeInfo<int> {
    static constexpr bool is_integral = true;
    static constexpr bool is_floating = false;
    static constexpr bool is_string = false;
    static const char* name() { return "int"; }
};

// 特化：double
template <>
struct TypeInfo<double> {
    static constexpr bool is_integral = false;
    static constexpr bool is_floating = true;
    static constexpr bool is_string = false;
    static const char* name() { return "double"; }
};

// 特化：std::string
template <>
struct TypeInfo<std::string> {
    static constexpr bool is_integral = false;
    static constexpr bool is_floating = false;
    static constexpr bool is_string = true;
    static const char* name() { return "std::string"; }
};

// 偏特化：指针类型
template <typename T>
struct TypeInfo<T*> {
    static constexpr bool is_integral = false;
    static constexpr bool is_floating = false;
    static constexpr bool is_string = false;
    static const char* name() { return std::format("pointer to {}", TypeInfo<T>::name()).c_str(); }
};

// 偏特化：引用类型
template <typename T>
struct TypeInfo<T&> {
    static constexpr bool is_integral = TypeInfo<T>::is_integral;
    static constexpr bool is_floating = TypeInfo<T>::is_floating;
    static constexpr bool is_string = TypeInfo<T>::is_string;
    static const char* name() { return std::format("reference to {}", TypeInfo<T>::name()).c_str(); }
};

// 偏特化：const类型
template <typename T>
struct TypeInfo<const T> {
    static constexpr bool is_integral = TypeInfo<T>::is_integral;
    static constexpr bool is_floating = TypeInfo<T>::is_floating;
    static constexpr bool is_string = TypeInfo<T>::is_string;
    static const char* name() { return std::format("const {}", TypeInfo<T>::name()).c_str(); }
};

void demo_specialization() {
    std::cout << "\n5. Template Specialization\n";
    std::cout << "---------------------------\n";
    
    std::cout << "TypeInfo<int>: " << TypeInfo<int>::name() << std::endl;
    std::cout << "  is_integral: " << TypeInfo<int>::is_integral << std::endl;
    std::cout << "TypeInfo<double>: " << TypeInfo<double>::name() << std::endl;
    std::cout << "  is_floating: " << TypeInfo<double>::is_floating << std::endl;
    std::cout << "TypeInfo<std::string>: " << TypeInfo<std::string>::name() << std::endl;
    std::cout << "  is_string: " << TypeInfo<std::string>::is_string << std::endl;
    std::cout << "TypeInfo<int*>: " << TypeInfo<int*>::name() << std::endl;
    std::cout << "TypeInfo<const double>: " << TypeInfo<const double>::name() << std::endl;
    std::cout << "TypeInfo<std::string&>: " << TypeInfo<std::string&>::name() << std::endl;
    
    // 使用type traits
    std::cout << "\nUsing type traits: " << std::endl;
    std::cout << "std::is_integral_v<int>: " << std::is_integral_v<int> << std::endl;
    std::cout << "std::is_floating_point_v<double>: " << std::is_floating_point_v<double> << std::endl;
    std::cout << "std::is_pointer_v<int*>: " << std::is_pointer_v<int*> << std::endl;
    std::cout << "std::is_const_v<const int>: " << std::is_const_v<const int> << std::endl;
    std::cout << "std::is_reference_v<int&>: " << std::is_reference_v<int&> << std::endl;
}

// 6. 类型萃取 (Type Traits)
// 自定义类型萃取：检查是否有begin()方法
template <typename T, typename = void>
struct has_begin : std::false_type {};

template <typename T>
struct has_begin<T, std::void_t<decltype(std::declval<T>().begin())>> : std::true_type {};

// 自定义类型萃取：检查是否有end()方法
template <typename T, typename = void>
struct has_end : std::false_type {};

template <typename T>
struct has_end<T, std::void_t<decltype(std::declval<T>().end())>> : std::true_type {};

// 组合类型萃取：检查是否为可迭代类型
template <typename T>
struct is_iterable : std::conjunction<has_begin<T>, has_end<T>> {};

// 使用类型萃取的泛型函数
template <typename T>
void print_iterable_info(const T& /* obj */) {
    if constexpr (is_iterable<T>::value) {
        std::cout << "Type is iterable" << std::endl;
    } else {
        std::cout << "Type is not iterable" << std::endl;
    }
}

// 类型转换模板
template <typename To, typename From>
To safe_cast(From&& from) {
    if constexpr (std::is_convertible_v<From, To>) {
        return static_cast<To>(std::forward<From>(from));
    } else {
        throw std::runtime_error("Type conversion not allowed");
    }
}

void demo_type_traits() {
    std::cout << "\n6. Type Traits\n";
    std::cout << "----------------\n";
    
    // 自定义类型萃取
    std::cout << "Custom type traits: " << std::endl;
    std::vector<int> vec = {1, 2, 3};
    int x = 42;
    print_iterable_info(vec);
    print_iterable_info(x);
    
    std::cout << "\nis_iterable<std::vector<int>>: " << is_iterable<std::vector<int>>::value << std::endl;
    std::cout << "is_iterable<int>: " << is_iterable<int>::value << std::endl;
    std::cout << "is_iterable<std::string>: " << is_iterable<std::string>::value << std::endl;
    
    // 类型转换
    std::cout << "\nType conversion: " << std::endl;
    int i = 42;
    double d = safe_cast<double>(i);
    std::cout << "safe_cast<double>(42): " << d << std::endl;
    
    std::string s = "123";
    // int i2 = safe_cast<int>(s); // 抛出异常，字符串不能直接转换为int
    
    // 标准库类型萃取
    std::cout << "\nStandard library type traits: " << std::endl;
    std::cout << "std::is_same_v<int, int>: " << std::is_same_v<int, int> << std::endl;
    std::cout << "std::is_same_v<int, double>: " << std::is_same_v<int, double> << std::endl;
    std::cout << "std::is_base_of_v<std::ios_base, std::ostream>: " << std::is_base_of_v<std::ios_base, std::ostream> << std::endl;
    std::cout << "std::is_move_constructible_v<std::unique_ptr<int>>: " << std::is_move_constructible_v<std::unique_ptr<int>> << std::endl;
    std::cout << "std::is_copy_constructible_v<std::unique_ptr<int>>: " << std::is_copy_constructible_v<std::unique_ptr<int>> << std::endl;
}

// 7. 泛型算法 (Generic Algorithms)
void demo_generic_algorithms() {
    std::cout << "\n7. Generic Algorithms\n";
    std::cout << "----------------------\n";
    
    std::vector<int> vec = {5, 2, 8, 1, 9, 3, 7, 4, 6};
    
    // 排序
    std::sort(vec.begin(), vec.end());
    std::cout << "Sorted vector: ";
    for (int i : vec) {
        std::cout << i << " ";
    }
    std::cout << std::endl;
    
    // 反转
    std::reverse(vec.begin(), vec.end());
    std::cout << "Reversed vector: ";
    for (int i : vec) {
        std::cout << i << " ";
    }
    std::cout << std::endl;
    
    // 查找
    auto it = std::find(vec.begin(), vec.end(), 5);
    if (it != vec.end()) {
        std::cout << "Found 5 at position: " << std::distance(vec.begin(), it) << std::endl;
    }
    
    // 计数
    int count = std::count(vec.begin(), vec.end(), 5);
    std::cout << "Count of 5: " << count << std::endl;
    
    // 累加
    int sum = std::accumulate(vec.begin(), vec.end(), 0);
    std::cout << "Sum of vector elements: " << sum << std::endl;
    
    // 转换
    std::vector<std::string> str_vec;
    std::transform(vec.begin(), vec.end(), std::back_inserter(str_vec),
                  [](int i) { return std::to_string(i); });
    std::cout << "Converted to strings: ";
    for (const auto& s : str_vec) {
        std::cout << s << " ";
    }
    std::cout << std::endl;
    
    // C++20 ranges算法
    std::cout << "\nC++20 ranges algorithms: " << std::endl;
    std::vector<int> vec2 = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    
    // 过滤和转换
    auto result = vec2 | std::views::filter([](int i) { return i % 2 == 0; })
                      | std::views::transform([](int i) { return i * i; });
    
    std::cout << "Even squares: ";
    for (int i : result) {
        std::cout << i << " ";
    }
    std::cout << std::endl;
    
    // 范围排序
    std::ranges::sort(vec2);
    std::cout << "Sorted with ranges::sort: ";
    for (int i : vec2) {
        std::cout << i << " ";
    }
    std::cout << std::endl;
}

// 8. 约束的类模板 (Constrained Class Templates)
// 使用concept约束的类模板
template <Arithmetic T>
class MathVector {
private:
    std::vector<T> data;
public:
    MathVector(std::initializer_list<T> init) : data(init) {}
    
    // 向量加法
    MathVector operator+(const MathVector& other) const {
        if (data.size() != other.data.size()) {
            throw std::runtime_error("Vectors must be same size");
        }
        MathVector result(*this);
        for (std::size_t i = 0; i < data.size(); ++i) {
            result.data[i] += other.data[i];
        }
        return result;
    }
    
    // 向量点积
    T dot(const MathVector& other) const {
        if (data.size() != other.data.size()) {
            throw std::runtime_error("Vectors must be same size");
        }
        return std::inner_product(data.begin(), data.end(), other.data.begin(), T{});
    }
    
    // 标量乘法
    MathVector operator*(T scalar) const {
        MathVector result(*this);
        for (auto& elem : result.data) {
            elem *= scalar;
        }
        return result;
    }
    
    // 获取大小
    std::size_t size() const { return data.size(); }
    
    // 获取元素
    T operator[](std::size_t index) const { return data[index]; }
    T& operator[](std::size_t index) { return data[index]; }
    
    // 打印
    friend std::ostream& operator<<(std::ostream& os, const MathVector& vec) {
        os << "[";
        for (std::size_t i = 0; i < vec.data.size(); ++i) {
            if (i > 0) os << ", ";
            os << vec.data[i];
        }
        os << "]";
        return os;
    }
};

void demo_constrained_classes() {
    std::cout << "\n8. Constrained Class Templates\n";
    std::cout << "------------------------------\n";
    
    // 使用约束的类模板
    MathVector<int> v1{1, 2, 3};
    MathVector<int> v2{4, 5, 6};
    
    std::cout << "v1: " << v1 << std::endl;
    std::cout << "v2: " << v2 << std::endl;
    
    // 向量加法
    auto v3 = v1 + v2;
    std::cout << "v1 + v2: " << v3 << std::endl;
    
    // 向量点积
    auto dot = v1.dot(v2);
    std::cout << "v1 · v2: " << dot << std::endl;
    
    // 标量乘法
    auto v4 = v1 * 2;
    std::cout << "v1 * 2: " << v4 << std::endl;
    
    // 使用double类型
    MathVector<double> v5{1.1, 2.2, 3.3};
    MathVector<double> v6{4.4, 5.5, 6.6};
    std::cout << "v5: " << v5 << std::endl;
    std::cout << "v6: " << v6 << std::endl;
    std::cout << "v5 + v6: " << v5 + v6 << std::endl;
    std::cout << "v5 · v6: " << v5.dot(v6) << std::endl;
    
    // 错误：不能使用非算术类型
    // MathVector<std::string> v7{"a", "b", "c"}; // 编译错误，string不是算术类型
}

// 9. 模板元编程 (Template Metaprogramming)
// 编译期阶乘
template <int N>
struct Factorial {
    static constexpr int value = N * Factorial<N-1>::value;
};

// 特化：基本情况
template <>
struct Factorial<0> {
    static constexpr int value = 1;
};

// 编译期斐波那契数列
template <int N>
struct Fibonacci {
    static constexpr int value = Fibonacci<N-1>::value + Fibonacci<N-2>::value;
};

template <>
struct Fibonacci<0> {
    static constexpr int value = 0;
};

template <>
struct Fibonacci<1> {
    static constexpr int value = 1;
};

// 编译期类型列表
template <typename... Args>
struct TypeList {};

// 获取类型列表大小
template <typename TList>
struct ListSize {};

template <typename... Args>
struct ListSize<TypeList<Args...>> {
    static constexpr std::size_t value = sizeof...(Args);
};

// 获取类型列表中的第N个类型
template <std::size_t N, typename TList>
struct ListGet {};

template <typename Head, typename... Tail>
struct ListGet<0, TypeList<Head, Tail...>> {
    using type = Head;
};

template <std::size_t N, typename Head, typename... Tail>
struct ListGet<N, TypeList<Head, Tail...>> {
    using type = typename ListGet<N-1, TypeList<Tail...>>::type;
};

void demo_template_metaprogramming() {
    std::cout << "\n9. Template Metaprogramming\n";
    std::cout << "--------------------------\n";
    
    // 编译期阶乘
    std::cout << "Compile-time factorial: " << std::endl;
    std::cout << "Factorial<0>::value: " << Factorial<0>::value << std::endl;
    std::cout << "Factorial<5>::value: " << Factorial<5>::value << std::endl;
    std::cout << "Factorial<10>::value: " << Factorial<10>::value << std::endl;
    
    // 编译期斐波那契
    std::cout << "\nCompile-time Fibonacci: " << std::endl;
    std::cout << "Fibonacci<0>::value: " << Fibonacci<0>::value << std::endl;
    std::cout << "Fibonacci<1>::value: " << Fibonacci<1>::value << std::endl;
    std::cout << "Fibonacci<5>::value: " << Fibonacci<5>::value << std::endl;
    std::cout << "Fibonacci<10>::value: " << Fibonacci<10>::value << std::endl;
    
    // 编译期类型列表
    std::cout << "\nCompile-time type list: " << std::endl;
    using MyTypeList = TypeList<int, double, std::string>;
    std::cout << "ListSize<MyTypeList>::value: " << ListSize<MyTypeList>::value << std::endl;
    
    using FirstType = ListGet<0, MyTypeList>::type;
    using SecondType = ListGet<1, MyTypeList>::type;
    using ThirdType = ListGet<2, MyTypeList>::type;
    
    std::cout << "First type: " << TypeInfo<FirstType>::name() << std::endl;
    std::cout << "Second type: " << TypeInfo<SecondType>::name() << std::endl;
    std::cout << "Third type: " << TypeInfo<ThirdType>::name() << std::endl;
}

// 10. 最佳实践和约定 (Best Practices & Conventions)
void demo_best_practices() {
    std::cout << "\n10. Best Practices & Conventions\n";
    std::cout << "--------------------------------\n";
    
    std::cout << "Generic Programming Best Practices:\n";
    std::cout << "=================================\n";
    std::cout << "1. Prefer concepts over SFINAE for constraints\n";
    std::cout << "2. Use requires expressions for complex constraints\n";
    std::cout << "3. Prefer constexpr over runtime calculations when possible\n";
    std::cout << "4. Use type traits for compile-time type checking\n";
    std::cout << "5. Prefer forward declarations for template parameters\n";
    std::cout << "6. Use std::forward for perfect forwarding\n";
    std::cout << "7. Prefer template aliases for complex types\n";
    std::cout << "8. Use static_assert for compile-time validation\n";
    std::cout << "9. Prefer std::enable_if_t over std::enable_if\n";
    std::cout << "10. Use std::decay_t for type normalization\n";
    std::cout << "11. Avoid unnecessary template instantiations\n";
    std::cout << "12. Use concepts to improve error messages\n";
    std::cout << "13. Prefer fold expressions over recursive templates\n";
    std::cout << "14. Use span and string_view for safer views\n";
    std::cout << "15. Follow the rule of three/five/zero for template classes\n";
    std::cout << "=================================\n";
}

} // namespace generic_programming

// 主函数
int main() {
    std::cout << "=== C++20 Generic Programming Demonstration ===\n\n";
    
    // 调用各个演示函数
    generic_programming::demo_basic_templates();
    generic_programming::demo_concepts();
    generic_programming::demo_requires_expressions();
    generic_programming::demo_variadic_templates();
    generic_programming::demo_specialization();
    generic_programming::demo_type_traits();
    generic_programming::demo_generic_algorithms();
    generic_programming::demo_constrained_classes();
    generic_programming::demo_template_metaprogramming();
    generic_programming::demo_best_practices();
    
    std::cout << "\n=== Demonstration Complete ===\n";
    return 0;
}