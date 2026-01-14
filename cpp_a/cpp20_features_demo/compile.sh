#!/bin/bash

echo "=== C++20 New Features Demonstration ==="
echo "Compiling cpp20_features_demo.cpp..."

# 检查编译器是否支持C++20
g++ --version | grep -q "10\|11\|12\|13\|14\|15"
if [ $? -ne 0 ]; then
    echo "Warning: Your g++ version may not fully support C++20 features."
    echo "Consider upgrading to g++ 10 or newer."
fi

# 编译程序，使用C++20标准
g++ -std=c++20 -o cpp20_features_demo cpp20_features_demo.cpp -pthread

# 检查编译结果
if [ $? -eq 0 ]; then
    echo "Compilation successful!"
    echo "Running cpp20_features_demo..."
    echo "----------------------------------"
    ./cpp20_features_demo
    echo "----------------------------------"
    echo "Execution completed."
else
    echo "Compilation failed!"
    exit 1
fi