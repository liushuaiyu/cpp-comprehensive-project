#!/bin/bash

echo "=== C++17 New Features Demonstration ==="
echo "Compiling cpp17_features_demo.cpp..."

# 编译程序，使用C++17标准
g++ -std=c++17 -o cpp17_features_demo cpp17_features_demo.cpp -lstdc++fs

# 检查编译结果
if [ $? -eq 0 ]; then
    echo "Compilation successful!"
    echo "Running cpp17_features_demo..."
    echo "----------------------------------"
    ./cpp17_features_demo
    echo "----------------------------------"
    echo "Execution completed."
else
    echo "Compilation failed!"
    exit 1
fi