#!/bin/bash

echo "=== C++20 Rust-Style Memory Safety Demonstration ==="
echo "Compiling rust_style_memory_safety.cpp..."

# 检查编译器是否支持C++20
g++ --version | grep -q "10\|11\|12\|13\|14\|15"
if [ $? -ne 0 ]; then
    echo "Warning: Your g++ version may not fully support C++20 features."
    echo "Consider upgrading to g++ 10 or newer."
fi

# 编译程序，使用C++20标准
g++ -std=c++20 -o rust_style_memory_safety rust_style_memory_safety.cpp -pthread -lstdc++fs

# 检查编译结果
if [ $? -eq 0 ]; then
    echo "Compilation successful!"
    echo "Running rust_style_memory_safety..."
    echo "----------------------------------"
    ./rust_style_memory_safety
    echo "----------------------------------"
    echo "Execution completed."
else
    echo "Compilation failed!"
    exit 1
fi