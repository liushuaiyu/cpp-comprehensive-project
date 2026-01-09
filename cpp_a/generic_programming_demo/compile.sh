#!/bin/bash

# 编译C++20程序
g++ -std=c++20 -o generic_programming_demo generic_programming_demo.cpp

# 检查编译是否成功
if [ $? -eq 0 ]; then
    echo "编译成功！"
    # 运行程序
    ./generic_programming_demo
else
    echo "编译失败！"
    exit 1
fi