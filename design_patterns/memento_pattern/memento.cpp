#include <iostream>
#include <vector>
#include <string>
#include <memory>
#include <string_view>

// Windows 环境下设置控制台为UTF-8编码
#ifdef _WIN32
#include <windows.h>
void setupConsole() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
}
#else
void setupConsole() {}
#endif

/**
 * @brief 备忘录模式（Memento Pattern）
 * 
 * 备忘录模式是一种行为设计模式，它允许在不暴露对象实现细节的情况下保存和恢复对象的内部状态。
 * 该模式通过将状态的保存和恢复封装起来，实现了对象状态的历史记录和撤销功能。
 * 
 * 主要角色：
 * 1. Originator（发起人）：创建一个备忘录，用于记录当前对象的状态，也可以使用备忘录恢复状态。
 * 2. Memento（备忘录）：存储发起人对象的内部状态，防止发起人以外的对象访问备忘录。
 * 3. Caretaker（管理者）：负责保存备忘录，但不能对备忘录的内容进行操作或检查。
 * 
 * 优点：
 * - 实现了对象状态的历史记录，支持撤销操作。
 * - 封装了对象状态的保存和恢复细节，符合封装原则。
 * - 允许发起人对象在不暴露其实现细节的情况下恢复状态。
 * 
 * 缺点：
 * - 如果对象状态很大，备忘录可能会占用较多内存。
 * - 如果频繁保存状态，可能会影响系统性能。
 * 
 * 适用场景：
 * - 需要实现撤销/重做功能的应用程序，如文本编辑器、图形编辑器等。
 * - 需要保存对象状态历史，以便在必要时恢复到之前状态的场景。
 * - 希望封装对象状态的保存和恢复细节，避免破坏对象封装性的情况。
 */

/**
 * @brief 备忘录类（Memento）
 * 存储文本编辑器的内部状态
 */
class EditorMemento {
private:
    // 只有Originator可以访问备忘录的内部状态
    friend class TextEditor;
    
    std::string content_;    // 文本内容
    size_t cursorPosition_;  // 光标位置
    
    /**
     * @brief 构造函数（私有）
     * @param content 文本内容
     * @param cursorPosition 光标位置
     */
    EditorMemento(std::string content, size_t cursorPosition)
        : content_(std::move(content)), cursorPosition_(cursorPosition) {}

public:
    /**
     * @brief 禁止复制构造函数
     */
    EditorMemento(const EditorMemento&) = delete;
    
    /**
     * @brief 禁止赋值运算符
     */
    EditorMemento& operator=(const EditorMemento&) = delete;
    
    /**
     * @brief 允许移动构造函数
     */
    EditorMemento(EditorMemento&&) noexcept = default;
    
    /**
     * @brief 允许移动赋值运算符
     */
    EditorMemento& operator=(EditorMemento&&) noexcept = default;
    
    /**
     * @brief 虚析构函数
     */
    ~EditorMemento() = default;
};

/**
 * @brief 发起人类（Originator）
 * 文本编辑器，创建备忘录并使用备忘录恢复状态
 */
class TextEditor {
private:
    std::string content_;    // 文本内容
    size_t cursorPosition_;  // 光标位置

public:
    /**
     * @brief 构造函数
     */
    TextEditor() : content_(), cursorPosition_(0) {}
    
    /**
     * @brief 插入文本
     * @param text 要插入的文本
     */
    void insertText(std::string_view text) {
        content_.insert(cursorPosition_, text);
        cursorPosition_ += text.size();
    }
    
    /**
     * @brief 删除文本
     * @param length 要删除的字符数
     */
    void deleteText(size_t length) {
        if (length > 0 && cursorPosition_ > 0) {
            size_t deleteStart = (length > cursorPosition_) ? 0 : cursorPosition_ - length;
            content_.erase(deleteStart, length);
            cursorPosition_ = deleteStart;
        }
    }
    
    /**
     * @brief 设置光标位置
     * @param position 新的光标位置
     */
    void setCursorPosition(size_t position) {
        if (position <= content_.size()) {
            cursorPosition_ = position;
        }
    }
    
    /**
     * @brief 创建备忘录
     * @return 包含当前状态的备忘录
     */
    std::unique_ptr<EditorMemento> createMemento() const {
        // 由于EditorMemento的构造函数是私有的，且std::make_unique无法访问
        // 所以需要手动创建unique_ptr
        return std::unique_ptr<EditorMemento>(new EditorMemento(content_, cursorPosition_));
    }
    
