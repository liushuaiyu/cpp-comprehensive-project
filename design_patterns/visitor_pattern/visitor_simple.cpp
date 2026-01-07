// =============================================================================
// Visitor Pattern Demo Program
// C++20 Standard Implementation
// =============================================================================
// Visitor Pattern Introduction:
// The visitor pattern is a behavioral design pattern that allows you to add
// new operations to existing object structures without modifying those structures.
// It separates algorithms from the objects on which they operate.
//
// Main Roles:
// 1. Visitor: Declares visit methods for each type of ConcreteElement
// 2. ConcreteVisitor: Implements the Visitor interface, performs specific operations
// 3. Element: Declares the accept method that accepts a visitor
// 4. ConcreteElement: Implements the Element interface, calls visitor's visit method
// 5. ObjectStructure: Manages a collection of elements, provides traversal methods
// =============================================================================

// Ensure math constants like M_PI are available
#define _USE_MATH_DEFINES

#include <iostream>
#include <vector>
#include <memory>
#include <cmath>
#include <string>

// Forward declarations of element classes
template <typename Visitor>
class Circle;
template <typename Visitor>
class Rectangle;
template <typename Visitor>
class Triangle;

// =============================================================================
// Visitor Interface: ShapeVisitor
// =============================================================================
template <typename Visitor>
class ShapeVisitor {
public:
    virtual ~ShapeVisitor() = default;
    virtual void visit(Circle<Visitor>& circle) = 0;
    virtual void visit(Rectangle<Visitor>& rectangle) = 0;
    virtual void visit(Triangle<Visitor>& triangle) = 0;
};

// =============================================================================
// Element Interface: Shape
// =============================================================================
template <typename Visitor>
class Shape {
public:
    virtual ~Shape() = default;
    virtual void accept(Visitor& visitor) = 0;
    virtual std::string getName() const = 0;
};

// =============================================================================
// Concrete Element: Circle
// =============================================================================
template <typename Visitor>
class Circle : public Shape<Visitor> {
private:
    double radius_;
    std::string name_;

public:
    Circle(double radius, const std::string& name) : radius_(radius), name_(name) {}
    
    void accept(Visitor& visitor) override {
        visitor.visit(*this);
    }
    
    std::string getName() const override {
        return name_;
    }
    
    [[nodiscard]] double getRadius() const {
        return radius_;
    }
};

// =============================================================================
// Concrete Element: Rectangle
// =============================================================================
template <typename Visitor>
class Rectangle : public Shape<Visitor> {
private:
    double width_;
    double height_;
    std::string name_;

public:
    Rectangle(double width, double height, const std::string& name) 
        : width_(width), height_(height), name_(name) {}
    
    void accept(Visitor& visitor) override {
        visitor.visit(*this);
    }
    
    std::string getName() const override {
        return name_;
    }
    
    [[nodiscard]] double getWidth() const {
        return width_;
    }
    
    [[nodiscard]] double getHeight() const {
        return height_;
    }
};

// =============================================================================
// Concrete Element: Triangle
// =============================================================================
template <typename Visitor>
class Triangle : public Shape<Visitor> {
private:
    double a_;
    double b_;
    double c_;
    std::string name_;

public:
    Triangle(double a, double b, double c, const std::string& name) 
        : a_(a), b_(b), c_(c), name_(name) {}
    
    void accept(Visitor& visitor) override {
        visitor.visit(*this);
    }
    
    std::string getName() const override {
        return name_;
    }
    
    [[nodiscard]] double getA() const {
        return a_;
    }
    
    [[nodiscard]] double getB() const {
        return b_;
    }
    
    [[nodiscard]] double getC() const {
        return c_;
    }
};

// =============================================================================
// Concrete Visitor: AreaVisitor
// =============================================================================
class AreaVisitor : public ShapeVisitor<AreaVisitor> {
private:
    double totalArea_ = 0.0;

public:
    void visit(Circle<AreaVisitor>& circle) override {
        double area = M_PI * circle.getRadius() * circle.getRadius();
        totalArea_ += area;
        std::cout << circle.getName() << " area: " << area << std::endl;
    }
    
    void visit(Rectangle<AreaVisitor>& rectangle) override {
        double area = rectangle.getWidth() * rectangle.getHeight();
        totalArea_ += area;
        std::cout << rectangle.getName() << " area: " << area << std::endl;
    }
    
