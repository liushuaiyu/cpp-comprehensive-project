#include <iostream>
#include <memory>
#include <optional>
#include <variant>
#include <any>
#include <tuple>
#include <string>
#include <vector>
#include <functional>
#include <stdexcept>

// 实用工具库演示 - C++20标准
void utilityDemo() {
    std::cout << "\n========== C++20 实用工具库演示 ==========" << std::endl;
    
    // ========== 1. 智能指针 ==========
    std::cout << "\n1. 智能指针：" << std::endl;
    
    // 1.1 unique_ptr - 独占所有权
    {   
        std::cout << "  1.1 unique_ptr 演示：" << std::endl;
        std::unique_ptr<int> uptr = std::make_unique<int>(42);
        std::cout << "  unique_ptr内容: " << *uptr << std::endl;
        
        // 移动语义
        std::unique_ptr<int> uptr2 = std::move(uptr);
        if (!uptr) {
            std::cout << "  uptr 已移动，现在为空" << std::endl;
        }
        std::cout << "  uptr2内容: " << *uptr2 << std::endl;
        
        // 重置
        uptr2.reset();
        if (!uptr2) {
            std::cout << "  uptr2 已重置，现在为空" << std::endl;
        }
    }
    
    // 1.2 shared_ptr - 共享所有权
    {   
        std::cout << "\n  1.2 shared_ptr 演示：" << std::endl;
        std::shared_ptr<std::string> sptr = std::make_shared<std::string>("Hello, C++20!");
        std::cout << "  shared_ptr内容: " << *sptr << std::endl;
        std::cout << "  引用计数: " << sptr.use_count() << std::endl;
        
        // 共享所有权
        std::shared_ptr<std::string> sptr2 = sptr;
        std::cout << "  共享后引用计数: " << sptr.use_count() << std::endl;
        
        // 重置一个指针
        sptr.reset();
        std::cout << "  重置后引用计数: " << sptr2.use_count() << std::endl;
    }
    
    // 1.3 weak_ptr - 弱引用
    {   
        std::cout << "\n  1.3 weak_ptr 演示：" << std::endl;
        std::shared_ptr<int> sptr = std::make_shared<int>(100);
        std::weak_ptr<int> wptr = sptr;
        
        std::cout << "  weak_ptr 有效: " << !wptr.expired() << std::endl;
        std::cout << "  weak_ptr 锁定后内容: " << *wptr.lock() << std::endl;
        
        // 释放shared_ptr
        sptr.reset();
        std::cout << "  shared_ptr释放后，weak_ptr 有效: " << !wptr.expired() << std::endl;
    }
    
    // ========== 2. Optional - 可选值 ==========
    std::cout << "\n2. Optional 演示：" << std::endl;
    
    // 2.1 基本用法
    std::optional<int> opt1 = 42;
    std::optional<int> opt2;
    
    std::cout << "  opt1 有值: " << opt1.has_value() << std::endl;
    std::cout << "  opt1 值: " << opt1.value() << std::endl;
    std::cout << "  opt1 值(operator*): " << *opt1 << std::endl;
    std::cout << "  opt2 有值: " << opt2.has_value() << std::endl;
    std::cout << "  opt2 默认值: " << opt2.value_or(0) << std::endl;
    
    // 2.2 Optional 与 lambda
    auto createOptional = [](bool hasValue) -> std::optional<std::string> {
        if (hasValue) {
            return "Hello Optional";
        }
        return std::nullopt;
    };
    
    auto result = createOptional(true);
    if (result) {
        std::cout << "  Optional lambda 结果: " << *result << std::endl;
    }
    
    // ========== 3. Variant - 变体类型 ==========
    std::cout << "\n3. Variant 演示：" << std::endl;
    
    // 3.1 基本用法
    std::variant<int, double, std::string> var1 = 42;
    std::variant<int, double, std::string> var2 = 3.14;
    std::variant<int, double, std::string> var3 = "Hello Variant";
    
    std::cout << "  var1 类型索引: " << var1.index() << std::endl;
    std::cout << "  var2 类型索引: " << var2.index() << std::endl;
    std::cout << "  var3 类型索引: " << var3.index() << std::endl;
    
    // 3.2 使用 std::visit 访问 variant
    auto visitor = [](auto&& arg) {
        std::cout << "  Variant 内容: " << arg << std::endl;
    };
    
    std::visit(visitor, var1);
    std::visit(visitor, var2);
    std::visit(visitor, var3);
    
    // 3.3 类型安全的访问
    if (auto int_ptr = std::get_if<int>(&var1)) {
        std::cout << "  var1 是 int 类型，值为: " << *int_ptr << std::endl;
    }
    
    // ========== 4. Any - 任意类型 ==========
    std::cout << "\n4. Any 演示：" << std::endl;
    
    // 4.1 基本用法
    std::any any1 = 42;
    std::any any2 = 3.14;
    std::any any3 = std::string("Hello Any");
    
    std::cout << "  any1 类型名称: " << any1.type().name() << std::endl;
    std::cout << "  any2 类型名称: " << any2.type().name() << std::endl;
    std::cout << "  any3 类型名称: " << any3.type().name() << std::endl;
    
    // 4.2 类型安全的访问
    try {
        int i = std::any_cast<int>(any1);
        std::cout << "  any1 转换为 int: " << i << std::endl;
        
        double d = std::any_cast<double>(any1); // 类型不匹配，会抛出异常
        std::cout << "  any1 转换为 double: " << d << std::endl;
    } catch (const std::bad_any_cast& e) {
        std::cout << "  类型转换错误: " << e.what() << std::endl;
    }
    
    // 4.3 非抛出式访问
    if (auto str_ptr = std::any_cast<std::string>(&any3)) {
        std::cout << "  any3 转换为 string: " << *str_ptr << std::endl;
    }
    
    // ========== 5. Tuple - 元组 ==========
    std::cout << "\n5. Tuple 演示：" << std::endl;
    
    // 5.1 基本用法
    std::tuple<int, std::string, double> t1(1, "Alice", 3.14);
    auto t2 = std::make_tuple(2, "Bob", 2.718);
    
    // 5.2 访问 tuple 元素
    std::cout << "  t1 第一个元素: " << std::get<0>(t1) << std::endl;
    std::cout << "  t1 第二个元素: " << std::get<1>(t1) << std::endl;
    std::cout << "  t1 第三个元素: " << std::get<2>(t1) << std::endl;
    
    // 5.3 结构化绑定 (C++17)
    auto [id, name, value] = t2;
    std::cout << "  t2 结构化绑定: id=" << id << ", name=" << name << ", value=" << value << std::endl;
    
    // 5.4 tuple 拼接
    auto t3 = std::tuple_cat(t1, t2);
    std::cout << "  t3 长度: " << std::tuple_size_v<decltype(t3)> << std::endl;
    
    // ========== 6. 其他实用工具 ==========
    std::cout << "\n6. 其他实用工具演示：" << std::endl;
    
    // 6.1 pair - 键值对
    std::pair<std::string, int> p("key", 42);
    std::cout << "  pair 内容: " << p.first << ": " << p.second << std::endl;
    
    // 6.2 函数包装器
    std::function<int(int, int)> add = [](int a, int b) { return a + b; };
    std::cout << "  函数包装器 add(3, 5): " << add(3, 5) << std::endl;
    
    // 6.3 交换
    int x = 10, y = 20;
    std::swap(x, y);
    std::cout << "  交换后 x=" << x << ", y=" << y << std::endl;
    
    // 6.4 移动
    std::vector<int> v1 = {1, 2, 3};
    std::vector<int> v2 = std::move(v1);
    std::cout << "  移动后 v1.size()=" << v1.size() << ", v2.size()=" << v2.size() << std::endl;
    
    std::cout << "\n========== 实用工具库演示结束 ==========" << std::endl;
}

int main() {
    utilityDemo();
    return 0;
}