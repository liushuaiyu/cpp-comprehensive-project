#include <iostream>          // 基本输入输出流
#include <string>            // 字符串类
#include <vector>            // 动态数组容器
#include <memory>            // 智能指针
#include <concepts>          // C++20概念
#include <type_traits>       // 类型特征
#include <stdexcept>         // 异常类
#include <cmath>             // 数学函数

// 定义PI常量，因为某些编译器可能不支持M_PI
#ifndef M_PI
    #define M_PI 3.14159265358979323846
#endif

// ========== C++20概念定义 ==========
// 数值类型概念
template <typename T>
concept Numeric = std::integral<T> || std::floating_point<T>;

// 可打印类型概念
template <typename T>
concept Printable = requires(T t) {
    { std::cout << t } -> std::same_as<std::ostream&>;
};

// ========== 1. 基础类和对象演示 ==========
// 基础的 Person 类，展示封装特性
class Person {
private:
    // 私有成员变量 - 封装
    std::string name;    // 姓名
    int age;             // 年龄
    std::string email;   // 邮箱

public:
    // 默认构造函数
    Person() : name("Unknown"), age(0), email("unknown@example.com") {
        std::cout << "[Person] 默认构造函数调用" << std::endl;
    }

    // 带参数的构造函数
    Person(const std::string& name, int age) : name(name), age(age) {
        // 设置默认邮箱
        email = name + "@example.com";
        std::cout << "[Person] 带参数构造函数调用: " << name << std::endl;
    }

    // 拷贝构造函数 - C++11 及以上推荐使用 const 引用
    Person(const Person& other) : name(other.name), age(other.age), email(other.email) {
        std::cout << "[Person] 拷贝构造函数调用: " << name << std::endl;
    }

    // 移动构造函数 - C++11 特性
    Person(Person&& other) noexcept : 
        name(std::move(other.name)), 
        age(other.age), 
        email(std::move(other.email)) {
        std::cout << "[Person] 移动构造函数调用: " << name << std::endl;
        // 重置源对象状态
        other.age = 0;
    }

    // 析构函数
    ~Person() {
        std::cout << "[Person] 析构函数调用: " << name << std::endl;
    }

    // ========== 访问器和修改器方法 ==========
    // 获取姓名
    [[nodiscard]] std::string getName() const {
        return name;
    }

    // 设置姓名
    void setName(const std::string& newName) {
        name = newName;
    }

    // 获取年龄
    [[nodiscard]] int getAge() const {
        return age;
    }

    // 设置年龄（带验证）
    void setAge(int newAge) {
        if (newAge < 0 || newAge > 150) {
            throw std::invalid_argument("年龄必须在 0-150 之间");
        }
        age = newAge;
    }

    // 获取邮箱
    [[nodiscard]] std::string getEmail() const {
        return email;
    }

    // 设置邮箱
    void setEmail(const std::string& newEmail) {
        email = newEmail;
    }

    // 普通成员函数
    void introduce() const {
        std::cout << "大家好，我是 " << name << "，今年 " << age << " 岁。" << std::endl;
    }

    // 静态成员函数
    static void showClassInfo() {
        std::cout << "这是 Person 类，用于表示人类。" << std::endl;
    }

    // ========== 运算符重载 ==========
    // 赋值运算符重载（拷贝赋值）
    Person& operator=(const Person& other) {
        if (this != &other) {
            name = other.name;
            age = other.age;
            email = other.email;
            std::cout << "[Person] 拷贝赋值运算符调用" << std::endl;
        }
        return *this;
    }

    // 赋值运算符重载（移动赋值）
    Person& operator=(Person&& other) noexcept {
        if (this != &other) {
            name = std::move(other.name);
            age = other.age;
            email = std::move(other.email);
            other.age = 0;
            std::cout << "[Person] 移动赋值运算符调用" << std::endl;
        }
        return *this;
    }

    // 比较运算符重载
    bool operator==(const Person& other) const {
        return name == other.name && age == other.age;
    }

    // ========== 友元函数 ==========
    // 友元函数可以访问私有成员
    friend std::ostream& operator<<(std::ostream& os, const Person& person);
};

