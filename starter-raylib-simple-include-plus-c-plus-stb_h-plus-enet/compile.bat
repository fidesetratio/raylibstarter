@echo off
title Raylib Build
cls

echo ===================================
echo         RAYLIB BUILD
echo ===================================
echo.


set ROOT=%~dp0
set RAYLIB_PATH=C:\raylib\raylib
set COMPILER=C:\raylib\w64devkit\bin
set ENET_PATH=%ROOT%vendor\enet
set LIB_PATH=%ROOT%lib
set COMMON_PATH=%ROOT%common

set SIMPLE_HEADER=%COMMON_PATH%

set PATH=%COMPILER%;%PATH%

cd /d "%ROOT%"

if exist server.exe del server.exe

echo.
echo ===================================
echo Building Server...
echo ===================================

gcc server\main.c %COMMON_PATH%\*.c  -o server.exe ^
-I%RAYLIB_PATH%\src ^
-I%SIMPLE_HEADER% ^
-L%RAYLIB_PATH%\src ^
-I%ENET_PATH%\include ^
-L%LIB_PATH% ^
-lenet ^
-lraylib ^
-lopengl32 ^
-lgdi32 ^
-lwinmm ^
-lshcore ^
-lws2_32

if errorlevel 1 goto :error





echo.
echo ===================================
echo Building Client...
echo ===================================


gcc client\main.c %COMMON_PATH%\*.c  -o client.exe ^
-I%RAYLIB_PATH%\src ^
-I%SIMPLE_HEADER% ^
-L%RAYLIB_PATH%\src ^
-I%ENET_PATH%\include ^
-L%LIB_PATH% ^
-lenet ^
-lraylib ^
-lopengl32 ^
-lgdi32 ^
-lwinmm ^
-lshcore ^
-lws2_32

if errorlevel 1 goto :error




echo.
echo ===================================
echo BUILD SUCCESS
echo ===================================
echo.

echo [2/2] Running...
server.exe

:error
echo BUILD FAILED
pause