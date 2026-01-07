/*
 * 外观模式（Facade Pattern）
 * 
 * 定义：
 * 外观模式是一种结构型设计模式，它提供了一个统一的接口，用来访问子系统中的一群接口。
 * 外观定义了一个高层接口，让子系统更容易使用。
 * 
 * 核心角色：
 * 1. 外观（Facade）：提供一个统一的接口，用来访问子系统中的一群接口
 * 2. 子系统类（Subsystem Classes）：实现子系统的功能，处理外观对象指派的任务
 * 3. 客户端（Client）：通过外观接口与子系统进行交互，而不是直接与子系统交互
 * 
 * 优点：
 * - 简化了客户端的使用：客户端不需要了解复杂的子系统结构，只需与外观交互
 * - 降低了客户端与子系统的耦合度：客户端与子系统之间的依赖关系被减少
 * - 提高了系统的灵活性：子系统内部的变化不会影响客户端
 * - 遵循迪米特法则：客户端只与外观类有依赖关系，不需要与子系统的其他类耦合
 * 
 * 缺点：
 * - 外观模式可能会导致系统设计不够灵活，因为外观类限制了客户端对子系统的访问
 * - 如果需要频繁地访问子系统的特定功能，外观模式可能会导致效率降低
 * - 外观类可能会变得非常复杂，因为它需要处理多个子系统的接口
 * 
 * 应用场景：
 * - 当需要为一个复杂的子系统提供一个简单的接口时
 * - 当客户端与多个子系统之间存在很大的依赖关系时
 * - 当需要构建一个层次化的系统时，使用外观模式定义系统中每一层的入口点
 * 
 * 典型例子：
 * - 家庭影院系统：通过一个遥控器（外观）控制DVD播放器、放大器、音响、投影仪等
 * - 操作系统的API：如Windows API，提供了一个统一的接口来访问底层的硬件资源
 * - 编译器：通过一个编译器命令（外观）处理词法分析、语法分析、代码生成等多个步骤
 * - 企业服务总线（ESB）：为企业应用提供统一的服务接口
 * 
 * C++20 特性应用：
 * - 智能指针：使用 std::unique_ptr 或 std::shared_ptr 管理对象生命周期
 * - 移动语义：提高性能
 * - 现代 C++ 语法：使用 override、default 等关键字
 * - UTF-8 控制台配置：解决中文输出乱码问题
 */

#include <iostream>
#include <memory>
#include <string>
#include <windows.h>

// 设置控制台输出为UTF-8编码
void setupConsole() {
    SetConsoleOutputCP(CP_UTF8);
}

// 子系统类：DVD播放器
class DVDPlayer {
public:
    void on() {
        std::cout << "DVD播放器已打开" << std::endl;
    }
    
    void off() {
        std::cout << "DVD播放器已关闭" << std::endl;
    }
    
    void play(const std::string& movie) {
        std::cout << "正在播放电影：《" << movie << "》" << std::endl;
    }
    
    void stop() {
        std::cout << "DVD播放已停止" << std::endl;
    }
    
    void eject() {
        std::cout << "DVD已弹出" << std::endl;
    }
};

// 子系统类：放大器
class Amplifier {
public:
    void on() {
        std::cout << "放大器已打开" << std::endl;
    }
    
    void off() {
        std::cout << "放大器已关闭" << std::endl;
    }
    
    void setVolume(int volume) {
        std::cout << "放大器音量已设置为：" << volume << std::endl;
    }
    
    void setSurroundSound() {
        std::cout << "放大器已设置为环绕声模式" << std::endl;
    }
};

// 子系统类：音响
class Speakers {
public:
    void on() {
        std::cout << "音响已打开" << std::endl;
    }
    
    void off() {
        std::cout << "音响已关闭" << std::endl;
    }
};

// 子系统类：投影仪
class Projector {
public:
    void on() {
        std::cout << "投影仪已打开" << std::endl;
    }
    
