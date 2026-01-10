// =============================================================================
// C++20 类型转换演示程序
// 演示各种类型转换方式，包括隐式转换、显式转换、C++20新特性等
// =============================================================================

#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <type_traits>
#include <bit>
#include <cmath>
#include <string_view>

// 中文显示配置（Windows）
#ifdef _WIN32
#include <windows.h>
#endif

// =============================================================================
// 1. 隐式类型转换
// =============================================================================

void implicitConversionDemo() {
    std::cout << "=== 隐式类型转换演示 ===" << std::endl;
    
    // 算术类型转换
    int i = 10;
    double d = i;  // int -> double，隐式转换
    std::cout << "int i = " << i << ", double d = i: " << d << std::endl;
    
    char c = 'A';
    int ic = c;     // char -> int，隐式转换
    std::cout << "char c = '" << c << "', int ic = c: " << ic << std::endl;
    
    // 指针转换
    void* voidPtr = &i;  // int* -> void*，隐式转换
    std::cout << "voidPtr指向i的地址: " << voidPtr << std::endl;
    
    // 引用转换
    const int& constRef = i;  // int -> const int&，隐式转换
    std::cout << "constRef引用i: " << constRef << std::endl;
    
    // 数值到布尔转换
    bool b = i;  // int -> bool，非零值转换为true
    std::cout << "int i = " << i << ", bool b = i: " << (b ? "true" : "false") << std::endl;
    
    // 空指针到布尔转换
    void* nullPtr = nullptr;
    bool bNull = nullPtr;  // nullptr -> bool，转换为false
    std::cout << "nullptr转换为bool: " << (bNull ? "true" : "false") << std::endl;
    
    std::cout << std::endl;
}

// =============================================================================
// 2. 显式类型转换 - C风格转换
// =============================================================================

void cStyleConversionDemo() {
    std::cout << "=== C风格类型转换演示 ===" << std::endl;
    
    double pi = 3.14159;
    int intPi = (int)pi;  // C风格转换，截断小数部分
    std::cout << "double pi = " << pi << ", int intPi = (int)pi: " << intPi << std::endl;
    
    char c = 'B';
    int ic = (int)c;
    std::cout << "char c = '" << c << "', int ic = (int)c: " << ic << std::endl;
    
    void* voidPtr = &pi;
    double* doublePtr = (double*)voidPtr;  // 指针类型转换
    std::cout << "voidPtr -> double*: " << *doublePtr << std::endl;
    
    std::cout << std::endl;
}

// =============================================================================
// 3. 显式类型转换 - static_cast
// =============================================================================

void staticCastDemo() {
    std::cout << "=== static_cast转换演示 ===" << std::endl;
    
    // 基本类型转换
    double d = 3.14159;
    int i = static_cast<int>(d);
    std::cout << "static_cast<int>(3.14159): " << i << std::endl;
    
    // 指针类型转换
    int* intPtr = &i;
    void* voidPtr = static_cast<void*>(intPtr);
    int* restoredPtr = static_cast<int*>(voidPtr);
    std::cout << "intPtr -> void* -> int*: " << *restoredPtr << std::endl;
    
    // 基类与派生类转换（编译时检查）
    class Base { 
    public:
        virtual void show() const { std::cout << "Base" << std::endl; }
        virtual ~Base() = default;
    };
    
    class Derived : public Base { 
    public:
        void show() const override { std::cout << "Derived" << std::endl; }
    };
    
    Derived derived;
    Base& baseRef = derived;  // 隐式转换，Derived& -> Base&
    
    // Base& -> Derived&，向上转换，安全
    Derived& derivedRef = static_cast<Derived&>(baseRef);
    derivedRef.show();
    
    // 数值到枚举转换
    enum Color { RED, GREEN, BLUE };
    int colorInt = 1;
    Color color = static_cast<Color>(colorInt);
    std::cout << "static_cast<Color>(1): " << color << std::endl;
    
    // 转换构造函数调用
    std::string s = static_cast<std::string>("Hello, C++20");
    std::cout << "static_cast<std::string>(\"Hello, C++20\"): " << s << std::endl;
    
    std::cout << std::endl;
}

