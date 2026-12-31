#pragma once

#include <optional>         // std::optional
#include <string>           // std::string

namespace Settings {
    void SettingsMainView();
    void SettingsSideBar();
    void SettingsView();
}

namespace Options {
    void showFps();
    void showNumberOfActiveWindows();
    void showChatRoomName();
    void showNumOfUsersConnected();
    [[nodiscard]] std::optional<std::string> clearChat();
    [[nodiscard]] std::optional<std::string> findNewSession();
    void showConnectedToUsername();
}