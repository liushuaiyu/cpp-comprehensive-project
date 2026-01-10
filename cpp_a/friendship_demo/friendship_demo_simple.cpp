// =============================================================================
// C++20 友元关系简化演示程序
// 演示友元函数、友元类、友元的使用场景
// =============================================================================

#include <iostream>
#include <string>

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
    friend class RectangleCalculator;

    // 获取私有成员的公共接口（用于测试）
    double getWidth() const { return width; }
    double getHeight() const { return height; }
};

// 友元函数定义：可以直接访问Rectangle的私有成员
double calculateArea(const Rectangle& rect) {
    return rect.width * rect.height;
}

double calculatePerimeter(const Rectangle& rect) {
    return 2 * (rect.width + rect.height);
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
// 演示3：友元与工厂模式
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
// 演示4：友元与继承 - 注意：友元关系不会被继承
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
    }
};

class DerivedFriend {
public:
    void accessDerived(const Derived& derived) {
        std::cout << "DerivedFriend accessing Derived: " 
                  << ", baseProtected=" << derived.baseProtected 
                  << ", basePublic=" << derived.basePublic 
                  << ", derivedPrivate=" << derived.derivedPrivate << std::endl;
    }
};

// =============================================================================
// 主函数
// =============================================================================
int main() {
    // 配置Windows控制台为UTF-8编码，确保中文正常显示
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif

    std::cout << "=======================================================" << std::endl;
    std::cout << "            C++20 友元关系简化演示程序" << std::endl;
    std::cout << "=======================================================" << std::endl;

    // =========================================================================
    // 1. 友元函数基础演示
    // =========================================================================
    std::cout << "\n=== 1. 友元函数基础演示 ===" << std::endl;

    Rectangle rect(5.0, 3.0);
    std::cout << "Rectangle: width=" << rect.getWidth() << ", height=" << rect.getHeight() << std::endl;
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
    std::cout << "After scaling by 2x: width=" << rect.getWidth() << ", height=" << rect.getHeight() << std::endl;
    std::cout << "New Area: " << calculateArea(rect) << std::endl;

    // =========================================================================
    // 3. 工厂模式演示
    // =========================================================================
    std::cout << "\n=== 3. 工厂模式演示 ===" << std::endl;

    SecretProductFactory factory;
    SecretProduct product1 = factory.createProduct("Test1");
    SecretProduct product2 = factory.createProduct("Test2");
    SecretProduct special = factory.createSpecialProduct();

    product1.printInfo();
    product2.printInfo();
    special.printInfo();

    // =========================================================================
    // 4. 友元与继承演示
    // =========================================================================
    std::cout << "\n=== 4. 友元与继承演示 ===" << std::endl;

    Base base;
    Derived derived;
    BaseFriend baseFriend;
    DerivedFriend derivedFriend;

    baseFriend.accessBase(base);
    baseFriend.accessDerived(derived);
    derivedFriend.accessDerived(derived);

    // =========================================================================
    // 5. 友元的最佳实践
    // =========================================================================
    std::cout << "\n=== 5. 友元的最佳实践 ===" << std::endl;
    std::cout << "1. 最小化友元关系，只授予必要的访问权限" << std::endl;
    std::cout << "2. 友元关系不会被继承，需要明确声明" << std::endl;
    std::cout << "3. 友元可以用于运算符重载和工厂模式" << std::endl;
    std::cout << "4. 友元可以访问私有构造函数，实现单例或工厂模式" << std::endl;

    std::cout << "\n=======================================================" << std::endl;
    std::cout << "              友元关系演示程序结束" << std::endl;
    std::cout << "=======================================================" << std::endl;

    return 0;
}
