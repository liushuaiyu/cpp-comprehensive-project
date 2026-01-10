#!/bin/bash

# 编译C++20指针与引用深入演示程序
g++ -std=c++20 -o pointers_references_demo pointers_references_demo.cpp

# 检查编译是否成功
if [ $? -eq 0 ]; then
    echo "编译成功！"
    # 运行程序
    ./pointers_references_demo
else
    echo "编译失败！"
    exit 1
fi