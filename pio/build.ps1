# Build helper for the M5StickS3 Marauder port.
#
#   powershell -ExecutionPolicy Bypass -File pio\build.ps1 [-Clean]
#
# Locates the PlatformIO core directory (PLATFORMIO_CORE_DIR, otherwise
# ~/.platformio), generates pio\platformio.ini from the template with this
# machine's core Network paths, then builds. Prints the resulting image.

param(
    [switch]$Clean
)

$ErrorActionPreference = 'Stop'
$here = Split-Path -Parent $MyInvocation.MyCommand.Path

if (-not $env:PLATFORMIO_CORE_DIR) {
    $env:PLATFORMIO_CORE_DIR = Join-Path $env:USERPROFILE '.platformio'
}

$networkLib = Join-Path $env:PLATFORMIO_CORE_DIR 'packages/framework-arduinoespressif32/libraries/Network'
$networkInc = Join-Path $networkLib 'src'
if (-not (Test-Path $networkInc)) {
    throw "Network library not found under $networkLib. Install the pioarduino 55.03.39 platform first (see README)."
}

$template = Join-Path $here 'platformio.ini.in'
$ini      = Join-Path $here 'platformio.ini'
# Backslashes in build flags confuse the ini parser, so use forward slashes.
(Get-Content $template -Raw).
    Replace('@NETWORK_LIB@', $networkLib.Replace('\', '/')).
    Replace('@NETWORK_INC@', $networkInc.Replace('\', '/')) |
    Set-Content $ini -NoNewline

Push-Location $here
try {
    if ($Clean) {
        python -m platformio run -t clean | Out-Host
    }
    python -m platformio run
    if ($LASTEXITCODE -ne 0) { throw "PlatformIO build failed with exit code $LASTEXITCODE" }
} finally {
    Pop-Location
}

$image = Join-Path $here '.pio/build/marauder-sticks3/firmware.factory.bin'
if (Test-Path $image) {
    Write-Host ""
    Write-Host "Image: $image"
    Write-Host "Size : $((Get-Item $image).Length) bytes"
    Write-Host "SHA  : $((Get-FileHash $image -Algorithm SHA256).Hash)"
} else {
    throw "Build finished but $image is missing"
}
