@echo off
@setlocal enableextensions
@cd /d "%~dp0"

rem Get the current directory path
for %%A in ("%~dp0.") do (
    set "currentDir=%%~fA"
)

echo Delete and Create the "release" folder and its contents
rd /S /Q "release_simple"
rd /S /Q "publish_simple"
rd /S /Q "build_simple"
mkdir publish_simple
mkdir release_simple
mkdir build_simple

echo Folders are Recreated successfully.

echo Testing Application with Coverage
echo Configure CMAKE
call cmake -B build_simple -DCMAKE_BUILD_TYPE=Debug -G "Visual Studio 17 2022" -DCMAKE_INSTALL_PREFIX:PATH=publish_simple
echo Build CMAKE Debug/Release
call cmake --build build_simple --config Debug -j4
call cmake --build build_simple --config Release -j4
call cmake --install build_simple --strip
echo Test CMAKE
cd build_simple
call ctest -C Debug --output-on-failure
cd ..

echo Running Test Executable

call .\publish_simple\bin\utility_tests.exe
call .\publish_simple\bin\carmaintenance_tests.exe
call .\publish_simple\bin\carmaintenanceapp_simple.exe

echo Files and folders copied successfully.

echo Package Publish Windows Binaries
tar -czvf release\windows-publish-binaries.tar.gz -C publish .

echo Package Publish Windows Binaries
call robocopy src\utility\header "build_simple\build\Release" /E
call robocopy src\carmaintenance\header "build_simple\build\Release" /E
call robocopy src\carmaintenanceapp\header "build_simple\build\Release" /E
tar -czvf release_simple\windows-release-binaries.tar.gz -C build_simple\build\Release .

echo Package Publish Debug Windows Binaries
call robocopy src\utility\header "build_simple\build\Debug" /E
call robocopy src\carmaintenance\header "build_simple\build\Debug" /E
call robocopy src\carmaintenanceapp\header "build_simple\build\Debug" /E
tar -czvf release_simple\windows-debug-binaries.tar.gz -C build_simple\build\Debug .

echo ....................
echo Operation Completed!
pause