#include <iostream>
#include <vector>
#include <string>
#include <cctype>

class ControlStructuresDemo {
private:
    int score;
    std::vector<int> numbers;
    std::string grade;

public:
    ControlStructuresDemo() : score(0) {
        // 初始化测试数据
        numbers = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15};
    }

    // ==================== 条件语句演示 ====================
    
    void demonstrateIfElse() {
        std::cout << "\n=== 条件语句演示 (if-else) ===" << std::endl;
        
        // 简单的if语句
        int age = 25;
        std::cout << "年龄: " << age << std::endl;
        
        if (age >= 18) {
            std::cout << "成年人" << std::endl;
        } else {
            std::cout << "未成年人" << std::endl;
        }

        // if-else if-else链
        score = 85;
        std::cout << "\n成绩: " << score << std::endl;
        
        if (score >= 90) {
            grade = "A";
            std::cout << "等级: A (优秀)" << std::endl;
        } else if (score >= 80) {
            grade = "B";
            std::cout << "等级: B (良好)" << std::endl;
        } else if (score >= 70) {
            grade = "C";
            std::cout << "等级: C (中等)" << std::endl;
        } else if (score >= 60) {
            grade = "D";
            std::cout << "等级: D (及格)" << std::endl;
        } else {
            grade = "F";
            std::cout << "等级: F (不及格)" << std::endl;
        }

        // 嵌套if语句
        if (score >= 60) {
            if (score >= 90) {
                std::cout << "恭喜！您获得了优秀成绩！" << std::endl;
            } else if (score >= 80) {
                std::cout << "成绩不错，继续保持！" << std::endl;
            } else {
                std::cout << "及格了，但还有提升空间。" << std::endl;
            }
        } else {
            std::cout << "需要更加努力学习了。" << std::endl;
        }
    }

    void demonstrateSwitchCase() {
        std::cout << "\n=== Switch-Case语句演示 ===" << std::endl;
        
        // 根据等级输出描述
        std::cout << "等级 " << grade << " 的描述: ";
        
        switch (grade[0]) {  // 取第一个字符
            case 'A':
                std::cout << "优秀 - 表现卓越" << std::endl;
                break;
            case 'B':
                std::cout << "良好 - 表现良好" << std::endl;
                break;
            case 'C':
                std::cout << "中等 - 表现一般" << std::endl;
                break;
            case 'D':
                std::cout << "及格 - 刚刚通过" << std::endl;
                break;
            case 'F':
                std::cout << "不及格 - 需要重修" << std::endl;
                break;
            default:
                std::cout << "未知等级" << std::endl;
        }

        // 数字转换为星期
        int dayNumber = 3;
        std::cout << "\n星期 " << dayNumber << ": ";
        
        switch (dayNumber) {
            case 1:
                std::cout << "星期一" << std::endl;
                break;
            case 2:
                std::cout << "星期二" << std::endl;
                break;
            case 3:
                std::cout << "星期三" << std::endl;
                break;
            case 4:
                std::cout << "星期四" << std::endl;
                break;
            case 5:
                std::cout << "星期五" << std::endl;
                break;
            case 6:
                std::cout << "星期六" << std::endl;
                break;
            case 7:
                std::cout << "星期日" << std::endl;
                break;
            default:
                std::cout << "无效的星期数" << std::endl;
        }

        // 多个case共享相同代码
        char gradeChar = 'B';
        std::cout << "\n成绩等级验证: ";
        
        switch (gradeChar) {
            case 'A':
            case 'B':
            case 'C':
                std::cout << "通过考试" << std::endl;
                break;
            case 'D':
                std::cout << "勉强通过" << std::endl;
                break;
            case 'F':
                std::cout << "考试失败" << std::endl;
                break;
            default:
                std::cout << "无效成绩" << std::endl;
        }
    }

    void demonstrateTernaryOperator() {
        std::cout << "\n=== 条件运算符演示 ===" << std::endl;
        
        int x = 10, y = 20;
        int max, min;
        
        // 使用条件运算符求最大值和最小值
        max = (x > y) ? x : y;
        min = (x < y) ? x : y;
        
        std::cout << "x = " << x << ", y = " << y << std::endl;
        std::cout << "最大值: " << max << std::endl;
        std::cout << "最小值: " << min << std::endl;
        
        // 嵌套条件运算符
        int num = 15;
        std::string result = (num > 0) ? 
                            ((num % 2 == 0) ? "正偶数" : "正奇数") : 
                            ((num == 0) ? "零" : "负数");
        
        std::cout << num << " 是: " << result << std::endl;
        
        // 在函数参数中使用条件运算符
        std::cout << "比较结果: " << 
                 ((x > y) ? "x大于y" : (x < y) ? "x小于y" : "x等于y") << std::endl;
    }

    // ==================== 循环语句演示 ====================
    
    void demonstrateForLoop() {
        std::cout << "\n=== For循环演示 ===" << std::endl;
        
        // 基本的for循环
        std::cout << "输出1到10: ";
        for (int i = 1; i <= 10; i++) {
            std::cout << i << " ";
        }
        std::cout << std::endl;
        
        // 反向for循环
        std::cout << "输出10到1: ";
        for (int i = 10; i >= 1; i--) {
            std::cout << i << " ";
        }
        std::cout << std::endl;
        
        // 计算1到100的和
        int sum = 0;
        for (int i = 1; i <= 100; i++) {
            sum += i;
        }
        std::cout << "1到100的和: " << sum << std::endl;
        
        // 嵌套for循环 - 打印乘法表
        std::cout << "\n乘法表 (1-5):" << std::endl;
        for (int i = 1; i <= 5; i++) {
            for (int j = 1; j <= 5; j++) {
                std::cout << i << "×" << j << "=" << (i*j) << "\t";
            }
            std::cout << std::endl;
        }
        
        // 使用逗号操作符的for循环
        std::cout << "\n同时计算最大值和最小值: ";
        int maxVal = numbers[0], minVal = numbers[0];
        for (int i = 1; i < numbers.size(); i++) {
            maxVal = (numbers[i] > maxVal) ? numbers[i] : maxVal;
            minVal = (numbers[i] < minVal) ? numbers[i] : minVal;
        }
        std::cout << "最大值: " << maxVal << ", 最小值: " << minVal << std::endl;
    }

    void demonstrateWhileLoop() {
        std::cout << "\n=== While循环演示 ===" << std::endl;
        
        // 计算数字的位数
        int num = 12345;
        int temp = num;
        int digitCount = 0;
        
        std::cout << "数字 " << num << " 的位数: ";
        while (temp > 0) {
            temp /= 10;
            digitCount++;
        }
        std::cout << digitCount << std::endl;
        
        // 反转数字
        temp = num;
        int reversed = 0;
        std::cout << "反转前的数字: " << num << std::endl;
        
        while (temp > 0) {
            int digit = temp % 10;
            reversed = reversed * 10 + digit;
            temp /= 10;
        }
        std::cout << "反转后的数字: " << reversed << std::endl;
        
        // 计算阶乘
        int factorial = 1;
        int n = 5;
        temp = n;
        std::cout << n << "! = ";
        while (temp > 0) {
            factorial *= temp;
            temp--;
            if (temp > 0) std::cout << temp << " × ";
            else std::cout << temp;
        }
        std::cout << " = " << factorial << std::endl;
        
        // 计算斐波那契数列前10项
        std::cout << "斐波那契数列前10项: ";
        int a = 0, b = 1;
        int fibCount = 10;
        while (fibCount > 0) {
            std::cout << a << " ";
            int next = a + b;
            a = b;
            b = next;
            fibCount--;
        }
        std::cout << std::endl;
    }

    void demonstrateDoWhileLoop() {
        std::cout << "\n=== Do-While循环演示 ===" << std::endl;
        
        // 用户输入验证 - 至少执行一次
        int userInput;
        std::cout << "请输入一个1-10之间的数字: ";
        
        // 注意：这里只是演示，实际使用时需要处理输入错误
        userInput = 7;  // 模拟用户输入
        std::cout << userInput << std::endl;
        
        do {
            std::cout << "输入的数字是: " << userInput;
            if (userInput >= 1 && userInput <= 10) {
                std::cout << " (有效)" << std::endl;
            } else {
                std::cout << " (无效，需要1-10之间)" << std::endl;
            }
            // userInput = getUserInput();  // 实际获取用户输入
        } while (userInput < 1 || userInput > 10);
        
        // 计算最大公约数 (GCD) 使用欧几里得算法
        int num1 = 48, num2 = 18;
        int gcd = num1 % num2;
        int temp;
        
        std::cout << "\n计算 " << num1 << " 和 " << num2 << " 的最大公约数: ";
        do {
            temp = gcd;
            gcd = num1 % num2;
            num1 = num2;
            num2 = temp;
        } while (gcd != 0);
        
        std::cout << num1 << std::endl;
        
        // 菜单驱动的程序结构（演示固定次数）
        std::cout << "\n简单的菜单系统（演示3次循环）:" << std::endl;
        int menuCount = 0;
        
        do {
            std::cout << "\n--- 菜单 ---" << std::endl;
            std::cout << "1. 显示信息" << std::endl;
            std::cout << "2. 计算总和" << std::endl;
            std::cout << "3. 退出" << std::endl;
            
            int choice = (menuCount % 3) + 1;  // 循环选择1,2,3
            std::cout << "选择: " << choice << std::endl;
            
            switch (choice) {
                case 1:
                    std::cout << "您选择了显示信息" << std::endl;
                    break;
                case 2:
                    std::cout << "计算1到100的和: " << 5050 << std::endl;
                    break;
                case 3:
                    std::cout << "退出程序" << std::endl;
                    break;
                default:
                    std::cout << "无效选择" << std::endl;
            }
            menuCount++;
        } while (menuCount < 6);  // 只演示3轮完整菜单
    }

    void demonstrateRangeBasedFor() {
        std::cout << "\n=== 基于范围的For循环演示 ===" << std::endl;
        
        // 遍历vector
        std::cout << "numbers数组元素: ";
        for (int num : numbers) {
            std::cout << num << " ";
        }
        std::cout << std::endl;
        
        // 使用auto关键字
        std::cout << "使用auto关键字遍历: ";
        for (auto num : numbers) {
            std::cout << num * 2 << " ";
        }
        std::cout << std::endl;
        
        // 字符串遍历
        std::string text = "Hello C++";
        std::cout << "字符串 \"" << text << "\" 的字符: ";
        for (char c : text) {
            std::cout << c << " ";
        }
        std::cout << std::endl;
        
        // 计算数组中偶数的个数
        int evenCount = 0;
        for (int num : numbers) {
            if (num % 2 == 0) {
                evenCount++;
            }
        }
        std::cout << "偶数个数: " << evenCount << std::endl;
        
        // 遍历并修改（需要使用引用）
        std::cout << "平方值: ";
        for (int& num : numbers) {
            num = num * num;
            std::cout << num << " ";
        }
        std::cout << std::endl;
        
        // 恢复原数组
        for (int i = 0; i < numbers.size(); i++) {
            numbers[i] = i + 1;
        }
    }

    // ==================== 跳转语句演示 ====================
    
    void demonstrateBreakStatement() {
        std::cout << "\n=== Break语句演示 ===" << std::endl;
        
        // 在for循环中使用break
        std::cout << "查找第一个大于10的数: ";
        for (int i = 1; i <= 20; i++) {
            if (i > 10) {
                std::cout << "找到: " << i << std::endl;
                break;
            }
        }
        
        // 在while循环中使用break
        int counter = 0;
        std::cout << "使用while循环，计数器: ";
        while (counter < 100) {
            counter++;
            std::cout << counter << " ";
            if (counter >= 5) {
                std::cout << "(提前结束)" << std::endl;
                break;
            }
        }
        
        // 在switch中使用break
        int option = 2;
        std::cout << "选项 " << option << ": ";
        switch (option) {
            case 1:
                std::cout << "执行操作1" << std::endl;
                break;
            case 2:
                std::cout << "执行操作2" << std::endl;
                break;
            case 3:
                std::cout << "执行操作3" << std::endl;
                break;
            default:
                std::cout << "无效选项" << std::endl;
        }
        
        // 嵌套循环中的break（只跳出内层循环）
        std::cout << "\n嵌套循环中的break: ";
        for (int i = 1; i <= 3; i++) {
            for (int j = 1; j <= 3; j++) {
                if (i == 2 && j == 2) {
                    std::cout << "在i=" << i << ", j=" << j << "处跳出内层循环" << std::endl;
                    break;  // 只跳出j循环
                }
                std::cout << "(" << i << "," << j << ") ";
            }
        }
        std::cout << std::endl;
    }

    void demonstrateContinueStatement() {
        std::cout << "\n=== Continue语句演示 ===" << std::endl;
        
        // 跳过偶数，只打印奇数
        std::cout << "1到20之间的奇数: ";
        for (int i = 1; i <= 20; i++) {
            if (i % 2 == 0) {
                continue;  // 跳过偶数
            }
            std::cout << i << " ";
        }
        std::cout << std::endl;
        
        // 跳过特定数字
        std::cout << "1到10之间，跳过5: ";
        for (int i = 1; i <= 10; i++) {
            if (i == 5) {
                continue;  // 跳过5
            }
            std::cout << i << " ";
        }
        std::cout << std::endl;
        
        // 嵌套循环中的continue
        std::cout << "\n嵌套循环中的continue: ";
        for (int i = 1; i <= 3; i++) {
            for (int j = 1; j <= 3; j++) {
                if (i == j) {
                    continue;  // 跳过i==j的情况
                }
                std::cout << "(" << i << "," << j << ") ";
            }
        }
        std::cout << std::endl;
        
        // 跳过空元素（模拟）
        std::vector<std::string> items = {"apple", "", "banana", "", "cherry", "date"};
        std::cout << "非空元素: ";
        for (const auto& item : items) {
            if (item.empty()) {
                continue;  // 跳过空字符串
            }
            std::cout << item << " ";
        }
        std::cout << std::endl;
    }

    void demonstrateGotoStatement() {
        std::cout << "\n=== Goto语句演示 ===" << std::endl;
        
        // 简单的goto使用
        int count = 0;
        std::cout << "使用goto实现循环: ";
        
    start_loop:
        std::cout << count << " ";
        count++;
        if (count < 5) {
            goto start_loop;  // 跳转到标签
        }
        std::cout << std::endl;
        
        // 使用goto进行错误处理
        std::cout << "使用goto进行错误处理: ";
        bool error = false;
        int value = -1;
        
        if (value < 0) {
            std::cout << "检测到负值，跳转到错误处理" << std::endl;
            goto error_handler;
        }
        
        // 正常处理逻辑
        std::cout << "正常处理完成" << std::endl;
        goto end_program;
        
    error_handler:
        std::cout << "执行错误处理逻辑" << std::endl;
        
    end_program:
        std::cout << "程序结束" << std::endl;
        
        // 多层嵌套跳出（虽然不推荐，但在某些情况下有用）
        std::cout << "\n使用goto跳出多层嵌套: ";
        for (int i = 1; i <= 3; i++) {
            for (int j = 1; j <= 3; j++) {
                for (int k = 1; k <= 3; k++) {
                    std::cout << "(" << i << "," << j << "," << k << ") ";
                    if (i == 2 && j == 2 && k == 2) {
                        std::cout << "(跳出所有循环)" << std::endl;
                        goto exit_all_loops;  // 跳出所有循环
                    }
                }
            }
        }
        
    exit_all_loops:
        std::cout << "已跳出所有循环" << std::endl;
    }

    void demonstrateReturnStatement() {
        std::cout << "\n=== Return语句演示 ===" << std::endl;
        
        // 函数中的return
        std::cout << "最大值: " << findMaximum(10, 20, 15) << std::endl;
        std::cout << "绝对值: " << absoluteValue(-25) << std::endl;
        std::cout << "是否偶数: " << (isEven(8) ? "是" : "否") << std::endl;
        
        // 早期返回模式
        std::cout << "检查数字状态: ";
        checkNumber(0);
        checkNumber(5);
        checkNumber(-3);
        checkNumber(10);
    }

    // 辅助函数
    int findMaximum(int a, int b, int c) {
        if (a >= b && a >= c) {
            return a;
        } else if (b >= a && b >= c) {
            return b;
        } else {
            return c;
        }
    }
    
    int absoluteValue(int num) {
        if (num < 0) {
            return -num;
        }
        return num;
    }
    
    bool isEven(int num) {
        return (num % 2 == 0);
    }
    
    void checkNumber(int num) {
        std::cout << num << ": ";
        
        if (num == 0) {
            std::cout << "零" << std::endl;
            return;  // 提前返回
        }
        
        if (num > 0) {
            std::cout << "正数";
            if (num > 100) {
                std::cout << " (大于100)" << std::endl;
                return;
            }
            std::cout << " (小于等于100)";
        } else {
            std::cout << "负数";
            if (num < -50) {
                std::cout << " (小于-50)" << std::endl;
                return;
            }
            std::cout << " (大于等于-50)";
        }
        
        if (num % 2 == 0) {
            std::cout << ", 偶数" << std::endl;
        } else {
            std::cout << ", 奇数" << std::endl;
        }
    }

    // 主运行函数
    void runAllDemos() {
        std::cout << "======================================" << std::endl;
        std::cout << "    C++ 控制结构完整演示程序" << std::endl;
        std::cout << "======================================" << std::endl;
        
        // 条件语句演示
        demonstrateIfElse();
        demonstrateSwitchCase();
        demonstrateTernaryOperator();
        
        // 循环语句演示
        demonstrateForLoop();
        demonstrateWhileLoop();
        demonstrateDoWhileLoop();
        demonstrateRangeBasedFor();
        
        // 跳转语句演示
        demonstrateBreakStatement();
        demonstrateContinueStatement();
        demonstrateGotoStatement();
        demonstrateReturnStatement();
        
        std::cout << "\n======================================" << std::endl;
        std::cout << "         演示完成！" << std::endl;
        std::cout << "======================================" << std::endl;
    }
};

// 主函数
int main() {
    ControlStructuresDemo demo;
    demo.runAllDemos();
    
    return 0;
}