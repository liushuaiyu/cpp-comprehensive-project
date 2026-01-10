#!/bin/bash

# 编译C++20命名空间与作用域演示程序
g++ -std=c++20 -o namespaces_scope_demo namespaces_scope_demo.cpp

# 检查编译是否成功
if [ $? -eq 0 ]; then
    echo "编译成功！"
    # 运行程序
    ./namespaces_scope_demo
else
    echo "编译失败！"
    exit 1
fi