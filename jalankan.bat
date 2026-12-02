@echo off
cd /d "%~dp0"
"C:\MinGW\bin\g++.exe" main.cpp primitives.cpp scene.cpp -o gosnake3d.exe -lfreeglut -lopengl32 -lglu32
if %errorlevel% equ 0 (
    start "" "%~dp0gosnake3d.exe"
) else (
    pause
)