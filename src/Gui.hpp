#pragma once

#include "../Dependencies/imgui/imgui.h"

#include <cstdint>          // std::uint32_t
#include <expected>         // std::expected
#include <format>           // std::format
#include <optional>         // std::optional
#include <string>           // std::string
#include <vector>           // std::vector

struct SettingsFlags {
    bool _show_fps{ true };
    bool _show_number_of_active_windows{ false };
    bool _show_profanity{ true };
    bool _hide_chat_room_name{ false };
    bool _clear_chat{ false };
    bool _show_num_of_users_connected{ true };
    bool _find_new_session{ false };
    bool _show_currently_connected_to_user{ true };
};

struct SettingsBufferFlags {
    char _flag_hide_chat_room_name_1[25]{ "/flag:chatRoomNameHide1" };
    char _flag_hide_chat_room_name_0[25]{ "/flag:chatRoomNameHide0" };
    char _clear_chat[17]{ "/flag:clearChat" };
    char _change_username[21]{ "/flag:changeUsername" };
    char _find_new_session_flag[21]{ "/flag:findNewSession" };
};

struct ViewFlags {
    bool _toggle_introduction_view{ true };
    bool _toggle_settings_main_view{ false };
    bool _toggle_settings_statistics_view{ false };
    bool _toggle_settings_miscellaneous_view{ false };
    bool _toggle_log_view{ false };
};

struct ChatRoomFlags {
    bool _toggle_enter_user_name_input_popup{ false };
    bool _toggle_chat_room_name_input_popup{ false };
    bool _toggle_chat_room_port_number_input_popup{ false };
    bool _toggle_chat_room_ip_input_popup{ false };
    bool _toggle_start_connection_server{ false };
    bool _toggle_start_connection_client{ false };
    bool _receive_user_name{ false };
    bool _send_user_name{ false };
    bool _user_name_exchange_finished{ false };
    bool _receive_chat_room_name{ false };
    bool _send_chat_room_name{ false };
    bool _check_for_flags{ false };

    // boolean values to specify who starts as server vs client
    bool _is_create_chat_room_event{ false };
    bool _is_join_chat_room_event{ false };

    bool _is_server{ false };
    bool _is_client{ false };
};

struct MainTextData {
    std::vector<std::string> messagesVec; // shared msgs vec
    std::string buffer{};
    std::string inputMessage{};
    std::string ip;
    std::string chatRoomName{};
    int port{};
    int intBuffer{};
};

struct UserData {
    std::vector<std::string> logs;
    std::string usernameBuffer{};
    std::string localUserName{};
    std::string otherUserName{};
    //std::uint16_t totalUsersConnected{};
};

namespace MainTextDataConstants {
    constexpr static std::string censoredChatRoomName{ "******" };
    constexpr static std::uint32_t BUFFERSIZE{ 256 };
}

inline SettingsFlags settings_flags;
inline SettingsBufferFlags settings_buffer_flags;
inline ViewFlags view_flags;
inline ChatRoomFlags chat_room_flags;
inline MainTextData text_box_data;
inline UserData user_data;

namespace MainMeasurements {
    // Constants
    inline constexpr float menu_bar_height_{ 30.0f };

    // Read displaySize live
    inline ImVec2 displaySize() { return ImGui::GetIO().DisplaySize; }

    // Main view formulas
    inline float introduction_buttons_pos_x_() { return displaySize().x / 2 - 300.0f; }
    inline float introduction_buttons_pos_y_() { return displaySize().y / 2; }

    inline float side_bar_width_() { return 0.15f * displaySize().x; }
    inline float side_bar_height_() { return displaySize().y - menu_bar_height_; }
    inline float text_box_main_view_width_() { return displaySize().x - side_bar_width_(); }
    inline float text_box_main_view_height_() { return side_bar_height_(); }

    inline float text_box_input_pos_y_() { return displaySize().y - 70; }
    inline float text_box_width_() { return displaySize().x - side_bar_width_(); }
    inline float text_box_height_() { return displaySize().y - menu_bar_height_ - 100.0f; }
}

namespace SubMeasurements {
    // Constants
    inline constexpr float settings_main_view_pos_x_{ 400.0f };
    inline constexpr float settings_main_view_pos_y_{ 100.0f };
    inline constexpr float settings_main_view_width_{ 1000.0f };
    inline constexpr float settings_main_view_height_{ 500.0f };

    // Views
    static const float settings_sidebar_pos_x_() { return settings_main_view_pos_x_; }
    static const float settings_sidebar_pos_y_() { return settings_main_view_pos_y_; }
    static const float settings_sidebar_width_() { return 0.15f * settings_main_view_width_; }
    static const float settings_sidebar_height_() { return settings_main_view_height_; }

    static const float settings_view_pos_x_() { return settings_sidebar_width_(); }
    static const float settings_view_pos_y_() { return settings_main_view_pos_y_; }
    static const float settings_view_width_() { return settings_main_view_width_ - settings_sidebar_width_(); }
    static const float settings_view_height_() { return settings_main_view_height_; }

    // Settings
    static const float fps_pos_x_() { return MainMeasurements::displaySize().x - 75.0f; }
    static const float active_windows_pos_x_() { return MainMeasurements::displaySize().x - 175.0f; }
    static const float active_window_pos_x_without_fps_toggled_() { return fps_pos_x_() - 25.0f; }
    static const float amount_of_users_connected_() { return MainMeasurements::text_box_width_() - 180.0f; }
    static const float name_of_user_connected_to_() { return MainMeasurements::text_box_width_() / 2.2; }
}

namespace Style {
    inline ImFont* staticFontLoader(unsigned char* fontData, const int fontLength, const float size = 25.0f) {
        const ImGuiIO& io = ImGui::GetIO();
        ImFontConfig cfg;
        cfg.FontDataOwnedByAtlas = false;

        return io.Fonts->AddFontFromMemoryTTF(fontData, fontLength, size, &cfg);
    }
}

template<typename T, typename Y>
void expectedLogHandling(const std::expected<T, Y>& result) {
    if(!result) {
        std::string errorMessage = std::format("[ERROR]: {}", result.error());
        user_data.logs.push_back({ errorMessage } );
    }
}

template<typename T>
void optionalLogHandling(const std::optional<T>& result) {
    if(result) {
        const std::string successMessage = std::format("{}", *result);
        user_data.logs.push_back({ successMessage });
    }
}