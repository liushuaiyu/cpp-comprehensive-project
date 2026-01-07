/*
 * 适配器模式（Adapter Pattern）
 * 
 * 定义：
 * 适配器模式是一种结构型设计模式，它允许将一个类的接口转换为客户端期望的另一个接口。
 * 适配器模式使得原本由于接口不兼容而不能一起工作的类可以一起工作。
 * 
 * 核心角色：
 * 1. 目标接口（Target）：客户端期望的接口
 * 2. 适配者（Adaptee）：已存在的、需要适配的类
 * 3. 适配器（Adapter）：将适配者接口转换为目标接口的类
 * 
 * 两种实现方式：
 * - 类适配器：使用多重继承
 * - 对象适配器：使用组合（更常用，避免多重继承问题）
 * 
 * 优点：
 * - 提高代码复用性：重用已存在的适配者类
 * - 解耦客户端与适配者：客户端只依赖目标接口
 * - 扩展性好：新增适配器无需修改现有代码
 * - 灵活性高：可以在运行时选择不同的适配者
 * 
 * 应用场景：
 * - 当需要使用一个已存在的类，但它的接口不符合需求时
 * - 当需要创建一个可复用的类，用于与不相关或不可预见的类协作时
 * - 当需要使用一些已存在的子类，但不可能对每一个都进行子类化以匹配它们的接口时
 * 
 * C++20 特性应用：
 * - 智能指针：使用 std::unique_ptr 管理对象生命周期
 * - 移动语义：提高性能
 * - 现代 C++ 语法：使用 override、default 等关键字
 * - 接口设计：使用纯虚函数定义目标接口
 */

#include <iostream>
#include <memory>
#include <string>
#include <windows.h>

// 设置控制台输出为UTF-8编码
void setupConsole() {
    SetConsoleOutputCP(CP_UTF8);
}

// 目标接口：媒体播放器
class MediaPlayer {
public:
    virtual ~MediaPlayer() = default;
    
    // 播放媒体文件的方法
    virtual void play(const std::string& mediaType, const std::string& fileName) = 0;
};

// 适配者：高级媒体播放器
class AdvancedMediaPlayer {
public:
    virtual ~AdvancedMediaPlayer() = default;
    
    // 播放MP4文件
    virtual void playMP4(const std::string& fileName) = 0;
    
    // 播放VLC文件
    virtual void playVLC(const std::string& fileName) = 0;
};

// 具体适配者1：MP4播放器
class Mp4Player : public AdvancedMediaPlayer {
public:
    void playMP4(const std::string& fileName) override {
        std::cout << "播放MP4文件：" << fileName << std::endl;
    }
    
    void playVLC(const std::string& fileName) override {
        // MP4播放器不支持VLC格式
        std::cout << "MP4播放器不支持VLC格式" << std::endl;
    }
};

// 具体适配者2：VLC播放器
class VlcPlayer : public AdvancedMediaPlayer {
public:
    void playMP4(const std::string& fileName) override {
        // VLC播放器不支持MP4格式
        std::cout << "VLC播放器不支持MP4格式" << std::endl;
    }
    
    void playVLC(const std::string& fileName) override {
        std::cout << "播放VLC文件：" << fileName << std::endl;
    }
};

// 适配器：媒体适配器（对象适配器）
class MediaAdapter : public MediaPlayer {
public:
    MediaAdapter(const std::string& mediaType) {
        // 根据媒体类型创建相应的高级媒体播放器
        if (mediaType == "mp4") {
            advancedPlayer = std::make_unique<Mp4Player>();
        } else if (mediaType == "vlc") {
            advancedPlayer = std::make_unique<VlcPlayer>();
        }
    }
    
    void play(const std::string& mediaType, const std::string& fileName) override {
        if (mediaType == "mp4") {
            advancedPlayer->playMP4(fileName);
        } else if (mediaType == "vlc") {
            advancedPlayer->playVLC(fileName);
        } else {
            std::cout << "不支持的媒体类型：" << mediaType << std::endl;
        }
    }
    
private:
    std::unique_ptr<AdvancedMediaPlayer> advancedPlayer; // 使用组合方式
};

// 具体目标：音频播放器（同时实现了MediaPlayer接口）
class AudioPlayer : public MediaPlayer {
public:
    void play(const std::string& mediaType, const std::string& fileName) override {
        // 内置支持MP3格式
        if (mediaType == "mp3") {
            std::cout << "播放MP3文件：" << fileName << std::endl;
        }
        // 使用适配器支持MP4和VLC格式
        else if (mediaType == "mp4" || mediaType == "vlc") {
            adapter = std::make_unique<MediaAdapter>(mediaType);
            adapter->play(mediaType, fileName);
        }
        // 不支持的格式
        else {
            std::cout << "不支持的媒体类型：" << mediaType << std::endl;
        }
    }
    
private:
    std::unique_ptr<MediaAdapter> adapter; // 使用适配器
};

// 客户端代码
int main() {
    // 设置控制台输出为UTF-8编码
    setupConsole();
    
    std::cout << "=== 适配器模式演示（C++20）===" << std::endl;
    
    // 创建音频播放器
    auto audioPlayer = std::make_unique<AudioPlayer>();
    
    // 播放不同格式的媒体文件
    std::cout << "\n--- 播放媒体文件 ---" << std::endl;
    audioPlayer->play("mp3", "beyond_the_horizon.mp3");
    audioPlayer->play("mp4", "alone.mp4");
    audioPlayer->play("vlc", "far_far_away.vlc");
    audioPlayer->play("avi", "mind_me.avi");
    
    std::cout << "\n=== 演示完成 ===" << std::endl;
    
    return 0;
}