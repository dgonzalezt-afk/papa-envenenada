@echo off
cd /d "%~dp0"
set PATH=C:\raylib\w64devkit\bin;%PATH%
g++ main.cpp -o papa.exe -O2 -I C:/raylib/raylib/src -L C:/raylib/raylib/src -lraylib -lopengl32 -lgdi32 -lwinmm
if errorlevel 1 (
    echo.
    echo ERROR AL COMPILAR, revisa el mensaje de arriba
    pause
    exit /b
)
start "" papa.exe
