// ==========================================================================
// 设计模式：迭代器模式（Iterator Pattern）
// 语言：C++20
// 环境：VS Code + MinGW
// 作者：TraeAI
// 日期：2025-12-21
//
// 【模式讲解】
// 迭代器模式是一种行为型设计模式，它提供了一种方法来顺序访问一个聚合对象中各个元素，
// 而又不暴露该对象的内部表示。这种模式将遍历集合的责任从集合对象中分离出来，
// 交给专门的迭代器对象，从而简化了集合的接口和实现。
//
// 核心角色：
// 1. 迭代器（Iterator）：定义访问和遍历元素的接口。
// 2. 具体迭代器（Concrete Iterator）：实现迭代器接口，跟踪遍历中的当前位置。
// 3. 聚合（Aggregate）：定义创建相应迭代器对象的接口。
// 4. 具体聚合（Concrete Aggregate）：实现聚合接口，返回一个具体迭代器的实例。
//
// 【设计原则体现】
// - 单一职责原则：集合类只负责存储元素，迭代器类只负责遍历元素。
// - 开闭原则：可以通过添加新的迭代器类来扩展遍历方式，而无需修改集合类。
// - 封装变化：将集合的内部结构与遍历方式分离，使两者可以独立变化。
//
// 【应用场景】
// - 需要访问一个聚合对象的内容而无需暴露其内部表示的场景。
// - 需要为一个聚合对象提供多种遍历方式的场景。
// - 需要为遍历不同的聚合结构提供一个统一接口的场景。
// - 如C++标准库中的容器和迭代器、Java的Collection框架等。
//
// 【C++20特性应用】
// - 范围概念（Ranges）：使迭代器更易用，支持范围for循环
// - 概念（Concepts）：约束模板参数，提高代码的可读性和安全性
// - 智能指针：管理对象生命周期，避免内存泄漏
// ==========================================================================

#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <iterator>
#include <ranges>
#include <algorithm>  // 用于std::find
#include <windows.h>  // 用于设置控制台编码

// 函数声明：设置控制台为UTF-8编码，解决中文乱码问题
void setupConsole();

// --------------------------------------------------------------------------
// 前向声明
// --------------------------------------------------------------------------
class BookCollection;

// --------------------------------------------------------------------------
// 迭代器接口（Iterator）
// --------------------------------------------------------------------------
class BookIterator {
public:
    virtual ~BookIterator() = default;
    
    // 判断是否还有下一个元素
    virtual bool hasNext() const = 0;
    
    // 获取当前元素并移动到下一个位置
    virtual std::string next() = 0;
    
    // 获取当前元素
    virtual std::string current() const = 0;
};

// --------------------------------------------------------------------------
// 具体迭代器（Concrete Iterator）：正向迭代器
// --------------------------------------------------------------------------
class ForwardBookIterator : public BookIterator {
public:
    explicit ForwardBookIterator(const BookCollection& collection);
    
    bool hasNext() const override;
    std::string next() override;
    std::string current() const override;
    
private:
    const BookCollection& collection_;
    size_t currentIndex_ = 0;
};

// --------------------------------------------------------------------------
// 具体迭代器（Concrete Iterator）：反向迭代器
// --------------------------------------------------------------------------
class ReverseBookIterator : public BookIterator {
public:
    explicit ReverseBookIterator(const BookCollection& collection);
    
    bool hasNext() const override;
    std::string next() override;
    std::string current() const override;
    
private:
    const BookCollection& collection_;
    size_t currentIndex_ = 0;
};

// --------------------------------------------------------------------------
// 聚合接口（Aggregate）
// --------------------------------------------------------------------------
class BookCollection {
public:
    virtual ~BookCollection() = default;
    
    // 添加书籍
    virtual void addBook(const std::string& book) = 0;
    
    // 移除书籍
    virtual void removeBook(const std::string& book) = 0;
    
    // 获取书籍数量
    virtual size_t getCount() const = 0;
    
    // 获取指定位置的书籍
    virtual std::string getBook(size_t index) const = 0;
    
    // 创建正向迭代器
    virtual std::unique_ptr<BookIterator> createForwardIterator() const = 0;
    
    // 创建反向迭代器
    virtual std::unique_ptr<BookIterator> createReverseIterator() const = 0;
};

// --------------------------------------------------------------------------
// 具体聚合（Concrete Aggregate）：图书集合
// --------------------------------------------------------------------------
class LibraryBookCollection : public BookCollection {
public:
    void addBook(const std::string& book) override {
        books_.push_back(book);
    }
    
    void removeBook(const std::string& book) override {
        auto it = std::find(books_.begin(), books_.end(), book);
        if (it != books_.end()) {
            books_.erase(it);
        }
    }
    
    size_t getCount() const override {
        return books_.size();
    }
    
