#include <iostream>
#include <vector>
#include <string>
#include <memory>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <unordered_map>
#include <tuple>
#include <array>
#include <forward_list>
#include <functional>
#include <algorithm>
#include <future>
#include <chrono>
#include <cstring>

// 演示C++11新特性的命名空间
namespace cpp11_features {

// 1. 自动类型推导 (auto)
void demo_auto() {
    std::cout << "\n1. Auto Type Deduction\n";
    std::cout << "-------------------\n";
    
    auto i = 42;                  // int
    auto d = 3.14;                // double
    auto s = "hello";             // const char*
    auto str = std::string("world"); // std::string
    auto v = std::vector<int>{1, 2, 3}; // std::vector<int>
    
    std::cout << "i: " << i << " (type: " << typeid(i).name() << ")" << std::endl;
    std::cout << "d: " << d << " (type: " << typeid(d).name() << ")" << std::endl;
    std::cout << "s: " << s << " (type: " << typeid(s).name() << ")" << std::endl;
    std::cout << "str: " << str << " (type: " << typeid(str).name() << ")" << std::endl;
    std::cout << "v size: " << v.size() << " (type: " << typeid(v).name() << ")" << std::endl;
}

// 2. 范围基于for循环
void demo_range_based_for() {
    std::cout << "\n2. Range-based For Loop\n";
    std::cout << "---------------------\n";
    
    std::vector<int> vec = {1, 2, 3, 4, 5};
    std::cout << "Vector elements: ";
    for (int elem : vec) {
        std::cout << elem << " ";
    }
    std::cout << std::endl;
    
    // 使用引用修改元素
    std::cout << "Vector elements after doubling: ";
    for (int& elem : vec) {
        elem *= 2;
        std::cout << elem << " ";
    }
    std::cout << std::endl;
    
    // 使用const引用避免拷贝
    std::string str = "hello world";
    std::cout << "String characters: ";
    for (const char& c : str) {
        std::cout << c << " ";
    }
    std::cout << std::endl;
}

// 3. nullptr
void demo_nullptr() {
    std::cout << "\n3. nullptr\n";
    std::cout << "--------\n";
    
    // nullptr是强类型的空指针常量
    int* p1 = nullptr;
    char* p2 = nullptr;
    void* p3 = nullptr;
    
    std::cout << "p1 is nullptr: " << (p1 == nullptr ? "true" : "false") << std::endl;
    std::cout << "p2 is nullptr: " << (p2 == nullptr ? "true" : "false") << std::endl;
    std::cout << "p3 is nullptr: " << (p3 == nullptr ? "true" : "false") << std::endl;
    
    // nullptr与NULL的区别
    int* p4 = NULL; // NULL通常是宏定义为0
    std::cout << "p4 is NULL: " << (p4 == NULL ? "true" : "false") << std::endl;
    std::cout << "p4 is nullptr: " << (p4 == nullptr ? "true" : "false") << std::endl;
}

// 4. 智能指针
void demo_smart_pointers() {
    std::cout << "\n4. Smart Pointers\n";
    std::cout << "---------------\n";
    
    // unique_ptr: 独占所有权
    std::cout << "unique_ptr: " << std::endl;
    std::unique_ptr<int> up1(new int(42));
    std::cout << "*up1: " << *up1 << std::endl;
    
    // 移动语义，转移所有权
    std::unique_ptr<int> up2 = std::move(up1);
    std::cout << "*up2: " << *up2 << std::endl;
    std::cout << "up1 is null: " << (up1 == nullptr ? "true" : "false") << std::endl;
    
    // shared_ptr: 共享所有权
    std::cout << "\nshared_ptr: " << std::endl;
    std::shared_ptr<int> sp1(new int(100));
    std::shared_ptr<int> sp2 = sp1;
    std::cout << "*sp1: " << *sp1 << ", use_count: " << sp1.use_count() << std::endl;
    std::cout << "*sp2: " << *sp2 << ", use_count: " << sp2.use_count() << std::endl;
    
    // weak_ptr: 不增加引用计数
    std::cout << "\nweak_ptr: " << std::endl;
    std::weak_ptr<int> wp = sp1;
    std::cout << "wp use_count: " << wp.use_count() << std::endl;
    
    // 检查weak_ptr是否有效
    if (auto locked = wp.lock()) {
        std::cout << "weak_ptr is valid, value: " << *locked << std::endl;
    } else {
        std::cout << "weak_ptr is invalid" << std::endl;
    }
    
    // 使用make_shared创建shared_ptr（更高效）
    std::cout << "\nmake_shared: " << std::endl;
    auto sp3 = std::make_shared<std::string>("Hello, shared_ptr!");
    std::cout << "*sp3: " << *sp3 << ", use_count: " << sp3.use_count() << std::endl;
}

// 5. Lambda表达式
void demo_lambda() {
    std::cout << "\n5. Lambda Expressions\n";
    std::cout << "-------------------\n";
    
    std::vector<int> vec = {3, 1, 4, 1, 5, 9, 2, 6};
    
    // 基本lambda
    std::cout << "Original vector: ";
    for (auto elem : vec) std::cout << elem << " ";
    std::cout << std::endl;
    
    // 排序，使用lambda作为比较函数
    std::sort(vec.begin(), vec.end(), [](int a, int b) { return a < b; });
    std::cout << "Sorted vector: ";
    for (auto elem : vec) std::cout << elem << " ";
    std::cout << std::endl;
    
    // lambda捕获外部变量
    int threshold = 5;
    std::cout << "Elements greater than " << threshold << ": ";
    for (auto elem : vec) {
        auto is_greater = [threshold](int x) { return x > threshold; };
        if (is_greater(elem)) {
            std::cout << elem << " ";
        }
    }
    std::cout << std::endl;
    
    // 捕获外部变量并修改（使用引用）
    int sum = 0;
    std::for_each(vec.begin(), vec.end(), [&sum](int x) { sum += x; });
    std::cout << "Sum of vector elements: " << sum << std::endl;
    
    // mutable lambda（可以修改按值捕获的变量）
    int count = 0;
    auto counter = [count]() mutable { return ++count; };
    std::cout << "counter(): " << counter() << std::endl;
    std::cout << "counter(): " << counter() << std::endl;
    std::cout << "Original count: " << count << std::endl; // 原始变量不变
}

// 6. 并发编程
void demo_concurrency() {
    std::cout << "\n6. Concurrency Support\n";
    std::cout << "--------------------\n";
    
    // 互斥锁保护共享数据
    std::mutex mtx;
    int shared_data = 0;
    
    // 线程函数
    auto thread_func = [&](int id) {
        for (int i = 0; i < 1000; ++i) {
            std::lock_guard<std::mutex> lock(mtx); // RAII风格的锁
            shared_data++; // 临界区
        }
        std::cout << "Thread " << id << " finished" << std::endl;
    };
    
    // 创建两个线程
    std::thread t1(thread_func, 1);
    std::thread t2(thread_func, 2);
    
    // 等待线程完成
    t1.join();
    t2.join();
    
    std::cout << "Final shared_data: " << shared_data << std::endl;
    
    // 使用future和async
    std::cout << "\nUsing future and async: " << std::endl;
    auto future_result = std::async(std::launch::async, []() {
        std::this_thread::sleep_for(std::chrono::milliseconds(500));
        return 42;
    });
    
    std::cout << "Waiting for async result..." << std::endl;
    std::cout << "Async result: " << future_result.get() << std::endl;
}

// 7. 新容器
void demo_new_containers() {
    std::cout << "\n7. New Containers\n";
    std::cout << "----------------\n";
    
    // unordered_map
    std::cout << "unordered_map: " << std::endl;
    std::unordered_map<std::string, int> umap = {{"apple", 1}, {"banana", 2}, {"cherry", 3}};
    for (const auto& pair : umap) {
        std::cout << pair.first << ": " << pair.second << std::endl;
    }
    
    // tuple
    std::cout << "\ntuple: " << std::endl;
    std::tuple<int, std::string, double> t(42, "hello", 3.14);
    std::cout << "tuple elements: " << std::get<0>(t) << ", " << std::get<1>(t) << ", " << std::get<2>(t) << std::endl;
    
    // array
    std::cout << "\narray: " << std::endl;
    std::array<int, 5> arr = {1, 2, 3, 4, 5};
    for (auto elem : arr) {
        std::cout << elem << " ";
    }
    std::cout << std::endl;
    
    // forward_list
    std::cout << "\nforward_list: " << std::endl;
    std::forward_list<int> flist = {10, 20, 30, 40, 50};
    for (auto elem : flist) {
        std::cout << elem << " ";
    }
    std::cout << std::endl;
}

// 8. 类型别名
void demo_type_aliases() {
    std::cout << "\n8. Type Aliases\n";
    std::cout << "-------------\n";
    
    // 使用using代替typedef
    using StringVector = std::vector<std::string>;
    using IntMap = std::unordered_map<int, std::string>;
    
    StringVector names = {"Alice", "Bob", "Charlie"};
    IntMap id_to_name = {{1, "Alice"}, {2, "Bob"}, {3, "Charlie"}};
    
    std::cout << "Names: " << std::endl;
    for (const auto& name : names) {
        std::cout << name << " ";
    }
    std::cout << std::endl;
    
    std::cout << "ID to Name: " << std::endl;
    for (const auto& pair : id_to_name) {
        std::cout << pair.first << ": " << pair.second << std::endl;
    }
}

// 9. 右值引用和移动语义
class MyString {
private:
    char* data;
    size_t length;
    
public:
    // 构造函数
    MyString(const char* str) {
        length = std::strlen(str);
        data = new char[length + 1];
        std::strcpy(data, str);
        std::cout << "Constructor: " << data << std::endl;
    }
    
