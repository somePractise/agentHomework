# Build Environment Check Script
# Checks if required tools are available

Write-Host "=== AUTOSAR CP R24-11 Build Environment Check ===" -ForegroundColor Cyan
Write-Host ""

$tools = @{
    "CMake" = "cmake"
    "GCC" = "gcc"
    "Make" = "make"
}

$allFound = $true

foreach ($tool in $tools.GetEnumerator()) {
    $found = Get-Command $tool.Value -ErrorAction SilentlyContinue
    if ($found) {
        $version = & $tool.Value --version 2>&1 | Select-Object -First 1
        Write-Host "[OK] $($tool.Key): $version" -ForegroundColor Green
    } else {
        Write-Host "[MISSING] $($tool.Key): Not found in PATH" -ForegroundColor Red
        $allFound = $false
    }
}

Write-Host ""

if ($allFound) {
    Write-Host "All required tools are available. Ready to build!" -ForegroundColor Green
    Write-Host ""
    Write-Host "To build, run:" -ForegroundColor Yellow
    Write-Host "  mkdir build" -ForegroundColor White
    Write-Host "  cd build" -ForegroundColor White
    Write-Host "  cmake .." -ForegroundColor White
    Write-Host "  cmake --build ." -ForegroundColor White
} else {
    Write-Host "Some tools are missing. Please install:" -ForegroundColor Yellow
    Write-Host "  - CMake: https://cmake.org/download/" -ForegroundColor White
    Write-Host "  - GCC: Install MinGW or your TC397 toolchain" -ForegroundColor White
}

Write-Host ""