// 全局友元函数定义
std::ostream& operator<<(std::ostream& os, const Person& person) {
    return os << "Person{name='" << person.name 
              << "', age=" << person.age 
              << ", email='" << person.email << "'}";
}

// ========== 2. 继承与多态演示 ==========
// 抽象基类 - 形状
class Shape {
protected:
    std::string color;  // 形状颜色

public:
    // 构造函数
    explicit Shape(const std::string& color) : color(color) {
        std::cout << "[Shape] 构造函数调用" << std::endl;
    }

    // 虚析构函数 - 多态基类必须有虚析构函数
    virtual ~Shape() {
        std::cout << "[Shape] 析构函数调用" << std::endl;
    }

    // 纯虚函数 - 抽象方法，子类必须实现
    [[nodiscard]] virtual double area() const = 0;
    
    // 纯虚函数 - 绘制方法
    virtual void draw() const = 0;

    // 普通虚函数 - 可以被重写
    virtual void describe() const {
        std::cout << "这是一个 " << color << " 颜色的形状。" << std::endl;
    }

    // 获取颜色
    [[nodiscard]] std::string getColor() const {
        return color;
    }
};

// 圆形类 - 继承自 Shape
class Circle : public Shape {
private:
    double radius;  // 半径

public:
    // 构造函数 - 调用父类构造函数
    Circle(const std::string& color, double radius) 
        : Shape(color), radius(radius) {
        std::cout << "[Circle] 构造函数调用" << std::endl;
    }

    // 析构函数
    ~Circle() override {
        std::cout << "[Circle] 析构函数调用" << std::endl;
    }

    // 重写纯虚函数 - 计算面积
    [[nodiscard]] double area() const override {
        return M_PI * radius * radius;
    }

    // 重写纯虚函数 - 绘制圆形
    void draw() const override {
        std::cout << "绘制一个 " << color << " 颜色的圆形，半径: " << radius << std::endl;
    }

    // 重写普通虚函数
    void describe() const override {
        std::cout << "这是一个 " << color << " 颜色的圆形，半径: " << radius << std::endl;
    }

    // 获取半径
    [[nodiscard]] double getRadius() const {
        return radius;
    }
};

// 矩形类 - 继承自 Shape
class Rectangle : public Shape {
private:
    double width;   // 宽度
    double height;  // 高度

public:
    // 构造函数
    Rectangle(const std::string& color, double width, double height) 
        : Shape(color), width(width), height(height) {
        std::cout << "[Rectangle] 构造函数调用" << std::endl;
    }

    // 析构函数
    ~Rectangle() override {
        std::cout << "[Rectangle] 析构函数调用" << std::endl;
    }

    // 重写纯虚函数 - 计算面积
    [[nodiscard]] double area() const override {
        return width * height;
    }

    // 重写纯虚函数 - 绘制矩形
    void draw() const override {
        std::cout << "绘制一个 " << color << " 颜色的矩形，宽: " << width << "，高: " << height << std::endl;
    }

    // 获取宽度
    [[nodiscard]] double getWidth() const {
        return width;
    }

    // 获取高度
    [[nodiscard]] double getHeight() const {
        return height;
    }
};

// 正方形类 - 继承自 Rectangle，展示多级继承
class Square : public Rectangle {
public:
    // 构造函数 - 调用父类构造函数
    explicit Square(const std::string& color, double side) 
        : Rectangle(color, side, side) {
        std::cout << "[Square] 构造函数调用" << std::endl;
    }

    // 析构函数
    ~Square() override {
        std::cout << "[Square] 析构函数调用" << std::endl;
    }

    // 重写绘制方法
    void draw() const override {
        std::cout << "绘制一个 " << getColor() << " 颜色的正方形，边长: " << getWidth() << std::endl;
    }

    // 获取边长
    [[nodiscard]] double getSide() const {
        return getWidth();
    }
};

// ========== 3. 模板类演示 ==========
// 简单的模板栈类
template <typename T, size_t Capacity = 100>
class Stack {
private:
    T elements[Capacity];  // 固定大小的数组
    size_t size;           // 当前元素数量

public:
    // 构造函数
    Stack() : size(0) {
        std::cout << "[Stack] 构造函数调用，容量: " << Capacity << std::endl;
    }

