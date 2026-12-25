#!/bin/bash

set -e

if [ "$(uname)" != "Linux" ] && [ "$(uname)" != "Darwin" ]; then
    echo "ERROR: OS NOT SUPPORTED"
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
        echo "ERROR: INVALID BUILD OPTION"
        echo "SELECT FROM: dev, debug, release" >&2
        exit 1
        ;;
esac

mkdir -p bin

if [ -d "build" ] && [ "$CLEAN" = 1 ]; then
    rm -rf build
fi

echo "BUILD STARTED"

cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE="$TYPE"
cmake --build build -j

if [ ! -f "build/device.utf2" ]; then
    echo "EXPECTED OUTPUT 'build/device.utf2' NOT FOUND" >&2
    exit 1
fi

cp -f build/device.utf2 bin/

echo "BUILD COMPLETE"