// =============================================================================
// C++20 指针与引用深入演示程序
// 演示指针和引用的各种高级特性，包括指针算术、const限定、引用折叠等
// =============================================================================

#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <functional>
#include <type_traits>

// 中文显示配置（Windows）
#ifdef _WIN32
#include <windows.h>
#endif

// =============================================================================
// 1. 指针的基本概念
// =============================================================================

void basicPointerDemo() {
    std::cout << "=== 指针的基本概念演示 ===" << std::endl;
    
    // 基本指针声明和初始化
    int num = 100;
    int* pNum = &num;  // 指向num的地址
    
    std::cout << "num 的值: " << num << std::endl;
    std::cout << "num 的地址: " << &num << std::endl;
    std::cout << "pNum 的值: " << pNum << std::endl;
    std::cout << "*pNum 解引用: " << *pNum << std::endl;
    
    // 修改指针指向的值
    *pNum = 200;
    std::cout << "修改后 num 的值: " << num << std::endl;
    
    // 空指针
    int* nullPtr = nullptr;
    std::cout << "nullptr 表示: " << nullPtr << std::endl;
    
    // 野指针（危险，仅演示）
    int* wildPtr;
    // *wildPtr = 500;  // 未初始化指针，危险！
    
    // 指针数组
    int arr[] = {1, 2, 3, 4, 5};
    int* pArr = arr;  // 数组名自动转换为指向首元素的指针
    
    std::cout << "数组第一个元素: " << *pArr << std::endl;
    std::cout << "数组第二个元素: " << *(pArr + 1) << std::endl;
    
    std::cout << std::endl;
}

// =============================================================================
// 2. 指针算术
// =============================================================================

void pointerArithmeticDemo() {
    std::cout << "=== 指针算术演示 ===" << std::endl;
    
    // 基本指针算术
    int arr[] = {10, 20, 30, 40, 50};
    int* p = arr;
    
    std::cout << "初始指针位置: " << p << std::endl;
    std::cout << "*p = " << *p << std::endl;
    
    // 指针递增
    p++;
    std::cout << "p++ 后指针位置: " << p << std::endl;
    std::cout << "*p = " << *p << std::endl;
    
    // 指针递减
    p--;
    std::cout << "p-- 后指针位置: " << p << std::endl;
    std::cout << "*p = " << *p << std::endl;
    
    // 指针加法
    p = p + 2;
    std::cout << "p + 2 后指针位置: " << p << std::endl;
    std::cout << "*p = " << *p << std::endl;
    
    // 指针减法
    p = p - 1;
    std::cout << "p - 1 后指针位置: " << p << std::endl;
    std::cout << "*p = " << *p << std::endl;
    
    // 指针比较
    int* pStart = arr;
    int* pEnd = arr + 5;
    
    std::cout << "pStart < pEnd: " << (pStart < pEnd ? "true" : "false") << std::endl;
    
    // 指针差值
    ptrdiff_t diff = pEnd - pStart;
    std::cout << "pEnd - pStart = " << diff << std::endl;
    
    // 遍历数组
    std::cout << "使用指针遍历数组: ";
    for (int* i = arr; i < pEnd; ++i) {
        std::cout << *i << " ";
    }
    std::cout << std::endl;
    
    std::cout << std::endl;
}

// =============================================================================
// 3. 指向指针的指针
// =============================================================================

void pointerToPointerDemo() {
    std::cout << "=== 指向指针的指针演示 ===" << std::endl;
    
    int value = 123;
    int* pValue = &value;
    int** ppValue = &pValue;
    
    std::cout << "value = " << value << std::endl;
    std::cout << "pValue = " << pValue << ", *pValue = " << *pValue << std::endl;
    std::cout << "ppValue = " << ppValue << ", *ppValue = " << *ppValue << ", **ppValue = " << **ppValue << std::endl;
    
    // 通过指向指针的指针修改值
    **ppValue = 456;
    std::cout << "修改后 value = " << value << std::endl;
    
    // 指向指针的指针数组
    int a = 1, b = 2, c = 3;
    int* ptrs[] = {&a, &b, &c};
    int** ppPtrs = ptrs;
    
    std::cout << "指针数组元素: ";
    for (int i = 0; i < 3; ++i) {
        std::cout << **(ppPtrs + i) << " ";
    }
    std::cout << std::endl;
    
    std::cout << std::endl;
}

