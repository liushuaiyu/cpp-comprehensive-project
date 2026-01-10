#!/bin/bash

echo "Compiling C++20 Friendship Demo..."
echo "Using g++ compiler with C++20 standard"

g++ -std=c++20 friendship_minimal.cpp -o friendship_demo

if [ $? -eq 0 ]; then
    echo "Compilation successful!"
    echo "Running program..."
    echo "========================================"
    ./friendship_demo
    echo "========================================"
    echo "Program execution completed"
else
    echo "Compilation failed!"
    exit 1
fi