@echo off
setlocal
cd /d "%~dp0"
where cmake >nul 2>nul
if errorlevel 1 (
    echo ERROR: CMake tidak ditemukan. Install CMake atau jalankan run.bat untuk aplikasi.
    exit /b 1
)
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug -DPORT_WARNINGS_AS_ERRORS=ON
if errorlevel 1 exit /b 1
cmake --build build --config Debug --parallel 2
if errorlevel 1 exit /b 1
ctest --test-dir build --build-config Debug --output-on-failure
if errorlevel 1 exit /b 1
endlocal
