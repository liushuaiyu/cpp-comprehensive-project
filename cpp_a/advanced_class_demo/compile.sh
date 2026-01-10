#!/bin/bash

echo "Compiling C++20 Advanced Class Features Demo..."
echo "Using g++ compiler with C++20 standard"

g++ -std=c++20 advanced_class_demo.cpp -o advanced_class_demo

if [ $? -eq 0 ]; then
    echo "Compilation successful!"
    echo "Running program..."
    echo "========================================"
    ./advanced_class_demo
    echo "========================================"
    echo "Program execution completed"
else
    echo "Compilation failed!"
    exit 1
fi