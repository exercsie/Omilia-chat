#pragma once

#include <expected>        // std::unexpected, std::expected
#include <string>          // std::string

namespace ChatRoomStartUp {
    void IntroductionView();
    [[nodiscard]] std::expected<bool, std::string> enterUsername();
    [[nodiscard]] std::expected<bool, std::string> enterChatRoomName();
    [[nodiscard]] std::expected<bool, std::string> enterPortNumber();
    [[nodiscard]] std::expected<bool, std::string> enterIP();
}