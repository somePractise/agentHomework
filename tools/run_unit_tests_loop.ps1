param(
    [string]$BuildDir = "build",
    [int]$MaxRuns = 5,
    [int]$DelaySeconds = 1
)

$run = 1
while ($run -le $MaxRuns) {
    Write-Host "Run $run of $MaxRuns"

    cmake --build $BuildDir
    if ($LASTEXITCODE -ne 0) {
        Write-Host "Build failed"
        exit 1
    }

    ctest --test-dir $BuildDir --output-on-failure
    if ($LASTEXITCODE -eq 0) {
        Write-Host "All tests passed"
        exit 0
    }

    Start-Sleep -Seconds $DelaySeconds
    $run++
}

Write-Host "Tests did not pass within $MaxRuns runs"
exit 1
