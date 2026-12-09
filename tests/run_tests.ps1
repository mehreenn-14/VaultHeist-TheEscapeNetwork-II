# Compile and run all standalone unit test suites (no SFML required).
# Usage: .\tests\run_tests.ps1   (run from repository root or anywhere inside the repo)

$ErrorActionPreference = "Stop"
$RepoRoot = Resolve-Path (Join-Path $PSScriptRoot "..")
Push-Location $RepoRoot

try {
    $OutDir = Join-Path $RepoRoot "tests\bin"
    New-Item -ItemType Directory -Force -Path $OutDir | Out-Null

    $CoreSources = @(
        "src/core/Graph.cpp",
        "src/core/MinHeap.cpp",
        "src/core/StepLog.cpp",
        "src/core/GraphAlgorithms.cpp",
        "src/engine/JsonReader.cpp",
        "src/engine/LevelManager.cpp",
        "src/engine/ScoreManager.cpp",
        "src/engine/Validator.cpp",
        "src/levels/Level1_1.cpp"
    )

    $Suites = @(
        @{ Name = "Level11Test"; Extra = @(); Test = "tests/Level11Test.cpp" },
        @{ Name = "Level12Test"; Extra = @("src/levels/Level1_2.cpp"); Test = "tests/Level12Test.cpp" },
        @{ Name = "Level21Test"; Extra = @("src/levels/Level2_1.cpp"); Test = "tests/Level21Test.cpp" },
        @{ Name = "Level22Test"; Extra = @("src/levels/Level2_2.cpp"); Test = "tests/Level22Test.cpp" },
        @{ Name = "Level51Test"; Extra = @("src/levels/Level5_1.cpp"); Test = "tests/Level51Test.cpp" },
        @{ Name = "Level52Test"; Extra = @("src/levels/Level5_2.cpp"); Test = "tests/Level52Test.cpp" }
    )

    $FailedSuites = @()

    foreach ($Suite in $Suites) {
        $ExePath = Join-Path $OutDir ($Suite.Name + ".exe")
        $CompileArgs = @("-std=c++17", "-Isrc") + $CoreSources + $Suite.Extra + @($Suite.Test, "-o", $ExePath)

        Write-Host "=== Compiling $($Suite.Name) ===" -ForegroundColor Cyan
        & g++ @CompileArgs
        if ($LASTEXITCODE -ne 0) {
            Write-Host "[COMPILE FAILED] $($Suite.Name)" -ForegroundColor Red
            $FailedSuites += $Suite.Name
            continue
        }

        Write-Host "=== Running $($Suite.Name) ===" -ForegroundColor Cyan
        & $ExePath
        if ($LASTEXITCODE -ne 0) {
            Write-Host "[TEST FAILED] $($Suite.Name) (exit code $LASTEXITCODE)" -ForegroundColor Red
            $FailedSuites += $Suite.Name
        } else {
            Write-Host "[SUITE PASSED] $($Suite.Name)`n" -ForegroundColor Green
        }
    }

    if ($FailedSuites.Count -gt 0) {
        Write-Host "FAILED SUITES: $($FailedSuites -join ', ')" -ForegroundColor Red
        exit 1
    }

    Write-Host "ALL $($Suites.Count) TEST SUITES PASSED!" -ForegroundColor Green
}
finally {
    Pop-Location
}
