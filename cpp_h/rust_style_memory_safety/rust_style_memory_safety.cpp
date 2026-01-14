#include <iostream>
#include <vector>
#include <string>
#include <memory>
#include <optional>
#include <span>
#include <string_view>
#include <concepts>
#include <type_traits>
#include <algorithm>
#include <ranges>
#include <atomic>
#include <mutex>
#include <condition_variable>
#include <format>
#include <stdexcept>
#include <cassert>
#include <filesystem>

// 演示Rust风格内存安全的命名空间
namespace rust_style {

// 1. 所有权系统 (Ownership System)
// 使用unique_ptr模拟Rust的所有权
void demo_ownership() {
    std::cout << "\n1. Ownership System\n";
    std::cout << "--------------------\n";
    
    // 创建一个拥有所有权的对象
    auto owner1 = std::make_unique<std::string>("Hello, Ownership!");
    std::cout << "owner1: " << *owner1 << std::endl;
    
    // 转移所有权（类似Rust的move）
    auto owner2 = std::move(owner1);
    std::cout << "owner2 after move: " << *owner2 << std::endl;
    
    // owner1现在是nullptr，不能再使用
    assert(owner1 == nullptr);
    std::cout << "owner1 is null after move: " << (owner1 == nullptr ? "true" : "false") << std::endl;
    
    // 禁止拷贝（类似Rust的!Copy）
    // auto owner3 = owner2; // 编译错误，unique_ptr不能拷贝
    
    // 只能移动或引用
    const std::string& ref = *owner2; // 不可变引用
    std::cout << "Immutable reference: " << ref << std::endl;
    
    std::string& mutable_ref = *owner2; // 可变引用
    mutable_ref += " Modified";
    std::cout << "After mutable reference modification: " << *owner2 << std::endl;
}

// 2. 借用规则 (Borrowing Rules)
// 模拟Rust的借用规则：要么一个可变引用，要么多个不可变引用
class BorrowChecker {
private:
    std::string data;
    mutable std::atomic<int> immutable_borrows{0};
    mutable std::atomic<bool> mutable_borrowed{false};
    mutable std::mutex borrow_mutex;
    
public:
    BorrowChecker(std::string d) : data(std::move(d)) {}
    
    // 获取不可变借用
    std::string_view borrow_immutable() const {
        std::lock_guard<std::mutex> lock(borrow_mutex);
        if (mutable_borrowed) {
            throw std::runtime_error("Cannot borrow immutable while mutable borrow exists");
        }
        immutable_borrows++;
        return data;
    }
    
    // 释放不可变借用
    void release_immutable() const {
        immutable_borrows--;
    }
    
    // 获取可变借用
    std::string& borrow_mutable() {
        std::lock_guard<std::mutex> lock(borrow_mutex);
        if (mutable_borrowed || immutable_borrows > 0) {
            throw std::runtime_error("Cannot borrow mutable while other borrows exist");
        }
        mutable_borrowed = true;
        return data;
    }
    
    // 释放可变借用
    void release_mutable() {
        mutable_borrowed = false;
    }
    
    // 获取借用计数
    int borrow_count() const {
        return immutable_borrows.load();
    }
    
    bool is_mutably_borrowed() const {
        return mutable_borrowed.load();
    }
};

// 借用守卫 - RAII风格管理借用
class ImmutableBorrowGuard {
private:
    const BorrowChecker& checker;
public:
    ImmutableBorrowGuard(const BorrowChecker& c) : checker(c) {
        // 自动获取借用
    }
    
    ~ImmutableBorrowGuard() {
        checker.release_immutable();
    }
};

class MutableBorrowGuard {
private:
    BorrowChecker& checker;
public:
    MutableBorrowGuard(BorrowChecker& c) : checker(c) {
        // 自动获取借用
    }
    
