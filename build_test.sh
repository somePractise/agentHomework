#!/bin/bash
# Build test script for AUTOSAR CP R24-11 Slim Profile

echo "=== AUTOSAR CP R24-11 Build Test ==="
echo ""

# Validate and generate configuration
echo "Validating configuration..."
python3 tools/validate_config.py --input-dir config/modules || {
    echo "ERROR: Configuration validation failed"
    exit 1
}

echo "Generating configuration..."
python3 tools/generate_config.py --input-dir config/modules --output generated || {
    echo "ERROR: Configuration generation failed"
    exit 1
}

# Create build directory
mkdir -p build
cd build

# Configure with CMake
echo "Configuring with CMake..."
cmake .. -DDISABLE_TARGET_MCAL=ON -DCMAKE_BUILD_TYPE=Debug || {
    echo "ERROR: CMake configuration failed"
    exit 1
}

# Build
echo ""
echo "Building..."
cmake --build . || {
    echo "ERROR: Build failed"
    exit 1
}

echo ""
echo "Running tests..."
ctest --output-on-failure || {
    echo "ERROR: Tests failed"
    exit 1
}

echo ""
echo "=== Build and tests successful ==="
echo "Output: build/"

