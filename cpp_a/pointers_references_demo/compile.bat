@echo off
setlocal

REM 编译C++20指针与引用深入演示程序
g++ -std=c++20 -o pointers_references_demo.exe pointers_references_demo.cpp

REM 检查编译是否成功
if %errorlevel% neq 0 (
    echo 编译失败！
    pause
    exit /b %errorlevel%
)

REM 运行程序
echo 编译成功，开始运行程序...
echo ===========================
pointers_references_demo.exe
echo ===========================
echo 程序运行结束

pause
endlocal