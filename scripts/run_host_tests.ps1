[CmdletBinding()]
param(
    [string]$BuildDirectory
)

$ErrorActionPreference = "Stop"
# Script lives in <repo>\scripts; resolve the SDK root relative to this file.
$sdkRoot = Split-Path -Parent $PSScriptRoot

if ([string]::IsNullOrWhiteSpace($BuildDirectory)) {
    $BuildDirectory = Join-Path (Split-Path -Parent $sdkRoot) "tmp\dextrion-sdk-tests"
}

# Discover host C++ compilers from the current PATH. Do not hardcode an installation path.
$pathDirectories = $env:PATH -split [IO.Path]::PathSeparator |
    Where-Object { -not [string]::IsNullOrWhiteSpace($_) }

$candidates = foreach ($directory in $pathDirectories) {
    $candidate = Join-Path $directory.Trim('"') "g++.exe"
    if (Test-Path -LiteralPath $candidate -PathType Leaf) {
        $fullPath = [IO.Path]::GetFullPath($candidate)
        $target = (& $fullPath -dumpmachine 2>$null | Select-Object -First 1)
        if ($LASTEXITCODE -eq 0 -and $target -match '^(x86_64|i686)-w64-mingw32$') {
            [PSCustomObject]@{
                Path = $fullPath
                Directory = Split-Path -Parent $fullPath
                Target = $target
                IsUcrt = ($fullPath -match '(?i)[\\/]ucrt64[\\/]')
            }
        }
    }
}

$compiler = $candidates | Sort-Object @{ Expression = { if ($_.IsUcrt) { 0 } else { 1 } } } |
    Select-Object -First 1

if (-not $compiler) {
    throw "No suitable MinGW host g++ compiler found on PATH. Add MSYS2 UCRT64 (or another MinGW-w64) bin directory to PATH, then rerun this script."
}

# Prioritize the selected compiler and its runtime DLLs for this process only.
$env:PATH = "$($compiler.Directory);$env:PATH"

$resolvedGxx = (Get-Command g++ -ErrorAction Stop).Source
if (-not [string]::Equals([IO.Path]::GetFullPath($resolvedGxx), $compiler.Path, [StringComparison]::OrdinalIgnoreCase)) {
    throw "Compiler selection mismatch: resolved '$resolvedGxx', expected '$($compiler.Path)'"
}

$cmake = Get-Command cmake -ErrorAction Stop
$ninja = Get-Command ninja -ErrorAction Stop

Write-Host "Host compiler: $($compiler.Path)"
Write-Host "Compiler target: $($compiler.Target)"
Write-Host "CMake: $($cmake.Source)"
Write-Host "Ninja: $($ninja.Source)"
Write-Host "Build directory: $BuildDirectory"

New-Item -ItemType Directory -Force -Path $BuildDirectory | Out-Null

& cmake -G Ninja -S (Join-Path $sdkRoot "tests") -B $BuildDirectory "-DCMAKE_CXX_COMPILER=$($compiler.Path)" -DCMAKE_BUILD_TYPE=Debug
if ($LASTEXITCODE -ne 0) {
    throw "CMake configuration failed with exit code $LASTEXITCODE"
}

& cmake --build $BuildDirectory
if ($LASTEXITCODE -ne 0) {
    throw "Host test build failed with exit code $LASTEXITCODE"
}

& ctest --test-dir $BuildDirectory --output-on-failure
if ($LASTEXITCODE -ne 0) {
    throw "Host tests failed with exit code $LASTEXITCODE"
}

Write-Host "All host tests passed."
