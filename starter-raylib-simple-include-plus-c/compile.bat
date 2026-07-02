@echo off
title Raylib Build
cls

echo ===================================
echo         RAYLIB BUILD
echo ===================================
echo.

set RAYLIB_PATH=C:\raylib\raylib
set COMPILER=C:\raylib\w64devkit\bin
set SIMPLE_HEADER=.

set PATH=%COMPILER%;%PATH%

cd /d "%~dp0"

if exist main.exe del main.exe

echo [1/2] Compiling...
gcc object.c main.c  -o main.exe ^
-I%RAYLIB_PATH%\src ^
-I%SIMPLE_HEADER% ^
-L%RAYLIB_PATH%\src ^
-lraylib ^
-lopengl32 ^
-lgdi32 ^
-lwinmm ^
-lshcore ^
-lws2_32

if errorlevel 1 (
    echo.
    echo ===================================
    echo BUILD FAILED
    echo ===================================
    pause
    exit /b
)

echo.
echo ===================================
echo BUILD SUCCESS
echo ===================================
echo.

echo [2/2] Running...
main.exe