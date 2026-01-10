// =============================================================================
// C++20 运算符重载演示程序
// 演示算术运算符、关系运算符、赋值运算符、流运算符重载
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
// 演示类：ComplexNumber
// 复数类，演示各种运算符重载
// =============================================================================

class ComplexNumber {
private:
    double real;    // 实部
    double imag;    // 虚部

public:
    // 构造函数
    constexpr ComplexNumber() : real(0.0), imag(0.0) {}
    constexpr ComplexNumber(double r, double i) : real(r), imag(i) {}
    constexpr ComplexNumber(double r) : real(r), imag(0.0) {}

    // 1. 算术运算符重载（成员函数形式）
    constexpr ComplexNumber operator+(const ComplexNumber& other) const {
        return ComplexNumber(real + other.real, imag + other.imag);
    }

    constexpr ComplexNumber operator-(const ComplexNumber& other) const {
        return ComplexNumber(real - other.real, imag - other.imag);
    }

    constexpr ComplexNumber operator*(const ComplexNumber& other) const {
        // (a+bi)*(c+di) = (ac-bd) + (ad+bc)i
        return ComplexNumber(
            real * other.real - imag * other.imag,
            real * other.imag + imag * other.real
        );
    }

    constexpr ComplexNumber operator/(const ComplexNumber& other) const {
        // (a+bi)/(c+di) = [(ac+bd)/(c²+d²)] + [(bc-ad)/(c²+d²)]i
        double denominator = other.real * other.real + other.imag * other.imag;
        if (denominator == 0.0) {
            throw std::runtime_error("Division by zero");
        }
        return ComplexNumber(
            (real * other.real + imag * other.imag) / denominator,
            (imag * other.real - real * other.imag) / denominator
        );
    }

    // 2. 复合赋值运算符重载（成员函数形式）
    constexpr ComplexNumber& operator+=(const ComplexNumber& other) {
        real += other.real;
        imag += other.imag;
        return *this;
    }

    constexpr ComplexNumber& operator-=(const ComplexNumber& other) {
        real -= other.real;
        imag -= other.imag;
        return *this;
    }

    constexpr ComplexNumber& operator*=(const ComplexNumber& other) {
        double temp_real = real * other.real - imag * other.imag;
        double temp_imag = real * other.imag + imag * other.real;
        real = temp_real;
        imag = temp_imag;
        return *this;
    }

    constexpr ComplexNumber& operator/=(const ComplexNumber& other) {
        double denominator = other.real * other.real + other.imag * other.imag;
        if (denominator == 0.0) {
            throw std::runtime_error("Division by zero");
        }
        double temp_real = (real * other.real + imag * other.imag) / denominator;
        double temp_imag = (imag * other.real - real * other.imag) / denominator;
        real = temp_real;
        imag = temp_imag;
        return *this;
    }

    // 3. 一元运算符重载
    constexpr ComplexNumber operator+() const {
        return *this;
    }

    constexpr ComplexNumber operator-() const {
        return ComplexNumber(-real, -imag);
    }

    // 前缀递增
    constexpr ComplexNumber& operator++() {
        ++real;
        return *this;
    }

    // 后缀递增
    constexpr ComplexNumber operator++(int) {
        ComplexNumber temp = *this;
        ++real;
        return temp;
    }

    // 前缀递减
    constexpr ComplexNumber& operator--() {
        --real;
        return *this;
    }

    // 后缀递减
    constexpr ComplexNumber operator--(int) {
        ComplexNumber temp = *this;
        --real;
        return temp;
    }

    // 4. 关系运算符重载（C++20 三路比较运算符）
    // 自动生成所有比较运算符（==, !=, <, <=, >, >=）
    auto operator<=>(const ComplexNumber& other) const {
        // 先比较实部，再比较虚部
        if (auto cmp = real <=> other.real; cmp != 0) {
            return cmp;
        }
        return imag <=> other.imag;
    }

    // 显式默认相等运算符
    bool operator==(const ComplexNumber& other) const = default;

    // 5. 类型转换运算符
    explicit constexpr operator double() const {
        // 返回模长
        return std::sqrt(real * real + imag * imag);
    }

