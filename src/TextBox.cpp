#include "TextBox.hpp"
#include "Gui.hpp"
#include "Connection.hpp"

#include <array>
#include <cstring>
#include <print>            // std::println

void TextBox::TextBoxMainView() {
    ImGui::SetNextWindowPos(ImVec2(MainMeasurements::side_bar_width_(), MainMeasurements::menu_bar_height_));
    ImGui::SetNextWindowSize(ImVec2(MainMeasurements::text_box_main_view_width_(), MainMeasurements::text_box_main_view_height_()));
    ImGui::Begin("Text Box", nullptr, ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoBringToFrontOnFocus);

    // send chatroom name
    if(chat_room_flags._send_chat_room_name) {
        if(chat_room_flags._is_server) {
            Connection::sendMessage(text_box_data.chatRoomName, sizeof(text_box_data.chatRoomName));
        }
        
        chat_room_flags._send_chat_room_name = false;
    }

    // recv chatroom name
    if(chat_room_flags._receive_chat_room_name) {
        if(chat_room_flags._is_client) {
            std::array<char, 256> msg = Connection::recvMessage();
            std::memcpy(text_box_data.chatRoomName, msg.data(), 15);
            text_box_data.chatRoomName[15] = '\0';
        }

        chat_room_flags._receive_chat_room_name = false;
    }

    if(settings_flags._hide_chat_room_name) [[ unlikely ]] {
        ImGui::Text("Chatroom name: *******");
    } else [[ likely ]] {
        ImGui::Text("Chatroom name: %s", text_box_data.chatRoomName);
    }

    ImGui::SetCursorPosY(MainMeasurements::text_box_input_height_());
    if(ImGui::InputTextWithHint("##", "Type here to chat with friends!", text_box_data.inputBuffer, sizeof(text_box_data.inputBuffer), ImGuiInputTextFlags_EnterReturnsTrue)) {
        std::println("you said \"{}\"", text_box_data.inputBuffer);
        text_box_data.inputBuffer[0] = '\0';
        ImGui::SetKeyboardFocusHere(-1); // Ensure user's cursor is on the input box after entering a value.
    }

    ImGui::End();
}