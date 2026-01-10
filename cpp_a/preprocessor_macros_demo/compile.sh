#!/bin/bash

echo "正在编译 C++20 预处理器与宏演示程序..."
echo "使用 g++ 编译器，C++20 标准"

g++ -std=c++20 preprocessor_macros_demo.cpp -o preprocessor_macros_demo

if [ $? -eq 0 ]; then
    echo "编译成功！"
    echo "正在运行程序..."
    echo "========================================"
    ./preprocessor_macros_demo
    echo "========================================"
    echo "程序运行结束"
else
    echo "编译失败！"
    exit 1
fi