#include "Views.hpp"
#include "Gui.hpp"
#include "SettingsView.hpp"

void Views::IntroductionView() {
    ImGui::SetNextWindowPos(ImVec2(0.0f, MainMeasurements::menu_bar_height_));
    ImGui::SetNextWindowSize(ImVec2(MainMeasurements::displaySize().x, MainMeasurements::text_box_main_view_height_()));
    ImGui::Begin("Intro", nullptr, ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoBringToFrontOnFocus);

    ImGui::SetCursorPos(ImVec2(MainMeasurements::introduction_buttons_pos_x_(), MainMeasurements::introduction_buttons_pos_y_()));
    if(ImGui::Button("Start chatroom", ImVec2(300.0f, 125.0f))) {
        chat_room_flags._toggle_chat_room_name_input_popup = true;
        //view_flags._toggle_introduction_view = false;
    }
    
    ImGui::SameLine();
    if(ImGui::Button("Join chatroom", ImVec2(300.0f, 125.0f))) {
        view_flags._toggle_introduction_view = false;
    }
    
    ImGui::End();
}

void Views::enterChatRoomName() {
    if(chat_room_flags._toggle_chat_room_name_input_popup) {
        ImGui::OpenPopup("Chatroom name");
        chat_room_flags._toggle_chat_room_name_input_popup = false;
    }

    bool close = true;
    if(ImGui::BeginPopupModal("Chatroom name", &close)) {
        if(ImGui::InputTextWithHint("##", "Enter chatroom name", text_box_data.chatRoomName, 
            sizeof(text_box_data.chatRoomName), ImGuiInputTextFlags_EnterReturnsTrue)) {
                view_flags._toggle_introduction_view = false;
                ImGui::CloseCurrentPopup();
            }
            
        ImGui::EndPopup();
    }
}

void Views::MenuBarView() {
    if(ImGui::BeginMainMenuBar()) {
        if(ImGui::BeginMenu("More")) {
            if(ImGui::MenuItem("Settings")) {
                view_flags._toggle_settings_main_view = true;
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
    ImGui::Begin("Side bar", nullptr, ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoBringToFrontOnFocus);

    ImGui::End();
}