// =============================================================================
// 4. 显式类型转换 - dynamic_cast
// =============================================================================

void dynamicCastDemo() {
    std::cout << "=== dynamic_cast转换演示 ===" << std::endl;
    
    class Base {
    public:
        virtual void show() const { std::cout << "Base" << std::endl; }
        virtual ~Base() = default;
    };
    
    class Derived : public Base {
    public:
        void show() const override { std::cout << "Derived" << std::endl; }
        void derivedMethod() const { std::cout << "Derived Method" << std::endl; }
    };
    
    class AnotherDerived : public Base {
    public:
        void show() const override { std::cout << "AnotherDerived" << std::endl; }
    };
    
    // 创建派生类对象
    std::unique_ptr<Base> basePtr1 = std::make_unique<Derived>();
    std::unique_ptr<Base> basePtr2 = std::make_unique<AnotherDerived>();
    
    // 成功的dynamic_cast（指向Derived的Base* -> Derived*）
    if (Derived* derivedPtr = dynamic_cast<Derived*>(basePtr1.get())) {
        std::cout << "dynamic_cast成功将basePtr1转换为Derived*" << std::endl;
        derivedPtr->show();
        derivedPtr->derivedMethod();
    } else {
        std::cout << "dynamic_cast失败" << std::endl;
    }
    
    // 失败的dynamic_cast（指向AnotherDerived的Base* -> Derived*）
    if (Derived* derivedPtr = dynamic_cast<Derived*>(basePtr2.get())) {
        std::cout << "dynamic_cast成功将basePtr2转换为Derived*" << std::endl;
        derivedPtr->show();
    } else {
        std::cout << "dynamic_cast失败：basePtr2不是Derived类型" << std::endl;
    }
    
    // 引用类型的dynamic_cast
    Derived derived;
    Base& baseRef = derived;
    
    try {
        Derived& derivedRef = dynamic_cast<Derived&>(baseRef);
        std::cout << "引用dynamic_cast成功" << std::endl;
        derivedRef.show();
    } catch (const std::bad_cast& e) {
        std::cout << "引用dynamic_cast失败: " << e.what() << std::endl;
    }
    
    std::cout << std::endl;
}

// 函数参数转换 - 在函数外部定义
void printInt(int* ptr) {
    std::cout << "printInt: " << *ptr << std::endl;
}

// =============================================================================
// 5. 显式类型转换 - const_cast
// =============================================================================

void constCastDemo() {
    std::cout << "=== const_cast转换演示 ===" << std::endl;
    
    // 移除const属性
    const int constInt = 100;
    int* mutableIntPtr = const_cast<int*>(&constInt);
    
    // 注意：修改const对象的行为是未定义的！
    // *mutableIntPtr = 200; // 未定义行为
    
    std::cout << "constInt = " << constInt << ", *mutableIntPtr = " << *mutableIntPtr << std::endl;
    
    // 移除volatile属性
    volatile int volatileInt = 200;
    int* nonVolatilePtr = const_cast<int*>(&volatileInt);
    *nonVolatilePtr = 300;
    std::cout << "volatileInt = " << volatileInt << ", *nonVolatilePtr = " << *nonVolatilePtr << std::endl;
    
    // 函数参数转换
    const int constArg = 400;
    printInt(const_cast<int*>(&constArg));
    
    std::cout << std::endl;
}

// =============================================================================
// 6. 显式类型转换 - reinterpret_cast
// =============================================================================