    ~MutableBorrowGuard() {
        checker.release_mutable();
    }
};

void demo_borrowing_rules() {
    std::cout << "\n2. Borrowing Rules\n";
    std::cout << "------------------\n";
    
    BorrowChecker checker("Initial Data");
    
    // 示例1: 多个不可变借用是允许的
    std::cout << "Example 1: Multiple immutable borrows\n";
    {
        auto ref1 = checker.borrow_immutable();
        auto ref2 = checker.borrow_immutable();
        std::cout << "ref1: " << ref1 << ", ref2: " << ref2 << std::endl;
        std::cout << "Borrow count: " << checker.borrow_count() << std::endl;
        checker.release_immutable();
        checker.release_immutable();
    }
    
    // 示例2: 不可变借用和可变借用不能同时存在
    std::cout << "\nExample 2: Immutable and mutable borrow conflict\n";
    {
        auto ref1 = checker.borrow_immutable();
        try {
            auto ref2 = checker.borrow_mutable(); // 应该抛出异常
            std::cout << "ERROR: Should have thrown an exception!" << std::endl;
        } catch (const std::runtime_error& e) {
            std::cout << "Expected exception: " << e.what() << std::endl;
        }
        checker.release_immutable();
    }
    
    // 示例3: 只有一个可变借用
    std::cout << "\nExample 3: Single mutable borrow\n";
    {
        auto& ref1 = checker.borrow_mutable();
        ref1 = "Modified Data";
        std::cout << "After modification: " << ref1 << std::endl;
        checker.release_mutable();
    }
    
    // 示例4: 可变借用期间不能有不可变借用
    std::cout << "\nExample 4: Mutable borrow prevents immutable borrow\n";
    {
        auto& ref1 = checker.borrow_mutable();
        try {
            auto ref2 = checker.borrow_immutable(); // 应该抛出异常
            std::cout << "ERROR: Should have thrown an exception!" << std::endl;
        } catch (const std::runtime_error& e) {
            std::cout << "Expected exception: " << e.what() << std::endl;
        }
        checker.release_mutable();
    }
}

// 3. 生命周期管理 (Lifetime Management)
// 使用span和string_view避免悬垂引用
void demo_lifetime_management() {
    std::cout << "\n3. Lifetime Management\n";
    std::cout << "----------------------\n";
    
    // 示例1: 使用string_view避免悬垂引用
    std::cout << "Example 1: string_view for safe string references\n";
    std::string_view sv;
    {
        std::string str = "Temporary string";
        sv = str; // string_view指向str
        std::cout << "Inside scope: " << sv << std::endl;
    } // str被销毁，sv现在是悬垂引用
    // std::cout << "Outside scope: " << sv << std::endl; // 未定义行为，已注释
    std::cout << "Warning: sv is now a dangling reference, accessing it would be undefined behavior!" << std::endl;
    
    // 示例2: 使用span管理数组/容器的生命周期
    std::cout << "\nExample 2: span for container views\n";
    {
        std::vector<int> vec = {1, 2, 3, 4, 5};
        std::span<int> span_vec(vec);
        
        // 修改span中的元素会修改原始vector
        span_vec[0] = 100;
        std::cout << "Modified vector via span: " << vec[0] << std::endl;
        
        // 切片操作
        auto slice = span_vec.subspan(1, 3); // 元素2,3,4
        std::cout << "Slice elements: ";
        for (auto x : slice) {
            std::cout << x << " ";
        }
        std::cout << std::endl;
    } // vec和span都被销毁，没有悬垂引用
    
    // 示例3: 使用optional避免空指针
    std::cout << "\nExample 3: optional to avoid null pointers\n";
    std::optional<int> opt;
    std::cout << "opt has value: " << opt.has_value() << std::endl;
    
    opt = 42;
    std::cout << "opt value: " << opt.value() << std::endl;
    std::cout << "opt value_or(0): " << opt.value_or(0) << std::endl;
    
    // 安全访问optional
    if (opt) {
        std::cout << "Safe access: " << *opt << std::endl;
    }
}

// 4. 智能指针的正确使用 (Smart Pointers)
class Node {
private:
    int value;
    std::shared_ptr<Node> next;
    
public:
    Node(int v) : value(v), next(nullptr) {}
    
    void set_next(std::shared_ptr<Node> n) {
        next = std::move(n);
    }
    
    std::shared_ptr<Node> get_next() {
        return next;
    }
    
    int get_value() const {
        return value;
    }
    
