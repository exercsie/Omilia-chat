#!/bin/bash
omiliaChat="Build/Omilia_chat"

#Functions
configure() {
    cmake -S . -B Build -G Ninja
}

build() {
    cmake --build Build
}

run() {
    # check file exists
    if [[ -f "$omiliaChat" ]]; then
        # check file is executable
        if [[ -x "$omiliaChat" ]]; then
            "./Build/Omilia_chat"
        else
            echo ""
            echo "[ERROR] Please give Omilia_chat execute permissions"
            echo "[CONSOLE] 'chmod +x Build/Omilia_chat'"
        fi
    else
        echo ""
        echo "[ERROR] Please run './run.sh build' first"
    fi
}

help() {
    echo ""
    echo "[CONSOLE] './run.sh' to build and run"
    echo "[CONSOLE] './run.sh build' to build"
    echo "[CONSOLE] './run.sh run' to run"
    echo ""
}

#Error handling
if [[ "$#" -gt 1 ]]; then
    echo ""
    echo "[CONSOLE] Cannot have more than one argument"
    help
    exit 0 # exit early 
elif [[ "$1" != "build" && "$1" != "" && "$1" != "run" ]]; then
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
elif [[ "$1" == "run" ]]; then
    echo ""
    echo "[CONSOLE] Running Omilia Chat..."
    run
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