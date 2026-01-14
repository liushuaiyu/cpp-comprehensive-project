#!/bin/bash

echo "=== C++11 New Features Demonstration ==="
echo "Compiling modern_cpp_features_demo.cpp..."

# 编译程序，使用C++11标准
g++ -std=c++11 -o modern_cpp_features_demo modern_cpp_features_demo.cpp -pthread

# 检查编译结果
if [ $? -eq 0 ]; then
    echo "Compilation successful!"
    echo "Running modern_cpp_features_demo..."
    echo "----------------------------------"
    ./modern_cpp_features_demo
    echo "----------------------------------"
    echo "Execution completed."
else
    echo "Compilation failed!"
    exit 1
fi