// =============================================================================
// 4. 指针与const限定符
// =============================================================================

void constPointerDemo() {
    std::cout << "=== 指针与const限定符演示 ===" << std::endl;
    
    int x = 10, y = 20;
    
    // 指向常量的指针（指针可以改变指向，但不能改变指向的值）
    const int* pConstValue = &x;
    std::cout << "指向常量的指针: *pConstValue = " << *pConstValue << std::endl;
    // *pConstValue = 50;  // 错误：不能修改指向的值
    pConstValue = &y;  // 正确：可以改变指向
    std::cout << "改变指向后: *pConstValue = " << *pConstValue << std::endl;
    
    // 常量指针（指针不能改变指向，但可以改变指向的值）
    int* const pConstPointer = &x;
    std::cout << "常量指针: *pConstPointer = " << *pConstPointer << std::endl;
    *pConstPointer = 50;  // 正确：可以修改指向的值
    std::cout << "修改值后: *pConstPointer = " << *pConstPointer << std::endl;
    // pConstPointer = &y;  // 错误：不能改变指向
    
    // 指向常量的常量指针（既不能改变指向，也不能改变指向的值）
    const int* const pConstBoth = &x;
    std::cout << "指向常量的常量指针: *pConstBoth = " << *pConstBoth << std::endl;
    // *pConstBoth = 100;  // 错误：不能修改值
    // pConstBoth = &y;  // 错误：不能改变指向
    
    // 指向volatile的指针
    volatile int volValue = 100;
    volatile int* pVol = &volValue;
    std::cout << "volatile 变量: *pVol = " << *pVol << std::endl;
    
    std::cout << std::endl;
}

// =============================================================================
// 5. 引用的基本概念
// =============================================================================

void basicReferenceDemo() {
    std::cout << "=== 引用的基本概念演示 ===" << std::endl;
    
    // 基本引用声明和初始化
    int num = 100;
    int& refNum = num;  // refNum是num的别名
    
    std::cout << "num 的值: " << num << std::endl;
    std::cout << "refNum 的值: " << refNum << std::endl;
    std::cout << "num 的地址: " << &num << std::endl;
    std::cout << "refNum 的地址: " << &refNum << std::endl;  // 与num地址相同
    
    // 修改引用值
    refNum = 200;
    std::cout << "修改refNum后num的值: " << num << std::endl;
    
    // 引用必须初始化
    // int& uninitializedRef;  // 错误：引用必须初始化
    
    // 引用不能重新绑定
    int anotherNum = 300;
    // refNum = anotherNum;  // 这是赋值，不是重新绑定
    std::cout << "refNum = anotherNum后num的值: " << num << std::endl;
    std::cout << "anotherNum的值: " << anotherNum << std::endl;
    
    // 引用作为函数参数（在后面的函数演示中详细介绍）
    
    std::cout << std::endl;
}

// =============================================================================
// 6. 左值引用与右值引用
// =============================================================================

void lvalueRvalueRefDemo() {
    std::cout << "=== 左值引用与右值引用演示 ===" << std::endl;
    
    // 左值引用（绑定到左值）
    int x = 10;  // x是左值
    int& refLvalue = x;  // 左值引用绑定到左值
    
    // 右值引用（绑定到右值）
    int&& refRvalue = 20;  // 右值引用绑定到右值
    std::cout << "右值引用refRvalue: " << refRvalue << std::endl;
    
    // 右值引用可以修改
    refRvalue = 30;
    std::cout << "修改后refRvalue: " << refRvalue << std::endl;
    
    // 将左值转换为右值
    int y = 40;
    int&& refCast = std::move(y);  // std::move将左值转换为右值
    std::cout << "std::move(y)后refCast: " << refCast << std::endl;
    
    // 引用折叠规则演示
    std::cout << "引用折叠规则: " << std::endl;
    std::cout << "int& & → int&" << std::endl;
    std::cout << "int& && → int&" << std::endl;
    std::cout << "int&& & → int&" << std::endl;
    std::cout << "int&& && → int&&" << std::endl;
    
    // C++20 概念检查引用类型
    std::cout << "std::is_lvalue_reference_v<int&>: " << std::boolalpha << std::is_lvalue_reference_v<int&> << std::endl;
    std::cout << "std::is_rvalue_reference_v<int&&>: " << std::is_rvalue_reference_v<int&&> << std::endl;
    std::cout << "std::is_lvalue_reference_v<int>: " << std::is_lvalue_reference_v<int> << std::endl;
    
    std::cout << std::endl;
}

