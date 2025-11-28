#!/bin/bash

echo "Building Inventory System Project..."

# Create build directory
mkdir -p build
cd build

# Configure with CMake
cmake ..
if [ $? -ne 0 ]; then
    echo "CMake configuration failed!"
    exit 1
fi

# Build the project
make
if [ $? -ne 0 ]; then
    echo "Build failed!"
    exit 1
fi

cd ..

# Create release directory
mkdir -p release

# Copy binary to release
cp build/inventory release/

# Copy documentation files
cp LICENSE release/
cp README.md release/
cp RELEASE_NOTES.md release/

# Create tar.gz archive
tar -czf release.tar.gz release/

echo "Build completed successfully!"
echo "Archive created: release.tar.gz"
echo "Inventory System is ready for distribution!"