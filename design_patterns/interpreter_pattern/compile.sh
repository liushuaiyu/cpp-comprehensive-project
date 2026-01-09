#!/bin/bash

# 编译设计模式演示程序
g++ -std=c++20 -o interpreter interpreter.cpp

# 检查编译是否成功
if [ $? -eq 0 ]; then
    echo "编译成功！"
    # 运行程序
    ./interpreter
else
    echo "编译失败！"
    exit 1
fi