/*
 * 享元模式（Flyweight Pattern）
 * 
 * 定义：
 * 享元模式是一种结构型设计模式，它通过共享技术来有效地支持大量细粒度对象的复用。
 * 享元模式尝试重用现有的同类对象，如果未找到匹配的对象，则创建新对象。
 * 
 * 核心角色：
 * 1. 享元（Flyweight）：定义对象的接口，通过这个接口可以接收并作用于外部状态
 * 2. 具体享元（ConcreteFlyweight）：实现享元接口，存储内部状态
 * 3. 享元工厂（FlyweightFactory）：创建和管理享元对象，确保享元对象被正确地共享
 * 4. 客户端（Client）：维护对所有享元对象的引用，并存储对象的外部状态
 * 
 * 内部状态与外部状态：
 * - 内部状态（Intrinsic State）：存储在享元对象内部，不会随环境变化而改变，可以共享
 * - 外部状态（Extrinsic State）：随环境变化而改变的状态，不可以共享，由客户端维护
 * 
 * 优点：
 * - 减少对象数量：通过共享技术减少需要创建的对象数量，降低内存占用
 * - 提高性能：减少对象的创建和销毁，提高系统性能
 * - 提高系统的可维护性：将对象的内部状态和外部状态分离，便于管理和维护
 * 
 * 缺点：
 * - 增加系统的复杂度：需要分离内部状态和外部状态，增加了系统的设计难度
 * - 可能会降低系统的灵活性：享元对象的内部状态一旦创建就不能修改
 * - 需要额外的工作来维护享元对象的共享：需要使用工厂模式来管理享元对象
 * 
 * 应用场景：
 * - 系统中存在大量相似对象，并且这些对象造成了很大的内存开销
 * - 对象的大部分状态可以外部化，可以将这些外部状态传入对象中
 * - 由于对象数量很大，使用享元模式可以大大提高系统的性能
 * - 需要缓冲池的场景
 * 
 * 典型例子：
 * - 文本编辑器：字符对象的共享
 * - 数据库连接池：数据库连接对象的共享
 * - 游戏中的粒子系统：粒子对象的共享
 * - 操作系统的文件系统：文件对象的共享
 * 
 * C++20 特性应用：
 * - 智能指针：使用 std::shared_ptr 管理享元对象的生命周期
 * - 现代 C++ 容器：使用 std::unordered_map 存储享元对象
 * - 移动语义：提高性能
 * - UTF-8 控制台配置：解决中文输出乱码问题
 */

#include <iostream>
#include <memory>
#include <string>
#include <unordered_map>
#include <vector>
#include <windows.h>

// 设置控制台输出为UTF-8编码
void setupConsole() {
    SetConsoleOutputCP(CP_UTF8);
}

// 享元接口：字符接口
class Character {
public:
    virtual ~Character() = default;
    
    // 显示字符，接收外部状态（颜色和位置）
    virtual void display(const std::string& color, int x, int y) const = 0;
    
    // 获取字符的内部状态
    virtual char getSymbol() const = 0;
};

// 具体享元：具体字符类
class ConcreteCharacter : public Character {
private:
    char symbol;  // 内部状态：字符符号
    
public:
    explicit ConcreteCharacter(char symbol) : symbol(symbol) {}
    
    void display(const std::string& color, int x, int y) const override {
        std::cout << "字符 '" << symbol << "'，颜色：" << color 
                  << "，位置：(" << x << ", " << y << ")" << std::endl;
    }
    
    char getSymbol() const override {
        return symbol;
    }
};

// 享元工厂：字符工厂类
class CharacterFactory {
private:
    // 使用 unordered_map 存储享元对象，键为字符符号
    std::unordered_map<char, std::shared_ptr<Character>> characters;
    
public:
    // 获取享元对象，如果不存在则创建
    std::shared_ptr<Character> getCharacter(char symbol) {
        // 查找是否存在该字符的享元对象
        auto it = characters.find(symbol);
        if (it != characters.end()) {
            return it->second;  // 返回已存在的享元对象
        }
        
        // 创建新的享元对象
        auto character = std::make_shared<ConcreteCharacter>(symbol);
        characters[symbol] = character;  // 存储新创建的享元对象
        std::cout << "创建新字符: '" << symbol << "'" << std::endl;
        return character;
    }
    
    // 获取创建的享元对象数量
    int getCharacterCount() const {
        return characters.size();
    }
};

// 客户端类：文本编辑器
class TextEditor {
private:
    CharacterFactory characterFactory;
    
    // 存储文本内容的结构：字符享元对象、颜色和位置
    struct TextElement {
        std::shared_ptr<Character> character;
        std::string color;
        int x;
        int y;
        
        TextElement(std::shared_ptr<Character> c, std::string col, int posX, int posY)
            : character(std::move(c)), color(std::move(col)), x(posX), y(posY) {}
    };
    
    std::vector<TextElement> textElements;
    
public:
    // 添加文本
    void addText(const std::string& text, const std::string& color, int startX, int startY) {
        int x = startX;
        int y = startY;
        
        for (char c : text) {
            // 获取字符享元对象
            auto character = characterFactory.getCharacter(c);
            
            // 创建文本元素，存储享元对象和外部状态
            textElements.emplace_back(character, color, x, y);
            
            // 移动到下一个位置
            x += 10;
            if (x >= 100) {
                x = startX;
                y += 20;
            }
        }
    }
    
    // 显示文本
    void displayText() const {
        std::cout << "\n--- 显示文本内容 ---" << std::endl;
        for (const auto& element : textElements) {
            element.character->display(element.color, element.x, element.y);
        }
    }
    
    // 获取使用的字符数量和享元对象数量
    void getStatistics() const {
        std::cout << "\n--- 统计信息 ---" << std::endl;
        std::cout << "文本总字符数: " << textElements.size() << std::endl;
        std::cout << "共享字符数: " << characterFactory.getCharacterCount() << std::endl;
        std::cout << "节省的内存比例: " 
                  << (1.0 - static_cast<double>(characterFactory.getCharacterCount()) / textElements.size()) * 100.0 
                  << "%" << std::endl;
    }
};

// 客户端代码
int main() {
    // 设置控制台输出为UTF-8编码
    setupConsole();
    
    std::cout << "=== 享元模式演示（C++20）===\n" << std::endl;
    
    // 创建文本编辑器
    TextEditor editor;
    
    // 添加文本内容
    std::cout << "--- 添加文本内容 ---" << std::endl;
    editor.addText("Hello, World! 你好，世界！", "红色", 10, 10);
    editor.addText("享元模式（Flyweight Pattern）", "蓝色", 10, 50);
    editor.addText("这是一个享元模式的演示程序。", "绿色", 10, 90);
    
    // 显示文本内容
    editor.displayText();
    
    // 显示统计信息
    editor.getStatistics();
    
    // 再次添加相同的文本，演示享元对象的共享
    std::cout << "\n--- 再次添加相同文本 ---" << std::endl;
    editor.addText("Hello, World! 你好，世界！", "黄色", 10, 130);
    
    // 显示更新后的文本内容
    editor.displayText();
    
    // 显示更新后的统计信息
    editor.getStatistics();
    
    std::cout << "\n=== 演示完成 ===" << std::endl;
    
    return 0;
}