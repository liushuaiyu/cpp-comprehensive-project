// =============================================================================
// C++20 友元关系演示程序
// 演示友元函数、友元类、友元的使用场景
// =============================================================================

#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <utility>
#include <cmath>

// 中文显示配置（Windows）
#ifdef _WIN32
#include <windows.h>
#endif

// =============================================================================
// 演示1：友元函数基础
// =============================================================================

class Rectangle {
private:
    double width;
    double height;

public:
    Rectangle(double w, double h) : width(w), height(h) {}

    // 声明友元函数：允许外部函数访问私有成员
    friend double calculateArea(const Rectangle& rect);
    friend double calculatePerimeter(const Rectangle& rect);
    friend std::ostream& operator<<(std::ostream& os, const Rectangle& rect);

    // 友元函数也可以是类的成员函数
    friend class RectangleCalculator;
};

// 友元函数定义：可以直接访问Rectangle的私有成员
double calculateArea(const Rectangle& rect) {
    return rect.width * rect.height;
}

double calculatePerimeter(const Rectangle& rect) {
    return 2 * (rect.width + rect.height);
}

// 流输出运算符作为友元函数 - 确保只处理Rectangle类型
inline std::ostream& operator<<(std::ostream& os, const Rectangle& rect) {
    os << "Rectangle(width=" << rect.width << ", height=" << rect.height << ")";
    return os;
}

// =============================================================================
// 演示2：友元类
// =============================================================================

class RectangleCalculator {
private:
    std::string name;

public:
    explicit RectangleCalculator(const std::string& n) : name(n) {}

    // 使用友元关系访问Rectangle的私有成员
    double getArea(const Rectangle& rect) const {
        return calculateArea(rect);
    }

    double getPerimeter(const Rectangle& rect) const {
        return calculatePerimeter(rect);
    }

    // 可以修改Rectangle的私有成员
    void scaleRectangle(Rectangle& rect, double factor) {
        rect.width *= factor;
        rect.height *= factor;
    }

    const std::string& getName() const { return name; }
};

// =============================================================================
// 演示3：嵌套友元类
// =============================================================================

class Outer {
private:
    int outerPrivate = 42;

    // 内部类声明为私有
    class InnerPrivate {
    private:
        int innerPrivate = 100;
    public:
        // 声明Outer为InnerPrivate的友元
        friend class Outer;
    };

public:
    // 内部类声明为公开
    class InnerPublic {
    private:
        int innerPublic = 200;
    public:
        // 声明Outer为InnerPublic的友元
        friend class Outer;
    };

    // 使用友元关系访问内部类的私有成员
    int getInnerPrivateValue() {
        InnerPrivate inner;
        return inner.innerPrivate;
    }

    int getInnerPublicValue() {
        InnerPublic inner;
        return inner.innerPublic;
    }

    // 外部友元类
    friend class OuterFriend;
};

// 外部类访问Outer的私有成员
class OuterFriend {
public:
    int getOuterPrivate(const Outer& outer) {
        return outer.outerPrivate;
    }
};



// =============================================================================
// 演示5：友元的使用场景 - 工厂模式
// =============================================================================

class SecretProduct {
private:
    std::string secretName;
    int secretValue;

    // 私有构造函数，只能通过友元工厂类创建
    SecretProduct(const std::string& name, int value) 
        : secretName(name), secretValue(value) {}

    // 声明工厂类为友元
    friend class SecretProductFactory;

public:
    void printInfo() const {
        std::cout << "SecretProduct(name='" << secretName 
                  << "', value=" << secretValue << ")" << std::endl;
    }
};

class SecretProductFactory {
private:
    int nextId = 0;

public:
    // 工厂方法：可以调用SecretProduct的私有构造函数
    SecretProduct createProduct(const std::string& name) {
        return SecretProduct(name, ++nextId);
    }

    SecretProduct createSpecialProduct() {
        return SecretProduct("Special", 999);
    }
};

// =============================================================================
// 演示6：友元与继承 - 注意：友元关系不会被继承
// =============================================================================

class Base {
private:
    int basePrivate = 10;

protected:
    int baseProtected = 20;

public:
    int basePublic = 30;

    // 声明友元类
    friend class BaseFriend;
};

class Derived : public Base {
private:
    int derivedPrivate = 100;

public:
    // Derived的友元不会自动获得Base的友元权限
    friend class DerivedFriend;
};

class BaseFriend {
public:
    void accessBase(const Base& base) {
        std::cout << "BaseFriend accessing Base: private=" << base.basePrivate 
                  << ", protected=" << base.baseProtected 
                  << ", public=" << base.basePublic << std::endl;
    }

    // 可以访问Base，但不能访问Derived的私有成员
    void accessDerived(const Derived& derived) {
        std::cout << "BaseFriend accessing Derived: " 
                  << ", baseProtected=" << derived.baseProtected 
                  << ", basePublic=" << derived.basePublic << std::endl;
        // 无法访问：derived.derivedPrivate
    }
};

class DerivedFriend {
public:
    void accessDerived(const Derived& derived) {
        std::cout << "DerivedFriend accessing Derived: " 
                  << ", baseProtected=" << derived.baseProtected 
                  << ", basePublic=" << derived.basePublic 
                  << ", derivedPrivate=" << derived.derivedPrivate << std::endl;
        // 无法访问：derived.basePrivate
    }
};

// =============================================================================
// 演示7：简化版通用面积计算器
// =============================================================================

// 简化版：通用面积计算器，不使用C++20概念
class GenericAreaCalculator {
private:
    std::string name;

public:
    explicit GenericAreaCalculator(const std::string& n) : name(n) {}