// =============================================================================
// 7. 引用与const限定符
// =============================================================================

void constReferenceDemo() {
    std::cout << "=== 引用与const限定符演示 ===" << std::endl;
    
    int x = 10;
    const int cx = 20;
    
    // 非const左值引用只能绑定到非const左值
    int& ref1 = x;  // 正确
    // int& ref2 = cx;  // 错误：不能绑定到const左值
    // int& ref3 = 30;  // 错误：不能绑定到右值
    
    // const左值引用可以绑定到任何类型
    const int& constRef1 = x;  // 正确：绑定到非const左值
    const int& constRef2 = cx;  // 正确：绑定到const左值
    const int& constRef3 = 30;  // 正确：绑定到右值
    
    std::cout << "constRef3 (绑定到右值): " << constRef3 << std::endl;
    
    // const右值引用
    const int&& constRvalueRef = 40;
    // constRvalueRef = 50;  // 错误：const右值引用不能修改
    
    std::cout << "constRvalueRef: " << constRvalueRef << std::endl;
    
    std::cout << std::endl;
}

// =============================================================================
// 8. 函数中的指针与引用
// =============================================================================

// 指针作为函数参数
void modifyByPointer(int* ptr) {
    *ptr = 100;
}

// 引用作为函数参数
void modifyByReference(int& ref) {
    ref = 200;
}

// 返回引用（危险，避免返回局部变量的引用）
int& returnReference(int& value) {
    return value;  // 返回传入的引用，安全
}

// 返回const引用
const std::string& getConstReference(const std::string& str) {
    return str;
}

// 右值引用作为参数（在函数外部定义）
void takeRvalueRef(int&& value) {
    std::cout << "右值引用参数: " << value << std::endl;
}

void functionPointerReferenceDemo() {
    std::cout << "=== 函数中的指针与引用演示 ===" << std::endl;
    
    int num = 0;
    
    std::cout << "初始num值: " << num << std::endl;
    
    // 通过指针修改
    modifyByPointer(&num);
    std::cout << "modifyByPointer后: " << num << std::endl;
    
    // 通过引用修改
    modifyByReference(num);
    std::cout << "modifyByReference后: " << num << std::endl;
    
    // 返回引用
    int& ref = returnReference(num);
    ref = 300;
    std::cout << "returnReference后: " << num << std::endl;
    
    // 避免返回局部变量的引用
    // int& dangerousReturn() { int local = 500; return local; }  // 危险！
    
    takeRvalueRef(500);  // 传入右值
    takeRvalueRef(std::move(num));  // 将左值转换为右值
    
    std::cout << std::endl;
}

// =============================================================================
// 9. 函数指针
// =============================================================================

// 普通函数
int add(int a, int b) {
    return a + b;
}

int subtract(int a, int b) {
    return a - b;
}

// 函数指针作为参数
void calculator(int a, int b, int (*func)(int, int)) {
    std::cout << "计算结果: " << func(a, b) << std::endl;
}

void functionPointerDemo() {
    std::cout << "=== 函数指针演示 ===" << std::endl;
    
    // 声明和初始化函数指针
    int (*funcPtr)(int, int) = add;
    
    // 调用函数指针
    int result1 = funcPtr(10, 5);
    std::cout << "funcPtr(10, 5) = " << result1 << std::endl;
    
    // 切换函数指针指向
    funcPtr = subtract;
    int result2 = funcPtr(10, 5);
    std::cout << "funcPtr(10, 5) = " << result2 << std::endl;
    
    // 函数指针作为参数
    std::cout << "calculator(20, 7, add): ";
    calculator(20, 7, add);
    
    std::cout << "calculator(20, 7, subtract): ";
    calculator(20, 7, subtract);
    
    // 使用typedef简化函数指针类型
    typedef int (*ArithmeticFunc)(int, int);
    ArithmeticFunc funcAdd = add;
    std::cout << "typedef函数指针: funcAdd(15, 3) = " << funcAdd(15, 3) << std::endl;
    
    // 使用std::function（C++11+）
    std::function<int(int, int)> func = add;
    std::cout << "std::function: func(12, 4) = " << func(12, 4) << std::endl;
    
    std::cout << std::endl;
}

