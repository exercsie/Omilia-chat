#include "Connection.hpp"
#include "Gui.hpp"
#include "SettingsView.hpp"
#include "Views.hpp"

#include <cstdlib>          // std::exit
#include <optional>         // std::optional
#include <string>           // std::string

void Views::MenuBarView() {
    if(ImGui::BeginMainMenuBar()) {
        if(ImGui::BeginMenu("More")) {
            if(ImGui::MenuItem("Settings")) {
                view_flags._toggle_settings_main_view = true;
            }
            
            if(ImGui::MenuItem("Exit")) {
                Connection::sendMessage(settings_buffer_flags._find_new_session_flag, sizeof(settings_buffer_flags._find_new_session_flag)); // tell other user to go to main menu
                Connection::closeConnection();
                std::exit(0);
            }

            ImGui::EndMenu();
        }

        Options::showFps();
        Options::showNumberOfActiveWindows();
        ImGui::EndMainMenuBar();
    }
}

void Views::SideBarView() {
    ImGui::SetNextWindowPos(ImVec2(0.0f, MainMeasurements::menu_bar_height_));
    ImGui::SetNextWindowSize(ImVec2(MainMeasurements::side_bar_width_(), MainMeasurements::side_bar_height_()));
    ImGui::Begin("Side bar", nullptr, ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoScrollbar 
        | ImGuiWindowFlags_NoBringToFrontOnFocus | ImGuiWindowFlags_NoTitleBar);

    if(ImGui::Button("Find a new chat")) {
        text_box_data.chatRoomName.clear();
        text_box_data.port = 0;
        Connection::sendMessage(settings_buffer_flags._find_new_session_flag, sizeof(settings_buffer_flags._find_new_session_flag)); // tell other user to go to main menu
        settings_flags._clear_chat = true;
        Connection::closeConnection();
        view_flags._toggle_introduction_view = true;
        optionalLogHandling(std::optional<std::string>("[SUCCESS] Chat exited successfully!"));
    }

    ImGui::End();
}

void Views::LogView() {
    if(!view_flags._toggle_log_view) {
        return;
    }

    ImGui::Begin("Logs", &view_flags._toggle_log_view);
    for(const auto& it : user_data.logs) {
        ImGui::TextUnformatted(it.c_str());
    }

    ImGui::End();
}