    // 析构函数
    ~Stack() {
        std::cout << "[Stack] 析构函数调用，元素数量: " << size << std::endl;
    }

    // 压栈操作
    void push(const T& element) {
        if (isFull()) {
            throw std::overflow_error("栈已满，无法压栈");
        }
        elements[size++] = element;
    }

    // 弹栈操作
    T pop() {
        if (isEmpty()) {
            throw std::underflow_error("栈为空，无法弹栈");
        }
        return elements[--size];
    }

    // 获取栈顶元素
    [[nodiscard]] const T& top() const {
        if (isEmpty()) {
            throw std::underflow_error("栈为空，无法获取栈顶元素");
        }
        return elements[size - 1];
    }

    // 检查栈是否为空
    [[nodiscard]] bool isEmpty() const {
        return size == 0;
    }

    // 检查栈是否已满
    [[nodiscard]] bool isFull() const {
        return size == Capacity;
    }

    // 获取当前元素数量
    [[nodiscard]] size_t getSize() const {
        return size;
    }

    // 获取栈容量
    [[nodiscard]] constexpr size_t getCapacity() const {
        return Capacity;
    }

    // 清空栈
    void clear() {
        size = 0;
    }
};

// ========== 4. C++20 特性演示 ==========
// 协变返回类型演示 - 使用普通指针
class Base {
public:
    virtual ~Base() = default;
    
    // 虚函数返回基类指针
    virtual Base* clone() const {
        return new Base(*this);
    }
    
    virtual void show() const {
        std::cout << "Base::show()" << std::endl;
    }
};

class Derived : public Base {
public:
    // 协变返回类型：返回派生类指针
    Derived* clone() const override {
        return new Derived(*this);
    }
    
    void show() const override {
        std::cout << "Derived::show()" << std::endl;
    }
};

// ========== 5. 组合与聚合演示 ==========
// 地址类
class Address {
private:
    std::string street;  // 街道
    std::string city;    // 城市
    std::string zipCode; // 邮政编码

public:
    Address(const std::string& street, const std::string& city, const std::string& zipCode)
        : street(street), city(city), zipCode(zipCode) {}

    friend std::ostream& operator<<(std::ostream& os, const Address& addr) {
        return os << addr.street << ", " << addr.city << " " << addr.zipCode;
    }
};

// 员工类 - 展示组合关系
class Employee {
private:
    Person person;               // 组合：Employee 包含 Person
    std::string employeeId;      // 员工ID
    double salary;               // 工资
    Address* address;            // 聚合：Employee 引用 Address（不负责生命周期）

public:
    // 构造函数
    Employee(const Person& person, const std::string& empId, double salary, Address* addr)
        : person(person), employeeId(empId), salary(salary), address(addr) {
        std::cout << "[Employee] 构造函数调用" << std::endl;
    }

    // 析构函数
    ~Employee() {
        // 注意：不删除 address，因为它是聚合关系
        std::cout << "[Employee] 析构函数调用" << std::endl;
    }

    void displayInfo() const {
        std::cout << "员工信息：" << std::endl;
        std::cout << "  基本信息：" << person << std::endl;
        std::cout << "  员工ID：" << employeeId << std::endl;
        std::cout << "  工资：" << salary << std::endl;
        if (address) {
            std::cout << "  地址：" << *address << std::endl;
        }
    }
};

// ========== 6. 智能指针与现代C++ ==========
class Resource {
private:
    std::string name;

public:
    explicit Resource(const std::string& name) : name(name) {
        std::cout << "[Resource] 构造: " << name << std::endl;
    }

    ~Resource() {
        std::cout << "[Resource] 析构: " << name << std::endl;
    }

    void use() const {
        std::cout << "使用资源: " << name << std::endl;
    }
};

