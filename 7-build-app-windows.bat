@echo off
@setlocal enableextensions
@cd /d "%~dp0"

:: ==============================================================
:: GLOBAL PATH FIXES - ensures all tools are found
:: ==============================================================
set PATH=%PATH%;"C:\Program Files\OpenCppCoverage";"C:\ProgramData\chocolatey\bin";"%USERPROFILE%\.dotnet\tools"

:: ==============================================================
:: CAPTURE CURRENT DIRECTORY
:: ==============================================================
for %%A in ("%~dp0.") do (
    set "currentDir=%%~fA"
)

:: ==============================================================
:: CLEAN AND RECREATE FOLDERS
:: ==============================================================
echo Creating main folders...
mkdir publish_simple
mkdir release_simple
mkdir build_simple

echo Creating documentation folders...
mkdir docs
cd docs
mkdir coverxygenlibwin
mkdir coverxygentestwin
mkdir coveragereportlibwin
mkdir coveragereporttestwin
mkdir doxygenlibwin
mkdir doxygentestwin
mkdir testresultswin
cd ..

mkdir site
echo Folders recreated successfully.

:: ==============================================================
:: GENERATE DOXYGEN DOCUMENTATION
:: ==============================================================
echo Generating Doxygen documentation...
set STRIP_FROM_PATH=%currentDir%

echo Generating Library documentation...
call doxygen DoxyfileLibWin

echo Generating Unit Test documentation...
call doxygen DoxyfileTestWin

:: ==============================================================
:: DOCUMENTATION COVERAGE
:: ==============================================================
echo Running Coverxygen for Library...
call python -m coverxygen --xml-dir ./docs/doxygenlibwin/xml --src-dir ./ --format lcov --output ./docs/coverxygenlibwin/lcov_doxygen_lib_win.info

echo Running Coverxygen for Unit Tests...
call python -m coverxygen --xml-dir ./docs/doxygentestwin/xml --src-dir ./ --format lcov --output ./docs/coverxygentestwin/lcov_doxygen_test_win.info

:: ==============================================================
:: DOC COVERAGE REPORTS (REPORTGENERATOR)
:: ==============================================================
echo Generating Documentation Coverage HTML (Library)...
call reportgenerator ^
    "-title:Car Maintenance Library Documentation Coverage Report (Windows)" ^
    "-reports:**/lcov_doxygen_lib_win.info" ^
    "-targetdir:docs/coverxygenlibwin" ^
    "-reporttypes:Html" ^
    "-filefilters:-*.md;-*.xml;-*[generated];-*build*" ^
    "-historydir:report_doc_lib_hist_win"

call reportgenerator ^
    "-reports:**/lcov_doxygen_lib_win.info" ^
    "-targetdir:assets/doccoveragelibwin" ^
    "-reporttypes:Badges" ^
    "-filefilters:-*.md;-*.xml;-*[generated];-*build*"

echo Generating Documentation Coverage HTML (Tests)...
call reportgenerator ^
    "-title:Car Maintenance Test Documentation Coverage Report (Windows)" ^
    "-reports:**/lcov_doxygen_test_win.info" ^
    "-targetdir:docs/coverxygentestwin" ^
    "-reporttypes:Html" ^
    "-filefilters:-*.md;-*.xml;-*[generated];-*build*" ^
    "-historydir:report_doc_test_hist_win"

call reportgenerator ^
    "-reports:**/lcov_doxygen_test_win.info" ^
    "-targetdir:assets/doccoveragetestwin" ^
    "-reporttypes:Badges" ^
    "-filefilters:-*.md;-*.xml;-*[generated];-*build*"

:: ==============================================================
:: BUILD AND TEST
:: ==============================================================
echo Building project in DEBUG mode (for coverage)...
call cmake -B build_simple -DCMAKE_BUILD_TYPE=Debug -G "Visual Studio 17 2022" -DCMAKE_INSTALL_PREFIX:PATH=publish_simple
call cmake --build build_simple --config Debug -j4

echo Installing debug and release builds...
start "Install Debug" cmake --install build_simple --config Debug --strip
start "Install Release" cmake --install build_simple --config Release --strip

echo Running unit tests...
cd build_simple
call ctest -C Debug -j4 --output-junit testResults_windows.xml --output-log test_results_windows.log
call junit2html testResults_windows.xml testResults_windows.html
call copy testResults_windows.html "..\docs\testresultswin\index.html"
cd ..

:: ==============================================================
:: CODE COVERAGE (OpenCppCoverage)
:: ==============================================================
echo Generating code coverage with available tests...
call "C:\Program Files\OpenCppCoverage\OpenCppCoverage.exe" ^
    --sources src\carmaintenance\src ^
    --sources src\carmaintenance\header ^
    --modules build_simple\build\Debug ^
    --export_type binary:test_runtime_security.cov ^
    -- .\build_simple\build\Debug\test_runtime_security.exe

