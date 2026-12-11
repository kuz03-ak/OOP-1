@echo off
cd /d "%~dp0"
if not exist lab1.exe (
    call build.bat
)
echo.
echo ==============================================
echo Running lab1.exe:
echo ==============================================
echo.
lab1.exe
echo.
echo ==============================================
pause
