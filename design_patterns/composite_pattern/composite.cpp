/*
 * 组合模式（Composite Pattern）
 * 
 * 定义：
 * 组合模式是一种结构型设计模式，它将对象组合成树形结构以表示"部分-整体"的层次结构。
 * 组合模式使得客户端对单个对象和组合对象的使用具有一致性。
 * 
 * 核心角色：
 * 1. 组件（Component）：定义组合中对象的接口，声明了类共有接口的操作
 * 2. 叶子节点（Leaf）：组合中的叶子对象，没有子节点
 * 3. 组合节点（Composite）：组合中的容器对象，包含子节点，可以是组件或其他组合
 * 4. 客户端（Client）：通过组件接口操作组合中的对象
 * 
 * 优点：
 * - 统一客户端接口：客户端可以一致地处理单个对象和组合对象
 * - 简化客户端代码：无需关心处理的是单个对象还是组合对象
 * - 易于扩展：新增叶子节点或组合节点无需修改现有代码
 * - 灵活性高：可以动态地组合对象形成复杂的树形结构
 * 
 * 应用场景：
 * - 当需要表示对象的部分-整体层次结构时
 * - 当客户端需要一致地处理单个对象和组合对象时
 * - 当需要动态地组织和管理对象集合时
 * 
 * 典型例子：
 * - 文件系统：文件夹可以包含文件或其他文件夹
 * - GUI组件：容器组件可以包含子组件
 * - 组织结构：部门可以包含员工或子部门
 * 
 * C++20 特性应用：
 * - 智能指针：使用 std::unique_ptr 管理对象生命周期
 * - 移动语义：提高性能
 * - 现代 C++ 语法：使用 override、default 等关键字
 * - 范围 for 循环：遍历子节点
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

// 组件（Component）：文件系统节点接口
class FileSystemNode {
public:
    virtual ~FileSystemNode() = default;
    
    // 获取节点名称
    virtual std::string getName() const = 0;
    
    // 获取节点大小
    virtual int getSize() const = 0;
    
    // 显示节点信息
    virtual void display(int depth = 0) const = 0;
    
    // 添加子节点（默认不支持，由Composite实现）
    virtual void add(std::unique_ptr<FileSystemNode> node) {
        throw std::runtime_error("不支持添加操作");
    }
    
    // 删除子节点（默认不支持，由Composite实现）
    virtual void remove(const std::string& name) {
        throw std::runtime_error("不支持删除操作");
    }
    
    // 获取子节点（默认不支持，由Composite实现）
    virtual FileSystemNode* getChild(const std::string& name) {
        throw std::runtime_error("不支持获取子节点操作");
    }
    
    // 判断是否为文件夹
    virtual bool isDirectory() const = 0;
};

// 叶子节点（Leaf）：文件类
class File : public FileSystemNode {
public:
    explicit File(const std::string& name, int size) 
        : name(name), size(size) {
    }
    
    std::string getName() const override {
        return name;
    }
    
    int getSize() const override {
        return size;
    }
    
    void display(int depth = 0) const override {
        // 输出缩进
        for (int i = 0; i < depth; ++i) {
            std::cout << "  ";
        }
        std::cout << "- " << name << " (" << size << "KB)" << std::endl;
    }
    
    bool isDirectory() const override {
        return false;
    }
    
private:
    std::string name;
    int size;
};

// 组合节点（Composite）：文件夹类
class Directory : public FileSystemNode {
public:
    explicit Directory(const std::string& name) 
        : name(name) {
    }
    
    std::string getName() const override {
        return name;
    }
    
    int getSize() const override {
        int totalSize = 0;
        // 递归计算所有子节点的大小
        for (const auto& child : children) {
            totalSize += child->getSize();
        }
        return totalSize;
    }
    
    void display(int depth = 0) const override {
        // 输出缩进
        for (int i = 0; i < depth; ++i) {
            std::cout << "  ";
        }
        std::cout << "+ " << name << " (" << getSize() << "KB)" << std::endl;
        
        // 递归显示所有子节点
        for (const auto& child : children) {
            child->display(depth + 1);
        }
    }
    
    void add(std::unique_ptr<FileSystemNode> node) override {
        children.push_back(std::move(node));
    }
    
    void remove(const std::string& name) override {
        // 查找并删除指定名称的子节点
        for (auto it = children.begin(); it != children.end(); ++it) {
            if ((*it)->getName() == name) {
                children.erase(it);
                std::cout << "已删除: " << name << std::endl;
                return;
            }
        }
        std::cout << "未找到: " << name << std::endl;
    }
    
    FileSystemNode* getChild(const std::string& name) override {
        // 查找并返回指定名称的子节点
        for (auto& child : children) {
            if (child->getName() == name) {
                return child.get();
            }
            // 如果是文件夹，递归查找
            if (child->isDirectory()) {
                auto* directoryChild = static_cast<Directory*>(child.get());
                auto* found = directoryChild->getChild(name);
                if (found) {
                    return found;
                }
            }
        }
        return nullptr;
    }
    
    bool isDirectory() const override {
        return true;
    }
    
private:
    std::string name;
    std::vector<std::unique_ptr<FileSystemNode>> children; // 子节点集合
};

// 客户端代码
int main() {
    // 设置控制台输出为UTF-8编码
    setupConsole();
    
    std::cout << "=== 组合模式演示（C++20）===" << std::endl;
    
    // 创建根目录
    std::unique_ptr<Directory> root = std::make_unique<Directory>("根目录");
    
    // 创建子目录
    auto documents = std::make_unique<Directory>("文档");
    auto pictures = std::make_unique<Directory>("图片");
    auto videos = std::make_unique<Directory>("视频");
    
    // 创建文件
    auto report = std::make_unique<File>("年度报告.docx", 1500);
    auto resume = std::make_unique<File>("简历.pdf", 500);
    auto photo1 = std::make_unique<File>("风景.jpg", 2000);
    auto photo2 = std::make_unique<File>("人像.png", 1200);
    auto video1 = std::make_unique<File>("旅行.mp4", 500000);
    
    // 构建文件系统结构
    std::cout << "\n--- 构建文件系统结构 ---" << std::endl;
    root->add(std::move(documents));
    root->add(std::move(pictures));
    root->add(std::move(videos));
    
    // 获取子目录并添加文件
    auto* docDir = static_cast<Directory*>(root->getChild("文档"));
    docDir->add(std::move(report));
    docDir->add(std::move(resume));
    
    auto* picDir = static_cast<Directory*>(root->getChild("图片"));
    picDir->add(std::move(photo1));
    picDir->add(std::move(photo2));
    
    auto* vidDir = static_cast<Directory*>(root->getChild("视频"));
    vidDir->add(std::move(video1));
    
    // 显示完整的文件系统结构
    std::cout << "\n--- 完整文件系统结构 ---" << std::endl;
    root->display();
    
    // 显示单个文件信息
    std::cout << "\n--- 单个文件信息 ---" << std::endl;
    auto* resumeFile = root->getChild("简历.pdf");
    if (resumeFile) {
        resumeFile->display();
    }
    
    // 显示文件夹大小
    std::cout << "\n--- 文件夹大小 ---" << std::endl;
    std::cout << "文档文件夹大小: " << docDir->getSize() << "KB" << std::endl;
    std::cout << "图片文件夹大小: " << picDir->getSize() << "KB" << std::endl;
    std::cout << "根目录总大小: " << root->getSize() << "KB" << std::endl;
    
    // 删除文件
    std::cout << "\n--- 删除文件 ---" << std::endl;
    docDir->remove("简历.pdf");
    
    // 显示删除后的结构
    std::cout << "\n--- 删除后文件系统结构 ---" << std::endl;
    root->display();
    
    // 尝试对文件执行添加操作（应该抛出异常）
    std::cout << "\n--- 尝试对文件执行添加操作 ---" << std::endl;
    try {
        auto* file = root->getChild("年度报告.docx");
        if (file) {
            file->add(std::make_unique<File>("test.txt", 100));
        }
    } catch (const std::exception& e) {
        std::cout << "异常信息: " << e.what() << std::endl;
    }
    
    std::cout << "\n=== 演示完成 ===" << std::endl;
    
    return 0;
}