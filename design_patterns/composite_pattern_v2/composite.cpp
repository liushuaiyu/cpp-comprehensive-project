/*
 * C++20 组合模式（Composite Pattern）演示程序
 * 
 * 享元模式（Flyweight Pattern）讲解：
 * 享元模式是一种结构型设计模式，它通过共享细粒度对象来减少内存使用和提高性能。
 * 享元模式的核心思想是将对象的状态分为内在状态（Intrinsic State）和外在状态（Extrinsic State）：
 * 
 * 1. 内在状态：对象的共享部分，存储在享元对象内部，不会随环境变化而变化。
 *    例如：字符的符号、字体等可以共享的属性。
 * 
 * 2. 外在状态：对象的非共享部分，由客户端在使用时传入，随环境变化而变化。
 *    例如：字符的颜色、位置等因上下文不同而不同的属性。
 * 
 * 享元模式的主要角色：
 * - Flyweight（享元接口）：定义享元对象的接口，接收并作用于外在状态。
 * - ConcreteFlyweight（具体享元类）：实现享元接口，存储内在状态。
 * - UnsharedConcreteFlyweight（非共享具体享元类）：不共享的享元对象，通常用于组合其他享元对象。
 * - FlyweightFactory（享元工厂）：管理享元对象的创建和复用，确保享元对象被正确共享。
 * 
 * 享元模式的应用场景：
 * - 系统中有大量相似对象，需要节省内存。
 * - 对象的大部分状态可以外部化，可以通过参数传递给对象。
 * - 分场景使用享元对象，可以通过共享减少创建对象的数量。
 * 
 * 享元模式的优点：
 * - 减少内存消耗，提高系统性能。
 * - 分离内在状态和外在状态，使对象可以在不同环境中复用。
 * 
 * 享元模式的缺点：
 * - 增加了系统的复杂度，需要分离内在状态和外在状态。
 * - 外在状态由客户端管理，可能导致客户端代码变得复杂。
 * 
 * 以下程序演示了组合模式，用于表示文件系统的层次结构。
 */

#include <iostream>
#include <vector>
#include <string>
#include <memory>
#include <algorithm>

// 设置控制台输出为UTF-8编码，确保中文正常显示
#ifdef _WIN32
#include <windows.h>
void setupConsole() {
    SetConsoleOutputCP(CP_UTF8);
}
#else
void setupConsole() {
    // 在非Windows系统上，通常默认支持UTF-8
}
#endif

// 抽象组件：文件系统节点
class FileSystemNode {
protected:
    std::string name; // 节点名称

public:
    explicit FileSystemNode(std::string name) : name(std::move(name)) {}
    virtual ~FileSystemNode() = default;

    // 获取节点名称
    std::string getName() const {
        return name;
    }

    // 纯虚函数：获取节点大小
    virtual int getSize() const = 0;

    // 纯虚函数：显示节点信息（带缩进）
    virtual void display(int depth = 0) const = 0;

    // 虚函数：添加子节点（默认不支持，子类可重写）
    virtual void add(std::unique_ptr<FileSystemNode> node) {
        throw std::runtime_error("不支持添加操作");
    }

    // 虚函数：删除子节点（默认不支持，子类可重写）
    virtual void remove(const std::string& name) {
        throw std::runtime_error("不支持删除操作");
    }

    // 虚函数：获取子节点（默认不支持，子类可重写）
    virtual FileSystemNode* getChild(const std::string& name) {
        throw std::runtime_error("不支持获取子节点操作");
    }
};

// 叶子节点：文件
class File : public FileSystemNode {
private:
    int size; // 文件大小（KB）

public:
    File(std::string name, int size) : FileSystemNode(std::move(name)), size(size) {}

    // 获取文件大小
    int getSize() const override {
        return size;
    }

    // 显示文件信息
    void display(int depth = 0) const override {
        // 输出缩进
        for (int i = 0; i < depth; ++i) {
            std::cout << "  ";
        }
        std::cout << "📄 " << name << " (" << size << "KB)" << std::endl;
    }
};

// 复合节点：目录
class Directory : public FileSystemNode {
private:
    std::vector<std::unique_ptr<FileSystemNode>> children; // 子节点列表

public:
    explicit Directory(std::string name) : FileSystemNode(std::move(name)) {}

