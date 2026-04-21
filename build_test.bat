@echo off
REM Build test script for AUTOSAR CP R24-11 Slim Profile (Windows)

echo === AUTOSAR CP R24-11 Build Test ===
echo.

REM Validate and generate configuration
echo Validating configuration...
python tools\validate_config.py --input-dir config\modules || (
    echo ERROR: Configuration validation failed
    exit /b 1
)

echo Generating configuration...
python tools\generate_config.py --input-dir config\modules --output generated || (
    echo ERROR: Configuration generation failed
    exit /b 1
)

REM Create a clean build directory (avoids stale configs and locked output files)
if exist build (
    echo Cleaning build directory...
    rmdir /s /q build || (
        echo ERROR: Failed to remove existing build directory
        exit /b 1
    )
)
mkdir build
cd build

REM Configure with CMake
echo Configuring with CMake...

REM Pick a usable generator on Windows.
set "CMAKE_GEN="
set "CMAKE_TOOLCHAIN_ARGS="
set "TOOLCHAIN_BIN="

REM Prefer MSYS2 MinGW64 toolchain if present (works without UCRT)
if exist "C:\msys64\mingw64\bin\gcc.exe" (
    set "TOOLCHAIN_BIN=C:\msys64\mingw64\bin"
    set "CMAKE_GEN=MinGW Makefiles"
    set "CMAKE_TOOLCHAIN_ARGS=-DCMAKE_C_COMPILER=C:\msys64\mingw64\bin\gcc.exe -DCMAKE_CXX_COMPILER=C:\msys64\mingw64\bin\g++.exe -DCMAKE_MAKE_PROGRAM=C:\msys64\mingw64\bin\mingw32-make.exe"
)

REM Fall back to MSYS2 UCRT64 toolchain if present, but require UCRT DLLs
if not defined TOOLCHAIN_BIN if exist "C:\msys64\ucrt64\bin\gcc.exe" (
    if not exist "%WINDIR%\System32\api-ms-win-crt-runtime-l1-1-0.dll" (
        echo ERROR: MSYS2 UCRT64 toolchain detected but Windows UCRT is missing.
        echo Install Microsoft Visual C++ Redistributable 2015-2022 ^(UCRT^), or install MSYS2 MinGW64.
        exit /b 1
    )
    set "TOOLCHAIN_BIN=C:\msys64\ucrt64\bin"
    set "CMAKE_GEN=MinGW Makefiles"
    set "CMAKE_TOOLCHAIN_ARGS=-DCMAKE_C_COMPILER=C:\msys64\ucrt64\bin\gcc.exe -DCMAKE_CXX_COMPILER=C:\msys64\ucrt64\bin\g++.exe -DCMAKE_MAKE_PROGRAM=C:\msys64\ucrt64\bin\mingw32-make.exe"
)

REM If we selected an MSYS2 toolchain, ensure its bin dir is on PATH so gcc can launch cc1/collect2.
if defined TOOLCHAIN_BIN (
    set "PATH=%TOOLCHAIN_BIN%;%PATH%"
)

REM Prefer Ninja only when we are not pinning to an MSYS2 MinGW Makefiles toolchain.
if not defined CMAKE_GEN (
    where ninja >nul 2>&1 && set "CMAKE_GEN=Ninja"
)
if not defined CMAKE_GEN (
    where mingw32-make >nul 2>&1 && set "CMAKE_GEN=MinGW Makefiles"
)
if not defined CMAKE_GEN (
    where make >nul 2>&1 && set "CMAKE_GEN=MinGW Makefiles"
)
if not defined CMAKE_GEN (
    where cl >nul 2>&1 && where msbuild >nul 2>&1 && set "CMAKE_GEN=Visual Studio 17 2022"
)

if not defined CMAKE_GEN (
    echo ERROR: No supported build toolchain found.
    echo Install one of: Ninja ^(recommended^), MinGW ^(mingw32-make^), or Visual Studio Build Tools.
    echo Then re-run this script.
    exit /b 1
)

echo Using generator: %CMAKE_GEN%
cmake -G "%CMAKE_GEN%" .. -DDISABLE_TARGET_MCAL=ON -DCMAKE_BUILD_TYPE=Debug %CMAKE_TOOLCHAIN_ARGS% || (
    echo ERROR: CMake configuration failed
    exit /b 1
)

REM Build
echo.
echo Building...
cmake --build . --config Debug || (
    echo ERROR: Build failed
    exit /b 1
)

echo.
echo Running tests...
ctest -C Debug --output-on-failure || (
    echo ERROR: Tests failed
    exit /b 1
)

echo.
echo === Build and tests successful ===
echo Output: build\

