/*
 * 原型模式（Prototype Pattern）
 * 
 * 定义：
 * 原型模式是一种创建型设计模式，它允许通过复制现有对象来创建新对象，
 * 而无需知道创建的具体细节。原型模式通过克隆方法来复制对象，而不是通过构造函数。
 * 
 * 核心角色：
 * 1. 抽象原型（Abstract Prototype）：声明克隆接口
 * 2. 具体原型（Concrete Prototype）：实现克隆接口，复制自己
 * 3. 客户端（Client）：使用原型对象克隆创建新对象
 * 
 * 优点：
 * - 提高性能：通过复制现有对象避免了重复初始化过程
 * - 简化对象创建：无需知道对象的具体类型和创建细节
 * - 动态创建对象：可以在运行时动态创建和配置对象
 * - 扩展性好：新增具体原型类无需修改现有代码
 * 
 * 浅拷贝 vs 深拷贝：
 * - 浅拷贝：只复制对象本身和基本数据类型成员，引用类型成员只复制引用
 * - 深拷贝：复制对象本身和所有成员，包括引用类型成员
 * 
 * 应用场景：
 * - 当创建新对象的成本较高时
 * - 当需要动态创建和配置对象时
 * - 当需要避免创建工厂类层次时
 * - 当类的实例可以有多种状态组合，而创建所有可能组合成本较高时
 * 
 * C++20 特性应用：
 * - 智能指针：使用 std::unique_ptr 管理对象生命周期
 * - 移动语义：提高克隆性能
 * - 协变返回类型：允许子类克隆方法返回更具体的类型
 * - 现代 C++ 语法：使用 override、default 等关键字
 */

#include <iostream>
#include <memory>
#include <string>
#include <vector>
#include <windows.h>

// 设置控制台输出为UTF-8编码
void setupConsole() {
    SetConsoleOutputCP(CP_UTF8);
}

// 抽象原型：文档类
class Document {
public:
    virtual ~Document() = default;
    
    // 克隆方法 - 使用协变返回类型
    virtual std::unique_ptr<Document> clone() const = 0;
    
    // 设置文档名称
    virtual void setName(const std::string& name) {
        this->name = name;
    }
    
    // 获取文档名称
    virtual std::string getName() const {
        return name;
    }
    
    // 添加内容
    virtual void addContent(const std::string& content) {
        this->content.push_back(content);
    }
    
    // 显示文档内容
    virtual void display() const {
        std::cout << "文档名称: " << name << std::endl;
        std::cout << "文档内容: " << std::endl;
        for (const auto& line : content) {
            std::cout << "  - " << line << std::endl;
        }
    }
    
    // 获取文档类型
    virtual std::string getType() const = 0;
    
protected:
    std::string name;
    std::vector<std::string> content; // 引用类型成员，用于演示深拷贝
};

// 具体原型：Word文档
class WordDocument : public Document {
public:
    WordDocument() {
        std::cout << "创建新的Word文档" << std::endl;
    }
    
    // 实现克隆方法 - 深拷贝
    std::unique_ptr<Document> clone() const override {
        auto clone = std::make_unique<WordDocument>();
        clone->name = this->name;
        clone->content = this->content; // 深拷贝，因为vector的赋值运算符会复制所有元素
        std::cout << "克隆了一个Word文档: " << name << std::endl;
        return clone;
    }
    
    std::string getType() const override {
        return "Word文档";
    }
    
    // Word文档特有方法：添加图片
    void addImage(const std::string& imagePath) {
        content.push_back("[图片: " + imagePath + "]");
        std::cout << "添加图片到Word文档: " << imagePath << std::endl;
    }
    
    // Word文档特有方法：添加表格
    void addTable(int rows, int columns) {
        content.push_back("[表格: " + std::to_string(rows) + "行 x " + std::to_string(columns) + "列]");
        std::cout << "添加表格到Word文档: " << rows << "行 x " << columns << "列" << std::endl;
    }
};

// 具体原型：PDF文档
class PdfDocument : public Document {
public:
    PdfDocument() {
        std::cout << "创建新的PDF文档" << std::endl;
    }
    
    // 实现克隆方法 - 深拷贝
    std::unique_ptr<Document> clone() const override {
        auto clone = std::make_unique<PdfDocument>();
        clone->name = this->name;
        clone->content = this->content; // 深拷贝
        std::cout << "克隆了一个PDF文档: " << name << std::endl;
        return clone;
    }
    
    std::string getType() const override {
        return "PDF文档";
    }
    
    // PDF文档特有方法：添加书签
    void addBookmark(const std::string& bookmarkName, int pageNumber) {
        content.push_back("[书签: " + bookmarkName + "，页码: " + std::to_string(pageNumber) + "]");
        std::cout << "添加书签到PDF文档: " << bookmarkName << " (第" << pageNumber << "页)" << std::endl;
    }
    