    explicit constexpr operator bool() const {
        // 非零复数为true
        return real != 0.0 || imag != 0.0;
    }

    // 6. 辅助方法
    constexpr double getReal() const { return real; }
    constexpr double getImag() const { return imag; }
    void setReal(double r) { real = r; }
    void setImag(double i) { imag = i; }

    constexpr double magnitude() const {
        return std::sqrt(real * real + imag * imag);
    }

    constexpr double argument() const {
        return std::atan2(imag, real);
    }
};

// =============================================================================
// 2. 算术运算符重载（非成员函数形式，支持左操作数为内置类型）
// =============================================================================

constexpr ComplexNumber operator+(double lhs, const ComplexNumber& rhs) {
    return ComplexNumber(lhs + rhs.getReal(), rhs.getImag());
}

constexpr ComplexNumber operator-(double lhs, const ComplexNumber& rhs) {
    return ComplexNumber(lhs - rhs.getReal(), -rhs.getImag());
}

constexpr ComplexNumber operator*(double lhs, const ComplexNumber& rhs) {
    return ComplexNumber(lhs * rhs.getReal(), lhs * rhs.getImag());
}

constexpr ComplexNumber operator/(double lhs, const ComplexNumber& rhs) {
    return lhs * ComplexNumber(1.0) / rhs;
}

// =============================================================================
// 3. 流运算符重载（非成员函数形式）
// =============================================================================

std::ostream& operator<<(std::ostream& os, const ComplexNumber& c) {
    if (c.getImag() >= 0) {
        os << c.getReal() << " + " << c.getImag() << "i";
    } else {
        os << c.getReal() << " - " << std::abs(c.getImag()) << "i";
    }
    return os;
}

std::istream& operator>>(std::istream& is, ComplexNumber& c) {
    double real, imag;
    char plus, i;
    is >> real >> plus >> imag >> i;
    if (plus == '-') {
        imag = -imag;
    }
    c.setReal(real);
    c.setImag(imag);
    return is;
}

// =============================================================================
// 演示类：Matrix2x2
// 2x2矩阵类，演示更复杂的运算符重载
// =============================================================================

class Matrix2x2 {
private:
    double data[2][2];

public:
    // 构造函数
    constexpr Matrix2x2() : data{{0.0, 0.0}, {0.0, 0.0}} {}
    constexpr Matrix2x2(double a, double b, double c, double d) 
        : data{{a, b}, {c, d}} {}

    // 1. 矩阵乘法（成员函数）
    constexpr Matrix2x2 operator*(const Matrix2x2& other) const {
        return Matrix2x2(
            data[0][0] * other.data[0][0] + data[0][1] * other.data[1][0],
            data[0][0] * other.data[0][1] + data[0][1] * other.data[1][1],
            data[1][0] * other.data[0][0] + data[1][1] * other.data[1][0],
            data[1][0] * other.data[0][1] + data[1][1] * other.data[1][1]
        );
    }

    // 2. 矩阵与向量乘法
    std::vector<double> operator*(const std::vector<double>& vec) const {
        if (vec.size() != 2) {
            throw std::invalid_argument("Vector must be of size 2");
        }
        return {
            data[0][0] * vec[0] + data[0][1] * vec[1],
            data[1][0] * vec[0] + data[1][1] * vec[1]
        };
    }

    // 3. 标量乘法（非成员函数）
    friend constexpr Matrix2x2 operator*(double scalar, const Matrix2x2& mat) {
        return Matrix2x2(
            scalar * mat.data[0][0], scalar * mat.data[0][1],
            scalar * mat.data[1][0], scalar * mat.data[1][1]
        );
    }

    friend constexpr Matrix2x2 operator*(const Matrix2x2& mat, double scalar) {
        return scalar * mat;
    }

    // 4. 矩阵加法
    constexpr Matrix2x2 operator+(const Matrix2x2& other) const {
        return Matrix2x2(
            data[0][0] + other.data[0][0], data[0][1] + other.data[0][1],
            data[1][0] + other.data[1][0], data[1][1] + other.data[1][1]
        );
    }

