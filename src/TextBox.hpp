#pragma once

#include <optional>
#include <string>

namespace TextBox {
    void TextBoxMainView();
    void textBox();
    void sendUsername();
    void receiveUsername();
    void sendChatRoomName();
    void receiveChatRoomName();
    std::optional<std::string> sendMessage();
    std::optional<std::string> receiveMessage();
}