    // PDF文档特有方法：设置加密
    void setEncryption(bool encrypted) {
        this->encrypted = encrypted;
        std::cout << "PDF文档加密设置: " << (encrypted ? "已加密" : "未加密") << std::endl;
    }
    
private:
    bool encrypted = false;
};

// 具体原型：演示浅拷贝问题的文档类
class ShallowCopyDocument : public Document {
public:
    ShallowCopyDocument() : sharedData(new std::string("共享数据")) {
        std::cout << "创建新的浅拷贝文档" << std::endl;
    }
    
    // 实现浅拷贝 - 仅演示问题，实际应用中应避免
    std::unique_ptr<Document> clone() const override {
        auto clone = std::make_unique<ShallowCopyDocument>();
        clone->name = this->name;
        clone->content = this->content;
        // 浅拷贝：只复制指针，不复制实际数据
        clone->sharedData = this->sharedData;
        std::cout << "浅拷贝了一个文档: " << name << std::endl;
        std::cout << "注意：sharedData指针地址相同！" << std::endl;
        return clone;
    }
    
    std::string getType() const override {
        return "浅拷贝文档";
    }
    
    // 修改共享数据
    void modifySharedData(const std::string& newData) {
        *sharedData = newData;
        std::cout << "修改了共享数据: " << newData << std::endl;
    }
    
    // 显示共享数据
    void displaySharedData() const {
        std::cout << "共享数据: " << *sharedData << " (地址: " << sharedData.get() << ")" << std::endl;
    }
    
private:
    std::shared_ptr<std::string> sharedData; // 共享数据指针，用于演示浅拷贝问题
};

// 客户端代码
int main() {
    // 设置控制台输出为UTF-8编码
    setupConsole();
    
    std::cout << "=== 原型模式演示（C++20）===" << std::endl;
    
    // 演示Word文档克隆
    std::cout << "\n--- Word文档克隆演示 ---" << std::endl;
    auto originalWord = std::make_unique<WordDocument>();
    originalWord->setName("项目需求文档.docx");
    originalWord->addContent("1. 项目背景");
    originalWord->addContent("2. 功能需求");
    originalWord->addImage("architecture.png");
    originalWord->addTable(5, 3);
    
    // 克隆Word文档
    auto clonedWord = originalWord->clone();
    clonedWord->setName("项目需求文档_v2.docx");
    clonedWord->addContent("3. 性能需求");
    
    // 显示原始和克隆文档
    std::cout << "\n原始Word文档:" << std::endl;
    originalWord->display();
    
    std::cout << "\n克隆后的Word文档:" << std::endl;
    clonedWord->display();
    
    // 演示PDF文档克隆
    std::cout << "\n--- PDF文档克隆演示 ---" << std::endl;
    auto originalPdf = std::make_unique<PdfDocument>();
    originalPdf->setName("用户手册.pdf");
    originalPdf->addContent("1. 产品介绍");
    originalPdf->addContent("2. 使用说明");
    originalPdf->addBookmark("产品介绍", 1);
    originalPdf->setEncryption(true);
    
    // 克隆PDF文档
    auto clonedPdf = originalPdf->clone();
    clonedPdf->setName("用户手册_v2.pdf");
    clonedPdf->addContent("3. 故障排除");
    
    // 显示原始和克隆文档
    std::cout << "\n原始PDF文档:" << std::endl;
    originalPdf->display();
    
    std::cout << "\n克隆后的PDF文档:" << std::endl;
    clonedPdf->display();
    
    // 演示浅拷贝问题
    std::cout << "\n--- 浅拷贝问题演示 ---" << std::endl;
    auto originalShallow = std::make_unique<ShallowCopyDocument>();
    originalShallow->setName("浅拷贝测试文档");
    originalShallow->addContent("测试内容");
    originalShallow->displaySharedData();
    
    // 克隆浅拷贝文档
    auto clonedShallow = originalShallow->clone();
    clonedShallow->setName("浅拷贝测试文档_克隆");
    
    // 显示克隆后的共享数据
    std::cout << "\n克隆后原始文档的共享数据:" << std::endl;
    originalShallow->displaySharedData();
    
    std::cout << "克隆后新文档的共享数据:" << std::endl;
    // 需要将clonedShallow转换为ShallowCopyDocument*类型来调用子类特有的方法
    static_cast<ShallowCopyDocument*>(clonedShallow.get())->displaySharedData();
    
    // 修改原始文档的共享数据，观察克隆文档的变化
    std::cout << "\n修改原始文档的共享数据..." << std::endl;
    originalShallow->modifySharedData("修改后的共享数据");
    
    std::cout << "修改后原始文档的共享数据:" << std::endl;
    originalShallow->displaySharedData();
    
    std::cout << "修改后克隆文档的共享数据（浅拷贝问题）:" << std::endl;
    static_cast<ShallowCopyDocument*>(clonedShallow.get())->displaySharedData();
    
    std::cout << "\n=== 演示完成 ===" << std::endl;
    
    return 0;
}