    ~Node() {
        std::cout << "Node " << value << " destroyed" << std::endl;
    }
};

void demo_smart_pointers() {
    std::cout << "\n4. Smart Pointers\n";
    std::cout << "-----------------\n";
    
    // 示例1: unique_ptr的正确使用
    std::cout << "Example 1: unique_ptr ownership\n";
    {
        auto unique_node = std::make_unique<Node>(10);
        std::cout << "unique_node value: " << unique_node->get_value() << std::endl;
        // 自动销毁，无需手动delete
    }
    std::cout << "unique_node destroyed automatically\n\n";
    
    // 示例2: shared_ptr的引用计数
    std::cout << "Example 2: shared_ptr reference counting\n";
    {
        auto shared_node1 = std::make_shared<Node>(20);
        std::cout << "shared_node1 use_count: " << shared_node1.use_count() << std::endl;
        
        {  
            auto shared_node2 = shared_node1;
            std::cout << "shared_node1 use_count after copy: " << shared_node1.use_count() << std::endl;
            std::cout << "shared_node2 use_count: " << shared_node2.use_count() << std::endl;
        }
        
        std::cout << "shared_node1 use_count after inner scope: " << shared_node1.use_count() << std::endl;
    }
    std::cout << "shared_node1 destroyed automatically\n\n";
    
    // 示例3: weak_ptr避免循环引用
    std::cout << "Example 3: weak_ptr to avoid cyclic references\n";
    {
        auto node1 = std::make_shared<Node>(30);
        auto node2 = std::make_shared<Node>(40);
        
        node1->set_next(node2);
        // node2->set_next(node1); // 会造成循环引用，导致内存泄漏
        
        std::cout << "node1 use_count: " << node1.use_count() << std::endl;
        std::cout << "node2 use_count: " << node2.use_count() << std::endl;
        
        // 使用weak_ptr观察node2
        std::weak_ptr<Node> weak_node = node2;
        std::cout << "weak_node expired: " << weak_node.expired() << std::endl;
        std::cout << "weak_node lock() successful: " << (weak_node.lock() != nullptr ? "true" : "false") << std::endl;
    }
    std::cout << "Nodes destroyed automatically\n";
}

// 5. RAII原则 (Resource Acquisition Is Initialization)
class FileHandle {
private:
    FILE* file = nullptr;
    
public:
    FileHandle(const std::string& filename, const std::string& mode) {
        file = fopen(filename.c_str(), mode.c_str());
        if (!file) {
            throw std::runtime_error(std::format("Failed to open file: {}", filename));
        }
        std::cout << "File opened: " << filename << std::endl;
    }
    
    // 禁止拷贝，类似Rust的!Copy
    FileHandle(const FileHandle&) = delete;
    FileHandle& operator=(const FileHandle&) = delete;
    
    // 允许移动
    FileHandle(FileHandle&& other) noexcept : file(other.file) {
        other.file = nullptr;
    }
    
    FileHandle& operator=(FileHandle&& other) noexcept {
        if (this != &other) {
            close();
            file = other.file;
            other.file = nullptr;
        }
        return *this;
    }
    
    // 写入文件
    void write(const std::string& data) {
        if (file) {
            fwrite(data.c_str(), 1, data.size(), file);
        }
    }
    
    // 关闭文件
    void close() {
        if (file) {
            fclose(file);
            file = nullptr;
            std::cout << "File closed" << std::endl;
        }
    }
    
