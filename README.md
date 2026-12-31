# Omilia chat

## Dependencies
- Dear ImGui (Installed as submodule): Graphics User Interface.
- GLFW: creates window.
- OpenGL: Renders GUI.
- CMake: Generates build files.
- Ninja: Used by CMake to build the project.

## Install GLFW and OpenGL files:
### Fedora
```
sudo dnf install cmake ninja-build glfw-devel mesa-libGL-devel
```

### Arch
```
sudo pacman -S cmake ninja glfw mesa libglvnd
```

### Debian
```
sudo apt install cmake ninja-build libglfw3-dev libgl1-mesa-dev
```

## Install
```
git clone --recurse-submodules https://github.com/exercsie/Omilia-chat
```

## Run
```
cd Omilia-chat
./run.sh
```
