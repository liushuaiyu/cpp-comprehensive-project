#!/bin/bash
# C++20 模板元编程基础演示程序编译脚本（Linux）

echo "======================================================="
echo "            C++20 模板元编程基础演示程序编译"
echo "======================================================="

# 使用g++编译，启用C++20标准
g++ template_metaprogramming_demo.cpp -o template_metaprogramming_demo -std=c++20 -Wall -Wextra

# 检查编译结果
if [ $? -eq 0 ]; then
    echo "编译成功！"
    echo "正在运行程序..."
    echo "======================================================="
    ./template_metaprogramming_demo
    echo "======================================================="
    echo "程序运行结束"
else
    echo "编译失败！"
    exit 1
fi