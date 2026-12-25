#!/bin/bash

set -e
set -o pipefail

trap 'echo "BUILD ERROR (line $LINENO)" >&2' ERR

if [ "$(uname)" != "Linux" ] && [ "$(uname)" != "Darwin" ]; then
    echo "ERROR: OS NOT SUPPORTED" >&2
    exit 1
fi

MODE=$1
CLEAN=1

case "$MODE" in
    dev)
        CLEAN=0
        TYPE=Debug
        ;;
    debug)
        TYPE=Debug
        ;;
    release)
        TYPE=Release
        ;;
    *)
        echo "ERROR: INVALID BUILD OPTION" >&2
        echo "SELECT FROM: dev, debug, release" >&2
        exit 1
        ;;
esac

for cmd in cmake ninja arm-none-eabi-gcc; do
    if ! command -v "$cmd" >/dev/null 2>&1; then
        echo "ERROR: MISSING TOOL: $cmd" >&2
        exit 1
    fi
done

if [ -z "$PICO_SDK_PATH" ]; then
    echo "ERROR: 'PICO_SDK_PATH' IS NOT SET" >&2
    exit 1
fi

mkdir -p bin

if [ -d "build" ] && [ "$CLEAN" = 1 ]; then
    rm -rf build
fi

echo "BUILD STARTED"

cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE="$TYPE"
cmake --build build -j

if [ ! -f "build/device.uf2" ]; then
    echo "EXPECTED OUTPUT 'build/device.uf2' NOT FOUND" >&2
    exit 1
fi

cp -f build/device.uf2 bin/

echo "BUILD COMPLETE"