// =============================================================================
// 10. 指针与lambda表达式
// =============================================================================

void pointerLambdaDemo() {
    std::cout << "=== 指针与lambda表达式演示 ===" << std::endl;
    
    // lambda捕获指针
    int value = 100;
    int* pValue = &value;
    
    auto lambdaCapturePtr = [pValue]() {
        std::cout << "lambda捕获指针: *pValue = " << *pValue << std::endl;
    };
    
    lambdaCapturePtr();
    
    // 修改指针指向的值
    *pValue = 200;
    lambdaCapturePtr();
    
    // lambda返回指针
    auto lambdaReturnPtr = []() -> int* {
        static int staticValue = 300;  // 静态变量，避免返回局部变量指针
        return &staticValue;
    };
    
    int* resultPtr = lambdaReturnPtr();
    std::cout << "lambda返回指针: *resultPtr = " << *resultPtr << std::endl;
    
    // lambda作为函数指针（使用+转换）
    auto lambda = [](int a, int b) -> int {
        return a * b;
    };
    
    int (*lambdaFuncPtr)(int, int) = +lambda;
    std::cout << "lambda作为函数指针: lambdaFuncPtr(5, 6) = " << lambdaFuncPtr(5, 6) << std::endl;
    
    std::cout << std::endl;
}

// =============================================================================
// 11. 指针与数组
// =============================================================================

void pointerArrayDemo() {
    std::cout << "=== 指针与数组演示 ===" << std::endl;
    
    // 数组名作为指针
    int arr[] = {1, 2, 3, 4, 5};
    int* p = arr;
    
    std::cout << "数组元素: ";
    for (size_t i = 0; i < 5; ++i) {
        std::cout << p[i] << " ";  // 指针可以使用数组下标访问
    }
    std::cout << std::endl;
    
    // 二维数组与指针
    int matrix[2][3] = {{1, 2, 3}, {4, 5, 6}};
    int (*pMatrix)[3] = matrix;  // 指向包含3个int的数组的指针
    
    std::cout << "二维数组元素: " << std::endl;
    for (int i = 0; i < 2; ++i) {
        for (int j = 0; j < 3; ++j) {
            std::cout << pMatrix[i][j] << " ";
        }
        std::cout << std::endl;
    }
    
    // 指针数组
    int a = 10, b = 20, c = 30;
    int* ptrs[] = {&a, &b, &c};
    
    std::cout << "指针数组元素: ";
    for (size_t i = 0; i < 3; ++i) {
        std::cout << *ptrs[i] << " ";
    }
    std::cout << std::endl;
    
    std::cout << std::endl;
}

// =============================================================================
// 12. 智能指针基础
// =============================================================================

void smartPointerDemo() {
    std::cout << "=== 智能指针基础演示 ===" << std::endl;
    
    // unique_ptr - 独占所有权
    std::unique_ptr<int> uniquePtr = std::make_unique<int>(100);
    std::cout << "unique_ptr: " << *uniquePtr << std::endl;
    
    // 转移所有权
    std::unique_ptr<int> uniquePtr2 = std::move(uniquePtr);
    // std::cout << *uniquePtr << std::endl;  // 错误：uniquePtr已无所有权
    std::cout << "unique_ptr2 (转移所有权): " << *uniquePtr2 << std::endl;
    
    // shared_ptr - 共享所有权
    std::shared_ptr<int> sharedPtr = std::make_shared<int>(200);
    std::shared_ptr<int> sharedPtr2 = sharedPtr;
    std::cout << "sharedPtr: " << *sharedPtr << ", use_count: " << sharedPtr.use_count() << std::endl;
    
    // weak_ptr - 弱引用，不增加引用计数
    std::weak_ptr<int> weakPtr = sharedPtr;
    std::cout << "weak_ptr lock(): " << *weakPtr.lock() << ", use_count: " << sharedPtr.use_count() << std::endl;
    
    // 自定义删除器
    std::shared_ptr<int> customDeleterPtr(new int[10], [](int* p) {
        std::cout << "自定义删除器被调用，释放数组内存" << std::endl;
        delete[] p;
    });
    
    std::cout << std::endl;
}

// =============================================================================
// 13. 指针与多态
// =============================================================================

class Shape {
public:
    virtual ~Shape() = default;
    virtual void draw() const = 0;
};

class Circle : public Shape {
public:
    // 默认构造函数
    Circle() = default;
    
