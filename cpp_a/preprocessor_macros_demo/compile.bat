@echo off
setlocal

echo Compiling C++20 Preprocessor and Macros Demo...
echo Using g++ compiler with C++20 standard

g++ -std=c++20 preprocessor_macros_demo.cpp -o preprocessor_macros_demo.exe

if %errorlevel% == 0 (
    echo Compilation successful!
    echo Running program...
    echo ========================================
    preprocessor_macros_demo.exe
    echo ========================================
    echo Program execution completed
) else (
    echo Compilation failed!
    pause
)

endlocal