call "C:\Program Files\OpenCppCoverage\OpenCppCoverage.exe" ^
    --sources src\carmaintenance\src ^
    --sources src\carmaintenance\header ^
    --modules build_simple\build\Debug ^
    --export_type binary:test_hardening.cov ^
    -- .\build_simple\build\Debug\test_hardening.exe

call "C:\Program Files\OpenCppCoverage\OpenCppCoverage.exe" ^
    --sources src\carmaintenance\src ^
    --sources src\carmaintenance\header ^
    --modules build_simple\build\Debug ^
    --export_type binary:test_transport.cov ^
    -- .\build_simple\build\Debug\test_transport_security.exe

call "C:\Program Files\OpenCppCoverage\OpenCppCoverage.exe" ^
    --sources src\carmaintenance\src ^
    --sources src\carmaintenance\header ^
    --modules build_simple\build\Debug ^
    --export_type binary:test_storage.cov ^
    -- .\build_simple\build\Debug\test_storage_encryption.exe

echo Combining all coverage results...
call "C:\Program Files\OpenCppCoverage\OpenCppCoverage.exe" ^
    --input_coverage=test_runtime_security.cov ^
    --input_coverage=test_hardening.cov ^
    --input_coverage=test_transport.cov ^
    --input_coverage=test_storage.cov ^
    --sources src\carmaintenance\src ^
    --sources src\carmaintenance\header ^
    --modules build_simple\build\Debug ^
    --export_type cobertura:carmaintenanceapp_unit_win_cobertura.xml

:: ==============================================================
:: CODE COVERAGE REPORTS
:: ==============================================================
echo Generating HTML coverage reports...
call reportgenerator ^
    "-title:Car Maintenance Library Unit Test Coverage Report (Windows)" ^
    "-targetdir:docs/coveragereportlibwin" ^
    "-reporttypes:Html" ^
    "-reports:**/carmaintenanceapp_unit_win_cobertura.xml" ^
    "-sourcedirs:src/utility/src;src/utility/header;src/carmaintenance/src;src/carmaintenance/header;src/carmaintenanceapp/src;src/carmaintenanceapp/header;src/tests/utility;src/tests/carmaintenance" ^
    "-filefilters:-*minkernel\*;-*gtest*;-*a_work\*;-*gtest-*;-*gtest.cc;-*gtest.h;-*build*" ^
    "-historydir:report_test_hist_win"

call reportgenerator ^
    "-targetdir:assets/codecoveragelibwin" ^
    "-reporttypes:Badges" ^
    "-reports:**/carmaintenanceapp_unit_win_cobertura.xml" ^
    "-sourcedirs:src/utility/src;src/utility/header;src/carmaintenance/src;src/carmaintenance/header;src/carmaintenanceapp/src;src/carmaintenanceapp/header;src/tests/utility;src/tests/carmaintenance" ^
    "-filefilters:-*minkernel\*;-*gtest*;-*a_work\*;-*gtest-*;-*gtest.cc;-*gtest.h;-*build*"

:: ==============================================================
:: FINAL PACKAGING
:: ==============================================================
echo Copying assets and README...
call robocopy assets "docs\assets" /E
call copy README.md "docs\index.md"

echo Packaging deliverables...
tar -czvf release_simple\windows-publish-binaries.tar.gz -C publish_simple .
call robocopy src\utility\header "build_simple\build\Release" /E
call robocopy src\carmaintenance\header "build_simple\build\Release" /E
call robocopy src\carmaintenanceapp\header "build_simple\build\Release" /E
tar -czvf release_simple\windows-release-binaries.tar.gz -C build_simple\build\Release .
call robocopy src\utility\header "build_simple\build\Debug" /E
call robocopy src\carmaintenance\header "build_simple\build\Debug" /E
call robocopy src\carmaintenanceapp\header "build_simple\build\Debug" /E
tar -czvf release_simple\windows-debug-binaries.tar.gz -C build_simple\build\Debug .

tar -czvf release_simple\windows-test-coverage-report.tar.gz -C docs\coveragereportlibwin .
tar -czvf release_simple\windows-lib-doc-coverage-report.tar.gz -C docs\coverxygenlibwin .
tar -czvf release_simple\windows-test-doc-coverage-report.tar.gz -C docs\coverxygentestwin .
tar -czvf release_simple\windows-doxygen-lib-documentation.tar.gz -C docs\doxygenlibwin .
tar -czvf release_simple\windows-doxygen-test-documentation.tar.gz -C docs\doxygentestwin .
tar -czvf release_simple\windows-test-results-report.tar.gz -C docs\testresultswin .

echo ....................
echo Operation Completed!
echo Coverage and documentation reports generated successfully!
echo ....................
pause
