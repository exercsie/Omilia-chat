#include "../Dependencies/imgui/imgui.h"
#include "../Dependencies/imgui/misc/cpp/imgui_stdlib.h"
#include "ChatRoomStartUp.hpp"
#include "Gui.hpp"

#include <optional>         // std::optional
#include <print>            // std::println
#include <string>           // std::string

void ChatRoomStartUp::IntroductionView() {
    ImGui::SetNextWindowPos(ImVec2(0.0f, MainMeasurements::menu_bar_height_));
    ImGui::SetNextWindowSize(ImVec2(MainMeasurements::displaySize().x, MainMeasurements::text_box_main_view_height_()));
    ImGui::Begin("Intro", nullptr, ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoScrollbar
        | ImGuiWindowFlags_NoBringToFrontOnFocus | ImGuiWindowFlags_NoTitleBar);

    ImGui::SetCursorPos(ImVec2(MainMeasurements::displaySize().x - 300.0f, MainMeasurements::menu_bar_height_ - 25.0f));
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

        // Clear chatroom name if you switch from create chatroom input to join chatroom
        if(!text_box_data.chatRoomName.empty()) {
            text_box_data.chatRoomName.clear();
        }
    }

    ImGui::End();
}

std::optional<std::string> ChatRoomStartUp::enterUsername() {
    if(chat_room_flags._toggle_enter_user_name_input_popup) {
        ImGui::OpenPopup("Username input");
        chat_room_flags._toggle_enter_user_name_input_popup = false;
    }

    bool close = true;
    if(ImGui::BeginPopupModal("Username input", &close)) {
        if(ImGui::IsWindowAppearing()) { // check if the window is appearing before setting keyboard here every frame
            ImGui::SetKeyboardFocusHere();
        }

        if(ImGui::InputTextWithHint("##", "Enter username", &user_data.usernameBuffer, ImGuiInputTextFlags_EnterReturnsTrue)) {
            if(user_data.usernameBuffer.empty()) {
                ImGui::EndPopup();
                return "[ERROR] You cannot enter an empty username!";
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

        ImGui::EndPopup();
    }

    return std::nullopt;
}

std::optional<std::string> ChatRoomStartUp::enterChatRoomName() {
    if(chat_room_flags._toggle_chat_room_name_input_popup) {
        ImGui::OpenPopup("Chatroom name");
        chat_room_flags._toggle_chat_room_name_input_popup = false;
    }

    bool close = true;
    if(ImGui::BeginPopupModal("Chatroom name", &close)) {
        if(ImGui::IsWindowAppearing()) {
            ImGui::SetKeyboardFocusHere();
        }

        if(text_box_data.port == 0) { // if a port has not been entered, clear the chat room name 
            text_box_data.chatRoomName.clear(); // This assumes you cancelled the port input and would have to enter the chat room name again
            text_box_data.intBuffer = 0; // clear old intBuffer if you didn't press enter
        }

        if(ImGui::InputTextWithHint("##", "Enter chatroom name", &text_box_data.buffer, ImGuiInputTextFlags_EnterReturnsTrue)) {
            if(text_box_data.buffer.empty()) {
                ImGui::EndPopup();
                return "[ERROR] You cannot enter an empty chatroom name!";
            }

            text_box_data.chatRoomName = text_box_data.buffer;
            text_box_data.buffer.clear();
            std::println("Chatroom name {}", text_box_data.chatRoomName);
            chat_room_flags._toggle_chat_room_port_number_input_popup = true;
            ImGui::CloseCurrentPopup();
        }
            
        ImGui::EndPopup();
    }

    return std::nullopt;
}

std::optional<std::string> ChatRoomStartUp::enterPortNumber() {
    if(chat_room_flags._toggle_chat_room_port_number_input_popup) {
        ImGui::OpenPopup("Chatroom port");
        chat_room_flags._toggle_chat_room_port_number_input_popup = false;
    }

    bool close = true;
    if(ImGui::BeginPopupModal("Chatroom port", &close)) {
        if(ImGui::IsWindowAppearing()) {
            ImGui::SetKeyboardFocusHere();
        }

        if(ImGui::InputInt("##", &text_box_data.intBuffer, 1, 100, ImGuiInputTextFlags_EnterReturnsTrue)) {
            if(!(text_box_data.intBuffer > 0 && text_box_data.intBuffer <= 65535)) { // ports use unsigned 16bit integers
                ImGui::EndPopup();
                return "[ERROR] Please enter a port between 1 and 65535";
            }
            
            text_box_data.port = text_box_data.intBuffer;
            text_box_data.intBuffer = 0;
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

    return std::nullopt;
}

std::optional<std::string> ChatRoomStartUp::enterIP() {
    if(chat_room_flags._toggle_chat_room_ip_input_popup) {
        ImGui::OpenPopup("Chatroom IP");
        chat_room_flags._toggle_chat_room_ip_input_popup = false;
    }

    bool close = true;
    if(ImGui::BeginPopupModal("Chatroom IP", &close)) {
        if(ImGui::IsWindowAppearing()) {
            ImGui::SetKeyboardFocusHere();
        }

        if(ImGui::InputTextWithHint("##", "Enter IP", &text_box_data.buffer, ImGuiInputTextFlags_EnterReturnsTrue)) {
            if(text_box_data.buffer.empty()) {
                ImGui::EndPopup();
                return "[ERROR] You cannot enter an empty IP!";
            }
            
            text_box_data.ip = text_box_data.buffer;
            text_box_data.buffer.clear();
            std::println("{}", text_box_data.ip);
            chat_room_flags._toggle_chat_room_port_number_input_popup = true;    
            ImGui::CloseCurrentPopup();
        }

        ImGui::EndPopup();
    }

    return std::nullopt;
}