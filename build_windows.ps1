$ErrorActionPreference = "Stop"

Write-Host "Checking for CMake..."
cmake --version | Out-Null

Write-Host "Configuring CURSE OF THE DARK..."
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release

Write-Host "Compiling..."
cmake --build build --config Release --parallel

$exe = Join-Path $PWD "build\Release\curse_of_the_dark.exe"
if (!(Test-Path $exe)) {
    throw "Build finished, but the EXE was not found at: $exe"
}

New-Item -ItemType Directory -Force "dist" | Out-Null
Copy-Item $exe "dist\curse_of_the_dark.exe" -Force
Copy-Item "README.md" "dist\README.txt" -Force

Write-Host ""
Write-Host "SUCCESS: dist\curse_of_the_dark.exe"
Start-Process explorer.exe (Join-Path $PWD "dist")