    // 5. 矩阵减法
    constexpr Matrix2x2 operator-(const Matrix2x2& other) const {
        return Matrix2x2(
            data[0][0] - other.data[0][0], data[0][1] - other.data[0][1],
            data[1][0] - other.data[1][0], data[1][1] - other.data[1][1]
        );
    }

    // 6. 矩阵比较
    bool operator==(const Matrix2x2& other) const {
        return data[0][0] == other.data[0][0] &&
               data[0][1] == other.data[0][1] &&
               data[1][0] == other.data[1][0] &&
               data[1][1] == other.data[1][1];
    }

    bool operator!=(const Matrix2x2& other) const {
        return !(*this == other);
    }

    // 7. 流输出
    friend std::ostream& operator<<(std::ostream& os, const Matrix2x2& mat) {
        os << "[" << mat.data[0][0] << ", " << mat.data[0][1] << "]" << std::endl;
        os << "[" << mat.data[1][0] << ", " << mat.data[1][1] << "]";
        return os;
    }

    // 辅助方法
    constexpr double determinant() const {
        return data[0][0] * data[1][1] - data[0][1] * data[1][0];
    }

    constexpr Matrix2x2 inverse() const {
        double det = determinant();
        if (det == 0.0) {
            throw std::runtime_error("Matrix is singular");
        }
        return Matrix2x2(
            data[1][1] / det, -data[0][1] / det,
            -data[1][0] / det, data[0][0] / det
        );
    }

    // 下标运算符重载
    double* operator[](size_t i) {
        return data[i];
    }

    const double* operator[](size_t i) const {
        return data[i];
    }
};

// =============================================================================
// C++20 范围for循环支持演示
// =============================================================================

class Range {
private:
    int start;
    int end_;  // 重命名成员变量，避免与end()函数冲突

public:
    Range(int s, int e) : start(s), end_(e) {}

    // 迭代器类
    class Iterator {
private:
        int current;
    public:
        explicit Iterator(int value) : current(value) {}

        bool operator!=(const Iterator& other) const {
            return current != other.current;
        }

        int operator*() const {
            return current;
        }

        const Iterator& operator++() {
            ++current;
            return *this;
        }
    };

    // 支持范围for循环
    Iterator begin() const {
        return Iterator(start);
    }

