@echo off
REM Install SQLite3 for Windows using scoop or chocolatey

echo ========================================
echo Installing SQLite3 for Windows
echo ========================================

REM Check if scoop is installed
where scoop >nul 2>nul
if %ERRORLEVEL% EQU 0 (
    echo Scoop found! Installing SQLite via scoop...
    scoop install sqlite
    goto :done
)

REM Check if chocolatey is installed
where choco >nul 2>nul
if %ERRORLEVEL% EQU 0 (
    echo Chocolatey found! Installing SQLite via chocolatey...
    choco install sqlite -y
    goto :done
)

REM Manual installation instructions
echo.
echo Neither Scoop nor Chocolatey found.
echo.
echo Please install SQLite manually:
echo 1. Download SQLite from: https://www.sqlite.org/download.html
echo    - Download "sqlite-dll-win64-x64-*.zip" (DLL)
echo    - Download "sqlite-tools-win32-x86-*.zip" (Tools)
echo.
echo 2. Extract both files to C:\sqlite\
echo.
echo 3. Add C:\sqlite\ to your PATH environment variable
echo.
echo Alternative: Install a package manager first
echo    - Scoop: https://scoop.sh/
echo    - Chocolatey: https://chocolatey.org/
echo.
pause
exit /b 1

:done
echo.
echo ========================================
echo SQLite3 installed successfully!
echo ========================================
echo.
echo Testing SQLite installation...
sqlite3 --version

if %ERRORLEVEL% EQU 0 (
    echo SQLite is working correctly!
) else (
    echo Warning: SQLite might not be in PATH
    echo You may need to restart your command prompt
)

echo.
pause
