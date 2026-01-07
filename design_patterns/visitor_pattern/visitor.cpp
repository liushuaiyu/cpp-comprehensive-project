// =============================================================================
// 访问者模式（Visitor Pattern）演示程序
// C++20标准实现
// =============================================================================
// 访问者模式简介：
// 访问者模式是一种行为型设计模式，它允许你在不修改现有类层次结构的情况下，
// 为该结构中的元素添加新的操作。这种模式的核心思想是将数据结构与操作分离，
// 使得操作可以独立地变化。
//
// 主要角色：
// 1. Visitor（访问者）：声明了对每一种ConcreteElement的访问操作visit()方法
// 2. ConcreteVisitor（具体访问者）：实现了Visitor接口，对不同元素执行具体操作
// 3. Element（元素）：声明了接受访问者的accept()方法
// 4. ConcreteElement（具体元素）：实现了Element接口，调用访问者的visit()方法
// 5. ObjectStructure（对象结构）：管理元素集合，提供遍历元素的方法
//
// 优缺点：
// 优点：
// - 符合单一职责原则，将相关操作集中到一个访问者类中
// - 增加新操作时无需修改元素类，只需添加新的访问者类
// - 可以在不修改元素结构的情况下，对元素进行复杂的操作
// 缺点：
// - 增加新元素类型时，需要修改所有访问者类
// - 破坏了元素类的封装性，访问者需要知道元素的内部结构
//
// 适用场景：
// - 元素类结构相对稳定，但需要经常添加新的操作
// - 需要对一个复杂对象结构中的所有元素执行某些操作
// - 需要将相关的操作集中到一个地方，而不是分散到各个元素类中
// =============================================================================

#include <iostream>
#include <vector>
#include <memory>
#include <cmath>
#include <string>

// 确保M_PI等数学常量可用
#define _USE_MATH_DEFINES

// 中文显示配置（Windows）
#ifdef _WIN32
#include <windows.h>
#endif

// 前向声明元素类
template <typename Visitor>
class Circle;
template <typename Visitor>
class Rectangle;
template <typename Visitor>
class Triangle;

// =============================================================================
// 访问者接口：ShapeVisitor
// 定义了对所有具体形状元素的访问方法
// =============================================================================
template <typename Visitor>
class ShapeVisitor {
public:
    virtual ~ShapeVisitor() = default;
    
    // 访问圆形
    virtual void visit(Circle<Visitor>& circle) = 0;
    
    // 访问矩形
    virtual void visit(Rectangle<Visitor>& rectangle) = 0;
    
    // 访问三角形
    virtual void visit(Triangle<Visitor>& triangle) = 0;
};

// =============================================================================
// 元素接口：Shape
// 定义了接受访问者的方法
// =============================================================================
template <typename Visitor>
class Shape {
public:
    virtual ~Shape() = default;
    
    // 接受访问者
    virtual void accept(Visitor& visitor) = 0;
    
    // 获取形状名称
    virtual std::string getName() const = 0;
};

// =============================================================================
// 具体元素：Circle（圆形）
// =============================================================================
template <typename Visitor>
class Circle : public Shape<Visitor> {
private:
    double radius_;  // 半径
    std::string name_;  // 名称

public:
    // 构造函数
    Circle(double radius, const std::string& name) : radius_(radius), name_(name) {}
    
    // 接受访问者（双分派机制）
    void accept(Visitor& visitor) override {
        visitor.visit(*this);
    }
    
    // 获取形状名称
    std::string getName() const override {
        return name_;
    }
    
    // 获取半径
    [[nodiscard]] double getRadius() const {
        return radius_;
    }
};

// =============================================================================
// 具体元素：Rectangle（矩形）
// =============================================================================
template <typename Visitor>
class Rectangle : public Shape<Visitor> {
private:
    double width_;   // 宽度
    double height_;  // 高度
    std::string name_;  // 名称

public:
    // 构造函数
    Rectangle(double width, double height, const std::string& name) 
        : width_(width), height_(height), name_(name) {}
    
    // 接受访问者
    void accept(Visitor& visitor) override {
        visitor.visit(*this);
    }
    
    // 获取形状名称
    std::string getName() const override {
        return name_;
    }
    
    // 获取宽度
    [[nodiscard]] double getWidth() const {
        return width_;
    }
    
    // 获取高度
    [[nodiscard]] double getHeight() const {
        return height_;
    }
};

// =============================================================================
// 具体元素：Triangle（三角形）
// =============================================================================
template <typename Visitor>
class Triangle : public Shape<Visitor> {
private:
    double a_;  // 边长a
    double b_;  // 边长b
    double c_;  // 边长c
    std::string name_;  // 名称

public:
    // 构造函数
    Triangle(double a, double b, double c, const std::string& name) 
        : a_(a), b_(b), c_(c), name_(name) {}
    
    // 接受访问者
    void accept(Visitor& visitor) override {
        visitor.visit(*this);
    }
    
    // 获取形状名称
    std::string getName() const override {
        return name_;
    }
    
    // 获取边长a
    [[nodiscard]] double getA() const {
        return a_;
    }
    
    // 获取边长b
    [[nodiscard]] double getB() const {
        return b_;
    }
    
    // 获取边长c
    [[nodiscard]] double getC() const {
        return c_;
    }
};

