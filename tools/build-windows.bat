@echo off
cd /d "%~dp0.."
cmake --preset windows || exit /b 1
cmake --build --preset windows --parallel || exit /b 1
ctest --test-dir build/windows -C Release --output-on-failure || exit /b 1
cd build/windows
cpack -C Release || exit /b 1