    Iterator end() const {
        return Iterator(end_);  // 使用重命名后的成员变量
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
    std::cout << "            C++20 运算符重载完整演示程序" << std::endl;
    std::cout << "=======================================================" << std::endl;

    // =========================================================================
    // 1. 复数类运算符重载演示
    // =========================================================================
    std::cout << "\n=== 1. 复数类运算符重载演示 ===" << std::endl;

    ComplexNumber c1(3.0, 4.0);  // 改为普通声明，支持修改
    ComplexNumber c2(1.0, 2.0);  // 改为普通声明，支持修改
    ComplexNumber c3;

    std::cout << "c1 = " << c1 << std::endl;
    std::cout << "c2 = " << c2 << std::endl;

    // 算术运算符
    c3 = c1 + c2;
    std::cout << "c1 + c2 = " << c3 << std::endl;

    c3 = c1 - c2;
    std::cout << "c1 - c2 = " << c3 << std::endl;

    c3 = c1 * c2;
    std::cout << "c1 * c2 = " << c3 << std::endl;

    c3 = c1 / c2;
    std::cout << "c1 / c2 = " << c3 << std::endl;

    // 复合赋值运算符
    ComplexNumber c4(5.0, 6.0);
    std::cout << "c4 = " << c4 << std::endl;
    c4 += c1;
    std::cout << "c4 += c1 = " << c4 << std::endl;

    // 一元运算符
    c3 = -c1;
    std::cout << "-c1 = " << c3 << std::endl;

    c3 = c1++;
    std::cout << "c1++ = " << c3 << ", c1 = " << c1 << std::endl;

    c3 = ++c1;
    std::cout << "++c1 = " << c3 << ", c1 = " << c1 << std::endl;

    // 关系运算符
    std::cout << "c1 == c2: " << (c1 == c2) << std::endl;
    std::cout << "c1 != c2: " << (c1 != c2) << std::endl;
    std::cout << "c1 > c2: " << (c1 > c2) << std::endl;
    std::cout << "c1 < c2: " << (c1 < c2) << std::endl;

    // 内置类型与自定义类型混合运算
    c3 = 5.0 + c1;
    std::cout << "5.0 + c1 = " << c3 << std::endl;

    c3 = c1 + 5.0;
    std::cout << "c1 + 5.0 = " << c3 << std::endl;

    // 类型转换
    double magnitude = static_cast<double>(c1);
    std::cout << "|c1| = " << magnitude << std::endl;

    // =========================================================================
    // 2. 矩阵类运算符重载演示
    // =========================================================================
    std::cout << "\n=== 2. 矩阵类运算符重载演示 ===" << std::endl;

    Matrix2x2 m1(1.0, 2.0, 3.0, 4.0);
    Matrix2x2 m2(0.0, 1.0, 2.0, 3.0);

    std::cout << "m1 = " << std::endl << m1 << std::endl;
    std::cout << "m2 = " << std::endl << m2 << std::endl;

    // 矩阵乘法
    Matrix2x2 m3 = m1 * m2;
    std::cout << "m1 * m2 = " << std::endl << m3 << std::endl;

    // 矩阵与标量乘法
    Matrix2x2 m4 = m1 * 2.0;
    std::cout << "m1 * 2.0 = " << std::endl << m4 << std::endl;

    Matrix2x2 m5 = 3.0 * m1;
    std::cout << "3.0 * m1 = " << std::endl << m5 << std::endl;

    // 矩阵加法
    Matrix2x2 m6 = m1 + m2;
    std::cout << "m1 + m2 = " << std::endl << m6 << std::endl;

    // 行列式和逆矩阵
    std::cout << "det(m1) = " << m1.determinant() << std::endl;
    std::cout << "inverse(m1) = " << std::endl << m1.inverse() << std::endl;

    // 下标运算符
    std::cout << "m1[0][0] = " << m1[0][0] << ", m1[1][1] = " << m1[1][1] << std::endl;

    // 矩阵与向量乘法
    std::vector<double> vec = {1.0, 2.0};
    std::vector<double> result = m1 * vec;
    std::cout << "m1 * [1, 2] = [" << result[0] << ", " << result[1] << "]" << std::endl;

    // =========================================================================
    // 3. 范围for循环支持演示
    // =========================================================================
    std::cout << "\n=== 3. 范围for循环支持演示 ===" << std::endl;

    Range r(1, 10);
    std::cout << "Range(1, 10): ";
    for (int i : r) {
        std::cout << i << " ";
    }
    std::cout << std::endl;

    // =========================================================================
    // 4. 编译期计算演示（C++20 constexpr）
    // =========================================================================
    std::cout << "\n=== 4. 编译期计算演示 ===" << std::endl;

    constexpr ComplexNumber c5(1.0, 1.0);
    constexpr ComplexNumber c6(2.0, 3.0);
    constexpr ComplexNumber c7 = c5 * c6;
    constexpr double c7_magnitude = static_cast<double>(c7);
    
    std::cout << "编译期计算: " << c5 << " * " << c6 << " = " << c7 << std::endl;
    std::cout << "编译期计算 |c7| = " << c7_magnitude << std::endl;

    // =========================================================================
    // 5. 输入输出运算符演示
    // =========================================================================
    std::cout << "\n=== 5. 输入输出运算符演示 ===" << std::endl;
    
    ComplexNumber c8;
    std::cout << "输入一个复数（格式：a + bi 或 a - bi）: ";
    // 注意：实际运行时才会等待输入，这里注释掉避免阻塞
    // std::cin >> c8;
    // std::cout << "您输入的复数是: " << c8 << std::endl;
    std::cout << "示例：输入 3 + 4i，输出 3 + 4i" << std::endl;

    std::cout << "\n=======================================================" << std::endl;
    std::cout << "              运算符重载演示程序结束" << std::endl;
    std::cout << "=======================================================" << std::endl;

    return 0;
}