    // 拷贝构造函数
    MyString(const MyString& other) {
        length = other.length;
        data = new char[length + 1];
        std::strcpy(data, other.data);
        std::cout << "Copy Constructor: " << data << std::endl;
    }
    
    // 移动构造函数
    MyString(MyString&& other) noexcept {
        data = other.data;
        length = other.length;
        other.data = nullptr;
        other.length = 0;
        std::cout << "Move Constructor: " << (data ? data : "null") << std::endl;
    }
    
    // 析构函数
    ~MyString() {
        if (data) {
            std::cout << "Destructor: " << data << std::endl;
            delete[] data;
        }
    }
    
    // 拷贝赋值运算符
    MyString& operator=(const MyString& other) {
        if (this != &other) {
            delete[] data;
            length = other.length;
            data = new char[length + 1];
            std::strcpy(data, other.data);
            std::cout << "Copy Assignment: " << data << std::endl;
        }
        return *this;
    }
    
    // 移动赋值运算符
    MyString& operator=(MyString&& other) noexcept {
        if (this != &other) {
            delete[] data;
            data = other.data;
            length = other.length;
            other.data = nullptr;
            other.length = 0;
            std::cout << "Move Assignment: " << (data ? data : "null") << std::endl;
        }
        return *this;
    }
    
