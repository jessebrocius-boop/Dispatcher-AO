@echo off
setlocal
cd /d "%~dp0"

set "VSVARS="
for %%r in ("%ProgramFiles%" "%ProgramFiles(x86)%") do (
    for /f "delims=" %%i in ('where /r "%%~r\Microsoft Visual Studio\2022" vcvarsall.bat 2^>nul') do set "VSVARS=%%i"
)

if not defined VSVARS (
    echo [ERROR] vcvarsall.bat not found.
    exit /b 1
)

call "%VSVARS%" x64 || exit /b 1

if not exist build mkdir build
echo Date: %DATE% %TIME%
git rev-parse HEAD
git status --short

set "FLAGS=/O2 /std:c++17 /openmp:experimental /EHsc /I include /Fobuild\"
echo Flags: %FLAGS%

cl %FLAGS% src\scheduler_kernel.cpp /Febuild\dispatcher_node.exe || exit /b 1
cl %FLAGS% tests\test_modulation.cpp /Febuild\test_modulation.exe || exit /b 1

build\test_modulation.exe || (echo [FAIL] tests & exit /b 1)
build\dispatcher_node.exe || (echo [FAIL] kernel & exit /b 1)
echo [SUCCESS] Build and tests passed.
