# Build Instructions

## Prerequisites

Before building, ensure you have:

1. **CMake** (version 3.15 or higher)
   - Download from: https://cmake.org/download/
   - Or install via package manager:
     - Windows: `choco install cmake` or `winget install Kitware.CMake`
     - Linux: `sudo apt-get install cmake` or `sudo yum install cmake`
     - Mac: `brew install cmake`

2. **C Compiler** (GCC or compatible)
   - For TC397: TriCore GCC toolchain
   - For testing: Standard GCC or MinGW

3. **Make** (usually comes with compiler)

## Build Steps

### Windows (PowerShell)

```powershell
# Navigate to project directory
cd d:\Autosar VSCODe

# Validate and generate configuration
python tools\validate_config.py --input-dir config\modules
python tools\generate_config.py --input-dir config\modules --output generated

# Create build directory
New-Item -ItemType Directory -Path build -Force | Out-Null
cd build

# Configure with CMake
cmake ..

# Build
cmake --build .
```

### Windows (Command Prompt)

```cmd
cd d:\Autosar VSCODe

python tools\validate_config.py --input-dir config\modules
python tools\generate_config.py --input-dir config\modules --output generated

mkdir build
cd build
cmake ..
cmake --build .
```

### Linux/Mac

```bash
cd /path/to/Autosar
python tools/validate_config.py --input-dir config/modules
python tools/generate_config.py --input-dir config/modules --output generated
mkdir -p build
cd build
cmake ..
make
```

## Build Output

After successful build, you should see:
- `build/libautosar_bsw.a` (Linux/Mac) or
- `build/libautosar_bsw.lib` (Windows) or
- `build/autosar_bsw.lib` (Windows MSVC)

## Troubleshooting

### CMake not found
- Install CMake and add it to PATH
- Or use full path to cmake executable

### Compiler not found
- Install GCC or appropriate toolchain
- Set CC environment variable: `set CC=gcc`

### Missing configuration files
- All configuration files are in `generated/` directory
- If missing, check that `generated/` directory exists with all subdirectories

### Include path errors
- Verify CMakeLists.txt include paths
- Check that all source files are in correct directories

## Quick Test Build

To verify the build system works without full compilation:

```powershell
cd d:\Autosar\build
cmake .. -DCMAKE_BUILD_TYPE=Debug
```

This will configure the project and show any configuration errors.

## Build + Test (recommended)

### Windows

Run the one-command build + CTest sequence:

```cmd
cd d:\Autosar VSCODe
build_test.bat
```

### Linux/Mac

```bash
cd /path/to/Autosar
./build_test.sh
```

## Next Steps After Build

1. Run unit tests (when implemented)
2. Link with application code
3. Deploy to target hardware (TC397)

