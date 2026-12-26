#include "ChatRoomStartUp.hpp"
#include "Gui.hpp"
#include "../Dependencies/imgui/misc/cpp/imgui_stdlib.h"

#include <print>            // std::println

void ChatRoomStartUp::IntroductionView() {
    ImGui::SetNextWindowPos(ImVec2(0.0f, MainMeasurements::menu_bar_height_));
    ImGui::SetNextWindowSize(ImVec2(MainMeasurements::displaySize().x, MainMeasurements::text_box_main_view_height_()));
    ImGui::Begin("Intro", nullptr, ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoScrollbar
        | ImGuiWindowFlags_NoBringToFrontOnFocus);

    ImGui::SetCursorPos(ImVec2(MainMeasurements::displaySize().x - 300.0f, MainMeasurements::menu_bar_height_));
    ImGui::Text("PORT %d", text_box_data.port);
    ImGui::SameLine();
    ImGui::Text("Chatroom name: %s", text_box_data.chatRoomName.data());

    ImGui::SetCursorPos(ImVec2(MainMeasurements::introduction_buttons_pos_x_(), MainMeasurements::introduction_buttons_pos_y_()));
    if(ImGui::Button("Start chatroom", ImVec2(300.0f, 125.0f))) {
        /* Instantly declare that this is a create chat room event
        * Check if the local username is empty
        * If so ask for a username
        * If not skip to entering chat room name 
        */
        chat_room_flags._is_create_chat_room_event = true;
        chat_room_flags._is_join_chat_room_event = false;

        if(user_data.localUserName.empty()) {
            chat_room_flags._toggle_enter_user_name_input_popup = true;
        } else {
            chat_room_flags._toggle_chat_room_name_input_popup = true;
        }
    }
    
    ImGui::SameLine();
    if(ImGui::Button("Join chatroom", ImVec2(300.0f, 125.0f))) {
        chat_room_flags._is_join_chat_room_event = true;
        chat_room_flags._is_create_chat_room_event = false;
        /* Check if username is empty
        * If so ask for a username
        * else skip to inputting the IP
        */
        if(user_data.localUserName.empty()) {
            chat_room_flags._toggle_enter_user_name_input_popup = true;
        } else {
            chat_room_flags._toggle_chat_room_ip_input_popup = true;
        }
    }

    ImGui::End();
}

bool ChatRoomStartUp::enterUsername() {
    if(chat_room_flags._toggle_enter_user_name_input_popup) {
        ImGui::OpenPopup("Username input");
        chat_room_flags._toggle_enter_user_name_input_popup = false;
    }

    bool close = true;
    ImGui::SetItemDefaultFocus();
    if(ImGui::BeginPopupModal("Username input", &close)) {
        ImGui::SetKeyboardFocusHere(); // Auto focus cursor on next popup
        while(true) {
            if(ImGui::InputTextWithHint("##", "Enter username", &user_data.usernameBuffer, ImGuiInputTextFlags_EnterReturnsTrue)) {
                if(user_data.usernameBuffer.empty()) {
                    continue;
                }

                user_data.localUserName = user_data.usernameBuffer;
                user_data.usernameBuffer.clear();
                std::println("Username: {}", user_data.localUserName);
                ImGui::CloseCurrentPopup();

                // When you enter your username check if it toggled via a join or create chat room event
                if(chat_room_flags._is_create_chat_room_event) {
                    chat_room_flags._toggle_chat_room_name_input_popup = true;
                }

                if(chat_room_flags._is_join_chat_room_event) {
                    chat_room_flags._toggle_chat_room_ip_input_popup = true;
                }
            }

            break;
        }

        ImGui::EndPopup();
    }

    return true;
}

bool ChatRoomStartUp::enterChatRoomName() {
    if(chat_room_flags._toggle_chat_room_name_input_popup) {
        ImGui::OpenPopup("Chatroom name");
        chat_room_flags._toggle_chat_room_name_input_popup = false;
    }

    bool close = true;
    if(ImGui::BeginPopupModal("Chatroom name", &close)) {
        ImGui::SetKeyboardFocusHere();
        if(ImGui::InputTextWithHint("##", "Enter chatroom name", &text_box_data.buffer, ImGuiInputTextFlags_EnterReturnsTrue)) {
            text_box_data.chatRoomName = text_box_data.buffer;
            text_box_data.buffer.clear();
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

    bool close = true;
    if(ImGui::BeginPopupModal("Chatroom port", &close)) {
        ImGui::SetKeyboardFocusHere();
        if(ImGui::InputInt("##", &text_box_data.port, 1, 100, ImGuiInputTextFlags_EnterReturnsTrue)) {
            view_flags._toggle_introduction_view = false;
            std::println("PORT: {}", text_box_data.port);
            ImGui::CloseCurrentPopup();

            if(chat_room_flags._is_join_chat_room_event) {
                chat_room_flags._toggle_start_connection_client = true;
                chat_room_flags._is_client = true;
                chat_room_flags._is_join_chat_room_event = false;
            } else if(chat_room_flags._is_create_chat_room_event) {
                chat_room_flags._toggle_start_connection_server = true;
                chat_room_flags._is_server = true;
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

    bool close = true;
    if(ImGui::BeginPopupModal("Chatroom IP", &close)) {
        ImGui::SetKeyboardFocusHere();
        if(ImGui::InputTextWithHint("##", "Enter IP", &text_box_data.ip, ImGuiInputTextFlags_EnterReturnsTrue)) {
            std::println("{}", text_box_data.ip);
            chat_room_flags._toggle_chat_room_port_number_input_popup = true;    
            ImGui::CloseCurrentPopup();
        }

        ImGui::EndPopup();
    }

    return true;
}