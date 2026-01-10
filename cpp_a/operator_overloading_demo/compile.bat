@echo off
setlocal

echo Compiling C++20 Operator Overloading Demo...
echo Using g++ compiler with C++20 standard

g++ -std=c++20 operator_overloading_demo.cpp -o operator_overloading_demo.exe

if %errorlevel% == 0 (
    echo Compilation successful!
    echo Running program...
    echo ========================================
    operator_overloading_demo.exe
    echo ========================================
    echo Program execution completed
) else (
    echo Compilation failed!
    pause
)

endlocal