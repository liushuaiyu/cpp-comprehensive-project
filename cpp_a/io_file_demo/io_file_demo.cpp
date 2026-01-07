#include <iostream>          // 基本输入输出流
#include <fstream>           // 文件输入输出流
#include <sstream>           // 字符串流
#include <string>            // 字符串类
#include <vector>            // 动态数组容器
#include <iomanip>           // 输入输出格式化
#include <stdexcept>         // 异常类
#include <filesystem>        // C++17 文件系统库
#include <array>             // 固定大小数组
#include <algorithm>         // 算法库

// 命名空间别名，简化代码
namespace fs = std::filesystem;

// ========== 1. 标准输入输出演示 ==========
// 基本输入输出函数 - 移除交互式输入，使用固定值演示
void basicIO() {
    std::cout << "\n========== 基本输入输出演示 ==========" << std::endl;
    
    std::cout << "Hello, C++20!" << std::endl;
    std::cout << "这是一个基本的输出示例。" << std::endl;
    
    // 使用固定值演示，避免交互式输入
    std::string name = "测试用户";
    int age = 25;
    
    std::cout << "\n姓名: " << name << std::endl;
    std::cout << "年龄: " << age << std::endl;
    
    std::cout << "\n你好，" << name << "，你今年" << age << "岁。" << std::endl;
}

// 格式化输出演示
void formattedOutput() {
    std::cout << "\n========== 格式化输出演示 ==========" << std::endl;
    
    int num = 42;
    double pi = 3.1415926535;
    std::string str = "Hello";
    
    std::cout << "1. 基本输出:" << std::endl;
    std::cout << "整数: " << num << ", 浮点数: " << pi << ", 字符串: " << str << std::endl;
    
    std::cout << "\n2. 宽度和对齐:" << std::endl;
    std::cout << "左对齐: " << std::left << std::setw(10) << "Name" << std::setw(5) << "Age" << std::endl;
    std::cout << std::left << std::setw(10) << "Alice" << std::setw(5) << 25 << std::endl;
    std::cout << std::left << std::setw(10) << "Bob" << std::setw(5) << 30 << std::endl;
    
    // 重置对齐方式
    std::cout << std::right;
    
    std::cout << "\n3. 浮点数精度:" << std::endl;
    std::cout << "默认精度: " << pi << std::endl;
    std::cout << "2位小数: " << std::fixed << std::setprecision(2) << pi << std::endl;
    std::cout << "4位小数: " << std::setprecision(4) << pi << std::endl;
    std::cout << "科学计数法: " << std::scientific << std::setprecision(3) << pi << std::endl;
    
    std::cout << "\n4. 进制转换:" << std::endl;
    std::cout << "十进制: " << std::dec << num << std::endl;
    std::cout << "八进制: " << std::oct << num << std::endl;
    std::cout << "十六进制: " << std::hex << num << std::endl;
    std::cout << "十六进制(大写): " << std::uppercase << num << std::endl;
    
    // 重置格式标志
    std::cout << std::resetiosflags(std::ios::uppercase) << std::dec;
    
    std::cout << "\n5. 布尔值输出:" << std::endl;
    std::cout << "默认: " << true << ", " << false << std::endl;
    std::cout << "布尔文字: " << std::boolalpha << true << ", " << false << std::endl;
    
    // 重置布尔输出格式
    std::cout << std::noboolalpha;
}

// 输入输出状态检查演示 - 使用字符串流替代交互式输入
void ioStateCheck() {
    std::cout << "\n========== 输入输出状态检查演示 ==========" << std::endl;
    
    // 演示1：有效的整数输入
    std::istringstream validInput("42");
    int num1;
    validInput >> num1;
    
    if (validInput.fail()) {
        std::cerr << "演示1 - 输入错误：请输入一个有效的整数！" << std::endl;
    } else {
        std::cout << "演示1 - 有效的整数输入：" << num1 << std::endl;
    }
    
    // 演示2：无效的整数输入（字母）
    std::istringstream invalidInput("abc");
    int num2;
    invalidInput >> num2;
    
    if (invalidInput.fail()) {
        std::cerr << "演示2 - 输入错误：请输入一个有效的整数！" << std::endl;
        // 清除错误状态
        invalidInput.clear();
    } else {
        std::cout << "演示2 - 你输入的整数是: " << num2 << std::endl;
    }
}