    std::string getBook(size_t index) const override {
        if (index < books_.size()) {
            return books_[index];
        }
        return "";
    }
    
    std::unique_ptr<BookIterator> createForwardIterator() const override {
        return std::make_unique<ForwardBookIterator>(*this);
    }
    
    std::unique_ptr<BookIterator> createReverseIterator() const override {
        return std::make_unique<ReverseBookIterator>(*this);
    }
    
    // C++20范围支持：实现begin()和end()方法
    auto begin() {
        return books_.begin();
    }
    
    auto end() {
        return books_.end();
    }
    
    auto begin() const {
        return books_.begin();
    }
    
    auto end() const {
        return books_.end();
    }
    
    // 反向范围支持
    auto rbegin() {
        return books_.rbegin();
    }
    
    auto rend() {
        return books_.rend();
    }
    
    auto rbegin() const {
        return books_.rbegin();
    }
    
    auto rend() const {
        return books_.rend();
    }
    
private:
    std::vector<std::string> books_;
};

// --------------------------------------------------------------------------
// ForwardBookIterator的实现
// --------------------------------------------------------------------------
ForwardBookIterator::ForwardBookIterator(const BookCollection& collection)
    : collection_(collection) {
}

bool ForwardBookIterator::hasNext() const {
    return currentIndex_ < collection_.getCount();
}

std::string ForwardBookIterator::next() {
    if (hasNext()) {
        return collection_.getBook(currentIndex_++);
    }
    return "";
}

std::string ForwardBookIterator::current() const {
    if (currentIndex_ < collection_.getCount()) {
        return collection_.getBook(currentIndex_);
    }
    return "";
}

// --------------------------------------------------------------------------
// ReverseBookIterator的实现
// --------------------------------------------------------------------------
ReverseBookIterator::ReverseBookIterator(const BookCollection& collection)
    : collection_(collection) {
    currentIndex_ = collection_.getCount() - 1;
}

bool ReverseBookIterator::hasNext() const {
    return currentIndex_ < collection_.getCount();
}

std::string ReverseBookIterator::next() {
    if (hasNext()) {
        return collection_.getBook(currentIndex_--);
    }
    return "";
}

std::string ReverseBookIterator::current() const {
    if (currentIndex_ < collection_.getCount()) {
        return collection_.getBook(currentIndex_);
    }
    return "";
}

// --------------------------------------------------------------------------
// 客户端（Client）：主函数
// --------------------------------------------------------------------------
int main() {
    // 设置控制台为UTF-8编码，解决中文乱码问题
    setupConsole();
    
    std::cout << "=== 迭代器模式演示 ===\n" << std::endl;
    
    // 创建图书集合
    LibraryBookCollection library;
    
    // 添加一些书籍
    library.addBook("《设计模式：可复用面向对象软件的基础》");
    library.addBook("《C++ Primer》");
    library.addBook("《Effective C++》");
    library.addBook("《算法导论》");
    library.addBook("《计算机程序设计艺术》");
    
    std::cout << "1. 使用自定义正向迭代器遍历：\n";
    auto forwardIterator = library.createForwardIterator();
    while (forwardIterator->hasNext()) {
        std::cout << "   - " << forwardIterator->next() << std::endl;
    }
    std::cout << std::endl;
    
    std::cout << "2. 使用自定义反向迭代器遍历：\n";
    auto reverseIterator = library.createReverseIterator();
    while (reverseIterator->hasNext()) {
        std::cout << "   - " << reverseIterator->next() << std::endl;
    }
    std::cout << std::endl;
    
    std::cout << "3. 使用C++20范围for循环正向遍历：\n";
    for (const auto& book : library) {
        std::cout << "   - " << book << std::endl;
    }
    std::cout << std::endl;
    
    std::cout << "4. 使用C++20范围for循环反向遍历：\n";
    for (const auto& book : std::ranges::reverse_view(library)) {
        std::cout << "   - " << book << std::endl;
    }
    std::cout << std::endl;
    
    // 移除一本书
    std::cout << "5. 移除《C++ Primer》后遍历：\n";
    library.removeBook("《C++ Primer》");
    for (const auto& book : library) {
        std::cout << "   - " << book << std::endl;
    }
    std::cout << std::endl;
    
    // 使用C++20的范围适配器
    std::cout << "6. 使用C++20范围适配器过滤包含'设计'的书籍：\n";
    auto filteredBooks = library | std::views::filter([](const std::string& book) {
        return book.find("设计") != std::string::npos;
    });
    
    for (const auto& book : filteredBooks) {
        std::cout << "   - " << book << std::endl;
    }
    
    std::cout << "\n=== 演示结束 ===" << std::endl;
    
    return 0;
}

// 设置控制台为UTF-8编码
void setupConsole() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
}