void reinterpretCastDemo() {
    std::cout << "=== reinterpret_cast转换演示 ===" << std::endl;
    
    // 指针类型之间的转换
    int i = 0x12345678;
    int* intPtr = &i;
    
    // 将int*转换为char*
    char* charPtr = reinterpret_cast<char*>(intPtr);
    std::cout << "int i = 0x" << std::hex << i << std::dec << std::endl;
    std::cout << "char* 指向的字节: ";
    for (size_t j = 0; j < sizeof(i); ++j) {
        std::cout << "0x" << std::hex << static_cast<int>(static_cast<unsigned char>(charPtr[j])) << " ";
    }
    std::cout << std::dec << std::endl;
    
    // 函数指针转换
    using FuncPtr = void(*)(int);
    FuncPtr funcPtr = reinterpret_cast<FuncPtr>(&i);
    std::cout << "函数指针地址: " << funcPtr << std::endl;
    
    // 数值到指针转换
    uintptr_t ptrValue = 0x7ffd0000;
    void* voidPtr = reinterpret_cast<void*>(ptrValue);
    std::cout << "uintptr_t 0x" << std::hex << ptrValue << " -> void*: " << voidPtr << std::dec << std::endl;
    
    std::cout << std::endl;
}

// =============================================================================
// 7. 位级转换演示（使用reinterpret_cast模拟）
// =============================================================================

void bitCastDemo() {
    std::cout << "=== 位级转换演示（使用reinterpret_cast） ===" << std::endl;
    
    // double到uint64_t的位级转换（使用reinterpret_cast模拟）
    double d = 3.14159;
    uint64_t bits = *reinterpret_cast<uint64_t*>(&d);
    std::cout << "double 3.14159 的位表示: 0x" << std::hex << bits << std::dec << std::endl;
    
    // 反向转换
    double restoredD = *reinterpret_cast<double*>(&bits);
    std::cout << "从位恢复的double值: " << restoredD << std::endl;
    
    // 验证转换的安全性
    static_assert(sizeof(d) == sizeof(bits), "类型大小不匹配，无法进行位级转换");
    
    // 结构体到字节数组的转换
    struct Point {
        float x;
        float y;
    };
    
    Point p = { 1.5f, 2.5f };
    
    // 使用reinterpret_cast将结构体转换为字节指针
    unsigned char* bytesPtr = reinterpret_cast<unsigned char*>(&p);
    
    std::cout << "Point{1.5f, 2.5f} 的字节表示: ";
    for (size_t i = 0; i < sizeof(Point); ++i) {
        std::cout << "0x" << std::hex << static_cast<int>(bytesPtr[i]) << " ";
    }
    std::cout << std::dec << std::endl;
    
    // 字节指针恢复为结构体
    Point* restoredPPtr = reinterpret_cast<Point*>(bytesPtr);
    std::cout << "恢复的Point: (" << restoredPPtr->x << ", " << restoredPPtr->y << ")" << std::endl;
    
    std::cout << std::endl;
}

// =============================================================================
// 8. 用户定义的转换 - 转换构造函数
// =============================================================================

class UserDefinedConversionDemo {
private:
    std::string name;
    int value;
    
public:
    // 普通构造函数
    UserDefinedConversionDemo(const std::string& n, int v) : name(n), value(v) {}
    
    // 转换构造函数（单参数，没有explicit）
    UserDefinedConversionDemo(int v) : name("Default"), value(v) {
        std::cout << "转换构造函数调用: UserDefinedConversionDemo(int v)" << std::endl;
    }
    
    // explicit转换构造函数（防止隐式转换）
    explicit UserDefinedConversionDemo(const char* str) : name(str), value(0) {
        std::cout << "explicit转换构造函数调用: UserDefinedConversionDemo(const char*)" << std::endl;
    }
    
    void show() const {
        std::cout << "UserDefinedConversionDemo{name='" << name << "', value=" << value << "}" << std::endl;
    }
};

void userDefinedConversionDemo() {
    std::cout << "=== 用户定义的转换演示 ===" << std::endl;
    
    // 隐式转换，调用转换构造函数
    UserDefinedConversionDemo obj1 = 100;  // int -> UserDefinedConversionDemo
    obj1.show();
    
    // 显式转换，调用explicit转换构造函数
    UserDefinedConversionDemo obj2 = UserDefinedConversionDemo("Hello");  // 显式调用
    obj2.show();
    
    // 隐式转换会失败，因为构造函数是explicit
    // UserDefinedConversionDemo obj3 = "Hello";  // 编译错误
    
    // 使用static_cast进行显式转换
    UserDefinedConversionDemo obj3 = static_cast<UserDefinedConversionDemo>(200);
    obj3.show();
    
    std::cout << std::endl;
}

