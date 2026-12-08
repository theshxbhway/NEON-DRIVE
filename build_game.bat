
@echo off
cd /d "%~dp0"

if not exist build mkdir build

g++ -std=c++17 -O2 -mconsole ^
-I"C:\raylib\raylib-6.2_win64_mingw-w64\include" ^
src\main.cpp ^
-o build\NEON_DRIVE.exe ^
-L"C:\raylib\raylib-6.2_win64_mingw-w64\lib" ^
-lraylib -lopengl32 -lgdi32 -lwinmm

if errorlevel 1 (
    echo.
    echo BUILD FAILED.
) else (
    echo.
    echo BUILD SUCCESSFUL.
)

pause
