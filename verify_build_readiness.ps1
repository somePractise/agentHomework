# Build Readiness Verification Script
# Verifies that all required files are in place for building

Write-Host "=== AUTOSAR CP R24-11 Build Readiness Check ===" -ForegroundColor Cyan
Write-Host ""

$errors = 0
$warnings = 0

# Check required directories
Write-Host "Checking directory structure..." -ForegroundColor Yellow
$requiredDirs = @(
    "src\Det",
    "src\EcuM",
    "src\BswM",
    "src\Com",
    "src\PduR",
    "src\CanSM",
    "src\CanIf",
    "src\ComM",
    "src\Std_Types",
    "mcal\TC3xx\Can",
    "mcal\TC3xx\Port",
    "mcal\TC3xx\Mcu",
    "generated\Det",
    "generated\EcuM",
    "generated\BswM",
    "generated\Com",
    "generated\PduR",
    "generated\CanSM",
    "generated\CanIf",
    "generated\Can",
    "generated\Port",
    "generated\Mcu",
    "generated\ComM",
    "generated\Os",
    "generated\Adc",
    "generated\Pwm",
    "generated\Dma"
)

foreach ($dir in $requiredDirs) {
    if (Test-Path $dir) {
        Write-Host "  [OK] $dir" -ForegroundColor Green
    } else {
        Write-Host "  [MISSING] $dir" -ForegroundColor Red
        $errors++
    }
}

Write-Host ""
Write-Host "Checking source files..." -ForegroundColor Yellow

# Check key source files
$requiredSources = @(
    "src\Det\Det.c",
    "src\Det\Det.h",
    "src\EcuM\EcuM.c",
    "src\EcuM\EcuM.h",
    "src\BswM\BswM.c",
    "src\BswM\BswM.h",
    "src\Com\Com.c",
    "src\Com\Com.h",
    "src\PduR\PduR.c",
    "src\PduR\PduR.h",
    "src\CanSM\CanSM.c",
    "src\CanSM\CanSM.h",
    "src\CanIf\CanIf.c",
    "src\CanIf\CanIf.h",
    "mcal\TC3xx\Can\Can.c",
    "mcal\TC3xx\Can\Can.h",
    "mcal\TC3xx\Port\Port.c",
    "mcal\TC3xx\Port\Port.h",
    "mcal\TC3xx\Mcu\Mcu.c",
    "mcal\TC3xx\Mcu\Mcu.h"
)

foreach ($file in $requiredSources) {
    if (Test-Path $file) {
        Write-Host "  [OK] $file" -ForegroundColor Green
    } else {
        Write-Host "  [MISSING] $file" -ForegroundColor Red
        $errors++
    }
}

Write-Host ""
Write-Host "Checking configuration files..." -ForegroundColor Yellow

# Check configuration files
$requiredConfigs = @(
    "generated\Det\Det_Cfg.h",
    "generated\EcuM\EcuM_Cfg.h",
    "generated\BswM\BswM_Cfg.h",
    "generated\Com\Com_Cfg.h",
    "generated\Com\Com_Cfg.c",
    "generated\PduR\PduR_Cfg.h",
    "generated\PduR\PduR_Cfg.c",
    "generated\CanSM\CanSM_Cfg.h",
    "generated\CanSM\CanSM_Cfg.c",
    "generated\CanIf\CanIf_Cfg.h",
    "generated\CanIf\CanIf_Cfg.c",
    "generated\Can\Can_Cfg.h",
    "generated\Can\Can_Cfg.c",
    "generated\Port\Port_Cfg.h",
    "generated\Port\Port_Cfg.c",
    "generated\Mcu\Mcu_Cfg.h",
    "generated\Mcu\Mcu_Cfg.c",
    "generated\ComM\ComM_Cfg.h",
    "generated\ComM\ComM_Cfg.c",
    "generated\Os\Os_Cfg.h",
    "generated\Os\Os_Cfg.c",
    "generated\Adc\Adc_Cfg.h",
    "generated\Adc\Adc_Cfg.c",
    "generated\Pwm\Pwm_Cfg.h",
    "generated\Pwm\Pwm_Cfg.c",
    "generated\Dma\Dma_Cfg.h"
)

foreach ($file in $requiredConfigs) {
    if (Test-Path $file) {
        Write-Host "  [OK] $file" -ForegroundColor Green
    } else {
        Write-Host "  [MISSING] $file" -ForegroundColor Red
        $errors++
    }
}

Write-Host ""
Write-Host "Checking build system..." -ForegroundColor Yellow

if (Test-Path "CMakeLists.txt") {
    Write-Host "  [OK] CMakeLists.txt" -ForegroundColor Green
} else {
    Write-Host "  [MISSING] CMakeLists.txt" -ForegroundColor Red
    $errors++
}

# Check for CMake
$cmakeFound = $false
$cmakePaths = @(
    "C:\Program Files\CMake\bin\cmake.exe",
    "C:\Program Files (x86)\CMake\bin\cmake.exe",
    "$env:ProgramFiles\CMake\bin\cmake.exe"
)

foreach ($path in $cmakePaths) {
    if (Test-Path $path) {
        Write-Host "  [OK] CMake found at: $path" -ForegroundColor Green
        $cmakeFound = $true
        break
    }
}

if (-not $cmakeFound) {
    $cmakeCmd = Get-Command cmake -ErrorAction SilentlyContinue
    if ($cmakeCmd) {
        Write-Host "  [OK] CMake found in PATH: $($cmakeCmd.Source)" -ForegroundColor Green
        $cmakeFound = $true
    } else {
        Write-Host "  [WARNING] CMake not found - install from https://cmake.org/download/" -ForegroundColor Yellow
        $warnings++
    }
}

Write-Host ""
Write-Host "=== Summary ===" -ForegroundColor Cyan

if ($errors -eq 0) {
    Write-Host "Project structure: READY" -ForegroundColor Green
    if ($cmakeFound) {
        Write-Host "Build tools: READY" -ForegroundColor Green
        Write-Host ""
        Write-Host "You can now build with:" -ForegroundColor Yellow
        Write-Host "  mkdir build" -ForegroundColor White
        Write-Host "  cd build" -ForegroundColor White
        Write-Host "  cmake .." -ForegroundColor White
        Write-Host "  cmake --build ." -ForegroundColor White
    } else {
        Write-Host "Build tools: CMake required" -ForegroundColor Yellow
        Write-Host ""
        Write-Host "Install CMake from: https://cmake.org/download/" -ForegroundColor Yellow
    }
} else {
    Write-Host "Project structure: $errors error(s) found" -ForegroundColor Red
}

if ($warnings -gt 0) {
    Write-Host "Warnings: $warnings" -ForegroundColor Yellow
}

Write-Host ""