// ========== 主函数 - 演示所有功能 ==========
int main() {
    std::cout << "========================================================" << std::endl;
    std::cout << "            C++20 对象和类完整演示程序" << std::endl;
    std::cout << "========================================================" << std::endl;

    // 1. 基础类和对象演示
    std::cout << "\n1. 基础类和对象演示：" << std::endl;
    std::cout << "----------------------------------------" << std::endl;
    
    Person alice("Alice", 25);
    Person bob("Bob", 30);
    
    alice.introduce();
    bob.introduce();
    
    // 静态成员函数调用
    Person::showClassInfo();
    
    // 运算符重载演示
    std::cout << "\nAlice: " << alice << std::endl;
    std::cout << "Bob: " << bob << std::endl;
    std::cout << "Alice == Bob? " << (alice == bob ? "是" : "否") << std::endl;
    
    // 2. 继承与多态演示
    std::cout << "\n2. 继承与多态演示：" << std::endl;
    std::cout << "----------------------------------------" << std::endl;
    
    // 使用智能指针管理对象
    std::vector<std::unique_ptr<Shape>> shapes;
    shapes.push_back(std::make_unique<Circle>("红色", 5.0));
    shapes.push_back(std::make_unique<Rectangle>("蓝色", 4.0, 6.0));
    shapes.push_back(std::make_unique<Square>("绿色", 3.0));
    
    // 多态调用
    for (const auto& shape : shapes) {
        shape->describe();
        shape->draw();
        std::cout << "面积: " << shape->area() << std::endl;
        std::cout << "------------------------------" << std::endl;
    }
    
    // 3. 模板类演示
    std::cout << "\n3. 模板类演示：" << std::endl;
    std::cout << "----------------------------------------" << std::endl;
    
    Stack<int> intStack;
    for (int i = 1; i <= 5; ++i) {
        intStack.push(i);
    }
    
    std::cout << "栈顶元素: " << intStack.top() << std::endl;
    std::cout << "栈大小: " << intStack.getSize() << std::endl;
    
    std::cout << "弹出元素: ";
    while (!intStack.isEmpty()) {
        std::cout << intStack.pop() << " ";
    }
    std::cout << std::endl;
    
    // 字符串栈
    Stack<std::string, 5> stringStack;
    stringStack.push("Hello");
    stringStack.push("C++20");
    stringStack.push("Object");
    stringStack.push("Class");
    stringStack.push("Demo");
    
    // 4. C++20 特性演示
    std::cout << "\n4. C++20 特性演示：" << std::endl;
    std::cout << "----------------------------------------" << std::endl;
    
    Derived derived;
    Base* basePtr = &derived;
    basePtr->show();
    
    // 协变返回类型演示
    Derived* clonedDerived = derived.clone();
    clonedDerived->show();
    // 释放内存
    delete clonedDerived;
    
    // 5. 组合与聚合演示
    std::cout << "\n5. 组合与聚合演示：" << std::endl;
    std::cout << "----------------------------------------" << std::endl;
    
    Address addr("科技路100号", "北京", "100080");
    Employee emp(alice, "EMP001", 8000.0, &addr);
    emp.displayInfo();
    
    // 6. 智能指针演示
    std::cout << "\n6. 智能指针演示：" << std::endl;
    std::cout << "----------------------------------------" << std::endl;
    
    // unique_ptr 演示
    std::unique_ptr<Resource> res1 = std::make_unique<Resource>("资源1");
    res1->use();
    
    // shared_ptr 演示
    std::shared_ptr<Resource> res2 = std::make_shared<Resource>("资源2");
    std::shared_ptr<Resource> res3 = res2;  // 引用计数增加
    
    std::cout << "资源2的引用计数: " << res2.use_count() << std::endl;
    res2->use();
    res3->use();
    
    // weak_ptr 演示
    std::weak_ptr<Resource> weakRes = res2;
    if (auto lockedRes = weakRes.lock()) {
        lockedRes->use();
    }
    
    // 7. 异常处理演示
    std::cout << "\n7. 异常处理演示：" << std::endl;
    std::cout << "----------------------------------------" << std::endl;
    
    try {
        // 尝试创建年龄无效的人
        Person invalidPerson("Invalid", 200);
    } catch (const std::invalid_argument& e) {
        std::cout << "捕获异常: " << e.what() << std::endl;
    }
    
    try {
        // 尝试弹空栈
        Stack<int> emptyStack;
        emptyStack.pop();
    } catch (const std::underflow_error& e) {
        std::cout << "捕获异常: " << e.what() << std::endl;
    }
    
    std::cout << "\n========================================================" << std::endl;
    std::cout << "               演示完成！" << std::endl;
    std::cout << "========================================================" << std::endl;
    
    return 0;
}