#!/bin/bash

# 编译设计模式演示程序
g++ -std=c++20 -o factory_method factory_method.cpp

# 检查编译是否成功
if [ $? -eq 0 ]; then
    echo "编译成功！"
    # 运行程序
    ./factory_method
else
    echo "编译失败！"
    exit 1
fi