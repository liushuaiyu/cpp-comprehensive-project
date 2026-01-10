#!/bin/bash

echo "Compiling C++20 Operator Overloading Demo..."
echo "Using g++ compiler with C++20 standard"

g++ -std=c++20 operator_overloading_demo.cpp -o operator_overloading_demo

if [ $? -eq 0 ]; then
    echo "Compilation successful!"
    echo "Running program..."
    echo "========================================"
    ./operator_overloading_demo
    echo "========================================"
    echo "Program execution completed"
else
    echo "Compilation failed!"
    exit 1
fi