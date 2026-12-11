@echo off
setlocal
cd /d "%~dp0"
where cmake >nul 2>nul
if errorlevel 1 (
    echo ERROR: CMake tidak ditemukan. Install CMake terlebih dahulu.
    exit /b 1
)
cmake -S . -B build -DPORT_WARNINGS_AS_ERRORS=ON
if errorlevel 1 exit /b 1
cmake --build build --config Debug --parallel 2
if errorlevel 1 (
    echo BUILD FAILED.
    exit /b 1
)
echo BUILD SUCCESS.
endlocal
