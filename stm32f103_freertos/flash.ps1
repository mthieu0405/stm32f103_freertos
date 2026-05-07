param(
    [string]$BuildDir = "build",
    [string]$ToolchainFile = "cmake/toolchain-arm-none-eabi.cmake",
    [string]$OpenOcdPath = "",
    [switch]$NoFlash
)

$ErrorActionPreference = "Stop"

function Add-ArmToolchainToPath {
    $candidates = @(
        "C:\Program Files (x86)\Arm GNU Toolchain arm-none-eabi\14.2 rel1\bin",
        "C:\Program Files\Arm GNU Toolchain arm-none-eabi\14.2 rel1\bin"
    )

    foreach ($candidate in $candidates) {
        if (Test-Path $candidate) {
            $env:Path = "$candidate;$env:Path"
            return
        }
    }
}

function Resolve-OpenOcdPath {
    param([string]$PreferredPath)

    if ($PreferredPath -and (Test-Path $PreferredPath)) {
        return $PreferredPath
    }

    $wingetPath = "C:\Users\$env:USERNAME\AppData\Local\Microsoft\WinGet\Packages\xpack-dev-tools.openocd-xpack_Microsoft.Winget.Source_8wekyb3d8bbwe\xpack-openocd-0.12.0-7\bin\openocd.exe"
    if (Test-Path $wingetPath) {
        return $wingetPath
    }

    $cmd = Get-Command openocd -ErrorAction SilentlyContinue
    if ($cmd) {
        return $cmd.Source
    }

    throw "Cannot find openocd.exe. Install openocd-xpack or pass -OpenOcdPath."
}

Add-ArmToolchainToPath

if (-not (Get-Command arm-none-eabi-gcc -ErrorAction SilentlyContinue)) {
    throw "arm-none-eabi-gcc not found. Install Arm GNU Toolchain first."
}

if (-not (Get-Command cmake -ErrorAction SilentlyContinue)) {
    throw "cmake not found."
}

if (-not (Get-Command ninja -ErrorAction SilentlyContinue)) {
    throw "ninja not found."
}

Write-Host "[1/3] Configure CMake..."
$cachePath = Join-Path $BuildDir "CMakeCache.txt"
if (Test-Path $cachePath) {
    cmake -S . -B $BuildDir -G "Ninja"
} else {
    cmake -S . -B $BuildDir -G "Ninja" "-DCMAKE_TOOLCHAIN_FILE=$ToolchainFile"
}

Write-Host "[2/3] Build firmware..."
cmake --build $BuildDir

if ($NoFlash) {
    Write-Host "[3/3] Skip flash because -NoFlash was provided."
    exit 0
}

$openocdExe = Resolve-OpenOcdPath -PreferredPath $OpenOcdPath
$elfPath = Join-Path $BuildDir "stm32f103_freertos.elf"

if (-not (Test-Path $elfPath)) {
    throw "ELF not found: $elfPath"
}

Write-Host "[3/3] Flash via ST-LINK + OpenOCD..."
& $openocdExe -f interface/stlink.cfg -f target/stm32f1x.cfg -c "program $elfPath verify reset exit"
