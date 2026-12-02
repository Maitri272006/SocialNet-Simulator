#!/bin/bash

# Compile the C++ program with g++ and enable C++17 standard
g++ -std=c++17 -o longAss longAss.cpp

# Check if compilation was successful
if [ $? -eq 0 ]; then
  echo "Compilation successful, running program..."
  ./longAss
else
  echo "Compilation failed."
fi