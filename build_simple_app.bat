@echo off
REM Build script for simplified Car Maintenance App with SQLite
REM Windows Version

echo ========================================
echo Building Simplified Car Maintenance App
echo ========================================

REM Create build directory
if not exist "build_simple" mkdir build_simple
cd build_simple

REM Configure with CMake using the simple CMakeLists
echo.
echo Configuring project...
cmake -S .. -B . -DCMAKE_BUILD_TYPE=Release

if %ERRORLEVEL% NEQ 0 (
    echo ERROR: CMake configuration failed!
    echo.
    echo Trying with explicit file...
    cmake .. -DCMAKE_BUILD_TYPE=Release
)

if %ERRORLEVEL% NEQ 0 (
    echo ERROR: CMake configuration failed!
    pause
    exit /b 1
)

REM Build the project
echo.
echo Building project...
cmake --build . --config Release

if %ERRORLEVEL% NEQ 0 (
    echo ERROR: Build failed!
    pause
    exit /b 1
)

echo.
echo ========================================
echo Build completed successfully!
echo Executable location: build_simple\build\Release\carmaintenanceapp_simple.exe
echo ========================================
echo.

REM Ask if user wants to run the app
set /p RUN="Do you want to run the application now? (Y/N): "
if /i "%RUN%"=="Y" (
    echo.
    echo Running Car Maintenance App...
    echo.
    .\build\Release\carmaintenanceapp_simple.exe
)

pause
