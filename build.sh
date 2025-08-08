#!/bin/bash

# Clean previous build
rm -rf build

# Create build directory
mkdir -p build

# Navigate to build directory
cd build

# Run CMake to configure the project
cmake ..

# Build the project
make

# Return to the project root
cd ..
