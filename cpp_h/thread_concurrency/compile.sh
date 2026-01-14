#!/bin/bash

# Ubuntu C++20 编译脚本
# 用于编译和运行线程与并发编程示例程序

# 编译参数
CXX=g++
CXXFLAGS="-std=c++20 -Wall -Wextra -pedantic -O2 -pthread"
LDFLAGS="-pthread"
TARGET="thread_concurrency_demo"
SOURCE="thread_concurrency_demo.cpp"

# 检查编译器是否可用
if ! command -v $CXX &> /dev/null; then
    echo "错误: 找不到 $CXX 编译器"
    echo "请安装 g++: sudo apt-get install g++"
    exit 1
fi

# 检查编译器版本
CXX_VERSION=$($CXX --version | head -n 1 | grep -oP '\d+\.\d+')
echo "使用编译器: $CXX ($CXX_VERSION)"

# 检查编译器是否支持C++20的barrier和latch
$CXX -std=c++20 -E -x c++ - << 'EOF' > /dev/null 2>&1
#include <barrier>
#include <latch>
EOF

if [ $? -ne 0 ]; then
    echo "警告: 编译器可能不支持C++20的barrier和latch特性"
    echo "建议使用g++ 10.0或更高版本"
fi

# 编译程序
echo "\n编译程序: $SOURCE"
echo "编译命令: $CXX $CXXFLAGS $SOURCE -o $TARGET $LDFLAGS"

$CXX $CXXFLAGS $SOURCE -o $TARGET $LDFLAGS

# 检查编译结果
if [ $? -eq 0 ]; then
    echo "编译成功!"
    
    # 运行程序
    echo "\n运行程序: ./$TARGET"
    echo "========================================"
    ./$TARGET
    echo "========================================"
    
    # 清理临时文件
    echo "\n清理临时文件..."
    rm -f $TARGET
    
    echo "演示完成!"
else
    echo "编译失败!"
    exit 1
fi