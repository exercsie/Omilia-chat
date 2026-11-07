#include "Gui.hpp"
#include "Server/ServerStartUp.hpp"
#include "ChatRoomStartUp.hpp"

#include <print>

void ChatRoomStartUp::IntroductionView() {
    ImGui::SetNextWindowPos(ImVec2(0.0f, MainMeasurements::menu_bar_height_));
    ImGui::SetNextWindowSize(ImVec2(MainMeasurements::displaySize().x, MainMeasurements::text_box_main_view_height_()));
    ImGui::Begin("Intro", nullptr, ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoScrollbar
        | ImGuiWindowFlags_NoBringToFrontOnFocus);

    ImGui::SetCursorPos(ImVec2(MainMeasurements::introduction_buttons_pos_x_(), MainMeasurements::introduction_buttons_pos_y_()));
    if(ImGui::Button("Start chatroom", ImVec2(300.0f, 125.0f))) {
        chat_room_flags._toggle_chat_room_name_input_popup = true;
    }
    
    ImGui::SameLine();
    if(ImGui::Button("Join chatroom", ImVec2(300.0f, 125.0f))) {
        view_flags._toggle_introduction_view = false;
    }
    
    ImGui::End();
}

void ChatRoomStartUp::enterChatRoomName() {
    if(chat_room_flags._toggle_chat_room_name_input_popup) {
        ImGui::OpenPopup("Chatroom name");
        chat_room_flags._toggle_chat_room_name_input_popup = false;
    }

    bool close = true;
    if(ImGui::BeginPopupModal("Chatroom name", &close)) {
        if(ImGui::InputTextWithHint("##", "Enter chatroom name", text_box_data.chatRoomName, 
            sizeof(text_box_data.chatRoomName), ImGuiInputTextFlags_EnterReturnsTrue)) {
                std::println("Chatroom name {}", text_box_data.chatRoomName);
                chat_room_flags._toggle_chat_room_port_number_input_popup = true;
                ImGui::CloseCurrentPopup();
            }
            
        ImGui::EndPopup();
    }
}

void ChatRoomStartUp::enterPortNumber() {
    if(chat_room_flags._toggle_chat_room_port_number_input_popup) {
        ImGui::OpenPopup("Chatroom port");
        chat_room_flags._toggle_chat_room_port_number_input_popup = false;
    }

    if(ImGui::BeginPopupModal("Chatroom port")) {
        if(ImGui::InputInt("##", &text_box_data.port, 1, 100, ImGuiInputTextFlags_EnterReturnsTrue)) {
            chat_room_flags._toggle_start_connection = true;
            view_flags._toggle_introduction_view = false;
            Server server(text_box_data.port);
            std::println("PORT: {}", text_box_data.port);
            ImGui::CloseCurrentPopup();
        }

        ImGui::EndPopup();
    }
}