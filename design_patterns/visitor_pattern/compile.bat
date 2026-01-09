@echo off
setlocal

echo === 编译设计模式演示程序 ===

echo 编译 visitor.cpp...
REM 编译visitor.cpp（主演示程序）
g++ -std=c++20 -o visitor.exe visitor.cpp

REM 检查编译是否成功
if %errorlevel% equ 0 (
    echo visitor.cpp 编译成功！
    echo 运行 visitor 演示程序...
    echo ==========================
    visitor.exe
    echo ==========================
) else (
    echo visitor.cpp 编译失败！
)

echo.

echo 编译 visitor_simple.cpp...
REM 编译visitor_simple.cpp（简化演示程序）
g++ -std=c++20 -o visitor_simple.exe visitor_simple.cpp

REM 检查编译是否成功
if %errorlevel% equ 0 (
    echo visitor_simple.cpp 编译成功！
    echo 运行 visitor_simple 演示程序...
    echo ==========================
    visitor_simple.exe
    echo ==========================
) else (
    echo visitor_simple.cpp 编译失败！
)

echo.
echo 所有编译任务完成！
pause
endlocal