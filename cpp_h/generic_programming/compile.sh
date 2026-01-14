#!/bin/bash

# 编译脚本：用于编译和运行C++20泛型编程演示程序

# 设置编译选项
CXX="g++"
CXXFLAGS="-std=c++20 -Wall -Wextra -Wpedantic -O2 -g"
LDFLAGS=""
TARGET="generic_programming_demo"
SOURCE="generic_programming.cpp"

# 打印编译信息
echo "=== 编译C++20泛型编程演示程序 ==="
echo "编译器: $CXX"
echo "编译选项: $CXXFLAGS"
echo "链接选项: $LDFLAGS"
echo "目标文件: $TARGET"
echo "源文件: $SOURCE"
echo ""

# 编译程序
$CXX $CXXFLAGS $SOURCE -o $TARGET $LDFLAGS

# 检查编译结果
if [ $? -eq 0 ]; then
    echo "✅ 编译成功！"
    echo ""
    echo "=== 运行演示程序 ==="
    echo ""
    # 运行程序
    ./$TARGET
else
    echo "❌ 编译失败！"
    exit 1
fi

# 清理临时文件
echo ""
echo "=== 清理临时文件 ==="
rm -f $TARGET

echo "✅ 演示完成！"