    // 普通友元函数，不使用概念约束
    friend double calculateGenericArea(const GenericAreaCalculator& calc, const Rectangle& obj) {
        return calculateArea(obj);
    }

    const std::string& getName() const { return name; }
};

// =============================================================================
// 演示8：友元与智能指针
// =============================================================================

class Resource {
private:
    std::string name;
    int value;

    Resource(const std::string& n, int v) : name(n), value(v) {}

    // 声明友元函数，用于创建智能指针
    friend std::unique_ptr<Resource> createResource(const std::string& name, int value);
    friend std::shared_ptr<Resource> createSharedResource(const std::string& name, int value);

public:
    ~Resource() {
        std::cout << "Resource '" << name << "' destroyed" << std::endl;
    }

    void print() const {
        std::cout << "Resource(name='" << name << "', value=" << value << ")" << std::endl;
    }
};

// 友元函数：创建unique_ptr
std::unique_ptr<Resource> createResource(const std::string& name, int value) {
    return std::unique_ptr<Resource>(new Resource(name, value));
}

// 友元函数：创建shared_ptr
std::shared_ptr<Resource> createSharedResource(const std::string& name, int value) {
    return std::shared_ptr<Resource>(new Resource(name, value));
}

// =============================================================================
// 主函数
// =============================================================================
int main() {
    // 配置Windows控制台为UTF-8编码，确保中文正常显示
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif

    std::cout << "=======================================================" << std::endl;
    std::cout << "            C++20 友元关系完整演示程序" << std::endl;
    std::cout << "=======================================================" << std::endl;

    // =========================================================================
    // 1. 友元函数基础演示
    // =========================================================================
    std::cout << "\n=== 1. 友元函数基础演示 ===" << std::endl;

    Rectangle rect(5.0, 3.0);
    std::cout << "Rectangle: " << rect << std::endl;
    std::cout << "Area: " << calculateArea(rect) << std::endl;
    std::cout << "Perimeter: " << calculatePerimeter(rect) << std::endl;

    // =========================================================================
    // 2. 友元类演示
    // =========================================================================
    std::cout << "\n=== 2. 友元类演示 ===" << std::endl;

    RectangleCalculator calculator("MyCalculator");
    std::cout << "Calculator: " << calculator.getName() << std::endl;
    std::cout << "Area (via calculator): " << calculator.getArea(rect) << std::endl;
    
    calculator.scaleRectangle(rect, 2.0);
    std::cout << "After scaling by 2x: " << rect << std::endl;
    std::cout << "New Area: " << calculateArea(rect) << std::endl;

    // =========================================================================
    // 3. 嵌套友元类演示
    // =========================================================================
    std::cout << "\n=== 3. 嵌套友元类演示 ===" << std::endl;

    Outer outer;
    std::cout << "Inner private value: " << outer.getInnerPrivateValue() << std::endl;
    std::cout << "Inner public value: " << outer.getInnerPublicValue() << std::endl;

    OuterFriend outerFriend;
    std::cout << "Outer private via friend: " << outerFriend.getOuterPrivate(outer) << std::endl;



    // =========================================================================
    // 5. 工厂模式演示
    // =========================================================================
    std::cout << "\n=== 5. 工厂模式演示 ===" << std::endl;

    SecretProductFactory factory;
    SecretProduct product1 = factory.createProduct("Test1");
    SecretProduct product2 = factory.createProduct("Test2");
    SecretProduct special = factory.createSpecialProduct();

    product1.printInfo();
    product2.printInfo();
    special.printInfo();

    // =========================================================================
    // 6. 友元与继承演示
    // =========================================================================
    std::cout << "\n=== 6. 友元与继承演示 ===" << std::endl;

    Base base;
    Derived derived;
    BaseFriend baseFriend;
    DerivedFriend derivedFriend;

    baseFriend.accessBase(base);
    baseFriend.accessDerived(derived);
    derivedFriend.accessDerived(derived);

    // =========================================================================
    // 7. C++20 约束友元演示
    // =========================================================================
    std::cout << "\n=== 7. C++20 约束友元演示 ===" << std::endl;

    GenericAreaCalculator genericCalc("GenericCalc");
    std::cout << "Generic calculator: " << genericCalc.getName() << std::endl;
    std::cout << "Calculated area: " << calculateGenericArea(genericCalc, rect) << std::endl;

    // =========================================================================
    // 8. 友元与智能指针演示
    // =========================================================================
    std::cout << "\n=== 8. 友元与智能指针演示 ===" << std::endl;

    auto uniqueRes = createResource("UniqueResource", 100);
    uniqueRes->print();

    auto sharedRes = createSharedResource("SharedResource", 200);
    sharedRes->print();
    std::cout << "Shared use count: " << sharedRes.use_count() << std::endl;

    // =========================================================================
    // 9. 友元的最佳实践
    // =========================================================================
    std::cout << "\n=== 9. 友元的最佳实践 ===" << std::endl;
    std::cout << "1. 最小化友元关系，只授予必要的访问权限" << std::endl;
    std::cout << "2. 友元关系不会被继承，需要明确声明" << std::endl;
    std::cout << "3. 友元可以用于运算符重载和工厂模式" << std::endl;
    std::cout << "4. 友元可以访问私有构造函数，实现单例或工厂模式" << std::endl;
    std::cout << "5. C++20 约束友元可以提高类型安全性" << std::endl;

    std::cout << "\n=======================================================" << std::endl;
    std::cout << "              友元关系演示程序结束" << std::endl;
    std::cout << "=======================================================" << std::endl;

    return 0;
}
