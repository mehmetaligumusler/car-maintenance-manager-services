@echo off
@setlocal enableextensions
@cd /d "%~dp0"

rem Get the current directory path
for %%A in ("%~dp0.") do (
    set "currentDir=%%~fA"
)

echo Create the "release" folder and its contents
mkdir publish_simple
mkdir release_simple
mkdir build_simple

echo Create the "docs" folder and its contents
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

rem Create the "site" folder and its contents
mkdir site

rem Folders are Recreated successfully.

rem Generate Documentation
set STRIP_FROM_PATH=%currentDir%

rem Generate HTML/LATEX/RTF/XML Documentation for Library (No Source Code Only Headers)
call doxygen DoxyfileLibWin

rem Generate HTML/LATEX/RTF/XML Documentation for Unit Tests (Test Sources and Test Data Sets)
call doxygen DoxyfileTestWin

rem Not: coverxygen uses doxygen xml output for coverage

rem Run Documentation Coverage Data Collector for Library (No Source Code Only Headers)
call python -m coverxygen --xml-dir ./docs/doxygenlibwin/xml --src-dir ./ --format lcov --output ./docs/coverxygenlibwin/lcov_doxygen_lib_win.info

rem Run Documentation Coverage Data Collector for Unit Tests (Test Sources and Test Data Sets)
call python -m coverxygen --xml-dir ./docs/doxygentestwin/xml --src-dir ./ --format lcov --output ./docs/coverxygentestwin/lcov_doxygen_test_win.info

:: ==============================================================
:: DOC COVERAGE REPORTS (REPORTGENERATOR)
:: ==============================================================
echo Generating Documentation Coverage HTML (Library)...
call reportgenerator "-title:Car Maintenance Library Documentation Coverage Report (Windows)" "-reports:**/lcov_doxygen_lib_win.info" "-targetdir:docs/coverxygenlibwin" "-reporttypes:Html" "-filefilters:-*.md;-*.xml;-*[generated];-*build*" "-historydir:report_doc_lib_hist_win"
call reportgenerator "-reports:**/lcov_doxygen_lib_win.info" "-targetdir:assets/doccoveragelibwin" "-reporttypes:Badges" "-filefilters:-*.md;-*.xml;-*[generated];-*build*"

echo Run Documentation Coverage Report Generator for Unit Tests
call reportgenerator "-title:Car Maintenance Library Test Documentation Coverage Report (Windows)" "-reports:**/lcov_doxygen_test_win.info" "-targetdir:docs/coverxygentestwin" "-reporttypes:Html" "-filefilters:-*.md;-*.xml;-*[generated];-*build*" "-historydir:report_doc_test_hist_win"
call reportgenerator "-reports:**/lcov_doxygen_test_win.info" "-targetdir:assets/doccoveragetestwin" "-reporttypes:Badges" "-filefilters:-*.md;-*.xml;-*[generated];-*build*"

rem Testing Application with Coverage
rem Configure CMAKE
call cmake -B build_simple -DCMAKE_BUILD_TYPE=Debug -G "Visual Studio 17 2022" -DCMAKE_INSTALL_PREFIX:PATH=publish_simple
rem Build CMAKE Debug/Release
call cmake --build build_simple --config Debug -j4
call cmake --build build_simple --config Release -j4
rem Test CMAKE
start "Install Debug" cmake --install build_simple --config Debug --strip
start "Install Release" cmake --install build_simple --config Release --strip
cd build_simple
rem Test are already run with OpenCppCoverage...
rem call ctest -C Debug -j4 --output-on-failure --output-log test_results_windows.log
call ctest -C Debug -j4 --output-junit testResults_windows.xml --output-log test_results_windows.log
call junit2html testResults_windows.xml testResults_windows.html
call copy testResults_windows.html "..\docs\testresultswin\index.html"
cd ..

rem Generate Test Coverage Data for Utility
call OpenCppCoverage.exe --export_type=binary:utility_tests_unit_win.cov --sources src\utility\src --sources src\utility\header --sources src\tests\utility -- build_simple\build\Debug\utility_tests.exe