    void draw() const override {
        std::cout << "绘制圆形" << std::endl;
    }
};

class Rectangle : public Shape {
public:
    // 默认构造函数
    Rectangle() = default;
    
    void draw() const override {
        std::cout << "绘制矩形" << std::endl;
    }
};

void pointerPolymorphismDemo() {
    std::cout << "=== 指针与多态演示 ===" << std::endl;
    
    // 使用基类指针指向派生类对象（使用new方式，兼容旧版编译器）
    std::unique_ptr<Shape> shape1(new Circle());
    
    // 动态绑定，调用正确的派生类方法
    shape1->draw();
    
    // 普通指针实现多态
    Shape* shapePtr = new Circle();
    shapePtr->draw();
    delete shapePtr;  // 虚析构函数确保正确释放
    
    std::cout << std::endl;
}

// =============================================================================
// 14. 指针与引用的区别
// =============================================================================

void pointerReferenceDifferenceDemo() {
    std::cout << "=== 指针与引用的区别演示 ===" << std::endl;
    
    // 1. 空值
    int* nullPtr = nullptr;  // 指针可以为空
    // int& nullRef;  // 错误：引用不能为空
    
    // 2. 重新绑定
    int a = 10, b = 20;
    int* p = &a;
    p = &b;  // 指针可以重新绑定
    
    int& ref = a;
    // ref = b;  // 这是赋值，不是重新绑定
    
    // 3. 多级指针与多级引用
    int** pp = &p;  // 指向指针的指针
    // int&& refref = ref;  // 引用折叠为int&，不是多级引用
    
    // 4. 算术运算
    int arr[] = {1, 2, 3};
    p = arr;
    p++;  // 指针可以进行算术运算
    // ref++;  // 这是对值的递增，不是对引用的运算
    
    // 5. 大小
    std::cout << "sizeof(int*): " << sizeof(int*) << std::endl;
    std::cout << "sizeof(int&): " << sizeof(int&) << std::endl;  // 引用大小等于所引用类型大小
    
    // 6. 解引用
    std::cout << "指针解引用: " << *p << std::endl;
    std::cout << "引用直接使用: " << ref << std::endl;
    
    std::cout << std::endl;
}

// =============================================================================
// 15. 指针与constexpr
// =============================================================================

void constexprPointerDemo() {
    std::cout << "=== 指针与constexpr演示 ===" << std::endl;
    
    // 静态数组（地址是常量表达式）
    static constexpr int arr[] = {1, 2, 3, 4, 5};
    
    // 指向静态数组的指针（编译时常量）
    constexpr const int* pArr = arr;
    std::cout << "指向静态数组的constexpr指针: *pArr = " << *pArr << std::endl;
    
    // 编译时计算指针差值
    constexpr ptrdiff_t diff = &arr[3] - pArr;
    std::cout << "编译时指针差值: " << diff << std::endl;
    
    // 指向数组元素的指针
    constexpr const int* pArr3 = &arr[3];
    std::cout << "指向数组元素的constexpr指针: *pArr3 = " << *pArr3 << std::endl;
    
    // 比较指针
    constexpr bool isEqual = pArr == &arr[0];
    std::cout << "pArr == &arr[0]: " << (isEqual ? "true" : "false") << std::endl;
    
    // 演示constexpr指针的基本使用
    std::cout << "数组元素访问: " << std::endl;
    std::cout << "arr[0] = " << pArr[0] << std::endl;
    std::cout << "arr[1] = " << *(pArr + 1) << std::endl;
    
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
    std::cout << "            C++20 指针与引用深入演示程序\n";
    std::cout << "=======================================================\n";
    
    // 运行各个演示函数
    basicPointerDemo();
    pointerArithmeticDemo();
    pointerToPointerDemo();
    constPointerDemo();
    basicReferenceDemo();
    lvalueRvalueRefDemo();
    constReferenceDemo();
    functionPointerReferenceDemo();
    functionPointerDemo();
    pointerLambdaDemo();
    pointerArrayDemo();
    smartPointerDemo();
    pointerPolymorphismDemo();
    pointerReferenceDifferenceDemo();
    constexprPointerDemo();
    
    std::cout << "=======================================================\n";
    std::cout << "               指针与引用深入演示程序结束！\n";
    std::cout << "=======================================================\n";
    
    return 0;
}