    const char* c_str() const { return data; }
};

void demo_rvalue_references() {
    std::cout << "\n9. Rvalue References and Move Semantics\n";
    std::cout << "--------------------------------------\n";
    
    MyString s1("Hello");
    MyString s2 = s1; // 拷贝构造
    MyString s3 = std::move(s1); // 移动构造
    
    MyString s4("World");
    s4 = s2; // 拷贝赋值
    s4 = std::move(s2); // 移动赋值
    
    // 移动语义在容器中的应用
    std::vector<MyString> vec;
    vec.push_back(MyString("Temp1")); // 移动构造
    vec.emplace_back("Temp2"); // 直接构造，更高效
}

// 10. Lambda表达式高级用法
void demo_lambda_advanced() {
    std::cout << "\n10. Advanced Lambda Features\n";
    std::cout << "--------------------------\n";
    
    // 函数对象包装器
    std::function<int(int, int)> func;
    
    // 捕获this指针（在类中使用lambda时）
    class MyClass {
    private:
        int value = 42;
    public:
        void demo() {
            auto lambda = [this]() { return value; };
            std::cout << "Lambda accessing this: " << lambda() << std::endl;
        }
    };
    
    MyClass obj;
    obj.demo();
    
    // 具体类型的lambda（C++11兼容）
    auto int_lambda = [](int x, int y) { return x + y; };
    auto double_lambda = [](double x, double y) { return x + y; };
    std::cout << "Int lambda: " << int_lambda(1, 2) << std::endl;
    std::cout << "Double lambda: " << double_lambda(1.5, 2.5) << std::endl;
    
    // 使用lambda作为回调函数
    std::vector<int> vec = {1, 2, 3, 4, 5};
    int threshold = 3;
    int count = 0;
    
    std::for_each(vec.begin(), vec.end(), [&count, threshold](int x) {
        if (x > threshold) {
            count++;
        }
    });
    
    std::cout << "Numbers greater than " << threshold << ": " << count << std::endl;
}

// 11. constexpr
constexpr int factorial(int n) {
    return n <= 1 ? 1 : n * factorial(n - 1);
}

void demo_constexpr() {
    std::cout << "\n11. constexpr\n";
    std::cout << "------------\n";
    
    // 编译期计算
    constexpr int fact5 = factorial(5);
    std::cout << "factorial(5) = " << fact5 << std::endl;
    
    // 编译期数组大小
    constexpr int arr_size = factorial(3);
    int arr[arr_size] = {1, 2, 3};
    std::cout << "Array size (constexpr): " << arr_size << std::endl;
    
    // constexpr对象
    constexpr std::array<int, 3> constexpr_arr = {1, 2, 3};
    std::cout << "constexpr array element: " << constexpr_arr[1] << std::endl;
}

// 12. override和final关键字
class Base {
public:
    virtual void func() { std::cout << "Base::func()" << std::endl; }
    virtual void another_func() { std::cout << "Base::another_func()" << std::endl; }
    void non_virtual() { std::cout << "Base::non_virtual()" << std::endl; }
};

class Derived : public Base {
public:
    // 明确表示重写基类方法
    void func() override { std::cout << "Derived::func()" << std::endl; }
    
