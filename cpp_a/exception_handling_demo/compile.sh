#!/bin/bash

# 编译C++20异常处理演示程序
g++ -std=c++20 -o exception_handling_demo exception_handling_demo.cpp

# 检查编译是否成功
if [ $? -eq 0 ]; then
    echo "编译成功！"
    # 运行程序
    ./exception_handling_demo
else
    echo "编译失败！"
    exit 1
fi