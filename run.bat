@echo off
setlocal
cd /d "%~dp0"
call build.bat
if errorlevel 1 exit /b 1
if exist build\port_console.exe (
    build\port_console.exe
) else if exist build\Debug\port_console.exe (
    build\Debug\port_console.exe
) else (
    echo ERROR: executable port_console.exe tidak ditemukan pada output CMake.
    exit /b 1
)
endlocal
