@echo off
setlocal

echo Compiling C++20 Advanced Class Features Demo...
echo Using g++ compiler with C++20 standard

g++ -std=c++20 advanced_class_demo.cpp -o advanced_class_demo.exe

if %errorlevel% == 0 (
    echo Compilation successful!
    echo Running program...
    echo ========================================
    advanced_class_demo.exe
    echo ========================================
    echo Program execution completed
) else (
    echo Compilation failed!
    pause
)

endlocal