@echo off
setlocal
cd /d "%~dp0"
cmake -S . -B build -G "Visual Studio 17 2022" -A x64 || goto fail
cmake --build build --config Release --parallel 3 || goto fail
ctest --test-dir build -C Release --output-on-failure || goto fail
echo Ready: build\Release\Aurevale.exe
pause
exit /b 0
:fail
echo Build or tests failed. Check CMake and Visual Studio 2022 Desktop development with C++.
pause
exit /b 1
