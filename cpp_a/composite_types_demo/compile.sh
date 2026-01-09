#!/bin/bash

# 编译C++20程序
g++ -std=c++20 -o composite_types_demo composite_types_demo.cpp

# 检查编译是否成功
if [ $? -eq 0 ]; then
    echo "编译成功！"
    # 运行程序
    ./composite_types_demo
else
    echo "编译失败！"
    exit 1
fi