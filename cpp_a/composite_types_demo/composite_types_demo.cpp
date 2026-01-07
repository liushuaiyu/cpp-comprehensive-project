#include <iostream>          // 基本输入输出流
#include <string>            // C++字符串类
#include <vector>            // C++标准库容器
#include <array>             // C++11引入的固定大小数组
#include <algorithm>         // 算法库
#include <numeric>           // 数值算法
#include <iomanip>           // 格式化输出
#include <optional>          // C++17的可选类型
#include <concepts>          // C++20概念
#include <span>              // C++20视图类型
#include <cmath>             // 数学函数
#include <cstring>           // C字符串函数

// ========== 定义演示用的结构体 ==========

// 简单的人员信息结构体
struct Person {
    std::string name;        // 姓名
    int age;                 // 年龄
    double height;           // 身高(米)
    
    // 成员函数：显示人员信息
    void display() const {
        std::cout << "姓名: " << name << ", 年龄: " << age 
                  << "岁, 身高: " << height << "米" << std::endl;
    }
    
    // 成员函数：计算年龄是否成年
    bool isAdult() const {
        return age >= 18;
    }
};

// 复杂的点结构体，支持C++20的概念约束
template <typename T>
concept Numeric = std::integral<T> || std::floating_point<T>;

struct Point2D {
    double x;
    double y;
    
    // 构造函数
    constexpr Point2D(double x_val = 0.0, double y_val = 0.0) : x(x_val), y(y_val) {}
    
    // 成员函数：计算到原点的距离
    constexpr double distanceFromOrigin() const {
        return std::sqrt(x * x + y * y);
    }
    
    // 成员函数：移动点
    constexpr void move(double dx, double dy) {
        x += dx;
        y += dy;
    }
    
    // 运算符重载：加法
    constexpr Point2D operator+(const Point2D& other) const {
        return Point2D(x + other.x, y + other.y);
    }
    
    // 运算符重载：输出
    friend std::ostream& operator<<(std::ostream& os, const Point2D& point) {
        return os << "(" << point.x << ", " << point.y << ")";
    }
};

// ========== 定义演示用的枚举 ==========

// 传统枚举 - 颜色
enum Color {
    RED = 1,
    GREEN = 2,
    BLUE = 3,
    YELLOW = 4,
    PURPLE = 5,
    CYAN = 6
};

// 枚举类 - 状态
enum class Status {
    SUCCESS = 0,
    ERROR = -1,
    PENDING = 1,
    CANCELLED = 2
};

// 枚举类 - 操作系统类型
enum class OSType {
    WINDOWS = 1,
    LINUX = 2,
    MACOS = 3,
    UNKNOWN = 0
};

// ========== 定义演示用的共用体 ==========

// 网络数据包头部共用体
union NetworkPacket {
    struct {
        unsigned char version : 4;     // 版本号 (4位)
        unsigned char type : 4;        // 类型 (4位)
        unsigned short length;         // 数据长度 (16位)
        unsigned int checksum;         // 校验和 (32位)
    } fields;
    
    unsigned char bytes[8];            // 原始字节数组
    unsigned int words[2];             // 字数组
};

// 传感器数据共用体
union SensorData {
    int integer_value;                 // 整数值
    float float_value;                 // 浮点值
    unsigned char byte_array[4];       // 字节数组
    struct {
        unsigned char high_byte;
        unsigned char low_byte;
    } split;
};

