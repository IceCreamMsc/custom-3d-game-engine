@echo off
setlocal
cd /d "%~dp0"

set "TOOLS="
for %%D in ("%MINGW_BIN%" "C:\msys64\mingw64\bin" "C:\mingw64\bin" "%~d0\Tools\mingw64\bin") do if not defined TOOLS if not "%%~D"=="" if exist "%%~D\g++.exe" set "TOOLS=%%~D"
if defined TOOLS set "PATH=%TOOLS%;%PATH%"

set "MISSING="
for %%T in (git g++ ninja cmake) do where %%T >nul 2>nul || set "MISSING=%%T"
if defined MISSING goto missing

set "CAFLAG="
set "CA="
for /f "delims=" %%G in ('git --exec-path') do set "CA=%%G/../../etc/ssl/certs/ca-bundle.crt"
if exist "%CA%" set CAFLAG="-DCMAKE_TLS_CAINFO=%CA%"

if exist "build\CMakeCache.txt" goto configured
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release -DCMAKE_C_COMPILER=gcc -DCMAKE_CXX_COMPILER=g++ %CAFLAG%
if errorlevel 1 goto failed
goto build

:configured
cmake -S . -B build %CAFLAG%
if errorlevel 1 goto failed

:build
cmake --build build --parallel 4
if errorlevel 1 goto failed

echo.
echo Build finished. Start Builds\GameEngineLauncher.exe
set "RESULT=0"
goto end

:missing
echo.
echo Could not find %MISSING%. Install CMake, Ninja, MinGW GCC and Git, see README.md.
echo If GCC is installed somewhere else, set MINGW_BIN to the folder that contains g++.exe.
set "RESULT=1"
goto end

:failed
echo.
echo Build failed. Close the editor and launcher if they are open and try again.
echo If it still fails, delete the build folder and run this file again.
set "RESULT=1"

:end
if /i not "%~1"=="nopause" pause
exit /b %RESULT%
