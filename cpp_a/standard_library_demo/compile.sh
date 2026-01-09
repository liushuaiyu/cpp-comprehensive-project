#!/bin/bash

# 编译C++20程序（包含所有演示文件）
g++ -std=c++20 -o standard_library_demo main_demo.cpp containers_demo.cpp algorithms_demo.cpp utility_demo.cpp

# 检查编译是否成功
if [ $? -eq 0 ]; then
    echo "编译成功！"
    # 运行程序
    ./standard_library_demo
else
    echo "编译失败！"
    exit 1
fi