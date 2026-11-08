cmake_minimum_required(VERSION 3.20)
project(Omilia_chat)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(glfw3 REQUIRED)
find_package(OpenGL REQUIRED)

set(IMGUI_DIR ${CMAKE_SOURCE_DIR}/Dependencies/imgui)

add_executable(Omilia_chat
        src/Main.cpp
        Assets/Fonts/NotoSans/NotoSans.hpp
        src/Gui.hpp
        src/Views.cpp
        src/Views.hpp
        ${IMGUI_DIR}/imgui.cpp
        ${IMGUI_DIR}/imgui_draw.cpp
        ${IMGUI_DIR}/imgui_tables.cpp
        ${IMGUI_DIR}/imgui_widgets.cpp
        ${IMGUI_DIR}/backends/imgui_impl_glfw.cpp
        ${IMGUI_DIR}/backends/imgui_impl_opengl3.cpp
        ${IMGUI_DIR}/misc/cpp/imgui_stdlib.cpp
        src/SettingsView.cpp
        src/SettingsView.hpp
        src/TextBox.cpp
        src/TextBox.hpp
        src/Server/ServerStartUp.cpp
        src/Server/ServerStartUp.hpp
        src/Client/ClientStartUp.cpp
        src/Client/ClientStartUp.hpp
        src/ChatRoomStartUp.cpp
        src/ChatRoomStartUp.hpp
        src/Connection.hpp
        src/Connection.cpp
)

target_include_directories(Omilia_chat PRIVATE
        ${IMGUI_DIR}
        ${IMGUI_DIR}/backends
)

target_link_libraries(Omilia_chat PRIVATE glfw OpenGL::GL)