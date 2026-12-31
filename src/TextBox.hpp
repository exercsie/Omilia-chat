#pragma once

#include <optional>         // std::optional
#include <string>           // std::string

namespace TextBox {
    void TextBoxMainView();
    void textBox();
    void sendUsername();
    void receiveUsername();
    void sendChatRoomName();
    void receiveChatRoomName();
    [[nodiscard]] std::optional<std::string> sendMessage();
    [[nodiscard]] std::optional<std::string> receiveMessage();
}