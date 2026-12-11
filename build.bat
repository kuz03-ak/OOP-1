@echo off
cd /d "%~dp0"
echo Compiling Lab1...
g++ -std=c++17 -Wall -Wextra Game.cpp SinglePlayerGame.cpp MultiplayerGame.cpp main.cpp -o lab1.exe
if %ERRORLEVEL% EQU 0 (
    echo [OK] Build successful: lab1.exe
) else (
    echo [ERROR] Build failed!
)
pause
