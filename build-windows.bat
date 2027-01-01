@echo off
setlocal
where cmake >nul 2>nul || (echo CMake is missing. Install CMake 3.22+ and add it to PATH.& exit /b 1)
cmake -S . -B build -A x64 -DCMAKE_BUILD_TYPE=Release || exit /b 1
cmake --build build --config Release --target SakuraCrush_VST3 || exit /b 1
echo.
echo Build finished. Look in build\SakuraCrush_artefacts\Release\VST3\
pause
