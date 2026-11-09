#include "Connection.hpp"
#include "Gui.hpp"
#include "SettingsView.hpp"
#include "TextBox.hpp"

#include <array>            // std::array
#include <cstring>          // std::memcpy
#include <print>            // std::println

void TextBox::TextBoxMainView() {
    ImGui::SetNextWindowPos(ImVec2(MainMeasurements::side_bar_width_(), MainMeasurements::menu_bar_height_));
    ImGui::SetNextWindowSize(ImVec2(MainMeasurements::text_box_main_view_width_(), MainMeasurements::text_box_main_view_height_()));
    ImGui::Begin("Text Box", nullptr, ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoScrollbar 
        | ImGuiWindowFlags_NoBringToFrontOnFocus | ImGuiWindowFlags_NoTitleBar);

    Options::showChatRoomName();
    sendChatRoomName();
    receiveChatRoomName();
    textBox();
    
    ImGui::SetCursorPosY(MainMeasurements::text_box_input_pos_y_());
    if(ImGui::InputTextWithHint("##", "Type here to chat with friends!", text_box_data.buffer, sizeof(text_box_data.buffer), ImGuiInputTextFlags_EnterReturnsTrue)) {
        std::memcpy(text_box_data.inputBuffer, text_box_data.buffer, 255);
        text_box_data.buffer[0] = '\0';
        // send message
        sendMessage();
        std::println("You sent {}", text_box_data.inputBuffer);
        ImGui::SetKeyboardFocusHere(-1); // Ensure user's cursor is on the input box after entering a value.
    }
    

    ImGui::End();
}

void TextBox::textBox() {
    ImGui::BeginChild("Actual textbox", ImVec2(MainMeasurements::text_box_width_(), MainMeasurements::text_box_height_()), true);
    
    // display user typed message
    ImGui::SetCursorPosY(5.0f);
    ImGui::Text("%s", text_box_data.inputBuffer);

    receiveMessage();
    Connection::remoteSettingsApplier();

    // display received message
    ImGui::SetCursorPosY(30.0f);
    ImGui::Text("%s", text_box_data.outputBuffer);
    ImGui::EndChild();
}

void TextBox::sendChatRoomName() {
    if(chat_room_flags._send_chat_room_name) {
        if(chat_room_flags._is_server) {
            Connection::sendMessage(text_box_data.chatRoomName, sizeof(text_box_data.chatRoomName));
        }
        
        chat_room_flags._send_chat_room_name = false;
    }
}

void TextBox::receiveChatRoomName() {
    if(chat_room_flags._receive_chat_room_name) {
        if(chat_room_flags._is_client) {
            std::array<char, 256> msg = Connection::recvMessage();
            std::memcpy(text_box_data.chatRoomName, msg.data(), 15);
            text_box_data.chatRoomName[15] = '\0';
        }

        chat_room_flags._receive_chat_room_name = false;
    }
}

void TextBox::sendMessage() {
    Connection::sendMessage(text_box_data.inputBuffer, sizeof(text_box_data.inputBuffer));
}

void TextBox::receiveMessage() {
    if(!Connection::hasIncomingMessage()) {
        return;
    }

    std::array<char, 256> msg = Connection::recvMessage();
    std::memcpy(text_box_data.outputBuffer, msg.data(), 255);
    text_box_data.outputBuffer[255] = '\0';
    std::println("You received {}", text_box_data.outputBuffer);
}