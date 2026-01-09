#!/bin/bash

# 编译设计模式演示程序
g++ -std=c++20 -o chain_of_responsibility chain_of_responsibility.cpp

# 检查编译是否成功
if [ $? -eq 0 ]; then
    echo "编译成功！"
    # 运行程序
    ./chain_of_responsibility
else
    echo "编译失败！"
    exit 1
fi