// =============================================================================
// 9. 转换运算符
// =============================================================================

class Temperature {
private:
    double celsius;
    
public:
    explicit Temperature(double c) : celsius(c) {}
    
    // 转换运算符 - 转换为double（摄氏度到华氏度）
    operator double() const {
        return celsius * 9.0 / 5.0 + 32.0;
    }
    
    // 转换运算符 - 转换为std::string
    operator std::string() const {
        return "温度: " + std::to_string(celsius) + "°C";
    }
    
    // explicit转换运算符
    explicit operator bool() const {
        return celsius > 0.0;
    }
    
    double getCelsius() const { return celsius; }
};

void conversionOperatorDemo() {
    std::cout << "=== 转换运算符演示 ===" << std::endl;
    
    Temperature temp(25.0);  // 25摄氏度
    
    // 转换为double（华氏度）
    double fahrenheit = temp;  // 调用operator double()
    std::cout << "25°C 转换为华氏度: " << fahrenheit << "°F" << std::endl;
    
    // 转换为std::string
    std::string tempStr = temp;  // 调用operator std::string()
    std::cout << "温度转换为字符串: " << tempStr << std::endl;
    
    // explicit转换运算符需要显式转换
    bool isWarm = static_cast<bool>(temp);  // 调用explicit operator bool()
    std::cout << "温度 > 0°C? " << (isWarm ? "是" : "否") << std::endl;
    
    Temperature freezing(0.0);
    bool isFreezingWarm = static_cast<bool>(freezing);
    std::cout << "0°C > 0°C? " << (isFreezingWarm ? "是" : "否") << std::endl;
    
    std::cout << std::endl;
}

// =============================================================================
// 10. 类型特征与转换
// =============================================================================

void typeTraitsDemo() {
    std::cout << "=== 类型特征与转换演示 ===" << std::endl;
    
    // 检查是否可以隐式转换
    std::cout << "int 可以转换为 double? " << std::boolalpha << std::is_convertible_v<int, double> << std::endl;
    std::cout << "double 可以转换为 int? " << std::is_convertible_v<double, int> << std::endl;
    std::cout << "std::string 可以转换为 char*? " << std::is_convertible_v<std::string, char*> << std::endl;
    std::cout << "char* 可以转换为 std::string? " << std::is_convertible_v<char*, std::string> << std::endl;
    
    // 检查是否为算术类型
    std::cout << "int 是算术类型? " << std::is_arithmetic_v<int> << std::endl;
    std::cout << "std::string 是算术类型? " << std::is_arithmetic_v<std::string> << std::endl;
    
    // 检查是否为指针类型
    std::cout << "int* 是指针类型? " << std::is_pointer_v<int*> << std::endl;
    std::cout << "int 是指针类型? " << std::is_pointer_v<int> << std::endl;
    
    // 移除const限定符
    using NonConstInt = std::remove_const_t<const int>;
    std::cout << "std::remove_const_t<const int> 是 const? " << std::is_const_v<NonConstInt> << std::endl;
    
    // 移除引用
    using NoRefInt = std::remove_reference_t<int&>;
    std::cout << "std::remove_reference_t<int&> 是引用? " << std::is_reference_v<NoRefInt> << std::endl;
    
    std::cout << std::endl;
}

// =============================================================================
// 11. 范围转换
// =============================================================================