    void off() {
        std::cout << "投影仪已关闭" << std::endl;
    }
    
    void setWideScreenMode() {
        std::cout << "投影仪已设置为宽屏模式" << std::endl;
    }
    
    void setBrightness(int brightness) {
        std::cout << "投影仪亮度已设置为：" << brightness << std::endl;
    }
};

// 子系统类：灯光
class Lights {
public:
    void dim(int level) {
        std::cout << "灯光已调暗至：" << level << "%" << std::endl;
    }
    
    void on() {
        std::cout << "灯光已打开" << std::endl;
    }
};

// 外观类：家庭影院外观
class HomeTheaterFacade {
private:
    DVDPlayer dvdPlayer;
    Amplifier amplifier;
    Speakers speakers;
    Projector projector;
    Lights lights;
    
public:
    // 观看电影的统一接口
    void watchMovie(const std::string& movie) {
        std::cout << "\n--- 准备观看电影 ---" << std::endl;
        lights.dim(10);          // 调暗灯光
        projector.on();          // 打开投影仪
        projector.setWideScreenMode(); // 设置宽屏模式
        projector.setBrightness(80);   // 设置亮度
        amplifier.on();          // 打开放大器
        amplifier.setSurroundSound();  // 设置环绕声
        amplifier.setVolume(7);  // 设置音量
        speakers.on();           // 打开音响
        dvdPlayer.on();          // 打开DVD播放器
        dvdPlayer.play(movie);   // 播放电影
        std::cout << "--- 电影正在播放 ---" << std::endl;
    }
    
    // 结束电影的统一接口
    void endMovie() {
        std::cout << "\n--- 结束观看电影 ---" << std::endl;
        lights.on();             // 打开灯光
        dvdPlayer.stop();        // 停止DVD播放
        dvdPlayer.eject();       // 弹出DVD
        dvdPlayer.off();         // 关闭DVD播放器
        speakers.off();          // 关闭音响
        amplifier.off();         // 关闭放大器
        projector.off();         // 关闭投影仪
        std::cout << "--- 所有设备已关闭 ---" << std::endl;
    }
    
    // 听音乐的统一接口
    void listenToMusic(const std::string& music) {
        std::cout << "\n--- 准备听音乐 ---" << std::endl;
        amplifier.on();          // 打开放大器
        amplifier.setVolume(5);  // 设置音量
        speakers.on();           // 打开音响
        dvdPlayer.on();          // 打开DVD播放器
        dvdPlayer.play(music);   // 播放音乐
        std::cout << "--- 音乐正在播放 ---" << std::endl;
    }
    
    // 停止听音乐的统一接口
    void endMusic() {
        std::cout << "\n--- 结束听音乐 ---" << std::endl;
        dvdPlayer.stop();        // 停止播放
        dvdPlayer.off();         // 关闭DVD播放器
        speakers.off();          // 关闭音响
        amplifier.off();         // 关闭放大器
        std::cout << "--- 所有设备已关闭 ---" << std::endl;
    }
};

// 客户端代码
int main() {
    // 设置控制台输出为UTF-8编码
    setupConsole();
    
    std::cout << "=== 外观模式演示（C++20）===\n" << std::endl;
    
    // 创建家庭影院外观
    HomeTheaterFacade homeTheater;
    
    // 使用外观接口观看电影
    homeTheater.watchMovie("星际穿越");
    
    // 模拟观看电影一段时间后结束
    std::cout << "\n（电影播放中... 按任意键继续）" << std::endl;
    std::cin.get();
    
    // 结束电影
    homeTheater.endMovie();
    
    // 使用外观接口听音乐
    homeTheater.listenToMusic("经典钢琴曲");
    
    // 模拟听音乐一段时间后结束
    std::cout << "\n（音乐播放中... 按任意键继续）" << std::endl;
    std::cin.get();
    
    // 结束音乐
    homeTheater.endMusic();
    
    std::cout << "\n=== 演示完成 ===" << std::endl;
    
    return 0;
}