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
#include <format>
#include <span>
#include <ranges>
#include <compare>
#include <bit>
#include <chrono>
#include <string>
#include <memory>
#include <atomic>

// 演示C++20新特性的命名空间
namespace cpp20_features {

// 1. 概念 (Concepts)
// 定义一个概念：整数类型
 template <typename T>
 concept Integral = std::is_integral_v<T>;

// 定义一个概念：浮点数类型
 template <typename T>
 concept FloatingPoint = std::is_floating_point_v<T>;

// 定义一个概念：算术类型（整数或浮点数）
 template <typename T>
 concept Arithmetic = Integral<T> || FloatingPoint<T>;

// 使用概念约束模板参数
 template <Arithmetic T>
 T add(T a, T b) {
     return a + b;
 }

// 使用requires表达式定义更复杂的概念
 template <typename T>
 concept Printable = requires(T t) {
     { std::cout << t } -> std::same_as<std::ostream&>;
 };

 template <Printable T>
 void print(const T& t) {
     std::cout << t << std::endl;
 }

void demo_concepts() {
    std::cout << "\n1. Concepts\n";
    std::cout << "----------\n";
    
    // 概念允许的类型
    std::cout << "add(1, 2): " << add(1, 2) << std::endl;
    std::cout << "add(3.14, 2.71): " << add(3.14, 2.71) << std::endl;
    
    // 打印可打印类型
    print(42);
    print(3.14);
    print(std::string("hello"));
    
    // 使用标准库概念
    static_assert(std::is_integral_v<int>);
    static_assert(std::is_floating_point_v<double>);
    static_assert(std::is_arithmetic_v<float>);
    static_assert(std::is_default_constructible_v<std::vector<int>>);
    
    std::cout << "All static_asserts passed!" << std::endl;
}

// 2. 三路比较运算符 (Spaceship Operator) <=>
struct Person {
    std::string name;
    int age;
    