// =============================================================================
// 具体访问者：AreaVisitor（面积计算访问者）
// 计算各种形状的面积
// =============================================================================
class AreaVisitor : public ShapeVisitor<AreaVisitor> {
private:
    double totalArea_ = 0.0;  // 总面积

public:
    // 访问圆形，计算面积
    void visit(Circle<AreaVisitor>& circle) override {
        double area = M_PI * circle.getRadius() * circle.getRadius();
        totalArea_ += area;
        std::cout << circle.getName() << "的面积: " << area << std::endl;
    }
    
    // 访问矩形，计算面积
    void visit(Rectangle<AreaVisitor>& rectangle) override {
        double area = rectangle.getWidth() * rectangle.getHeight();
        totalArea_ += area;
        std::cout << rectangle.getName() << "的面积: " << area << std::endl;
    }
    
    // 访问三角形，计算面积（海伦公式）
    void visit(Triangle<AreaVisitor>& triangle) override {
        double a = triangle.getA();
        double b = triangle.getB();
        double c = triangle.getC();
        double s = (a + b + c) / 2;
        double area = std::sqrt(s * (s - a) * (s - b) * (s - c));
        totalArea_ += area;
        std::cout << triangle.getName() << "的面积: " << area << std::endl;
    }
    
    // 获取总面积
    [[nodiscard]] double getTotalArea() const {
        return totalArea_;
    }
};

// =============================================================================
// 具体访问者：PerimeterVisitor（周长计算访问者）
// 计算各种形状的周长
// =============================================================================
class PerimeterVisitor : public ShapeVisitor<PerimeterVisitor> {
private:
    double totalPerimeter_ = 0.0;  // 总周长

public:
    // 访问圆形，计算周长
    void visit(Circle<PerimeterVisitor>& circle) override {
        double perimeter = 2 * M_PI * circle.getRadius();
        totalPerimeter_ += perimeter;
        std::cout << circle.getName() << "的周长: " << perimeter << std::endl;
    }
    
    // 访问矩形，计算周长
    void visit(Rectangle<PerimeterVisitor>& rectangle) override {
        double perimeter = 2 * (rectangle.getWidth() + rectangle.getHeight());
        totalPerimeter_ += perimeter;
        std::cout << rectangle.getName() << "的周长: " << perimeter << std::endl;
    }
    
    // 访问三角形，计算周长
    void visit(Triangle<PerimeterVisitor>& triangle) override {
        double perimeter = triangle.getA() + triangle.getB() + triangle.getC();
        totalPerimeter_ += perimeter;
        std::cout << triangle.getName() << "的周长: " << perimeter << std::endl;
    }
    
    // 获取总周长
    [[nodiscard]] double getTotalPerimeter() const {
        return totalPerimeter_;
    }
};

// =============================================================================
// 对象结构：ShapeCollection（形状集合）
// 管理形状元素集合，提供遍历和接受访问者的方法
// =============================================================================
template <typename Visitor>
class ShapeCollection {
private:
    // 使用智能指针管理形状对象，确保内存安全
    std::vector<std::unique_ptr<Shape<Visitor>>> shapes_;

public:
    // 添加形状
    void addShape(std::unique_ptr<Shape<Visitor>> shape) {
        shapes_.push_back(std::move(shape));
    }
    
    // 接受访问者，遍历所有形状
    void accept(Visitor& visitor) {
        for (auto& shape : shapes_) {
            shape->accept(visitor);
        }
    }
    
    // 获取形状数量
    [[nodiscard]] size_t getShapeCount() const {
        return shapes_.size();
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
    
    std::cout << "访问者模式演示程序（C++20）" << std::endl;
    std::cout << "====================================" << std::endl;
    
    // 创建形状集合
    ShapeCollection<AreaVisitor> areaCollection;
    ShapeCollection<PerimeterVisitor> perimeterCollection;
    
    // 添加各种形状到集合中
    areaCollection.addShape(std::make_unique<Circle<AreaVisitor>>(5.0, "圆形1"));
    areaCollection.addShape(std::make_unique<Rectangle<AreaVisitor>>(4.0, 6.0, "矩形1"));
    areaCollection.addShape(std::make_unique<Triangle<AreaVisitor>>(3.0, 4.0, 5.0, "三角形1"));
    
    perimeterCollection.addShape(std::make_unique<Circle<PerimeterVisitor>>(5.0, "圆形1"));
    perimeterCollection.addShape(std::make_unique<Rectangle<PerimeterVisitor>>(4.0, 6.0, "矩形1"));
    perimeterCollection.addShape(std::make_unique<Triangle<PerimeterVisitor>>(3.0, 4.0, 5.0, "三角形1"));
    
    std::cout << std::endl << "=== 计算面积 ===" << std::endl;
    AreaVisitor areaVisitor;
    areaCollection.accept(areaVisitor);
    std::cout << "总面积: " << areaVisitor.getTotalArea() << std::endl;
    
    std::cout << std::endl << "=== 计算周长 ===" << std::endl;
    PerimeterVisitor perimeterVisitor;
    perimeterCollection.accept(perimeterVisitor);
    std::cout << "总周长: " << perimeterVisitor.getTotalPerimeter() << std::endl;
    
    std::cout << std::endl << "演示结束，按任意键退出..." << std::endl;
    std::cin.get();
    
    return 0;
}