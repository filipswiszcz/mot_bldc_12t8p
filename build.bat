@echo off
setlocal

set "mode=%~1"
set "clean=1"

if "%mode%"=="dev" goto dev
if "%mode%"=="debug" goto debug
if "%mode%"=="release" goto release

echo ERROR: INVALID BUILD OPTION >&2
echo SELECT FROM: dev, debug, release >&2
exit /b 1

:dev
set "clean=0"
set "type=Debug"
goto check

:debug
set "type=Debug"
goto check

:release
set "type=Release"

:check
for %%T in (cmake ninja arm-none-eabi-gcc) do (
    where %%T >nul 2>&1
    if errorlevel 1 (
        echo ERROR: MISSING TOOL: %%T >&2
        exit /b 1
    )
)

if not defined PICO_SDK_PATH (
    echo ERROR: 'PICO_SDK_PATH' IS NOT SET >&2
    exit /b 1
)

:compile
if not exist bin mkdir bin
if "%clean%"=="1" if exist build rmdir /s /q build

echo BUILD STARTED

cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=%type%
if errorlevel 1 goto error

cmake --build build
if errorlevel 1 goto error

if not exist build\device.uf2 (
    echo ERROR: EXPECTED OUTPUT 'build\device.uf2' NOT FOUND >&2
    exit /b 1
)

copy /y build\device.uf2 bin\ >nul
if errorlevel 1 goto error

echo BUILD COMPLETE
exit /b 0

:error
echo BUILD ERROR >&2
exit /b %errorlevel%