    // 析构函数自动关闭文件
    ~FileHandle() {
        close();
    }
};

void demo_raii() {
    std::cout << "\n5. RAII Principle\n";
    std::cout << "------------------\n";
    
    try {
        // 示例1: 自动资源管理
        std::cout << "Example 1: Automatic file management\n";
        {
            FileHandle file("test.txt", "w");
            file.write("Hello, RAII!\n");
            file.write("This file will be closed automatically.\n");
        } // 文件自动关闭
        
        // 示例2: 异常安全
        std::cout << "\nExample 2: Exception safety\n";
        {
            FileHandle file("test.txt", "a");
            file.write("Adding more content.\n");
            
            // 模拟异常
            // throw std::runtime_error("Test exception"); // 取消注释查看效果
            
            file.write("This line might not be written.\n");
        } // 文件仍然会自动关闭，即使发生异常
        
        // 示例3: 移动语义
        std::cout << "\nExample 3: Move semantics\n";
        FileHandle file1("test.txt", "a");
        FileHandle file2 = std::move(file1); // 移动所有权
        file2.write("Written via moved file handle.\n");
        // file1现在是无效的，不会再次关闭文件
        
    } catch (const std::exception& e) {
        std::cerr << "Exception: " << e.what() << std::endl;
    }
    
    // 清理测试文件
    std::filesystem::remove("test.txt");
}

// 6. 避免悬垂引用 (Avoiding Dangling References)
void process_data(std::span<const int> data) {
    std::cout << "Processing data: ";
    for (int val : data) {
        std::cout << val << " ";
    }
    std::cout << std::endl;
}

void demo_avoid_dangling() {
    std::cout << "\n6. Avoiding Dangling References\n";
    std::cout << "------------------------------\n";
    
    // 示例1: 使用span代替指针
    std::cout << "Example 1: Using span instead of pointers\n";
    {
        std::vector<int> vec = {1, 2, 3, 4, 5};
        process_data(vec); // 安全，span与vec生命周期绑定
    } // vec销毁后，span不再被使用
    
    // 示例2: 使用string_view代替const char*
    std::cout << "\nExample 2: Using string_view instead of const char*\n";
    {
        std::string str = "Hello, string_view!";
        std::string_view sv = str;
        std::cout << "string_view: " << sv << std::endl;
        std::cout << "sv.size(): " << sv.size() << std::endl;
        std::cout << "sv.substr(7): " << sv.substr(7) << std::endl;
    } // str销毁后，sv不再被使用
    
    // 示例3: 使用智能指针代替裸指针
    std::cout << "\nExample 3: Using smart pointers instead of raw pointers\n";
    {
        auto ptr = std::make_unique<int>(42);
        // 永远不会有悬垂指针，因为ptr会自动销毁
    }
}

// 7. 编译期检查 (Compile-time Checks)
// 使用concepts模拟Rust的trait bounds
template <typename T>
concept Printable = requires(T t) {
    { std::cout << t } -> std::same_as<std::ostream&>;
};

template <typename T>
concept Numeric = std::is_arithmetic_v<T>;

template <Printable T>
void safe_print(const T& value) {
    std::cout << value << std::endl;
}

template <Numeric T>
T safe_add(T a, T b) {
    return a + b;
}

void demo_compile_time_checks() {
    std::cout << "\n7. Compile-time Checks\n";
    std::cout << "---------------------\n";
    
    // 示例1: 使用concepts进行类型检查
    std::cout << "Example 1: Concepts for type safety\n";
    safe_print(42);
    safe_print(3.14);
    safe_print(std::string("Hello, Concepts!"));
    // safe_print(std::make_unique<int>(100)); // 编译错误，unique_ptr不可打印
    
    // 示例2: 数值类型安全加法
    std::cout << "\nExample 2: Safe numeric addition\n";
    std::cout << "safe_add(1, 2): " << safe_add(1, 2) << std::endl;
    std::cout << "safe_add(3.14, 2.71): " << safe_add(3.14, 2.71) << std::endl;
    // safe_add(1, 2.5); // 编译错误，类型不匹配
    
    // 示例3: static_assert进行编译期验证
    std::cout << "\nExample 3: static_assert validation\n";
    static_assert(std::is_integral_v<int>);
    static_assert(std::is_floating_point_v<double>);
    static_assert(!std::is_same_v<int, double>);
    std::cout << "All static_asserts passed!" << std::endl;
}

// 8. 线程安全 (Thread Safety)
class ThreadSafeCounter {
private:
    std::atomic<int> counter = 0;
    mutable std::mutex mutex;
    std::vector<int> history;
    
public:
    // 原子递增
    void increment() {
        counter.fetch_add(1, std::memory_order_relaxed);
        
        // 非原子操作需要加锁
        std::lock_guard<std::mutex> lock(mutex);
        history.push_back(counter.load(std::memory_order_relaxed));
    }
    
    // 原子递减
    void decrement() {
        counter.fetch_sub(1, std::memory_order_relaxed);
        
        std::lock_guard<std::mutex> lock(mutex);
        history.push_back(counter.load(std::memory_order_relaxed));
    }
    
    // 原子获取
    int get() const {
        return counter.load(std::memory_order_relaxed);
    }
    
