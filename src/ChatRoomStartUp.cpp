#include "Gui.hpp"
#include "Server/ServerStartUp.hpp"
#include "Client/ClientStartUp.hpp"
#include "ChatRoomStartUp.hpp"
#include "../Dependencies/imgui/misc/cpp/imgui_stdlib.h"

#include <print>

void ChatRoomStartUp::IntroductionView() {
    ImGui::SetNextWindowPos(ImVec2(0.0f, MainMeasurements::menu_bar_height_));
    ImGui::SetNextWindowSize(ImVec2(MainMeasurements::displaySize().x, MainMeasurements::text_box_main_view_height_()));
    ImGui::Begin("Intro", nullptr, ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoScrollbar
        | ImGuiWindowFlags_NoBringToFrontOnFocus);

    ImGui::SetCursorPos(ImVec2(MainMeasurements::introduction_buttons_pos_x_(), MainMeasurements::introduction_buttons_pos_y_()));
    if(ImGui::Button("Start chatroom", ImVec2(300.0f, 125.0f))) {
        chat_room_flags._is_create_chat_room_event = true;
        chat_room_flags._toggle_chat_room_name_input_popup = true;
    }
    
    ImGui::SameLine();
    if(ImGui::Button("Join chatroom", ImVec2(300.0f, 125.0f))) {
        chat_room_flags._is_join_chat_room_event = true;
        chat_room_flags._toggle_chat_room_ip_input_popup = true;
    }
    
    ImGui::End();
}

bool ChatRoomStartUp::enterChatRoomName() {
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

    return true;
}

bool ChatRoomStartUp::enterPortNumber() {
    if(chat_room_flags._toggle_chat_room_port_number_input_popup) {
        ImGui::OpenPopup("Chatroom port");
        chat_room_flags._toggle_chat_room_port_number_input_popup = false;
    }

    if(ImGui::BeginPopupModal("Chatroom port")) {
        if(ImGui::InputInt("##", &text_box_data.port, 1, 100, ImGuiInputTextFlags_EnterReturnsTrue)) {
            view_flags._toggle_introduction_view = false;
            std::println("PORT: {}", text_box_data.port);
            ImGui::CloseCurrentPopup();

            if(chat_room_flags._is_join_chat_room_event) {
                chat_room_flags._toggle_start_connection_client = true;
                chat_room_flags._is_join_chat_room_event = false;
            } else if(chat_room_flags._is_create_chat_room_event) {
                chat_room_flags._toggle_start_connection_server = true;
                chat_room_flags._is_create_chat_room_event = false;
            }
        }

        ImGui::EndPopup();
    }

    return true;
}

bool ChatRoomStartUp::enterIP() {
    if(chat_room_flags._toggle_chat_room_ip_input_popup) {
        ImGui::OpenPopup("Chatroom IP");
        chat_room_flags._toggle_chat_room_ip_input_popup = false;
    }

    if(ImGui::BeginPopupModal("Chatroom IP")) {
        if(ImGui::InputTextWithHint("##", "Enter IP", &text_box_data.ip, ImGuiInputTextFlags_EnterReturnsTrue)) {
            std::println("{}", text_box_data.ip);
            chat_room_flags._toggle_chat_room_port_number_input_popup = true;    
            ImGui::CloseCurrentPopup();
        }

        ImGui::EndPopup();
    }

    return true;
}

void ChatRoomStartUp::startConnectionServer() {
    if(!chat_room_flags._toggle_start_connection_server) {
        return;
    }

    Server server(text_box_data.port);
    chat_room_flags._toggle_start_connection_server = false;
}

void ChatRoomStartUp::startConnectionClient() {
    if(!chat_room_flags._toggle_start_connection_client) {
        return;
    }

    Client client(text_box_data.ip, text_box_data.port);
    chat_room_flags._toggle_start_connection_client = false;
}