    /**
     * @brief 从备忘录恢复状态
     * @param memento 要恢复的备忘录
     */
    void restoreFromMemento(const EditorMemento& memento) {
        content_ = memento.content_;
        cursorPosition_ = memento.cursorPosition_;
    }
    
    /**
     * @brief 获取文本内容
     * @return 文本内容
     */
    [[nodiscard]] const std::string& getContent() const noexcept {
        return content_;
    }
    
    /**
     * @brief 获取光标位置
     * @return 光标位置
     */
    [[nodiscard]] size_t getCursorPosition() const noexcept {
        return cursorPosition_;
    }
    
    /**
     * @brief 显示编辑器状态
     */
    void display() const {
        std::cout << "当前文本内容: " << content_ << std::endl;
        std::cout << "光标位置: " << cursorPosition_ << std::endl;
        std::cout << "----------------------------------------" << std::endl;
    }
};

/**
 * @brief 管理者类（Caretaker）
 * 负责保存和管理备忘录
 */
class HistoryManager {
private:
    std::vector<std::unique_ptr<EditorMemento>> history_;  // 备忘录历史记录
    size_t currentIndex_;  // 当前位置索引

public:
    /**
     * @brief 构造函数
     */
    HistoryManager() : currentIndex_(-1) {}
    
    /**
     * @brief 保存状态
     * @param memento 要保存的备忘录
     */
    void saveState(std::unique_ptr<EditorMemento> memento) {
        // 清除当前位置之后的历史记录（如果存在）
        if (currentIndex_ < history_.size() - 1) {
            history_.erase(history_.begin() + currentIndex_ + 1, history_.end());
        }
        
        // 添加新的备忘录
        history_.push_back(std::move(memento));
        currentIndex_ = history_.size() - 1;
    }
    
    /**
     * @brief 撤销操作
     * @return 前一个状态的备忘录，如果没有则返回nullptr
     */
    const EditorMemento* undo() {
        if (currentIndex_ > 0) {
            --currentIndex_;
            return history_[currentIndex_].get();
        }
        return nullptr;
    }
    
    /**
     * @brief 重做操作
     * @return 后一个状态的备忘录，如果没有则返回nullptr
     */
    const EditorMemento* redo() {
        if (currentIndex_ < history_.size() - 1) {
            ++currentIndex_;
            return history_[currentIndex_].get();
        }
        return nullptr;
    }
    
    /**
     * @brief 获取当前历史记录大小
     * @return 历史记录大小
     */
    [[nodiscard]] size_t getHistorySize() const noexcept {
        return history_.size();
    }
    
    /**
     * @brief 获取当前位置
     * @return 当前位置索引
     */
    [[nodiscard]] size_t getCurrentIndex() const noexcept {
        return currentIndex_;
    }
};

/**
 * @brief 主函数
 * 演示备忘录模式的使用
 */
int main() {
    // 设置控制台为UTF-8编码
    setupConsole();

    std::cout << "备忘录模式演示 - 文本编辑器撤销功能\n";
    std::cout << "========================================\n\n";

    // 创建文本编辑器和历史记录管理器
    TextEditor editor;
    HistoryManager historyManager;

    // 保存初始状态
    historyManager.saveState(editor.createMemento());
    editor.display();

    // 插入文本
    editor.insertText("Hello");
    historyManager.saveState(editor.createMemento());
    editor.display();

    // 继续插入文本
    editor.insertText(", World!");
    historyManager.saveState(editor.createMemento());
    editor.display();

    // 删除一些文本
    editor.setCursorPosition(5);
    editor.deleteText(2);  // 删除逗号和空格
    historyManager.saveState(editor.createMemento());
    editor.display();

    // 插入新文本
    editor.insertText(" ");  // 插入空格
    historyManager.saveState(editor.createMemento());
    editor.display();

    // 开始撤销操作
    std::cout << "=== 开始撤销操作 ===\n";
    
    const EditorMemento* memento = historyManager.undo();
    if (memento) {
        editor.restoreFromMemento(*memento);
        std::cout << "撤销一次:\n";
        editor.display();
    }

    memento = historyManager.undo();
    if (memento) {
        editor.restoreFromMemento(*memento);
        std::cout << "再次撤销:\n";
        editor.display();
    }

    // 开始重做操作
    std::cout << "=== 开始重做操作 ===\n";
    
    memento = historyManager.redo();
    if (memento) {
        editor.restoreFromMemento(*memento);
        std::cout << "重做一次:\n";
        editor.display();
    }

    // 继续编辑
    std::cout << "=== 继续编辑 ===\n";
    editor.insertText(" beautiful");
    historyManager.saveState(editor.createMemento());
    editor.display();

    std::cout << "备忘录模式演示结束\n";
    return 0;
}