// ========== 2. 字符串流演示 ==========
void stringStreamDemo() {
    std::cout << "\n========== 字符串流演示 ==========" << std::endl;
    
    // 1. ostringstream - 用于构建字符串
    std::ostringstream oss;
    oss << "姓名: " << "张三" << ", 年龄: " << 25 << ", 分数: " << 95.5;
    std::string info = oss.str();
    std::cout << "1. ostringstream 输出: " << info << std::endl;
    
    // 2. istringstream - 用于解析字符串
    std::string data = "123 45.67 Hello"; 
    std::istringstream iss(data);
    
    int intVal;
    double doubleVal;
    std::string strVal;
    
    iss >> intVal >> doubleVal >> strVal;
    
    std::cout << "2. istringstream 解析结果: " << std::endl;
    std::cout << "   整数: " << intVal << std::endl;
    std::cout << "   浮点数: " << doubleVal << std::endl;
    std::cout << "   字符串: " << strVal << std::endl;
    
    // 3. 字符串流的格式化
    std::ostringstream formatted;
    formatted << std::fixed << std::setprecision(2);
    formatted << "圆周率: " << 3.1415926535 << ", 自然对数: " << 2.7182818284;
    std::cout << "\n3. 格式化的字符串流: " << formatted.str() << std::endl;
}

// ========== 3. 文件输入输出演示 ==========
// 文本文件写入
void writeTextFile() {
    std::cout << "\n========== 文本文件写入演示 ==========" << std::endl;
    
    // 创建输出文件流
    std::ofstream outFile("demo.txt");
    
    // 检查文件是否成功打开
    if (!outFile.is_open()) {
        throw std::runtime_error("无法打开文件进行写入");
    }
    
    // 写入数据
    outFile << "这是一个文本文件演示" << std::endl;
    outFile << "C++20 文件输入输出" << std::endl;
    outFile << "\n学生成绩表:" << std::endl;
    outFile << std::left << std::setw(10) << "姓名" << std::setw(5) << "年龄" << std::setw(10) << "分数" << std::endl;
    outFile << std::left << std::setw(10) << "Alice" << std::setw(5) << 20 << std::setw(10) << 95.5 << std::endl;
    outFile << std::left << std::setw(10) << "Bob" << std::setw(5) << 21 << std::setw(10) << 88.0 << std::endl;
    outFile << std::left << std::setw(10) << "Charlie" << std::setw(5) << 22 << std::setw(10) << 92.5 << std::endl;
    
    // 关闭文件（自动会在析构时关闭，但显式关闭是好习惯）
    outFile.close();
    
    std::cout << "文本文件 'demo.txt' 写入成功！" << std::endl;
}

// 文本文件读取
void readTextFile() {
    std::cout << "\n========== 文本文件读取演示 ==========" << std::endl;
    
    // 创建输入文件流
    std::ifstream inFile("demo.txt");
    
    // 检查文件是否成功打开
    if (!inFile.is_open()) {
        throw std::runtime_error("无法打开文件进行读取");
    }
    
    std::cout << "文件内容：" << std::endl;
    std::cout << "----------------------------------------" << std::endl;
    
    // 逐行读取文件内容
    std::string line;
    while (std::getline(inFile, line)) {
        std::cout << line << std::endl;
    }
    
    // 检查读取过程中是否发生错误
    if (inFile.bad()) {
        throw std::runtime_error("文件读取过程中发生错误");
    }
    
    inFile.close();
    
    std::cout << "----------------------------------------" << std::endl;
    std::cout << "文本文件 'demo.txt' 读取成功！" << std::endl;
}

