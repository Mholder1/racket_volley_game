#!/usr/bin/env bash

SCRIPT_DIR=$( cd -- "$( dirname -- "${BASH_SOURCE[0]}" )" &> /dev/null && pwd )

cd $SCRIPT_DIR

mkdir -p build

gcc -I./libs/raylib/build/raylib/include/ -L./libs/raylib/build/ -lraylib -o build/Game src/first_window.c 
