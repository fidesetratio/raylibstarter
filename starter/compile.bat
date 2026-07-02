@echo off
echo ============================
echo BUILD ENET RTS
echo ============================

set RAYLIB_PATH=C:\raylib\raylib
set ENET_PATH=C:\raylib\project\starter\vendor\enet
set LIB_PATH=C:\raylib\project\starter\lib
set COMPILER=C:\raylib\w64devkit\bin

set PATH=%COMPILER%;%PATH%

cd /d %~dp0

echo Cleaning...
del server.exe 2>nul
del client.exe 2>nul

echo ============================
echo BUILD SERVER
echo ============================
%COMPILER%\gcc server.c -o server.exe ^
-I%ENET_PATH%\include ^
-L%LIB_PATH% ^
-lenet ^
-lws2_32 ^
-lwinmm ^
-lraylib ^
-lopengl32 -lgdi32 -lshcore

if %errorlevel% neq 0 (
    echo SERVER BUILD FAILED
    pause
    exit /b
)

echo ============================
echo BUILD CLIENT
echo ============================
%COMPILER%\gcc main.c -o client.exe ^
-I%ENET_PATH%\include ^
-I%RAYLIB_PATH%\src ^
-L%LIB_PATH% ^
-lenet ^
-lraylib ^
-lopengl32 -lgdi32 -lwinmm -lshcore -lws2_32

if %errorlevel% neq 0 (
    echo CLIENT BUILD FAILED
    pause
    exit /b
)

echo ============================
echo DONE SUCCESS
echo ============================
pause