// 二进制文件写入
void writeBinaryFile() {
    std::cout << "\n========== 二进制文件写入演示 ==========" << std::endl;
    
    // 定义一个结构体用于二进制写入
    struct Person {
        char name[20];
        int age;
        double height;
    };
    
    // 创建二进制输出文件流
    std::ofstream outFile("binary_demo.dat", std::ios::binary);
    
    if (!outFile.is_open()) {
        throw std::runtime_error("无法打开二进制文件进行写入");
    }
    
    // 创建测试数据
    Person persons[3] = {
        {"Alice", 20, 165.5},
        {"Bob", 21, 175.0},
        {"Charlie", 22, 180.5}
    };
    
    // 写入数据
    outFile.write(reinterpret_cast<const char*>(persons), sizeof(persons));
    
    if (outFile.bad()) {
        throw std::runtime_error("二进制文件写入失败");
    }
    
    outFile.close();
    
    std::cout << "二进制文件 'binary_demo.dat' 写入成功！" << std::endl;
    std::cout << "写入了 " << sizeof(persons) << " 字节的数据。" << std::endl;
}

// 二进制文件读取
void readBinaryFile() {
    std::cout << "\n========== 二进制文件读取演示 ==========" << std::endl;
    
    // 定义结构体，与写入时的结构一致
    struct Person {
        char name[20];
        int age;
        double height;
    };
    
    // 创建二进制输入文件流
    std::ifstream inFile("binary_demo.dat", std::ios::binary);
    
    if (!inFile.is_open()) {
        throw std::runtime_error("无法打开二进制文件进行读取");
    }
    
    // 获取文件大小
    inFile.seekg(0, std::ios::end);
    std::streampos fileSize = inFile.tellg();
    inFile.seekg(0, std::ios::beg);
    
    std::cout << "文件大小: " << fileSize << " 字节" << std::endl;
    
    // 计算可以读取的Person数量
    size_t personCount = fileSize / sizeof(Person);
    std::vector<Person> persons(personCount);
    
    // 读取数据
    inFile.read(reinterpret_cast<char*>(persons.data()), fileSize);
    
    if (inFile.bad()) {
        throw std::runtime_error("二进制文件读取失败");
    }
    
    inFile.close();
    
    // 输出读取结果
    std::cout << "\n读取到的数据：" << std::endl;
    std::cout << std::left << std::setw(15) << "姓名" << std::setw(5) << "年龄" << std::setw(10) << "身高" << std::endl;
    std::cout << "----------------------------------------" << std::endl;
    
    for (const auto& p : persons) {
        std::cout << std::left << std::setw(15) << p.name 
                  << std::setw(5) << p.age 
                  << std::setw(10) << p.height << std::endl;
    }
    
    std::cout << "二进制文件 'binary_demo.dat' 读取成功！" << std::endl;
}

// 文件复制演示
void copyFileDemo() {
    std::cout << "\n========== 文件复制演示 ==========" << std::endl;
    
    std::string sourceFile = "demo.txt";
    std::string destFile = "demo_copy.txt";
    
    // 创建输入输出文件流
    std::ifstream inFile(sourceFile, std::ios::binary);
    std::ofstream outFile(destFile, std::ios::binary);
    
    if (!inFile.is_open()) {
        throw std::runtime_error("无法打开源文件进行复制");
    }
    
    if (!outFile.is_open()) {
        throw std::runtime_error("无法打开目标文件进行复制");
    }
    
    // 设置缓冲区大小
    constexpr size_t bufferSize = 4096;
    std::array<char, bufferSize> buffer;
    
    // 复制文件内容
    while (inFile.read(buffer.data(), bufferSize) || inFile.gcount() > 0) {
        outFile.write(buffer.data(), inFile.gcount());
    }
    
    if (inFile.bad() || outFile.bad()) {
        throw std::runtime_error("文件复制过程中发生错误");
    }
    
    inFile.close();
    outFile.close();
    
    std::cout << "文件复制成功：" << sourceFile << " -> " << destFile << std::endl;
    
    // 检查文件大小
    std::cout << "源文件大小: " << fs::file_size(sourceFile) << " 字节" << std::endl;
    std::cout << "目标文件大小: " << fs::file_size(destFile) << " 字节" << std::endl;
}

