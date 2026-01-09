#!/bin/bash

echo "=== 编译设计模式演示程序 ==="

# 编译visitor.cpp（主演示程序）
echo "编译 visitor.cpp..."
g++ -std=c++20 -o visitor visitor.cpp

# 检查编译是否成功
if [ $? -eq 0 ]; then
    echo "visitor.cpp 编译成功！"
    echo "运行 visitor 演示程序..."
    echo "=========================="
    ./visitor
    echo "=========================="
else
    echo "visitor.cpp 编译失败！"
fi

echo ""

# 编译visitor_simple.cpp（简化演示程序）
echo "编译 visitor_simple.cpp..."
g++ -std=c++20 -o visitor_simple visitor_simple.cpp

# 检查编译是否成功
if [ $? -eq 0 ]; then
    echo "visitor_simple.cpp 编译成功！"
    echo "运行 visitor_simple 演示程序..."
    echo "=========================="
    ./visitor_simple
    echo "=========================="
else
    echo "visitor_simple.cpp 编译失败！"
fi

echo ""
echo "所有编译任务完成！"