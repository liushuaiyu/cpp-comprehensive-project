#include <iostream>
#include <vector>
#include <string>
#include <tuple>
#include <array>
#include <map>
#include <optional>
#include <string_view>
#include <filesystem>
#include <algorithm>
#include <numeric>
#include <iterator>
#include <cmath>
#include <type_traits>
#include <fstream>

// 演示C++17新特性的命名空间
namespace cpp17_features {

// 模板声明移到命名空间作用域
// 自定义类的CTAD示例
namespace ctad_example {
    template <typename T, typename U>
    struct MyPair {
        T first;
        U second;
        MyPair(T t, U u) : first(std::move(t)), second(std::move(u)) {}
    };
    
    // 隐式推导指南
    template <typename T, typename U>
    MyPair(T, U) -> MyPair<T, U>;
}

// 变量模板移到命名空间作用域
template <typename T>
constexpr T pi = T(3.14159265358979323846);

template <typename T>
constexpr T area_of_circle(T r) {
    return pi<T> * r * r;
}

template <typename T>
constexpr bool is_integral = std::is_integral_v<T>;

// 模板参数使用auto的示例
template <auto N> 
struct Number {
    static constexpr auto value = N;
};

template <auto... Values>
auto sum_values() {
    return (Values + ...);
}

// 编译期类型转换模板
template <typename T, typename U>
auto safe_cast(U value) {
    if constexpr (std::is_convertible_v<U, T>) {
        return static_cast<T>(value);
    } else {
        return T{};
    }
}

// 编译期函数重载模板
template <typename T>
auto process(T value) {
    if constexpr (std::is_integral_v<T>) {
        return value * 2;
    } else if constexpr (std::is_floating_point_v<T>) {
        return value * 3.14;
    } else if constexpr (std::is_same_v<T, std::string> || std::is_same_v<T, std::string_view>) {
        return std::string(value) + " processed";
    } else {
        return value;
    }
}

// [[nodiscard]]函数移到命名空间作用域
[[nodiscard]] int calculate_value() {
    return 42;
}

// 1. 结构化绑定 (Structured Bindings)
void demo_structured_bindings() {
    std::cout << "\n1. Structured Bindings\n";
    std::cout << "-------------------\n";
    
    // 绑定tuple元素
    std::tuple<int, std::string, double> t(42, "hello", 3.14);
    auto [id, name, value] = t;
    std::cout << "Tuple elements: " << id << ", " << name << ", " << value << std::endl;
    
    // 绑定数组元素
    int arr[] = {1, 2, 3};
    auto [a, b, c] = arr;
    std::cout << "Array elements: " << a << ", " << b << ", " << c << std::endl;
    
    // 绑定pair元素
    std::pair<std::string, int> p("apple", 5);
    auto [fruit, count] = p;
    std::cout << "Pair elements: " << fruit << ", " << count << std::endl;
    
    // 绑定map的键值对
    std::map<std::string, int> m = {{"one", 1}, {"two", 2}};
    for (const auto& [key, val] : m) {
        std::cout << "Map entry: " << key << ": " << val << std::endl;
    }
    
    // 绑定自定义结构体
    struct Point { int x, y; };
    Point pt{10, 20};
    auto [x, y] = pt;
    std::cout << "Point coordinates: (" << x << ", " << y << ")" << std::endl;
}

// 2. if constexpr
void demo_if_constexpr() {
    std::cout << "\n2. if constexpr\n";
    std::cout << "-------------\n";
    
    auto print_type = [](auto value) {
        if constexpr (std::is_integral_v<decltype(value)>) {
            std::cout << "Integral type: " << value << std::endl;
        } else if constexpr (std::is_floating_point_v<decltype(value)>) {
            std::cout << "Floating point type: " << value << std::endl;
        } else if constexpr (std::is_same_v<decltype(value), std::string>) {
            std::cout << "String type: " << value << std::endl;
        } else {
            std::cout << "Other type" << std::endl;
        }
    };
    
    print_type(42);
    print_type(3.14);
    print_type(std::string("hello"));
    print_type(100L);
}

// 3. 折叠表达式 (Fold Expressions)
void demo_fold_expressions() {
    std::cout << "\n3. Fold Expressions\n";
    std::cout << "----------------\n";
    
    // 一元右折叠：(a1 + (a2 + (a3 + a4)))
    auto sum = [](auto... args) {
        return (args + ...);
    };
    
    // 一元左折叠：((((a1 + a2) + a3) + a4) + a5)
    auto sum_left = [](auto... args) {
        return (... + args);
    };
    
    // 二元右折叠：(a1 + (a2 + (a3 + (a4 + 0))))
    auto sum_with_init = [](auto... args) {
        return (args + ... + 0);
    };
    
    std::cout << "Sum (right fold): " << sum(1, 2, 3, 4) << std::endl;
    std::cout << "Sum (left fold): " << sum_left(1, 2, 3, 4, 5) << std::endl;
    std::cout << "Sum with init: " << sum_with_init() << std::endl; // 空参数列表
    std::cout << "Sum with init: " << sum_with_init(1, 2, 3) << std::endl;
    
    // 其他操作符的折叠表达式
    auto product = [](auto... args) {
        return (args * ... * 1);
    };
    
    auto concat = [](const auto&... args) {
        std::string result;
        (result += ... += args);
        return result;
    };
    
    std::cout << "Product: " << product(2, 3, 4) << std::endl;
    std::cout << "Concatenated string: " << concat("Hello", ", ", "C++17", "!") << std::endl;
}

// 4. 类模板参数推导 (CTAD)
void demo_class_template_argument_deduction() {
    std::cout << "\n4. Class Template Argument Deduction (CTAD)\n";
    std::cout << "--------------------------------------\n";
    
    // 不需要显式指定模板参数
    std::pair p(1, "hello"); // 推导为 std::pair<int, const char*>
    std::tuple t(42, 3.14, "world"); // 推导为 std::tuple<int, double, const char*>
    std::array arr{1, 2, 3, 4, 5}; // 推导为 std::array<int, 5>
    std::vector v{1, 2, 3, 4}; // 推导为 std::vector<int>
    
    std::cout << "Pair: " << p.first << ", " << p.second << std::endl;
    std::cout << "Tuple elements: " << std::get<0>(t) << ", " << std::get<1>(t) << ", " << std::get<2>(t) << std::endl;
    std::cout << "Array size: " << arr.size() << std::endl;
    std::cout << "Vector size: " << v.size() << std::endl;
    
    // 自定义类的CTAD
    ctad_example::MyPair mp(10, "test"); // 推导为 MyPair<int, const char*>
    std::cout << "MyPair: " << mp.first << ", " << mp.second << std::endl;
}

// 5. inline变量
// inline变量在C++17中用于头文件定义，这里演示其用法
inline const int global_inline_var = 42;
inline constexpr double PI = 3.141592653589793;

// 类的inline静态变量示例
class InlineStaticExample {
public:
    inline static int static_member = 100;
};

void demo_inline_variables() {
    std::cout << "\n5. inline Variables\n";
    std::cout << "----------------\n";
    
    // 使用命名空间作用域的inline变量
    std::cout << "Global inline variable: " << global_inline_var << std::endl;
    std::cout << "Inline constexpr PI: " << PI << std::endl;
    
    // 类的inline静态变量
    std::cout << "Class inline static member: " << InlineStaticExample::static_member << std::endl;
    InlineStaticExample::static_member = 200;
    std::cout << "Updated static member: " << InlineStaticExample::static_member << std::endl;
}

// 6. 条件分支初始化 (if with initializer)
void demo_if_with_initializer() {
    std::cout << "\n6. if with Initializer\n";
    std::cout << "-------------------\n";
    
    // if语句中初始化变量
    std::vector<int> vec = {1, 2, 3, 4, 5};
    if (auto it = std::find(vec.begin(), vec.end(), 3); it != vec.end()) {
        std::cout << "Found element: " << *it << " at position: " << std::distance(vec.begin(), it) << std::endl;
    } else {
        std::cout << "Element not found" << std::endl;
    }
    
    // switch语句中初始化变量
    int value = 2;
    switch (auto temp = value * 2; temp) {
        case 4:
            std::cout << "Case 4: " << temp << std::endl;
            break;
        default:
            std::cout << "Default case: " << temp << std::endl;
            break;
    }
    
    // 在lambda中使用
    auto func = [](int x) {
        if (auto y = x * x; y > 10) {
            return y;
        } else {
            return x;
        }
    };
    
    std::cout << "func(3): " << func(3) << std::endl; // 3*3=9 <=10, 返回3
    std::cout << "func(4): " << func(4) << std::endl; // 4*4=16 >10, 返回16
}

// 7. 字符串视图 (std::string_view)
void demo_string_view() {
    std::cout << "\n7. std::string_view\n";
    std::cout << "----------------\n";
    
    const char* cstr = "Hello, C++17!";
    std::string str = "Hello, C++17!";
    
    // 从C字符串创建string_view
    std::string_view sv1(cstr);
    // 从std::string创建string_view
    std::string_view sv2(str);
    // 直接创建string_view
    std::string_view sv3 = "Hello, C++17!";
    
    std::cout << "sv1: " << sv1 << std::endl;
    std::cout << "sv2: " << sv2 << std::endl;
    std::cout << "sv3: " << sv3 << std::endl;
    
    // 视图操作 - C++17兼容
    std::cout << "sv1.substr(7, 5): " << sv1.substr(7, 5) << std::endl; // "C++17"
    std::cout << "sv1.size(): " << sv1.size() << std::endl;
    
    // C++17中没有starts_with和ends_with，使用substr替代
    bool starts_with_hello = sv1.substr(0, 5) == "Hello";
    bool ends_with_17 = sv1.substr(sv1.size() - 3) == "17!";
    std::cout << "sv1 starts with \"Hello\": " << starts_with_hello << std::endl;
    std::cout << "sv1 ends with \"17!\": " << ends_with_17 << std::endl;
    
    // 不复制字符串，提高性能
    auto process_string = [](std::string_view sv) {
        // 处理字符串，无需复制
        return sv.substr(0, 5);
    };
    
    std::cout << "Processed string: " << process_string(str) << std::endl;
    std::cout << "Original string remains: " << str << std::endl;
}

// 8. std::optional
void demo_optional() {
    std::cout << "\n8. std::optional\n";
    std::cout << "----------------\n";
    
    // 创建optional
    std::optional<int> opt1;
    std::optional<int> opt2 = 42;
    std::optional<int> opt3 = std::nullopt;
    
    std::cout << "opt1 has value: " << opt1.has_value() << std::endl;
    std::cout << "opt2 has value: " << opt2.has_value() << std::endl;
    std::cout << "opt3 has value: " << opt3.has_value() << std::endl;
    
    // 访问值
    if (opt2) {
        std::cout << "opt2 value: " << *opt2 << std::endl;
    }
    
    // 使用value_or获取值或默认值
    std::cout << "opt1 value_or(0): " << opt1.value_or(0) << std::endl;
    std::cout << "opt2 value_or(0): " << opt2.value_or(0) << std::endl;
    
    // 返回optional的函数
    auto find_in_vector = [](const std::vector<int>& vec, int value) -> std::optional<size_t> {
        auto it = std::find(vec.begin(), vec.end(), value);
        if (it != vec.end()) {
            return std::distance(vec.begin(), it);
        }
        return std::nullopt;
    };
    
    std::vector<int> vec = {1, 3, 5, 7, 9};
    auto result = find_in_vector(vec, 5);
    if (result) {
        std::cout << "Found at index: " << *result << std::endl;
    } else {
        std::cout << "Not found" << std::endl;
    }
    
    result = find_in_vector(vec, 10);
    std::cout << "Find 10, result: " << (result.has_value() ? std::to_string(*result) : "not found") << std::endl;
}

// 9. 变量模板
void demo_variable_templates() {
    std::cout << "\n9. Variable Templates\n";
    std::cout << "----------------\n";
    
    // 使用命名空间作用域的变量模板
    std::cout << "pi<float>: " << pi<float> << std::endl;
    std::cout << "pi<double>: " << pi<double> << std::endl;
    std::cout << "pi<long double>: " << pi<long double> << std::endl;
    
    std::cout << "Area of circle with radius 2.0: " << area_of_circle(2.0) << std::endl;
    
    // 类型特性相关的变量模板
    std::cout << "is_integral<int>: " << is_integral<int> << std::endl;
    std::cout << "is_integral<double>: " << is_integral<double> << std::endl;
    std::cout << "is_integral<std::string>: " << is_integral<std::string> << std::endl;
}

// 10. 新的属性 (Attributes)
// [[nodiscard]]函数已移到命名空间作用域

void demo_attributes() {
    std::cout << "\n10. New Attributes\n";
    std::cout << "----------------\n";
    
    // [[fallthrough]] - 明确表示故意的case穿透
    int value = 2;
    switch (value) {
        case 1:
            std::cout << "Case 1" << std::endl;
            [[fallthrough]];
        case 2:
            std::cout << "Case 2" << std::endl;
            break;
        default:
            std::cout << "Default case" << std::endl;
    }
    
    // [[maybe_unused]] - 抑制未使用变量的警告
    [[maybe_unused]] int unused_var = 100;
    
    // [[nodiscard]]在类中
    class [[nodiscard]] Resource {
    public:
        Resource() { std::cout << "Resource acquired" << std::endl; }
        ~Resource() { std::cout << "Resource released" << std::endl; }
    };
    
    // 使用calculate_value的返回值
    int result = calculate_value();
    std::cout << "calculate_value() result: " << result << std::endl;
    
    // 创建Resource对象
    Resource resource;
}

// 11. 模板参数的auto
void demo_template_auto() {
    std::cout << "\n11. Template Parameter auto\n";
    std::cout << "------------------------\n";
    
    // 使用命名空间作用域的模板
    // C++17中模板非类型参数不能使用浮点数类型，只能使用整数类型、枚举、指针等
    Number<42> num_int;
    Number<'a'> num_char;
    Number<100L> num_long;
    
    std::cout << "Number<42>::value: " << num_int.value << std::endl;
    std::cout << "Number<'a'>::value: " << num_char.value << std::endl;
    std::cout << "Number<100L>::value: " << num_long.value << std::endl;
    
    // 函数模板使用auto参数 - 只能使用整数类型
    std::cout << "sum_values<1, 2, 3, 4>(): " << sum_values<1, 2, 3, 4>() << std::endl;
    std::cout << "sum_values<10, 20, 30>(): " << sum_values<10, 20, 30>() << std::endl;
    std::cout << "sum_values<5, 5, 5, 5, 5>(): " << sum_values<5, 5, 5, 5, 5>() << std::endl;
}

// 12. constexpr lambda
void demo_constexpr_lambda() {
    std::cout << "\n12. constexpr Lambda\n";
    std::cout << "------------------\n";
    
    // constexpr lambda
    constexpr auto square = [](int x) {
        return x * x;
    };
    
    // 编译期计算
    constexpr int result1 = square(5);
    constexpr int result2 = square(10);
    
    std::cout << "square(5) (constexpr): " << result1 << std::endl;
    std::cout << "square(10) (constexpr): " << result2 << std::endl;
    
    // 在constexpr函数中使用lambda
    constexpr auto compute = [](int a, int b) {
        auto add = [](int x, int y) { return x + y; };
        auto multiply = [](int x, int y) { return x * y; };
        
        return multiply(add(a, b), add(a, b));
    };
    
    constexpr int computed = compute(2, 3); // (2+3)*(2+3) = 25
    std::cout << "compute(2, 3) (constexpr): " << computed << std::endl;
    
    // 编译期数组初始化
    constexpr std::array<int, 5> arr = []() {
        std::array<int, 5> result = {0};
        for (int i = 0; i < 5; ++i) {
            result[i] = i * i;
        }
        return result;
    }();
    
    std::cout << "constexpr array: ";
    for (auto elem : arr) {
        std::cout << elem << " ";
    }
    std::cout << std::endl;
}

// 13. 文件系统库 (std::filesystem)
void demo_filesystem() {
    std::cout << "\n13. std::filesystem\n";
    std::cout << "------------------\n";
    
    namespace fs = std::filesystem;
    
    // 获取当前路径
    fs::path current_path = fs::current_path();
    std::cout << "Current path: " << current_path << std::endl;
    
    // 创建临时目录
    fs::path temp_dir = current_path / "temp_test_dir";
    if (!fs::exists(temp_dir)) {
        fs::create_directory(temp_dir);
        std::cout << "Created directory: " << temp_dir << std::endl;
    }
    
    // 创建临时文件
    fs::path temp_file = temp_dir / "test.txt";
    std::ofstream file(temp_file);
    if (file.is_open()) {
        file << "Hello, std::filesystem!" << std::endl;
        file.close();
        std::cout << "Created file: " << temp_file << std::endl;
    }
    
    // 文件属性
    if (fs::exists(temp_file)) {
        std::cout << "File exists: " << temp_file << std::endl;
        std::cout << "File size: " << fs::file_size(temp_file) << " bytes" << std::endl;
    }
    
    // 遍历目录
    std::cout << "Directory contents: " << std::endl;
    for (const auto& entry : fs::directory_iterator(temp_dir)) {
        std::cout << "  " << entry.path().filename();
        if (fs::is_directory(entry.status())) {
            std::cout << " (directory)";
        } else {
            std::cout << " (file, " << fs::file_size(entry.path()) << " bytes)";
        }
        std::cout << std::endl;
    }
    
    // 清理
    fs::remove_all(temp_dir);
    std::cout << "Removed directory: " << temp_dir << std::endl;
}

// 14. if constexpr 高级用法
// 使用命名空间作用域的模板函数
void demo_if_constexpr_advanced() {
    std::cout << "\n14. Advanced if constexpr\n";
    std::cout << "-----------------------\n";
    
    // 使用命名空间作用域的process函数
    std::cout << "process(42): " << process(42) << std::endl;
    std::cout << "process(3.14): " << process(3.14) << std::endl;
    std::cout << "process(\"hello\"): " << process(std::string("hello")) << std::endl;
    std::cout << "process(std::string_view(\"world\")): " << process(std::string_view("world")) << std::endl;
    
    // 使用命名空间作用域的safe_cast函数
    std::cout << "safe_cast<int>(3.14): " << safe_cast<int>(3.14) << std::endl;
    std::cout << "safe_cast<std::string>(42): " << safe_cast<std::string>(42) << std::endl;
}

} // namespace cpp17_features

// 主函数
int main() {
    std::cout << "=== C++17 New Features Demonstration ===\n";
    
    // 调用各个演示函数
    cpp17_features::demo_structured_bindings();
    cpp17_features::demo_if_constexpr();
    cpp17_features::demo_fold_expressions();
    cpp17_features::demo_class_template_argument_deduction();
    cpp17_features::demo_inline_variables();
    cpp17_features::demo_if_with_initializer();
    cpp17_features::demo_string_view();
    cpp17_features::demo_optional();
    cpp17_features::demo_variable_templates();
    cpp17_features::demo_attributes();
    cpp17_features::demo_template_auto();
    cpp17_features::demo_constexpr_lambda();
    cpp17_features::demo_filesystem();
    cpp17_features::demo_if_constexpr_advanced();
    
    std::cout << "\n=== Demonstration Complete ===\n";
    return 0;
}