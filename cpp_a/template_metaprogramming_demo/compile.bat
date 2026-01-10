@echo off
REM C++20 模板元编程基础演示程序编译脚本（Windows）

REM 使用g++编译，启用C++20标准
g++ template_metaprogramming_demo.cpp -o template_metaprogramming_demo.exe -std=c++20 -Wall -Wextra

REM 检查编译结果
if %ERRORLEVEL% equ 0 (
    echo 编译成功！
    echo 正在运行程序...
    echo ===================================
    template_metaprogramming_demo.exe
) else (
    echo 编译失败！
    exit /b 1
)

echo ===================================
echo 程序运行结束
pause