    void visit(Triangle<AreaVisitor>& triangle) override {
        double a = triangle.getA();
        double b = triangle.getB();
        double c = triangle.getC();
        double s = (a + b + c) / 2;
        double area = std::sqrt(s * (s - a) * (s - b) * (s - c));
        totalArea_ += area;
        std::cout << triangle.getName() << " area: " << area << std::endl;
    }
    
    [[nodiscard]] double getTotalArea() const {
        return totalArea_;
    }
};

// =============================================================================
// Concrete Visitor: PerimeterVisitor
// =============================================================================
class PerimeterVisitor : public ShapeVisitor<PerimeterVisitor> {
private:
    double totalPerimeter_ = 0.0;

public:
    void visit(Circle<PerimeterVisitor>& circle) override {
        double perimeter = 2 * M_PI * circle.getRadius();
        totalPerimeter_ += perimeter;
        std::cout << circle.getName() << " perimeter: " << perimeter << std::endl;
    }
    
    void visit(Rectangle<PerimeterVisitor>& rectangle) override {
        double perimeter = 2 * (rectangle.getWidth() + rectangle.getHeight());
        totalPerimeter_ += perimeter;
        std::cout << rectangle.getName() << " perimeter: " << perimeter << std::endl;
    }
    
    void visit(Triangle<PerimeterVisitor>& triangle) override {
        double perimeter = triangle.getA() + triangle.getB() + triangle.getC();
        totalPerimeter_ += perimeter;
        std::cout << triangle.getName() << " perimeter: " << perimeter << std::endl;
    }
    
    [[nodiscard]] double getTotalPerimeter() const {
        return totalPerimeter_;
    }
};

// =============================================================================
// Object Structure: ShapeCollection
// =============================================================================
template <typename Visitor>
class ShapeCollection {
private:
    std::vector<std::unique_ptr<Shape<Visitor>>> shapes_;

public:
    void addShape(std::unique_ptr<Shape<Visitor>> shape) {
        shapes_.push_back(std::move(shape));
    }
    
    void accept(Visitor& visitor) {
        for (auto& shape : shapes_) {
            shape->accept(visitor);
        }
    }
    
    [[nodiscard]] size_t getShapeCount() const {
        return shapes_.size();
    }
};

// =============================================================================
// Main Function
// =============================================================================
int main() {
    std::cout << "Visitor Pattern Demo (C++20)" << std::endl;
    std::cout << "====================================" << std::endl;
    
    // Create shape collections
    ShapeCollection<AreaVisitor> areaCollection;
    ShapeCollection<PerimeterVisitor> perimeterCollection;
    
    // Add shapes to collections
    areaCollection.addShape(std::make_unique<Circle<AreaVisitor>>(5.0, "Circle1"));
    areaCollection.addShape(std::make_unique<Rectangle<AreaVisitor>>(4.0, 6.0, "Rectangle1"));
    areaCollection.addShape(std::make_unique<Triangle<AreaVisitor>>(3.0, 4.0, 5.0, "Triangle1"));
    
    perimeterCollection.addShape(std::make_unique<Circle<PerimeterVisitor>>(5.0, "Circle1"));
    perimeterCollection.addShape(std::make_unique<Rectangle<PerimeterVisitor>>(4.0, 6.0, "Rectangle1"));
    perimeterCollection.addShape(std::make_unique<Triangle<PerimeterVisitor>>(3.0, 4.0, 5.0, "Triangle1"));
    
    std::cout << std::endl << "=== Calculating Areas ===" << std::endl;
    AreaVisitor areaVisitor;
    areaCollection.accept(areaVisitor);
    std::cout << "Total Area: " << areaVisitor.getTotalArea() << std::endl;
    
    std::cout << std::endl << "=== Calculating Perimeters ===" << std::endl;
    PerimeterVisitor perimeterVisitor;
    perimeterCollection.accept(perimeterVisitor);
    std::cout << "Total Perimeter: " << perimeterVisitor.getTotalPerimeter() << std::endl;
    
    std::cout << std::endl << "Demo finished. Press any key to exit..." << std::endl;
    std::cin.get();
    
    return 0;
}