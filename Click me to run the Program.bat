@echo off
echo ========================================
echo   Compiling FinalProject.cpp...
echo ========================================
g++ -std=c++17 FinalProject.cpp -o FinalProject.exe

if %errorlevel% == 0 (
    echo.
    echo Compilation successful!
    echo ========================================
    echo   Running program...
    echo ========================================
    echo.
    FinalProject.exe
) else (
    echo.
    echo ERROR: Compilation failed!
    echo Please check the error messages above.
    pause
)