    // 获取目录大小（递归计算所有子节点大小）
    int getSize() const override {
        int totalSize = 0;
        for (const auto& child : children) {
            totalSize += child->getSize();
        }
        return totalSize;
    }

    // 显示目录信息（递归显示所有子节点）
    void display(int depth = 0) const override {
        // 输出缩进和目录信息
        for (int i = 0; i < depth; ++i) {
            std::cout << "  ";
        }
        std::cout << "📁 " << name << " (" << getSize() << "KB)" << std::endl;

        // 递归显示子节点
        for (const auto& child : children) {
            child->display(depth + 1);
        }
    }

    // 添加子节点
    void add(std::unique_ptr<FileSystemNode> node) override {
        children.push_back(std::move(node));
    }

    // 删除子节点
    void remove(const std::string& name) override {
        auto it = std::remove_if(children.begin(), children.end(),
            [&name](const std::unique_ptr<FileSystemNode>& node) {
                return node->getName() == name;
            });

        if (it != children.end()) {
            children.erase(it, children.end());
        } else {
            // 递归查找子目录中的节点
            for (auto& child : children) {
                try {
                    child->remove(name);
                    return;
                } catch (const std::exception&) {
                    // 忽略不支持删除操作的节点
                }
            }
            throw std::runtime_error("未找到要删除的节点");
        }
    }

    // 获取子节点
    FileSystemNode* getChild(const std::string& name) override {
        // 查找直接子节点
        for (auto& child : children) {
            if (child->getName() == name) {
                return child.get();
            }
        }

        // 递归查找子目录中的节点
        for (auto& child : children) {
            try {
                FileSystemNode* found = child->getChild(name);
                if (found) {
                    return found;
                }
            } catch (const std::exception&) {
                // 忽略不支持获取子节点操作的节点
            }
        }

        return nullptr;
    }
};

int main() {
    setupConsole();

    std::cout << "=== C++20 组合模式演示（文件系统）===\n" << std::endl;

    // 创建根目录
    auto root = std::make_unique<Directory>("根目录");

    // 创建子目录
    auto documents = std::make_unique<Directory>("文档");
    auto pictures = std::make_unique<Directory>("图片");
    auto music = std::make_unique<Directory>("音乐");

    // 创建文件
    auto report = std::make_unique<File>("报告.pdf", 2048);
    auto resume = std::make_unique<File>("简历.docx", 512);
    auto photo1 = std::make_unique<File>("照片1.jpg", 1024);
    auto photo2 = std::make_unique<File>("照片2.jpg", 2048);
    auto song1 = std::make_unique<File>("歌曲1.mp3", 5120);
    auto song2 = std::make_unique<File>("歌曲2.mp3", 4096);

    // 构建文件系统结构
    documents->add(std::move(report));
    documents->add(std::move(resume));

    pictures->add(std::move(photo1));
    pictures->add(std::move(photo2));

    music->add(std::move(song1));
    music->add(std::move(song2));

    root->add(std::move(documents));
    root->add(std::move(pictures));
    root->add(std::move(music));

    // 显示文件系统结构
    std::cout << "1. 文件系统结构：\n";
    root->display();
    std::cout << std::endl;

    // 获取特定节点信息
    std::cout << "2. 获取特定节点信息：\n";
    FileSystemNode* docsDir = root->getChild("文档");
    if (docsDir) {
        std::cout << "文档目录大小：" << docsDir->getSize() << "KB\n";
    }

    FileSystemNode* pic1 = root->getChild("照片1.jpg");
    if (pic1) {
        std::cout << "照片1.jpg 大小：" << pic1->getSize() << "KB\n";
    }
    std::cout << std::endl;

    // 删除节点并显示更新后的结构
    std::cout << "3. 删除 '照片1.jpg' 后的文件系统结构：\n";
    try {
        root->remove("照片1.jpg");
        root->display();
    } catch (const std::exception& e) {
        std::cout << "删除失败：" << e.what() << std::endl;
    }
    std::cout << std::endl;

    // 删除目录并显示更新后的结构
    std::cout << "4. 删除 '音乐' 目录后的文件系统结构：\n";
    try {
        root->remove("音乐");
        root->display();
    } catch (const std::exception& e) {
        std::cout << "删除失败：" << e.what() << std::endl;
    }

    std::cout << "\n=== 演示结束 ===\n";

    return 0;
}