    // 自动生成所有比较运算符
    auto operator<=>(const Person&) const = default;
};

void demo_spaceship_operator() {
    std::cout << "\n2. Spaceship Operator <=>\n";
    std::cout << "------------------------\n";
    
    Person p1{"Alice", 30};
    Person p2{"Bob", 25};
    Person p3{"Alice", 30};
    
    std::cout << "p1 < p2: " << (p1 < p2) << std::endl;
    std::cout << "p1 > p2: " << (p1 > p2) << std::endl;
    std::cout << "p1 == p3: " << (p1 == p3) << std::endl;
    std::cout << "p1 <= p3: " << (p1 <= p3) << std::endl;
    
    // 标准库类型也支持spaceship运算符
    std::string s1 = "apple";
    std::string s2 = "banana";
    
    // 将strong_ordering转换为可打印的整数
    auto compare_result = s1 <=> s2;
    int cmp_val1 = (compare_result < 0) ? -1 : (compare_result > 0) ? 1 : 0;
    std::cout << "s1 <=> s2: " << cmp_val1 << std::endl;
    
    int a = 42;
    int b = 42;
    compare_result = a <=> b;
    int cmp_val2 = (compare_result < 0) ? -1 : (compare_result > 0) ? 1 : 0;
    std::cout << "a <=> b: " << cmp_val2 << std::endl;
}

// 3. 范围库 (Ranges Library)
void demo_ranges() {
    std::cout << "\n3. Ranges Library\n";
    std::cout << "----------------\n";
    
    std::vector<int> vec = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    
    // 过滤和转换
    std::cout << "Even numbers multiplied by 2: " << std::endl;
    auto result = vec | std::views::filter([](int x) { return x % 2 == 0; })
                      | std::views::transform([](int x) { return x * 2; });
    
    for (auto x : result) {
        std::cout << x << " ";
    }
    std::cout << std::endl;
    
    // 范围适配器链
    std::cout << "Numbers greater than 5, reversed: " << std::endl;
    auto result2 = vec | std::views::filter([](int x) { return x > 5; })
                       | std::views::reverse;
    
    for (auto x : result2) {
        std::cout << x << " ";
    }
    std::cout << std::endl;
    
    // 范围算法 - 使用C++20兼容的std::accumulate
    std::cout << "Sum of all elements: " << std::accumulate(vec.begin(), vec.end(), 0) << std::endl;
    
    // 排序范围
    std::vector<int> vec2 = {5, 2, 8, 1, 9};
    std::ranges::sort(vec2);
    
    std::cout << "Sorted vector: ";
    for (auto x : vec2) {
        std::cout << x << " ";
    }
    std::cout << std::endl;
    
    // 查找元素
    auto it = std::ranges::find(vec, 7);
    if (it != vec.end()) {
        std::cout << "Found element: " << *it << " at position: " << std::distance(vec.begin(), it) << std::endl;
    }
}

// 4. std::format - 类型安全的格式化输出
void demo_format() {
    std::cout << "\n4. std::format\n";
    std::cout << "--------------\n";
    
    // 基本格式化
    std::string formatted = std::format("Hello, {}!", "world");
    std::cout << formatted << std::endl;
    
    // 数字格式化
    std::cout << std::format("The answer is {}", 42) << std::endl;
    std::cout << std::format("Pi is approximately {:.2f}", 3.14159) << std::endl;
    std::cout << std::format("Hexadecimal: {:x}", 255) << std::endl;
    std::cout << std::format("Octal: {:o}", 64) << std::endl;
    std::cout << std::format("Binary: {:b}", 16) << std::endl;
    
    // 对齐和宽度
    std::cout << std::format("{:<10} {:>10}", "Left", "Right") << std::endl;
    std::cout << std::format("{:^10}", "Center") << std::endl;
    
    // 类型安全
    // std::format("{} + {} = {}", "1", "2", 3); // 编译错误，类型不匹配
    std::cout << std::format("{} + {} = {}", 1, 2, 3) << std::endl;
    
    // 格式化日期时间
    auto now = std::chrono::system_clock::now();
    std::cout << std::format("Current time: {:%Y-%m-%d %H:%M:%S}", now) << std::endl;
}

// 5. std::span - 连续内存的视图
void demo_span() {
    std::cout << "\n5. std::span\n";
    std::cout << "------------\n";
    
    // 从数组创建span
    int arr[] = {1, 2, 3, 4, 5};
    std::span<int> span_from_arr(arr);
    
    // 从vector创建span
    std::vector<int> vec = {6, 7, 8, 9, 10};
    std::span<int> span_from_vec(vec);
    
    // 从部分序列创建span
    std::span<int> span_partial(arr + 1, 3); // 元素2,3,4
    
    std::cout << "Span from array: ";
    for (auto x : span_from_arr) {
        std::cout << x << " ";
    }
    std::cout << std::endl;
    
    std::cout << "Span from vector: ";
    for (auto x : span_from_vec) {
        std::cout << x << " ";
    }
    std::cout << std::endl;
    
    std::cout << "Partial span: ";
    for (auto x : span_partial) {
        std::cout << x << " ";
    }
    std::cout << std::endl;
    
    // 修改span中的元素（会修改原始数据）
    span_from_arr[0] = 100;
    std::cout << "Modified array[0]: " << arr[0] << std::endl;
    
    // 使用span作为函数参数
    auto print_span = [](std::span<const int> s) {
        for (auto x : s) {
            std::cout << x << " ";
        }
        std::cout << std::endl;
    };
    
    print_span(span_from_arr);
    print_span(span_from_vec);
}

// 6. 位运算增强
void demo_bit_operations() {
    std::cout << "\n6. Bit Operations Enhancements\n";
    std::cout << "-----------------------------\n";
    
    // std::bit_cast - 类型安全的位转换
    float f = 3.14159f;
    auto i = std::bit_cast<uint32_t>(f);
    std::cout << std::format("float {} as uint32_t: 0x{:08x}", f, i) << std::endl;
    
    // 检查是否为2的幂 - 需要无符号整数
    std::cout << "is_power_of_two(8): " << std::has_single_bit(8u) << std::endl;
    std::cout << "is_power_of_two(10): " << std::has_single_bit(10u) << std::endl;
    
    // 计算前导零和尾随零
    std::cout << "countl_zero(16): " << std::countl_zero(16u) << std::endl;
    std::cout << "countr_zero(16): " << std::countr_zero(16u) << std::endl;
    
    // 旋转位
    uint8_t val = 0b10101010;
    std::cout << "rotl(val, 1): " << std::format("0b{:08b}", std::rotl(val, 1)) << std::endl;
    std::cout << "rotr(val, 1): " << std::format("0b{:08b}", std::rotr(val, 1)) << std::endl;
    
    // 位计数
    std::cout << "popcount(0b10101010): " << std::popcount(val) << std::endl;
}

// 7. consteval - 立即函数
consteval int square(int n) {
    return n * n;
}

void demo_consteval() {
    std::cout << "\n7. consteval - Immediate Functions\n";
    std::cout << "-----------------------------------\n";
    
    // 编译期计算
    constexpr int result1 = square(5);
    std::cout << "square(5) (constexpr): " << result1 << std::endl;
    
    // 运行期调用也会在编译期计算
    int n = 10;
    // int result2 = square(n); // 编译错误，n不是常量表达式
    
    // 但可以使用常量
    const int m = 7;
    int result3 = square(m);
    std::cout << "square(7) (const): " << result3 << std::endl;
    
    // 可以在constexpr上下文中使用
    std::array<int, square(3)> arr;
    std::cout << "Array size (square(3)): " << arr.size() << std::endl;
}

// 8. 日历和时区库
void demo_calendar_timezone() {
    std::cout << "\n8. Calendar and Timezone Library\n";
    std::cout << "-------------------------------\n";
    
    // 获取当前时间点
    auto now = std::chrono::system_clock::now();
    
    // 转换为日历日期
    auto today = std::chrono::floor<std::chrono::days>(now);
    auto ymd = std::chrono::year_month_day{today};
    
    std::cout << std::format("Current date: {}-{:02d}-{:02d}", 
        static_cast<int>(ymd.year()), 
        static_cast<unsigned>(ymd.month()), 
        static_cast<unsigned>(ymd.day())) << std::endl;
    
    // 计算日期差
    auto tomorrow = today + std::chrono::days{1};
    auto yesterday = today - std::chrono::days{1};
    
    std::cout << std::format("Tomorrow: {}-{:02d}-{:02d}", 
        static_cast<int>(std::chrono::year_month_day{tomorrow}.year()), 
        static_cast<unsigned>(std::chrono::year_month_day{tomorrow}.month()), 
        static_cast<unsigned>(std::chrono::year_month_day{tomorrow}.day())) << std::endl;
    
    // 计算两个日期之间的天数
    auto date1 = std::chrono::year{2020} / std::chrono::month{1} / std::chrono::day{1};
    auto date2 = std::chrono::year{2023} / std::chrono::month{12} / std::chrono::day{31};
    
    if (date1.ok() && date2.ok()) {
        auto days_diff = std::chrono::sys_days{date2} - std::chrono::sys_days{date1};
        std::cout << "Days between 2020-01-01 and 2023-12-31: " << days_diff.count() << std::endl;
    }
}

// 9. 原子智能指针
void demo_atomic_smart_pointers() {
    std::cout << "\n9. Atomic Smart Pointers\n";
    std::cout << "------------------------\n";
    
    // 创建原子shared_ptr
    std::atomic<std::shared_ptr<int>> atomic_sp = std::make_shared<int>(42);
    
    // 加载原子shared_ptr
    auto sp1 = atomic_sp.load();
    std::cout << "atomic_sp value: " << *sp1 << std::endl;
    
    // 存储新值
    atomic_sp.store(std::make_shared<int>(100));
    auto sp2 = atomic_sp.load();
    std::cout << "atomic_sp after store: " << *sp2 << std::endl;
    
    // 比较交换
    std::shared_ptr<int> expected = sp2;
    std::shared_ptr<int> desired = std::make_shared<int>(200);
    bool exchanged = atomic_sp.compare_exchange_strong(expected, desired);
    std::cout << "compare_exchange_strong succeeded: " << exchanged << std::endl;
    std::cout << "atomic_sp after exchange: " << *(atomic_sp.load()) << std::endl;
}

// 10. 范围适配器 - 更强大的视图组合
void demo_range_adapters() {
    std::cout << "\n10. Range Adapters\n";
    std::cout << "------------------\n";
    
    std::vector<int> vec = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    
    // 组合多个适配器
    auto result = vec | std::views::filter([](int x) { return x % 2 == 0; })
                      | std::views::transform([](int x) { return x * x; })
                      | std::views::take(3);
    
    std::cout << "Even squares (first 3): ";
    for (auto x : result) {
        std::cout << x << " ";
    }
    std::cout << std::endl;
    
    // 反向视图
    std::cout << "Reversed vector: ";
    for (auto x : vec | std::views::reverse) {
        std::cout << x << " ";
    }
    std::cout << std::endl;
    
    // 切片视图
    std::cout << "Elements 2-5: ";
    for (auto x : vec | std::views::drop(1) | std::views::take(4)) {
        std::cout << x << " ";
    }
    std::cout << std::endl;
    
    // 过滤后的排序 - C++20兼容方式
    std::vector<int> unsorted = {5, 2, 8, 1, 9, 3};
    std::cout << "Sorted even numbers: ";
    // 使用传统方式过滤和排序
    std::vector<int> even_numbers;
    for (int i : unsorted) {
        if (i % 2 == 0) {
            even_numbers.push_back(i);
        }
    }
    std::sort(even_numbers.begin(), even_numbers.end());
    for (auto x : even_numbers) {
        std::cout << x << " ";
    }
    std::cout << std::endl;
}

// 11. 结构化绑定增强
struct Point {
    int x, y;
};

void demo_structured_bindings_enhanced() {
    std::cout << "\n11. Enhanced Structured Bindings\n";
    std::cout << "--------------------------------\n";
    
    // 数组结构化绑定
    int arr[] = {1, 2};
    auto [a, b] = arr;
    std::cout << "Array binding: a = " << a << ", b = " << b << std::endl;
    
    // 结构体结构化绑定
    Point pt{3, 4};
    auto [x, y] = pt;
    std::cout << "Struct binding: x = " << x << ", y = " << y << std::endl;
    
    // 初始化语句中的结构化绑定
    if (auto [tx, ty] = Point{5, 6}; tx > 3) {
        std::cout << "Initialization in if: tx = " << tx << ", ty = " << ty << std::endl;
    }
    
    // 范围for循环中的结构化绑定
    std::map<std::string, int> m = {{"apple", 1}, {"banana", 2}, {"cherry", 3}};
    std::cout << "Map elements: " << std::endl;
    for (const auto& [key, value] : m) {
        std::cout << "  " << key << ": " << value << std::endl;
    }
}

// 12. 协程示例 - 简单的生成器
// 注意：C++20协程需要额外的库支持和编译器配置
// 此处省略协程演示，因为它需要更复杂的设置

// void demo_coroutines() {
//     std::cout << "\n12. Coroutines\n";
//     std::cout << "--------------\n";
//     
//     // 协程需要额外的库支持，此处省略实现
//     std::cout << "Coroutines require additional library support and compiler configuration." << std::endl;
// }

} // namespace cpp20_features

// 主函数
int main() {
    std::cout << "=== C++20 New Features Demonstration ===\n";
    
    // 调用各个演示函数
    cpp20_features::demo_concepts();
    cpp20_features::demo_spaceship_operator();
    cpp20_features::demo_ranges();
    cpp20_features::demo_format();
    cpp20_features::demo_span();
    cpp20_features::demo_bit_operations();
    cpp20_features::demo_consteval();
    cpp20_features::demo_calendar_timezone();
    cpp20_features::demo_atomic_smart_pointers();
    cpp20_features::demo_range_adapters();
    cpp20_features::demo_structured_bindings_enhanced();
    
    // 协程演示已省略，因为它需要额外的库支持
    // cpp20_features::demo_coroutines();
    
    std::cout << "\n=== Demonstration Complete ===\n";
    return 0;
}