    // 禁止进一步重写
    void another_func() final { std::cout << "Derived::another_func()" << std::endl; }
};

// 无法继承自Derived，因为another_func是final
// class Derived2 : public Derived {
// public:
//     void another_func() override { } // 编译错误
// };

void demo_override_final() {
    std::cout << "\n12. override and final Keywords\n";
    std::cout << "------------------------------\n";
    
    Base* base_ptr = new Derived();
    base_ptr->func();
    base_ptr->another_func();
    base_ptr->non_virtual();
    delete base_ptr;
}

} // namespace cpp11_features

// 主函数
int main() {
    std::cout << "=== C++11 New Features Demonstration ===\n";
    
    // 调用各个演示函数
    cpp11_features::demo_auto();
    cpp11_features::demo_range_based_for();
    cpp11_features::demo_nullptr();
    cpp11_features::demo_smart_pointers();
    cpp11_features::demo_lambda();
    cpp11_features::demo_concurrency();
    cpp11_features::demo_new_containers();
    cpp11_features::demo_type_aliases();
    cpp11_features::demo_rvalue_references();
    cpp11_features::demo_lambda_advanced();
    cpp11_features::demo_constexpr();
    cpp11_features::demo_override_final();
    
    std::cout << "\n=== Demonstration Complete ===\n";
    return 0;
}