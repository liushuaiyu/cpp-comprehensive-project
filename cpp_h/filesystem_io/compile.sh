#!/bin/bash

# C++ 编译脚本 - 文件系统与I/O演示

# 检查编译器是否可用
if ! command -v g++ &> /dev/null; then
    echo "错误: 找不到 g++ 编译器"
    echo "请安装 g++: sudo apt-get install g++"
    exit 1
fi

# 编译器版本信息
echo "使用编译器: $(g++ --version | head -n 1)"
echo ""

# 编译参数
CXX="g++"
CXXFLAGS="-std=c++20 -Wall -Wextra -pedantic -pthread"
TARGET="filesystem_io_demo"
SOURCE="filesystem_io_demo.cpp"

# 编译命令
echo "编译命令: $CXX $CXXFLAGS $SOURCE -o $TARGET"
$CXX $CXXFLAGS $SOURCE -o $TARGET

# 检查编译结果
if [ $? -eq 0 ]; then
    echo "\n编译成功!"
    echo ""
    
    # 运行程序
    echo "运行演示程序..."
    echo ""
    ./$TARGET
    
    # 清理可执行文件
    echo "\n清理可执行文件..."
    rm -f $TARGET
    
    echo "\n演示完成!"
else
    echo "\n编译失败!"
    exit 1
fi
