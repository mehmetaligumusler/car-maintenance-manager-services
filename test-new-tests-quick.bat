@echo off
@setlocal enableextensions
@cd /d "%~dp0"

echo ============================================================================
echo Quick Test Runner - New Tests Only
echo ============================================================================
echo This script tests ONLY the newly created test files:
echo   - diagnostic_test.cpp
echo   - component_test.cpp  
echo   - expense_test.cpp
echo   - fuel_test.cpp
echo ============================================================================
echo.

rem Create temporary build directory for quick tests
set QUICK_BUILD_DIR=build_quick_test
set QUICK_DB_DIR=quick_test_dbs

echo [1/5] Creating temporary build directory...
if exist %QUICK_BUILD_DIR% (
    echo Cleaning old quick test build...
    rmdir /s /q %QUICK_BUILD_DIR%
)
mkdir %QUICK_BUILD_DIR%

echo.
echo [2/5] Configuring CMake for quick test build...
cmake -B %QUICK_BUILD_DIR% -DCMAKE_BUILD_TYPE=Debug -G "Visual Studio 17 2022" -DCMAKE_INSTALL_PREFIX:PATH=publish_win
if errorlevel 1 (
    echo ERROR: CMake configuration failed!
    pause
    exit /b 1
)

echo.
echo [3/5] Building ONLY carmaintenance_tests.exe (Debug)...
cmake --build %QUICK_BUILD_DIR% --config Debug --target carmaintenance_tests -j4
if errorlevel 1 (
    echo ERROR: Build failed!
    echo.
    echo Please check the error messages above.
    echo Common issues:
    echo   - Missing includes
    echo   - Syntax errors
    echo   - Undefined references
    pause
    exit /b 1
)

echo.
echo [4/5] Running ONLY the new tests with filter...
echo Running: diagnostic_test.cpp tests...
%QUICK_BUILD_DIR%\build\Debug\carmaintenance_tests.exe --gtest_filter=*Diagnostic_* --gtest_color=yes
set DIAGNOSTIC_RESULT=%errorlevel%

echo.
echo Running: component_test.cpp tests...
%QUICK_BUILD_DIR%\build\Debug\carmaintenance_tests.exe --gtest_filter=*Component_* --gtest_color=yes
set COMPONENT_RESULT=%errorlevel%

echo.
echo Running: expense_test.cpp tests...
%QUICK_BUILD_DIR%\build\Debug\carmaintenance_tests.exe --gtest_filter=*Expense_* --gtest_color=yes
set EXPENSE_RESULT=%errorlevel%

echo.
echo Running: fuel_test.cpp tests...
%QUICK_BUILD_DIR%\build\Debug\carmaintenance_tests.exe --gtest_filter=*Fuel_* --gtest_color=yes
set FUEL_RESULT=%errorlevel%

echo.
echo [5/5] Cleaning up test database files...
if exist test_*.db (
    del /q test_*.db
    echo Test database files cleaned.
)

echo.
echo ============================================================================
echo TEST RESULTS SUMMARY
echo ============================================================================
if %DIAGNOSTIC_RESULT%==0 (
    echo [PASS] Diagnostic Tests
) else (
    echo [FAIL] Diagnostic Tests - %DIAGNOSTIC_RESULT% errors
)

if %COMPONENT_RESULT%==0 (
    echo [PASS] Component Tests
) else (
    echo [FAIL] Component Tests - %COMPONENT_RESULT% errors
)

if %EXPENSE_RESULT%==0 (
    echo [PASS] Expense Tests
) else (
    echo [FAIL] Expense Tests - %EXPENSE_RESULT% errors
)

if %FUEL_RESULT%==0 (
    echo [PASS] Fuel Tests
) else (
    echo [FAIL] Fuel Tests - %FUEL_RESULT% errors
)
echo ============================================================================
echo.

set /a TOTAL_ERRORS=%DIAGNOSTIC_RESULT%+%COMPONENT_RESULT%+%EXPENSE_RESULT%+%FUEL_RESULT%

if %TOTAL_ERRORS%==0 (
    echo ========================================
    echo ALL NEW TESTS PASSED! ✓
    echo ========================================
    echo.
    echo You can now run the full test suite with: 8-build-test-windows.bat
) else (
    echo ========================================
    echo SOME TESTS FAILED! ✗
    echo Total Errors: %TOTAL_ERRORS%
    echo ========================================
    echo.
    echo Please fix the errors above before running full test suite.
)

echo.
echo Press any key to exit...
pause >nul

