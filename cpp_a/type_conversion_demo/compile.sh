#!/bin/bash

# 编译C++20类型转换演示程序
g++ -std=c++20 -o type_conversion_demo type_conversion_demo.cpp

# 检查编译是否成功
if [ $? -eq 0 ]; then
    echo "编译成功！"
    # 运行程序
    ./type_conversion_demo
else
    echo "编译失败！"
    exit 1
fi