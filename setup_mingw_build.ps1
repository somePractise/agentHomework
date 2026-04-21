# Setup and Build Script for MSYS2/MinGW
# This script helps set up MinGW from MSYS2 and build the project

Write-Host "=== AUTOSAR CP R24-11 MinGW Build Setup ===" -ForegroundColor Cyan
Write-Host ""

# Check for MSYS2
$msys2Paths = @("C:\msys64", "c:\SME-Toolchain\MSYS")
$msys2Path = $null

foreach ($path in $msys2Paths) {
    if (Test-Path $path) {
        $msys2Path = $path
        Write-Host "[OK] Found MSYS2 at: $path" -ForegroundColor Green
        break
    }
}

if (-not $msys2Path) {
    Write-Host "[ERROR] MSYS2 not found. Please install MSYS2 first." -ForegroundColor Red
    Write-Host "Download from: https://www.msys2.org/" -ForegroundColor Yellow
    exit 1
}

# Check for MinGW packages
$mingwVariants = @("mingw64", "ucrt64", "clang64")
$gccPath = $null
$makePath = $null
$gppPath = $null

foreach ($variant in $mingwVariants) {
    $gcc = "$msys2Path\$variant\bin\gcc.exe"
    $make = "$msys2Path\$variant\bin\mingw32-make.exe"
    $gpp = "$msys2Path\$variant\bin\g++.exe"
    
    if (Test-Path $gcc) {
        Write-Host "[OK] Found MinGW-$variant" -ForegroundColor Green
        $gccPath = $gcc
        $makePath = $make
        $gppPath = $gpp
        break
    }
}

if (-not $gccPath) {
    Write-Host "[WARNING] MinGW packages not found in MSYS2" -ForegroundColor Yellow
    Write-Host ""
    Write-Host "To install MinGW, run in MSYS2 terminal:" -ForegroundColor Yellow
    Write-Host "  pacman -S mingw-w64-x86_64-gcc" -ForegroundColor White
    Write-Host "  pacman -S mingw-w64-x86_64-make" -ForegroundColor White
    Write-Host ""
    Write-Host "Or install via MSYS2 package manager GUI" -ForegroundColor Yellow
    exit 1
}

Write-Host "[OK] GCC: $gccPath" -ForegroundColor Green
Write-Host "[OK] G++: $gppPath" -ForegroundColor Green
Write-Host "[OK] Make: $makePath" -ForegroundColor Green
Write-Host ""

# Get versions
Write-Host "Compiler versions:" -ForegroundColor Yellow
& $gccPath --version | Select-Object -First 1
& $makePath --version | Select-Object -First 1
Write-Host ""

# Configure and build
Write-Host "Configuring CMake..." -ForegroundColor Yellow
cd d:\Autosar

if (Test-Path build) {
    Remove-Item -Recurse -Force build -ErrorAction SilentlyContinue
}
New-Item -ItemType Directory -Path build -Force | Out-Null
cd build

$cmakePath = "C:\Program Files\CMake\bin\cmake.exe"

Write-Host "Running: cmake .. -G `"MinGW Makefiles`" ..." -ForegroundColor Cyan
& $cmakePath .. `
    -G "MinGW Makefiles" `
    -DCMAKE_C_COMPILER="$gccPath" `
    -DCMAKE_CXX_COMPILER="$gppPath" `
    -DCMAKE_MAKE_PROGRAM="$makePath"

if ($LASTEXITCODE -eq 0) {
    Write-Host ""
    Write-Host "[SUCCESS] CMake configuration completed!" -ForegroundColor Green
    Write-Host ""
    Write-Host "Building project..." -ForegroundColor Yellow
    & $cmakePath --build .
    
    if ($LASTEXITCODE -eq 0) {
        Write-Host ""
        Write-Host "[SUCCESS] Build completed!" -ForegroundColor Green
        Write-Host "Library: build\libautosar_bsw.a" -ForegroundColor Cyan
    } else {
        Write-Host ""
        Write-Host "[ERROR] Build failed. Check errors above." -ForegroundColor Red
    }
} else {
    Write-Host ""
    Write-Host "[ERROR] CMake configuration failed. Check errors above." -ForegroundColor Red
}

