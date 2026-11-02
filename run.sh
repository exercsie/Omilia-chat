#!/bin/bash
#Functions
configure() {
    cmake -S . -B Build -G Ninja
}

build() {
    cmake --build Build
}

run() {
    "./Build/Omilia_chat"
}

help() {
    echo ""
    echo "[CONSOLE] './run.sh' to build and run"
    echo "[CONSOLE] './run.sh build' to build"
    echo ""
}

#Error handling
if [[ "$#" -gt 1 ]]; then
    echo ""
    echo "[CONSOLE] Cannot have more than one argument"
    help
    exit 0
elif [[ "$1" != "build" && "$1" != "" ]]; then
    echo ""
    echo "[CONSOLE] Argument not found"
    help
fi

#Program
if [[ "$1" == "build" ]]; then
    echo ""
    echo "[CONSOLE] Configuring..."
    configure

    echo ""
    echo "[CONSOLE] Building Omilia Chat..."
    build

    echo ""
elif [[ "$1" == "" ]]; then
    echo ""
    echo "[CONSOLE] Configuring..."
    configure

    echo ""
    echo "[CONSOLE] Building Omilia Chat..."
    build
    
    echo ""
    echo "[CONSOLE] Running Omilia Chat..."
    run
    echo ""
fi