class CompositeTypesDemo {
private:
    // ========== 演示用的数组数据 ==========
    int numbers[5] = {10, 20, 30, 40, 50};
    double scores[3][2] = {{85.5, 90.0}, {78.5, 82.0}, {95.0, 88.5}};
    std::string fruits[4] = {"苹果", "香蕉", "橙子", "葡萄"};
    
public:
    // ========== 数组演示 ==========
    void demonstrateArrays() {
        std::cout << "\n========== 数组演示 ==========" << std::endl;
        
        // ========== 一维数组 ==========
        std::cout << "\n--- 一维数组 ---" << std::endl;
        std::cout << "数组numbers的地址: " << numbers << std::endl;
        std::cout << "数组首元素: " << numbers[0] << std::endl;
        std::cout << "数组大小: " << sizeof(numbers) / sizeof(numbers[0]) << " 个元素" << std::endl;
        
        // 数组遍历
        std::cout << "数组元素: ";
        for (int i = 0; i < 5; i++) {
            std::cout << numbers[i] << " ";
        }
        std::cout << std::endl;
        
        // ========== 二维数组 ==========
        std::cout << "\n--- 二维数组 (3行2列) ---" << std::endl;
        std::cout << "数组scores的地址: " << scores << std::endl;
        std::cout << "第一行: " << scores[0][0] << ", " << scores[0][1] << std::endl;
        
        // 二维数组遍历
        for (int i = 0; i < 3; i++) {
            std::cout << "第" << (i+1) << "行: ";
            for (int j = 0; j < 2; j++) {
                std::cout << scores[i][j] << " ";
            }
            std::cout << std::endl;
        }
        
        // ========== C++20 std::array (固定大小数组) ==========
        std::cout << "\n--- C++20 std::array ---" << std::endl;
        std::array<int, 5> cpp_array = {100, 200, 300, 400, 500};
        
        std::cout << "std::array大小: " << cpp_array.size() << std::endl;
        std::cout << "std::array内容: ";
        for (const auto& num : cpp_array) {
            std::cout << num << " ";
        }
        std::cout << std::endl;
        
        // ========== C++20 std::span (数组视图) ==========
        std::cout << "\n--- C++20 std::span (数组视图) ---" << std::endl;
        std::span<int> array_view(numbers, 5);
        std::cout << "std::span大小: " << array_view.size() << std::endl;
        std::cout << "std::span内容: ";
        for (const auto& num : array_view) {
            std::cout << num << " ";
        }
        std::cout << std::endl;
    }
    
    // ========== 字符串演示 ==========
    void demonstrateStrings() {
        std::cout << "\n========== 字符串演示 ==========" << std::endl;
        
        // ========== C风格字符串 ==========
        std::cout << "\n--- C风格字符串 ---" << std::endl;
        const char* c_string = "Hello, C++20!";
        std::cout << "C字符串: " << c_string << std::endl;
        std::cout << "字符串长度: " << strlen(c_string) << std::endl;
        std::cout << "字符串大小: " << sizeof(c_string) << " (指针大小)" << std::endl;
        
        // ========== C++ std::string ==========
        std::cout << "\n--- C++ std::string ---" << std::endl;
        std::string cpp_string = "Hello, C++20!";
        std::string another_string = " World";
        
        std::cout << "C++字符串: " << cpp_string << std::endl;
        std::cout << "字符串长度: " << cpp_string.length() << std::endl;
        std::cout << "字符串大小: " << cpp_string.size() << std::endl;
        std::cout << "字符串容量: " << cpp_string.capacity() << std::endl;
        
        // 字符串操作
        cpp_string += another_string;
        std::cout << "拼接后: " << cpp_string << std::endl;
        
        // ========== 字符串数组 ==========
        std::cout << "\n--- 字符串数组 ---" << std::endl;
        std::cout << "水果列表: ";
        for (const auto& fruit : fruits) {
            std::cout << fruit << " ";
        }
        std::cout << std::endl;
        
        // ========== C++20字符串视图 ==========
        std::cout << "\n--- C++20 std::string_view ---" << std::endl;
        std::string_view string_view(cpp_string);
        std::cout << "string_view内容: " << string_view << std::endl;
        std::cout << "string_view长度: " << string_view.length() << std::endl;
        std::cout << "string_view大小: " << string_view.size() << " 字节" << std::endl;
    }
    
