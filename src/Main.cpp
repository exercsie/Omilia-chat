#include "../Assets/Fonts/NotoSans/NotoSans.hpp"
#include "../Dependencies/imgui/backends/imgui_impl_glfw.h"
#include "../Dependencies/imgui/backends/imgui_impl_opengl3.h"
#include "../Dependencies/imgui/imgui.h"
#include "ChatRoomStartUp.hpp"
#include "Connection.hpp"
#include "Gui.hpp"
#include "SettingsView.hpp"
#include "TextBox.hpp"
#include "Views.hpp"

#include <GLFW/glfw3.h>         // gl apis

int main() {
    glfwInit();

    // Start maximised
    //glfwWindowHint(GLFW_MAXIMIZED, GLFW_TRUE);

    GLFWwindow* window = glfwCreateWindow(960, 540, "TEST GUI", nullptr, nullptr);

    glfwMakeContextCurrent(window);

    ImGui::CreateContext();

    ImGui::GetStyle().Colors[ImGuiCol_ModalWindowDimBg] = ImVec4(0, 0, 0, 0);

    ImGuiIO& io = ImGui::GetIO();

    // Load custom fonts
    ImFont* notoSansFont = Style::staticFontLoader(NotoSans_Regular_ttf, NotoSans_Regular_ttf_len, 25.0f);
    //ImFont* newFont = staticFontLoader(NewFont_Regular_ttf, NewFont_Regular_ttf_len, x.yf);

    // default ImGui font
    ImFontConfig cfg;
    cfg.SizePixels = 25.0f;
    ImFont* defaultImGuiFont = io.Fonts->AddFontDefault(&cfg);

    // Set default font
    io.FontDefault = notoSansFont;

    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init("#version 130");

    while(!glfwWindowShouldClose(window)) {
        glfwPollEvents();

        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();

        if(view_flags._toggle_introduction_view) {
            ChatRoomStartUp::IntroductionView();
        }
        
        // Views
        Views::MenuBarView();
        Views::SideBarView();
        Views::LogView();

        // Chatroom start up
        optionalLogHandling(ChatRoomStartUp::enterUsername());
        optionalLogHandling(ChatRoomStartUp::enterChatRoomName());
        optionalLogHandling(ChatRoomStartUp::enterPortNumber());
        optionalLogHandling(ChatRoomStartUp::enterIP());
        Connection::startConnectionServer();
        Connection::startConnectionClient();
        TextBox::TextBoxMainView();
        Settings::SettingsMainView();
        optionalLogHandling(Options::clearChat());
        optionalLogHandling(Options::findNewSession());

        ImGui::Render();
        glClear(GL_COLOR_BUFFER_BIT);
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
        glfwSwapBuffers(window);
    }

    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();

    glfwDestroyWindow(window);
    glfwTerminate();
}