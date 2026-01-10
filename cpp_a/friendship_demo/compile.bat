@echo off
setlocal

echo Compiling C++20 Friendship Demo...
echo Using g++ compiler with C++20 standard

g++ -std=c++20 friendship_minimal.cpp -o friendship_demo.exe

if %errorlevel% == 0 (
    echo Compilation successful!
    echo Running program...
    echo ========================================
    friendship_demo.exe
    echo ========================================
    echo Program execution completed
) else (
    echo Compilation failed!
    pause
)

endlocal