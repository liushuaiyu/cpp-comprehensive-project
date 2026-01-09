#include <iostream>
#include <string>

// 声明各演示函数
void containersDemo();
void algorithmsDemo();
void utilityDemo();

// 主演示程序 - C++20标准
int main() {
    std::cout << "========================================================" << std::endl;
    std::cout << "            C++20 标准库综合演示程序" << std::endl;
    std::cout << "========================================================" << std::endl;
    
    // 显示菜单
    int choice;
    do {
        std::cout << "\n请选择要演示的标准库模块：" << std::endl;
        std::cout << "1. 容器库 (Containers)" << std::endl;
        std::cout << "2. 算法库 (Algorithms)" << std::endl;
        std::cout << "3. 实用工具库 (Utilities)" << std::endl;
        std::cout << "0. 退出程序" << std::endl;
        std::cout << "\n输入你的选择: ";
        std::cin >> choice;
        
        // 处理用户选择
        switch (choice) {
            case 1:
                containersDemo();
                break;
            case 2:
                algorithmsDemo();
                break;
            case 3:
                utilityDemo();
                break;
            case 0:
                std::cout << "\n感谢使用 C++20 标准库演示程序！" << std::endl;
                break;
            default:
                std::cout << "\n无效的选择，请重新输入！" << std::endl;
                break;
        }
        
        if (choice != 0) {
            std::cout << "\n按 Enter 键继续..." << std::endl;
            std::cin.ignore();
            std::cin.get();
        }
        
    } while (choice != 0);
    
    return 0;
}