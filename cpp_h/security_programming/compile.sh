#!/bin/bash

# 编译脚本 - 安全编程示例

# 设置编译器和编译选项
CXX=g++
CXXFLAGS="-std=c++20 -Wall -Wextra -pedantic -g -fstack-protector-all"
LDFLAGS="-pthread"
TARGET="security_programming_demo"
SOURCE="security_programming_demo.cpp"

# 清理之前的编译结果
echo "清理之前的编译结果..."
rm -f $TARGET

# 编译
echo "正在编译 $SOURCE..."
$CXX $CXXFLAGS $SOURCE -o $TARGET $LDFLAGS

# 检查编译结果
if [ $? -eq 0 ]; then
    echo "编译成功！"
    echo "正在运行程序..."
    echo "================================================="
    "./$TARGET"
    echo "================================================="
    echo "程序运行完毕！"
else
    echo "编译失败！"
    exit 1
fi

# 可选：清理编译结果
echo "是否清理编译结果？(y/n)"
read -r answer
if [ "$answer" = "y" ] || [ "$answer" = "Y" ]; then
    rm -f $TARGET
    echo "编译结果已清理。"
fi