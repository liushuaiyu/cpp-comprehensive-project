#!/bin/bash

echo "=== C++20 Friendship Features Demonstration ==="
echo "Compiling friendship_demo.cpp..."

# 编译程序
g++ -std=c++20 -o friendship_demo friendship_demo.cpp -pthread

# 检查编译结果
if [ $? -eq 0 ]; then
    echo "Compilation successful!"
    echo "Running friendship_demo..."
    echo "----------------------------------"
    ./friendship_demo
    echo "----------------------------------"
    echo "Execution completed."
else
    echo "Compilation failed!"
    exit 1
fi