    // 获取历史记录（需要加锁）
    std::vector<int> get_history() const {
        std::lock_guard<std::mutex> lock(mutex);
        return history;
    }
};

void demo_thread_safety() {
    std::cout << "\n8. Thread Safety\n";
    std::cout << "-----------------\n";
    
    ThreadSafeCounter counter;
    
    // 示例1: 原子操作
    std::cout << "Example 1: Atomic operations\n";
    counter.increment();
    counter.increment();
    counter.decrement();
    
    std::cout << "Counter value: " << counter.get() << std::endl;
    
    // 示例2: 线程安全的历史记录
    std::cout << "\nExample 2: Thread-safe history\n";
    auto history = counter.get_history();
    std::cout << "History: ";
    for (int val : history) {
        std::cout << val << " ";
    }
    std::cout << std::endl;
    
    // 示例3: 避免数据竞争
    std::cout << "\nExample 3: Avoiding data races\n";
    // 即使在多线程环境下，counter也是安全的
    // 因为所有修改操作都是原子的或受锁保护
}

// 9. 最佳实践和约定 (Best Practices & Conventions)
void demo_best_practices() {
    std::cout << "\n9. Best Practices & Conventions\n";
    std::cout << "------------------------------\n";
    
    // 示例1: 避免裸指针
    std::cout << "Example 1: Avoid raw pointers\n";
    auto ptr = std::make_unique<int>(42); // 好：使用智能指针
    // int* raw_ptr = new int(42); // 坏：裸指针，容易泄漏
    // delete raw_ptr; // 需要手动释放
    
    // 示例2: 使用span和string_view代替裸指针+长度
    std::cout << "\nExample 2: Use span/string_view instead of pointer+length\n";
    std::vector<int> vec = {1, 2, 3, 4, 5};
    std::span<int> span_vec(vec); // 好：包含长度信息
    // int* raw_array = vec.data(); // 坏：需要单独传递长度
    // int length = vec.size();
    
    // 示例3: 显式所有权转移
    std::cout << "\nExample 3: Explicit ownership transfer\n";
    auto owner1 = std::make_unique<std::string>("Hello");
    auto owner2 = std::move(owner1); // 好：显式转移所有权
    // owner1现在是nullptr，不能再使用
    
    // 示例4: 优先使用const引用
    std::cout << "\nExample 4: Prefer const references\n";
    const std::string& ref = *owner2; // 好：不可变引用，安全
    // std::string& mutable_ref = *owner2; // 要谨慎使用：可变引用
    
    // 示例5: 避免悬垂引用
    std::cout << "\nExample 5: Avoid dangling references\n";
    std::string_view sv = *owner2; // 好：但要确保owner2的生命周期长于sv
    // 不要返回局部变量的引用或指针
}

// 10. 总结和对比 (Summary & Comparison)
void demo_summary() {
    std::cout << "\n10. Summary & Comparison with Rust\n";
    std::cout << "-----------------------------------\n";
    
    std::cout << "Rust vs C++20 Memory Safety:\n";
    std::cout << "===================================\n";
    std::cout << "| Feature                | Rust                          | C++20\n";
    std::cout << "|------------------------|-------------------------------|------------------------------\n";
    std::cout << "| Ownership System       | Built-in, enforced by compiler| Smart pointers (unique_ptr)\n";
    std::cout << "| Borrow Checking        | Compiler-enforced rules       | Manual, using references & spans\n";
    std::cout << "| Lifetimes              | Explicit syntax              | Implicit, span/string_view\n";
    std::cout << "| Null Safety            | No null pointers              | optional, span, string_view\n";
    std::cout << "| Thread Safety          | Send/Sync traits             | Mutex, atomic, thread_local\n";
    std::cout << "| RAII                   | Built-in                     | Manual, but well-supported\n";
    std::cout << "| Compile-time Checks    | Strong type system           | Concepts, static_assert\n";
    std::cout << "| Move Semantics         | Built-in                     | std::move, && references\n";
    std::cout << "===================================\n";
    
    std::cout << "\nKey Takeaways for C++ Memory Safety:\n";
    std::cout << "1. Use smart pointers instead of raw pointers\n";
    std::cout << "2. Prefer references, span, and string_view over bare pointers\n";
    std::cout << "3. Follow RAII principle for resource management\n";
    std::cout << "4. Use const references whenever possible\n";
    std::cout << "5. Avoid dangling references by managing lifetimes carefully\n";
    std::cout << "6. Use concepts for compile-time type checking\n";
    std::cout << "7. Use atomic operations and mutexes for thread safety\n";
    std::cout << "8. Follow explicit ownership transfer with std::move\n";
    std::cout << "9. Use optional to represent optional values\n";
    std::cout << "10. Adopt consistent coding conventions\n";
}

} // namespace rust_style

// 主函数
int main() {
    std::cout << "=== C++20 Rust-Style Memory Safety ===\n\n";
    
    // 调用各个演示函数
    rust_style::demo_ownership();
    rust_style::demo_borrowing_rules();
    rust_style::demo_lifetime_management();
    rust_style::demo_smart_pointers();
    rust_style::demo_raii();
    rust_style::demo_avoid_dangling();
    rust_style::demo_compile_time_checks();
    rust_style::demo_thread_safety();
    rust_style::demo_best_practices();
    rust_style::demo_summary();
    
    std::cout << "\n=== Demonstration Complete ===\n";
    return 0;
}