/*
 * 桥接模式（Bridge Pattern）
 * 
 * 定义：
 * 桥接模式是一种结构型设计模式，它将抽象部分与实现部分分离，使它们都可以独立地变化。
 * 桥接模式通过组合关系代替继承关系，避免了继承带来的类爆炸问题。
 * 
 * 核心角色：
 * 1. 抽象化（Abstraction）：定义抽象类的接口，维护一个指向实现化对象的引用
 * 2. 扩展抽象化（RefinedAbstraction）：抽象化的子类，扩展抽象化接口
 * 3. 实现化（Implementor）：定义实现类的接口，与抽象化接口对应但不依赖
 * 4. 具体实现化（ConcreteImplementor）：实现化的子类，具体实现实现化接口
 * 
 * 优点：
 * - 分离抽象与实现：使抽象和实现可以独立变化
 * - 减少子类数量：避免了继承带来的类爆炸问题
 * - 提高扩展性：可以独立扩展抽象部分和实现部分
 * - 符合开闭原则：新增抽象或实现无需修改现有代码
 * - 符合单一职责原则：抽象和实现各自关注自己的职责
 * 
 * 应用场景：
 * - 当一个类存在两个独立变化的维度，且这两个维度都需要扩展时
 * - 当需要避免使用继承导致的类爆炸问题时
 * - 当需要在运行时切换实现时
 * - 当一个系统需要跨越多个平台时
 * 
 * C++20 特性应用：
 * - 智能指针：使用 std::unique_ptr 管理对象生命周期
 * - 移动语义：提高性能
 * - 现代 C++ 语法：使用 override、default 等关键字
 * - 接口设计：使用纯虚函数定义抽象接口
 */

#include <iostream>
#include <memory>
#include <string>
#include <windows.h>

// 设置控制台输出为UTF-8编码
void setupConsole() {
    SetConsoleOutputCP(CP_UTF8);
}

// 实现化：媒体格式接口
class MediaFormat {
public:
    virtual ~MediaFormat() = default;
    
    // 播放媒体文件的方法
    virtual void play(const std::string& fileName) = 0;
    
    // 获取媒体格式名称
    virtual std::string getFormatName() const = 0;
};

// 具体实现化：MP3格式
class MP3Format : public MediaFormat {
public:
    void play(const std::string& fileName) override {
        std::cout << "使用MP3解码器播放：" << fileName << std::endl;
    }
    
    std::string getFormatName() const override {
        return "MP3";
    }
};

// 具体实现化：MP4格式
class MP4Format : public MediaFormat {
public:
    void play(const std::string& fileName) override {
        std::cout << "使用MP4解码器播放：" << fileName << std::endl;
    }
    
    std::string getFormatName() const override {
        return "MP4";
    }
};

// 具体实现化：VLC格式
class VLCFormat : public MediaFormat {
public:
    void play(const std::string& fileName) override {
        std::cout << "使用VLC解码器播放：" << fileName << std::endl;
    }
    
    std::string getFormatName() const override {
        return "VLC";
    }
};

// 抽象化：媒体播放器接口
class MediaPlayer {
public:
    virtual ~MediaPlayer() = default;
    
    // 构造函数：注入媒体格式实现
    explicit MediaPlayer(std::unique_ptr<MediaFormat> format)
        : mediaFormat(std::move(format)) {}
    
    // 播放媒体文件
    virtual void playFile(const std::string& fileName) = 0;
    
    // 切换媒体格式
    void setMediaFormat(std::unique_ptr<MediaFormat> format) {
        mediaFormat = std::move(format);
        std::cout << "切换到" << mediaFormat->getFormatName() << "格式" << std::endl;
    }
    
protected:
    std::unique_ptr<MediaFormat> mediaFormat; // 桥接：维护实现化对象的引用
};

// 扩展抽象化：基础媒体播放器
class BasicPlayer : public MediaPlayer {
public:
    explicit BasicPlayer(std::unique_ptr<MediaFormat> format)
        : MediaPlayer(std::move(format)) {}
    
    void playFile(const std::string& fileName) override {
        std::cout << "[基础播放器] ";
        mediaFormat->play(fileName);
    }
};

// 扩展抽象化：高级媒体播放器
class AdvancedPlayer : public MediaPlayer {
public:
    explicit AdvancedPlayer(std::unique_ptr<MediaFormat> format)
        : MediaPlayer(std::move(format)) {}
    
    void playFile(const std::string& fileName) override {
        std::cout << "[高级播放器] ";
        std::cout << "正在加载高级功能... ";
        mediaFormat->play(fileName);
        std::cout << "[高级播放器] 正在应用音效增强... " << std::endl;
    }
    
    // 高级播放器特有功能：设置均衡器
    void setEqualizer(const std::string& preset) {
        std::cout << "[高级播放器] 设置均衡器预设：" << preset << std::endl;
    }
    
    // 高级播放器特有功能：设置播放速度
    void setPlaybackSpeed(double speed) {
        std::cout << "[高级播放器] 设置播放速度：" << speed << "x" << std::endl;
    }
};

// 客户端代码
int main() {
    // 设置控制台输出为UTF-8编码
    setupConsole();
    
    std::cout << "=== 桥接模式演示（C++20）===" << std::endl;
    
    // 创建基础播放器，初始使用MP3格式
    std::cout << "\n--- 创建基础播放器（MP3格式）---" << std::endl;
    auto basicPlayer = std::make_unique<BasicPlayer>(std::make_unique<MP3Format>());
    basicPlayer->playFile("song.mp3");
    
    // 切换基础播放器到MP4格式
    std::cout << "\n--- 切换基础播放器到MP4格式 ---" << std::endl;
    basicPlayer->setMediaFormat(std::make_unique<MP4Format>());
    basicPlayer->playFile("video.mp4");
    
    // 创建高级播放器，初始使用VLC格式
    std::cout << "\n--- 创建高级播放器（VLC格式）---" << std::endl;
    auto advancedPlayer = std::make_unique<AdvancedPlayer>(std::make_unique<VLCFormat>());
    advancedPlayer->playFile("movie.vlc");
    
    // 使用高级播放器的特有功能
    std::cout << "\n--- 使用高级播放器特有功能 ---" << std::endl;
    advancedPlayer->setEqualizer("摇滚");
    advancedPlayer->setPlaybackSpeed(1.5);
    advancedPlayer->playFile("live_concert.vlc");
    
    // 切换高级播放器到MP3格式
    std::cout << "\n--- 切换高级播放器到MP3格式 ---" << std::endl;
    advancedPlayer->setMediaFormat(std::make_unique<MP3Format>());
    advancedPlayer->playFile("classical.mp3");
    
    // 演示两个维度的独立变化
    std::cout << "\n--- 演示桥接模式的灵活性 ---" << std::endl;
    std::cout << "抽象维度：基础播放器 -> 高级播放器" << std::endl;
    std::cout << "实现维度：MP3 -> MP4 -> VLC" << std::endl;
    std::cout << "两个维度可以独立扩展，无需修改现有代码" << std::endl;
    
    std::cout << "\n=== 演示完成 ===" << std::endl;
    
    return 0;
}