    // ========== 结构体演示 ==========
    void demonstrateStructures() {
        std::cout << "\n========== 结构体演示 ==========" << std::endl;
        
        // ========== 简单结构体 ==========
        std::cout << "\n--- 简单结构体 ---" << std::endl;
        Person person1 = {"张三", 25, 1.75};
        Person person2 = {"李四", 17, 1.60};
        
        std::cout << "Person1结构体大小: " << sizeof(Person) << " 字节" << std::endl;
        
        person1.display();
        person2.display();
        
        std::cout << person1.name << "是否成年: " << (person1.isAdult() ? "是" : "否") << std::endl;
        std::cout << person2.name << "是否成年: " << (person2.isAdult() ? "是" : "否") << std::endl;
        
        // ========== 复杂结构体 (Point2D) ==========
        std::cout << "\n--- 复杂结构体 (Point2D) ---" << std::endl;
        Point2D point1(3.0, 4.0);
        Point2D point2(1.0, 1.0);
        
        std::cout << "Point2D结构体大小: " << sizeof(Point2D) << " 字节" << std::endl;
        std::cout << "点1: " << point1 << std::endl;
        std::cout << "点2: " << point2 << std::endl;
        std::cout << "点1到原点距离: " << point1.distanceFromOrigin() << std::endl;
        
        point1.move(2.0, -1.0);
        std::cout << "点1移动后: " << point1 << std::endl;
        
        Point2D point3 = point1 + point2;
        std::cout << "点1 + 点2 = " << point3 << std::endl;
        
        // ========== 结构体数组 ==========
        std::cout << "\n--- 结构体数组 ---" << std::endl;
        Person people[3] = {
            {"王五", 30, 1.80},
            {"赵六", 22, 1.65},
            {"孙七", 35, 1.70}
        };
        
        std::cout << "人员列表:" << std::endl;
        for (const auto& person : people) {
            person.display();
        }
        
        // ========== C++20结构化绑定 ==========
        std::cout << "\n--- C++20结构化绑定 ---" << std::endl;
        auto [name, age, height] = person1;
        std::cout << "结构化绑定: " << name << ", " << age << "岁, " << height << "米" << std::endl;
    }
    
    // ========== 共用体演示 ==========
    void demonstrateUnions() {
        std::cout << "\n========== 共用体演示 ==========" << std::endl;
        
        // ========== 网络数据包共用体 ==========
        std::cout << "\n--- 网络数据包共用体 ---" << std::endl;
        NetworkPacket packet;
        
        std::cout << "NetworkPacket共用体大小: " << sizeof(NetworkPacket) << " 字节" << std::endl;
        
        // 设置字段值
        packet.fields.version = 1;
        packet.fields.type = 2;
        packet.fields.length = 1024;
        packet.fields.checksum = 0x12345678;
        
        std::cout << "设置字段值后:" << std::endl;
        std::cout << "  版本: " << (int)packet.fields.version << std::endl;
        std::cout << "  类型: " << (int)packet.fields.type << std::endl;
        std::cout << "  长度: " << packet.fields.length << std::endl;
        std::cout << "  校验和: 0x" << std::hex << packet.fields.checksum << std::dec << std::endl;
        
        std::cout << "按字节显示:" << std::endl;
        for (int i = 0; i < 8; i++) {
            std::cout << "  字节" << i << ": 0x" << std::hex << std::setfill('0') 
                      << std::setw(2) << (int)packet.bytes[i] << std::dec << std::endl;
        }
        
        // ========== 传感器数据共用体 ==========
        std::cout << "\n--- 传感器数据共用体 ---" << std::endl;
        SensorData sensor;
        
        std::cout << "SensorData共用体大小: " << sizeof(SensorData) << " 字节" << std::endl;
        
        // 作为整数使用
        sensor.integer_value = 0x12345678;
        std::cout << "作为整数: 0x" << std::hex << sensor.integer_value << std::dec << std::endl;
        
        // 作为浮点数使用
        sensor.float_value = 3.14159f;
        std::cout << "作为浮点数: " << sensor.float_value << std::endl;
        
        // 按字节访问
        std::cout << "按字节访问:" << std::endl;
        for (int i = 0; i < 4; i++) {
            std::cout << "  字节" << i << ": 0x" << std::hex << std::setfill('0') 
                      << std::setw(2) << (int)sensor.byte_array[i] << std::dec << std::endl;
        }
    }
    
