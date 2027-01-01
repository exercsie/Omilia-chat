#include "Connection.hpp"
#include "Gui.hpp"
#include "SettingsView.hpp"

#include <optional>             // std::optional
#include <string>               // std::string

void Settings::SettingsMainView() {
    if(!view_flags._toggle_settings_main_view) {
        return;
    }

    ImGui::SetNextWindowPos(ImVec2(SubMeasurements::settings_main_view_pos_x_, SubMeasurements::settings_main_view_pos_y_), ImGuiCond_Once);
    ImGui::SetNextWindowSize(ImVec2(SubMeasurements::settings_main_view_width_, SubMeasurements::settings_main_view_height_), ImGuiCond_Once);
    ImGui::Begin("Settings", &view_flags._toggle_settings_main_view, ImGuiWindowFlags_NoCollapse);

    Settings::SettingsSideBar();
    ImGui::SameLine();
    Settings::SettingsView();

    ImGui::End();
}

void Settings::SettingsSideBar() {
    ImGui::BeginChild("Settings Sidebar", ImVec2(SubMeasurements::settings_sidebar_width_(), SubMeasurements::settings_sidebar_height_()));
    if(ImGui::CollapsingHeader("General")) {
        if(ImGui::Button("Statistics")) {
            view_flags._toggle_settings_statistics_view = true;

            // set all other views to false (replacement)
            view_flags._toggle_settings_miscellaneous_view = false;
        }

    }

    if(ImGui::CollapsingHeader("More")) {
        if(ImGui::Button("Miscellaneous")) {
            view_flags._toggle_settings_miscellaneous_view = true;

            // set all other views to false (replacement)
            view_flags._toggle_settings_statistics_view = false;
        }
    }

    ImGui::EndChild();
}

void Settings::SettingsView() {
    ImGui::BeginChild("Settings View", ImVec2(SubMeasurements::settings_view_width_(), SubMeasurements::settings_view_height_()));
    if(view_flags._toggle_settings_statistics_view) {
        if(ImGui::Checkbox("Show FPS", &settings_flags._show_fps)) {
            optionalLogHandling(std::optional<std::string>(settings_flags._show_fps ? "[SUCCESS]: FPS visible!" : "[SUCCESS]: FPS hidden!"));
        }

        if(ImGui::Checkbox("Show num of active windows", &settings_flags._show_number_of_active_windows)) {
            optionalLogHandling(std::optional<std::string>(settings_flags._show_number_of_active_windows 
                ? "[SUCCESS]: Number of active windows visible!" : "[SUCCESS]: Number of active windows hidden!"));
        }

        if(ImGui::Checkbox("Show number of connected users", &settings_flags._show_num_of_users_connected)) {
            optionalLogHandling(std::optional<std::string>(settings_flags._show_num_of_users_connected ? "[SUCCESS]: Number of users visible!" 
                : "[SUCCESS]: Number of users hidden!"));
        }

        if(ImGui::Checkbox("Show connected usernames", &settings_flags._show_currently_connected_to_user)) {
            optionalLogHandling(std::optional<std::string>(settings_flags._show_currently_connected_to_user ? "[SUCCESS]: Username connected to visible!" 
                : "[SUCCESS]: Username connected to hidden!"));
        }

        ImGui::Checkbox("Show logs", &view_flags._toggle_log_view);
    }

    if(view_flags._toggle_settings_miscellaneous_view) {
        ImGui::Checkbox("Show profanity", &settings_flags._show_profanity);
        if(ImGui::Checkbox("Hide chatroom name", &settings_flags._hide_chat_room_name)) {
            Connection::sendMessage(settings_flags._hide_chat_room_name ? settings_buffer_flags._flag_hide_chat_room_name_1
                : settings_buffer_flags._flag_hide_chat_room_name_0, sizeof(settings_buffer_flags._flag_hide_chat_room_name_1));

            optionalLogHandling(std::optional<std::string>(settings_flags._hide_chat_room_name ? "[SUCCESS] Chatroom name hidden!" : "[SUCCESS] Chatroom name visible!"));
        }

        if(ImGui::Button("Clear chat")) {
            settings_flags._clear_chat = true;
            Connection::sendMessage(settings_buffer_flags._clear_chat, sizeof(settings_buffer_flags._clear_chat));
        }
    }

    ImGui::EndChild();
}

// SETTINGS OPTIONS
void Options::showFps() {
    if(!settings_flags._show_fps) {
        return;
    }

    ImGui::SetCursorPosX(SubMeasurements::fps_pos_x_());
    const auto fps = static_cast<int>(ImGui::GetIO().Framerate);
    ImGui::Text("%d fps", fps);
}

void Options::showNumberOfActiveWindows() {
    if(!settings_flags._show_number_of_active_windows) {
        return;
    }

    // if fps is true take normal active window pos if false take fps pos - 25.0f
    const float activeWindowCursorPosX = settings_flags._show_fps ? SubMeasurements::active_windows_pos_x_() : SubMeasurements::active_window_pos_x_without_fps_toggled_();
    ImGui::SetCursorPosX(activeWindowCursorPosX);
    const auto numberOfActiveWindows = ImGui::GetIO().MetricsActiveWindows;
    ImGui::Text("%d windows", numberOfActiveWindows);
}

void Options::showChatRoomName() {
    // Either show chatroom name or censored chatroom name
    ImGui::Text("Chatroom name: %s", settings_flags._hide_chat_room_name ? MainTextDataConstants::censoredChatRoomName.data() : text_box_data.chatRoomName.data());
}

void Options::showNumOfUsersConnected() {
    if(!settings_flags._show_num_of_users_connected) {
        return;
    }

    ImGui::SetCursorPosX(SubMeasurements::amount_of_users_connected_());
    ImGui::Text("Users connected: %d", 2); // hardcode 2 for now
}

std::optional<std::string> Options::clearChat() {
    if(!settings_flags._clear_chat) {
        return std::nullopt;
    }

    text_box_data.inputMessage.clear(); // clear stale vals left in the inputbuffer
    text_box_data.messagesVec.clear();
    settings_flags._clear_chat = false;
    return "[SUCCESS] Chat cleared successfully!";
}

std::optional<std::string> Options::findNewSession() {
    if(!settings_flags._find_new_session) {
        return std::nullopt;
    }

    text_box_data.port = 0;
    text_box_data.chatRoomName.clear();
    settings_flags._clear_chat = true;
    view_flags._toggle_introduction_view = true;
    user_data.otherUserName.clear();
    Connection::closeConnection();
    settings_flags._find_new_session = false;
    return "[SUCCESS] Chat exited successfully!";
}

void Options::showConnectedToUsername() {
    if(!settings_flags._show_currently_connected_to_user) {
        return;
    }

    ImGui::SetCursorPosX(SubMeasurements::name_of_user_connected_to_());
    ImGui::Text("Connected to: %s", user_data.otherUserName.data());
}