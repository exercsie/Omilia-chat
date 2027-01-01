#pragma once

#include <optional>         // std::optional
#include <string>           // std::string
#include <string_view>      // std::string_view

namespace TextBox {
    void TextBoxMainView();
    void textBox();
    void sendUsername();
    void receiveUsername();
    void sendChatRoomName();
    void receiveChatRoomName();
    [[nodiscard]] std::optional<std::string> sendMessage();
    [[nodiscard]] std::optional<std::string> receiveMessage();
    bool remoteSettingsApplier(std::string_view msg);
}