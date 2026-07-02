@echo off
setlocal EnableDelayedExpansion

REM ============================================
REM CONFIG
REM ============================================
set REPO_URL=https://github.com/fidesetratio/raylibstarter.git
set COUNTER_FILE=.git_counter

REM ============================================
REM GET DATE
REM ============================================
for /f %%i in ('powershell -NoProfile -Command "Get-Date -Format dd-MM-yyyy"') do set TODAY=%%i

REM ============================================
REM FIRST RUN
REM ============================================
if not exist ".git" (

    echo Initializing repository...

    git init
    git add .
    git commit -m "Initial commit"

    git branch -M main

    git remote remove origin >nul 2>nul
    git remote add origin %REPO_URL%

    git push -u origin main

    echo 1 > %COUNTER_FILE%

    set BRANCH=001-%TODAY%

    git checkout -b !BRANCH!
    git push -u origin !BRANCH!

    echo.
    echo Created: !BRANCH!
    pause
    exit /b
)

REM ============================================
REM CURRENT BRANCH
REM ============================================
for /f %%i in ('git branch --show-current') do set CURRENT=%%i

echo Current Branch: %CURRENT%

if /I "%CURRENT%"=="main" (
    echo ERROR: You are on main. Switch to feature branch first.
    pause
    exit /b
)

REM ============================================
REM COMMIT
REM ============================================
git add .

git diff --cached --quiet
if errorlevel 1 (
    git commit -m "Finish %CURRENT%"
)

REM ============================================
REM MERGE TO MAIN
REM ============================================
git checkout main
git merge %CURRENT%
git push origin main

REM ============================================
REM LOAD COUNTER
REM ============================================
set /p NUM=<%COUNTER_FILE%
set /a NUM+=1
echo %NUM% > %COUNTER_FILE%

REM ============================================
REM FORMAT NUMBER (3 DIGIT)
REM ============================================
if %NUM% LSS 10 (
    set PREFIX=00%NUM%
) else if %NUM% LSS 100 (
    set PREFIX=0%NUM%
) else (
    set PREFIX=%NUM%
)

REM ============================================
REM CREATE NEXT BRANCH
REM ============================================
set BRANCH=%PREFIX%-%TODAY%

echo Next Branch: %BRANCH%

git checkout -b %BRANCH%
git push -u origin %BRANCH%

echo.
echo ============================================
echo DONE
echo Current Branch: %BRANCH%
echo ============================================

pause