rem Generate Test Coverage Data for Car Maintenance
call OpenCppCoverage.exe --export_type=binary:carmaintenance_tests_unit_win.cov --sources src\carmaintenance\src --sources src\carmaintenance\header --sources src\tests\carmaintenance -- build_simple\build\Debug\carmaintenance_tests.exe

rem Generate Test Coverage Data for Car Maintenance App and Combine Results
call OpenCppCoverage.exe --input_coverage=utility_tests_unit_win.cov --input_coverage=carmaintenance_tests_unit_win.cov --export_type=cobertura:carmaintenanceapp_unit_win_cobertura.xml --sources src\utility\src --sources src\utility\header --sources src\carmaintenance\src --sources src\carmaintenance\header --sources src\carmaintenanceapp\src --sources src\carmaintenanceapp\header --sources src\tests\utility --sources src\tests\carmaintenance -- build_simple\build\Debug\carmaintenanceapp_simple.exe

rem Generate Unit Test Coverage Report
call reportgenerator "-title:Car Maintenance Library Unit Test Coverage Report (Windows)" "-targetdir:docs/coveragereportlibwin" "-reporttypes:Html" "-reports:**/carmaintenanceapp_unit_win_cobertura.xml" "-sourcedirs:src/utility/src;src/utility/header;src/carmaintenance/src;src/carmaintenance/header;src/carmaintenanceapp/src;src/carmaintenanceapp/header;src/tests/utility;src/tests/carmaintenance" "-filefilters:-*minkernel\*;-*gtest*;-*a\_work\*;-*gtest-*;-*gtest.cc;-*gtest.h;-*build*" "-historydir:report_test_hist_win"
call reportgenerator "-targetdir:assets/codecoveragelibwin" "-reporttypes:Badges" "-reports:**/carmaintenanceapp_unit_win_cobertura.xml" "-sourcedirs:src/utility/src;src/utility/header;src/carmaintenance/src;src/carmaintenance/header;src/carmaintenanceapp/src;src/carmaintenanceapp/header;src/tests/utility;src/tests/carmaintenance" "-filefilters:-*minkernel\*;-*gtest*;-*a\_work\*;-*gtest-*;-*gtest.cc;-*gtest.h;-*build*"

rem Copy the "assets" folder and its contents to "docs" recursively
call robocopy assets "docs\assets" /E

rem Copy the "README.md" file to "docs\index.md"
call copy README.md "docs\index.md"

rem Files and folders copied successfully.

rem Package Publish Windows Binaries
tar -czvf release_simple\windows-publish-binaries.tar.gz -C publish_simple .

rem Package Publish Windows Binaries
call robocopy src\utility\header "build_simple\build\Release" /E
call robocopy src\carmaintenance\header "build_simple\build\Release" /E
call robocopy src\carmaintenanceapp\header "build_simple\build\Release" /E
tar -czvf release_simple\windows-release-binaries.tar.gz -C build_simple\build\Release .

rem Package Publish Debug Windows Binaries
call robocopy src\utility\header "build_simple\build\Debug" /E
call robocopy src\carmaintenance\header "build_simple\build\Debug" /E
call robocopy src\carmaintenanceapp\header "build_simple\build\Debug" /E
tar -czvf release_simple\windows-debug-binaries.tar.gz -C build_simple\build\Debug .

rem Package Publish Test Coverage Report
tar -czvf release_simple\windows-test-coverage-report.tar.gz -C docs\coveragereportlibwin .

rem Package Publish Library Doc Coverage Report
tar -czvf release_simple\windows-lib-doc-coverage-report.tar.gz -C docs\coverxygenlibwin .

rem Package Publish Unit Test Doc Coverage Report
tar -czvf release_simple\windows-test-doc-coverage-report.tar.gz -C docs\coverxygentestwin .

rem Package Publish Library Documentation
tar -czvf release_simple\windows-doxygen-lib-documentation.tar.gz -C docs\doxygenlibwin .

rem Package Publish Unit Test Documentation
tar -czvf release_simple\windows-doxygen-test-documentation.tar.gz -C docs\doxygentestwin .

rem Package Publish Test Results Report
tar -czvf release_simple\windows-test-results-report.tar.gz -C docs\testresultswin .

echo ....................
echo Operation Completed!
echo Coverage and documentation reports generated successfully!
echo ....................
pause