    // ========== 枚举演示 ==========
    void demonstrateEnums() {
        std::cout << "\n========== 枚举演示 ==========" << std::endl;
        
        // ========== 传统枚举 ==========
        std::cout << "\n--- 传统枚举 ---" << std::endl;
        Color my_color = BLUE;
        
        std::cout << "我的颜色: " << my_color << std::endl;
        std::cout << "颜色值: " << static_cast<int>(my_color) << std::endl;
        
        // 遍历所有颜色
        std::cout << "所有颜色:" << std::endl;
        std::cout << "  RED: " << RED << std::endl;
        std::cout << "  GREEN: " << GREEN << std::endl;
        std::cout << "  BLUE: " << BLUE << std::endl;
        std::cout << "  YELLOW: " << YELLOW << std::endl;
        std::cout << "  PURPLE: " << PURPLE << std::endl;
        std::cout << "  CYAN: " << CYAN << std::endl;
        
        // ========== 枚举类 ==========
        std::cout << "\n--- 枚举类 ---" << std::endl;
        Status current_status = Status::SUCCESS;
        OSType os_type = OSType::WINDOWS;
        
        std::cout << "当前状态: " << static_cast<int>(current_status) << std::endl;
        std::cout << "操作系统: " << static_cast<int>(os_type) << std::endl;
        
        // 状态检查函数
        auto checkStatus = [](Status status) -> std::string {
            switch (status) {
                case Status::SUCCESS: return "成功";
                case Status::ERROR: return "错误";
                case Status::PENDING: return "待处理";
                case Status::CANCELLED: return "已取消";
                default: return "未知";
            }
        };
        
        std::cout << "状态检查: " << checkStatus(current_status) << std::endl;
        
        // ========== 枚举类的优势 ==========
        std::cout << "\n--- 枚举类的优势 ---" << std::endl;
        
        // 枚举类不会与整数隐式转换
        // int value = Status::SUCCESS; // 这会编译错误
        int value = static_cast<int>(Status::SUCCESS); // 正确的方式
        
        // 枚举类不会与全局作用域冲突
        enum class LocalColor { RED, GREEN, BLUE };
        LocalColor local_color = LocalColor::RED;
        
        std::cout << "局部颜色: " << static_cast<int>(local_color) << std::endl;
        std::cout << "全局颜色: " << my_color << std::endl;
        
        // ========== C++20强类型枚举 ==========
        std::cout << "\n--- C++20强类型枚举 ---" << std::endl;
        
        // C++20允许指定底层类型
        enum class ByteStatus : unsigned char {
            OK = 0x00,
            WARNING = 0x01,
            ERROR = 0x02
        };
        
        ByteStatus byte_status = ByteStatus::OK;
        std::cout << "字节状态大小: " << sizeof(ByteStatus) << " 字节" << std::endl;
        std::cout << "字节状态值: " << static_cast<int>(byte_status) << std::endl;
    }
    
    // ========== C++20新增特性演示 ==========
    void demonstrateCpp20Features() {
        std::cout << "\n========== C++20新增特性演示 ==========" << std::endl;
        
        // ========== std::span 演示 ==========
        std::cout << "\n--- std::span (数组视图) ---" << std::endl;
        std::span<const int> const_span(numbers, 5);
        std::cout << "const span内容: ";
        for (const auto& num : const_span) {
            std::cout << num << " ";
        }
        std::cout << std::endl;
        
        // ========== 概念约束演示 ==========
        std::cout << "\n--- 概念约束 ---" << std::endl;
        
        auto sum = [](Numeric auto a, Numeric auto b) {
            return a + b;
        };
        
        std::cout << "整数求和: " << sum(10, 20) << std::endl;
        std::cout << "浮点求和: " << sum(3.14, 2.86) << std::endl;
        
        // ==========  constexpr lambda ==========
        std::cout << "\n--- constexpr lambda ---" << std::endl;
        constexpr auto square = [](int x) constexpr { return x * x; };
        
        constexpr int result = square(5);
        std::cout << "constexpr lambda结果: " << result << std::endl;
    }
    
    // ========== 主运行函数 ==========
    void runAllDemos() {
        std::cout << "=======================================================" << std::endl;
        std::cout << "         C++20 复合类型完整演示程序" << std::endl;
        std::cout << "=======================================================" << std::endl;
        
        demonstrateArrays();
        demonstrateStrings();
        demonstrateStructures();
        demonstrateUnions();
        demonstrateEnums();
        demonstrateCpp20Features();
        
        std::cout << "\n=======================================================" << std::endl;
        std::cout << "              演示完成！" << std::endl;
        std::cout << "=======================================================" << std::endl;
    }
};

// 主函数
int main() {
    CompositeTypesDemo demo;
    demo.runAllDemos();
    
    return 0;
}