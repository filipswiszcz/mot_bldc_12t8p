@echo off

set "mode=%1"
set "clean=1"

if "%mode%"=="dev" goto dev
if "%mode%"=="debug" goto debug
if "%mode%"=="release" goto release

echo BUILD OPTIONS: dev, debug, release
goto eof

:dev
set "clean=0"
set "type=Debug"
goto compile

:debug
set "type=Debug"
goto compile

:release
set "type=Release"

:compile
if not exist bin mkdir bin
if exist build if "%clean%"=="1" rmdir /s /q build

cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=%type%
if %errorlevel% neq 0 goto error

cmake --build build
if %errorlevel% neq 0 goto error

copy /y build\device.uf2 bin\ >nul
echo BUILD COMPLETE
goto eof

:error
echo BUILD ERROR
exit /b %errorlevel%

:eof