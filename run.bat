@echo off
echo ====================================
echo COMPILING ALL FILES FOR PRESENTATION...
echo ====================================

C:\msys64\ucrt64\bin\g++.exe src\*.cpp -Iinclude -o app.exe
if errorlevel 1 (
    echo ====================================
    echo COMPILATION FAILED.
    echo ====================================
    pause
    exit /b 1
)

echo ====================================
echo COMPILATION SUCCESSFUL! RUNNING APP:
echo ====================================
echo.

app.exe

pause
