@echo off
g++ main.cpp primitives.cpp scene.cpp -o snake3d.exe -lfreeglut -lopengl32 -lglu32
if %errorlevel% equ 0 (
    start "" "snake3d.exe"
) else (
    pause
)