void rangeConversionDemo() {
    std::cout << "=== 范围转换演示 ===" << std::endl;
    
    // std::string_view 转换
    std::string s = "Hello, C++20 Range Conversion";
    std::string_view sv = s;
    
    // 子范围转换
    std::string_view subSv = sv.substr(7, 4);  // "C++2"
    std::cout << "子范围转换: " << subSv << std::endl;
    
    // 字符串视图到字符串转换
    std::string sFromView = std::string(subSv);
    std::cout << "string_view到string转换: " << sFromView << std::endl;
    
    // 数组到指针转换
    int arr[] = {1, 2, 3, 4, 5};
    auto ptr = arr;  // 数组到指针的隐式转换
    std::cout << "数组到指针转换，*ptr: " << *ptr << std::endl;
    
    // 数组遍历（不使用views::all）
    std::cout << "数组元素: ";
    for (auto elem : arr) {
        std::cout << elem << " ";
    }
    std::cout << std::endl;
    
    std::cout << std::endl;
}

// =============================================================================
// 12. 安全类型转换最佳实践
// =============================================================================

void safeConversionBestPractices() {
    std::cout << "=== 安全类型转换最佳实践 ===" << std::endl;
    
    // 使用static_cast进行相关类型转换
    double d = 3.14159;
    int i = static_cast<int>(d);
    std::cout << "安全转换: static_cast<int>(3.14159) = " << i << std::endl;
    
    // 使用dynamic_cast进行多态类型转换
    class Base { 
    public: 
        virtual ~Base() = default; 
        virtual void show() const { std::cout << "Base" << std::endl; }
    };
    
    class Derived : public Base { 
    public: 
        void show() const override { std::cout << "Derived" << std::endl; }
        void derivedMethod() const { std::cout << "Derived Method" << std::endl; }
    };
    
    std::unique_ptr<Base> basePtr = std::make_unique<Derived>();
    
    if (auto derivedPtr = dynamic_cast<Derived*>(basePtr.get())) {
        std::cout << "dynamic_cast安全转换成功" << std::endl;
        derivedPtr->derivedMethod();
    } else {
        std::cout << "dynamic_cast转换失败" << std::endl;
    }
    
    // 使用reinterpret_cast进行位级转换
    struct Vector2D { float x, y; };
    Vector2D vec = { 1.5f, 2.5f };
    
    // 使用reinterpret_cast将结构体转换为字节指针
    unsigned char* vecBytesPtr = reinterpret_cast<unsigned char*>(&vec);
    std::cout << "Vector2D{1.5f, 2.5f} 的字节表示: ";
    for (size_t i = 0; i < sizeof(Vector2D); ++i) {
        std::cout << "0x" << std::hex << static_cast<int>(vecBytesPtr[i]) << " ";
    }
    std::cout << std::dec << std::endl;
    
    // 字节指针恢复为结构体
    Vector2D* restoredVec = reinterpret_cast<Vector2D*>(vecBytesPtr);
    std::cout << "恢复的Vector2D: (" << restoredVec->x << ", " << restoredVec->y << ")" << std::endl;
    
    // 使用explicit关键字防止意外的隐式转换
    class SafeInt {
    public:
        explicit SafeInt(int v) : value(v) {}
        int getValue() const { return value; }
    private:
        int value;
    };
    
    // SafeInt safe = 100;  // 编译错误，防止意外转换
    SafeInt safe = SafeInt(100);  // 必须显式转换
    std::cout << "explicit关键字防止意外隐式转换" << std::endl;
    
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
    
    std::cout << "=======================================================\n";
    std::cout << "            C++20 类型转换完整演示程序\n";
    std::cout << "=======================================================\n";
    
    // 运行各个演示函数
    implicitConversionDemo();
    cStyleConversionDemo();
    staticCastDemo();
    dynamicCastDemo();
    constCastDemo();
    reinterpretCastDemo();
    
    // C++20特性演示
    bitCastDemo();
    rangeConversionDemo();
    
    // 用户定义转换
    userDefinedConversionDemo();
    conversionOperatorDemo();
    
    // 类型特征
    typeTraitsDemo();
    
    // 最佳实践
    safeConversionBestPractices();
    
    std::cout << "=======================================================\n";
    std::cout << "               类型转换演示程序结束！\n";
    std::cout << "=======================================================\n";
    
    return 0;
}