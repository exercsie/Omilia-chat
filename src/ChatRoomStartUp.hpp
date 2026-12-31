#pragma once

#include <optional>        // std::optional
#include <string>          // std::string

namespace ChatRoomStartUp {
    void IntroductionView();
    [[nodiscard]] std::optional<std::string> enterUsername();
    [[nodiscard]] std::optional<std::string> enterChatRoomName();
    [[nodiscard]] std::optional<std::string> enterPortNumber();
    [[nodiscard]] std::optional<std::string> enterIP();
}