// ========== 3. C++20 特性演示 ==========
// 演示C++20的一些I/O相关特性
void cpp20IODemo() {
    std::cout << "\n========== C++20 I/O 特性演示 ==========" << std::endl;
    
    // 1. 三向比较运算符用于流状态
    std::cout << "\n1. 流状态比较：" << std::endl;
    std::istringstream iss("123");
    std::istringstream iss2("abc");
    
    std::cout << "流1有效? " << (iss ? "是" : "否") << std::endl;
    std::cout << "流2有效? " << (iss2 ? "是" : "否") << std::endl;
    
    // 2. 使用string_view作为输出
    std::cout << "\n2. string_view输出：" << std::endl;
    std::string_view sv = "这是一个string_view字符串";
    std::cout << "string_view内容: " << sv << std::endl;
    
    // 3. 更安全的文件操作
    std::cout << "\n3. 安全的文件路径处理：" << std::endl;
    fs::path filePath = "demo.txt";
    
    if (fs::exists(filePath)) {
        std::cout << "文件存在: " << filePath << std::endl;
        std::cout << "文件大小: " << fs::file_size(filePath) << " 字节" << std::endl;
        std::cout << "文件最后修改时间: " << fs::last_write_time(filePath).time_since_epoch().count() << std::endl;
    }
}

// ========== 4. 文件系统操作演示 ==========
void filesystemDemo() {
    std::cout << "\n========== 文件系统操作演示 ==========" << std::endl;
    
    // 当前工作目录
    std::cout << "当前工作目录: " << fs::current_path() << std::endl;
    
    // 创建目录
    std::cout << "\n1. 创建目录: " << std::endl;
    fs::path testDir = "test_dir";
    if (!fs::exists(testDir)) {
        fs::create_directory(testDir);
        std::cout << "成功创建目录: " << testDir << std::endl;
    } else {
        std::cout << "目录已存在: " << testDir << std::endl;
    }
    
    // 写入测试文件到目录
    std::ofstream testFile(testDir / "test.txt");
    if (testFile.is_open()) {
        testFile << "这是目录中的测试文件" << std::endl;
        testFile.close();
        std::cout << "成功在目录中创建测试文件" << std::endl;
    }
    
    // 遍历目录
    std::cout << "\n2. 遍历目录内容: " << std::endl;
    if (fs::exists(testDir) && fs::is_directory(testDir)) {
        for (const auto& entry : fs::directory_iterator(testDir)) {
            std::cout << (fs::is_directory(entry) ? "[DIR] " : "[FILE]") 
                      << entry.path().filename() << " 大小: " 
                      << (fs::is_regular_file(entry) ? std::to_string(fs::file_size(entry)) : "-") 
                      << " 字节" << std::endl;
        }
    }
    
    // 删除文件和目录
    std::cout << "\n3. 删除文件和目录: " << std::endl;
    fs::remove(testDir / "test.txt");
    std::cout << "已删除测试文件" << std::endl;
    
    fs::remove(testDir);
    std::cout << "已删除测试目录" << std::endl;
}

// ========== 主函数 - 演示所有功能 ==========
int main() {
    std::cout << "========================================================" << std::endl;
    std::cout << "            C++20 输入输出与文件完整演示程序" << std::endl;
    std::cout << "========================================================" << std::endl;
    
    try {
        // 1. 标准输入输出演示
        basicIO();
        formattedOutput();
        ioStateCheck();
        
        // 2. 字符串流演示
        stringStreamDemo();
        
        // 3. 文件操作演示
        writeTextFile();
        readTextFile();
        
        writeBinaryFile();
        readBinaryFile();
        
        copyFileDemo();
        
        // 4. C++20特性演示
        cpp20IODemo();
        
        // 5. 文件系统操作
        filesystemDemo();
        
        // 6. 清理临时文件
        std::cout << "\n========== 清理临时文件 ==========" << std::endl;
        
        // 删除创建的文件
        std::vector<std::string> filesToDelete = {"demo.txt", "demo_copy.txt", "binary_demo.dat"};
        for (const auto& file : filesToDelete) {
            if (fs::exists(file)) {
                fs::remove(file);
                std::cout << "已删除文件: " << file << std::endl;
            }
        }
        
        std::cout << "\n========================================================" << std::endl;
        std::cout << "               演示完成！" << std::endl;
        std::cout << "========================================================" << std::endl;
        
    } catch (const std::exception& e) {
        // 捕获并处理异常
        std::cerr << "\n发生错误: " << e.what() << std::endl;
        return 1;
    } catch (...) {
        // 捕获所有其他异常
        std::cerr << "\n发生未知错误！" << std::endl;
        return 1;
    }
    
    return 0;
}