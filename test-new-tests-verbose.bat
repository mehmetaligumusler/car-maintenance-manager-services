@echo off
@setlocal enableextensions
@cd /d "%~dp0"

echo ============================================================================
echo Quick Test Runner - New Tests VERBOSE MODE
echo ============================================================================
echo This script provides detailed output for debugging test issues.
echo ============================================================================
echo.

rem Create temporary build directory
set QUICK_BUILD_DIR=build_quick_test
set TEST_LOG=quick_test_results.log

echo [INFO] Starting quick test run at %DATE% %TIME% > %TEST_LOG%
echo. >> %TEST_LOG%

echo [1/6] Cleaning previous build...
if exist %QUICK_BUILD_DIR% (
    rmdir /s /q %QUICK_BUILD_DIR%
    echo   - Removed old build directory
)
mkdir %QUICK_BUILD_DIR%
echo   - Created fresh build directory
echo.

echo [2/6] Configuring CMake...
echo [CMAKE] Configuration started >> %TEST_LOG%
cmake -B %QUICK_BUILD_DIR% -DCMAKE_BUILD_TYPE=Debug -G "Visual Studio 17 2022" >> %TEST_LOG% 2>&1
if errorlevel 1 (
    echo ERROR: CMake configuration failed!
    echo See %TEST_LOG% for details.
    type %TEST_LOG%
    pause
    exit /b 1
)
echo   - CMake configured successfully
echo.

echo [3/6] Building tests...
echo [BUILD] Build started >> %TEST_LOG%
cmake --build %QUICK_BUILD_DIR% --config Debug --target carmaintenance_tests -j4 >> %TEST_LOG% 2>&1
if errorlevel 1 (
    echo ERROR: Build failed!
    echo.
    echo ========== BUILD LOG (Last 50 lines) ==========
    powershell -Command "Get-Content %TEST_LOG% -Tail 50"
    echo ===============================================
    echo.
    echo Full log saved to: %TEST_LOG%
    pause
    exit /b 1
)
echo   - Build completed successfully
echo.

echo [4/6] Counting new tests...
%QUICK_BUILD_DIR%\build\Debug\carmaintenance_tests.exe --gtest_list_tests --gtest_filter=*Diagnostic_*:*Component_*:*Expense_*:*Fuel_* > test_list.txt 2>&1
findstr /C:"Diagnostic_" /C:"Component_" /C:"Expense_" /C:"Fuel_" test_list.txt > test_count.txt
for /f %%C in ('find /c /v "" ^< test_count.txt') do set TEST_COUNT=%%C
echo   - Found %TEST_COUNT% new tests to run
echo.

echo [5/6] Running tests with detailed output...
echo.
echo ============================================================================
echo DIAGNOSTIC TESTS
echo ============================================================================
%QUICK_BUILD_DIR%\build\Debug\carmaintenance_tests.exe --gtest_filter=*Diagnostic_* --gtest_color=yes
set DIAGNOSTIC_RESULT=%errorlevel%
echo.

echo ============================================================================
echo COMPONENT TESTS  
echo ============================================================================
%QUICK_BUILD_DIR%\build\Debug\carmaintenance_tests.exe --gtest_filter=*Component_* --gtest_color=yes
set COMPONENT_RESULT=%errorlevel%
echo.

echo ============================================================================
echo EXPENSE TESTS
echo ============================================================================
%QUICK_BUILD_DIR%\build\Debug\carmaintenance_tests.exe --gtest_filter=*Expense_* --gtest_color=yes
set EXPENSE_RESULT=%errorlevel%
echo.

echo ============================================================================
echo FUEL TESTS
echo ============================================================================
%QUICK_BUILD_DIR%\build\Debug\carmaintenance_tests.exe --gtest_filter=*Fuel_* --gtest_color=yes
set FUEL_RESULT=%errorlevel%
echo.

echo [6/6] Cleanup...
if exist test_*.db (
    del /q test_*.db
    echo   - Cleaned test database files
)
if exist test_list.txt del test_list.txt
if exist test_count.txt del test_count.txt
echo.

echo ============================================================================
echo FINAL RESULTS
echo ============================================================================
set /a TOTAL_ERRORS=%DIAGNOSTIC_RESULT%+%COMPONENT_RESULT%+%EXPENSE_RESULT%+%FUEL_RESULT%

echo.
echo Test Group         Status      Error Code
echo --------------------------------------------------
if %DIAGNOSTIC_RESULT%==0 (
    echo Diagnostic         [PASS]      0
) else (
    echo Diagnostic         [FAIL]      %DIAGNOSTIC_RESULT%
)

if %COMPONENT_RESULT%==0 (
    echo Component          [PASS]      0
) else (
    echo Component          [FAIL]      %COMPONENT_RESULT%
)

if %EXPENSE_RESULT%==0 (
    echo Expense            [PASS]      0
) else (
    echo Expense            [FAIL]      %EXPENSE_RESULT%
)

if %FUEL_RESULT%==0 (
    echo Fuel               [PASS]      0
) else (
    echo Fuel               [FAIL]      %FUEL_RESULT%
)
echo --------------------------------------------------
echo.

if %TOTAL_ERRORS%==0 (
    echo ========================================
    echo ✓ SUCCESS: ALL %TEST_COUNT% TESTS PASSED!
    echo ========================================
    echo.
    echo Next steps:
    echo   1. Run full test suite: 8-build-test-windows.bat
    echo   2. Check coverage report in docs/coveragereportlibwin/
) else (
    echo ========================================
    echo ✗ FAILED: %TOTAL_ERRORS% TEST GROUPS HAVE ERRORS
    echo ========================================
    echo.
    echo Troubleshooting:
    echo   1. Check error messages above
    echo   2. Review build log: %TEST_LOG%
    echo   3. Fix errors and run this script again
)

echo.
echo Test run completed at %DATE% %TIME%
echo Full log saved to: %TEST_LOG%
echo.
pause

