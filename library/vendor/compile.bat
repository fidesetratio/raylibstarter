@echo off
echo ============================
echo Build ENet -> libenet.a
echo ============================

set W64=C:\raylib\w64devkit\bin
set PATH=%W64%;%PATH%

cd /d %~dp0

del libenet.a 2>nul
del *.o 2>nul

echo.
echo Step 1: Compile objects...
gcc -c callbacks.c compress.c host.c list.c packet.c peer.c protocol.c win32.c -Iinclude

if errorlevel 1 (
    echo ERROR: compile failed
    pause
    exit /b
)

echo.
echo Step 2: Create static library...

"%W64%\ar.exe" rcs libenet.a ^
callbacks.o ^
compress.o ^
host.o ^
list.o ^
packet.o ^
peer.o ^
protocol.o ^
win32.o

if errorlevel 1 (
    echo ERROR: archive failed
    pause
    exit /b
)

echo.
echo ============================
echo SUCCESS: libenet.a created
echo ============================
pause