@echo off
cd /d "%~dp0"
where cmake >nul 2>nul || (echo CMake not found. Run: winget install Kitware.CMake  then restart your PC. & pause & exit /b 1)
cmake -S . -B build -A x64 || goto fail
cmake --build build --config Release || goto fail
cmake --install build --config Release --prefix dist || goto fail
cd dist
start "" Nova2D.exe
exit /b 0
:fail
echo Build failed. Copy the text above and send it for help.
pause
exit /b 1
