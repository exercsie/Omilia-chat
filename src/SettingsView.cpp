#include "Connection.hpp"
#include "Gui.hpp"
#include "SettingsView.hpp"

#include <array>            // std::array
#include <cstring>          // std::memcpy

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
    if(settings_flags._show_test_text) {
        ImGui::Text("LOL");
    }

    if(view_flags._toggle_settings_statistics_view) {
        ImGui::Checkbox("Show FPS", &settings_flags._show_fps);
        ImGui::Checkbox("Show num of active windows", &settings_flags._show_number_of_active_windows);
    }

    if(view_flags._toggle_settings_miscellaneous_view) {
        ImGui::Checkbox("Show text", &settings_flags._show_test_text);
        ImGui::Checkbox("Show profanity", &settings_flags._show_profanity);
        if(ImGui::Checkbox("Hide chatroom name", &settings_flags._hide_chat_room_name)) {
            Connection::sendMessage(settings_flags._hide_chat_room_name ? settings_buffer_flags._flag_hide_chat_room_name_1
                : settings_buffer_flags._flag_hide_chat_room_name_0, sizeof(settings_buffer_flags._flag_hide_chat_room_name_1));
        }

        if(ImGui::Button("Clear chat")) {
            Options::clearChat();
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
    ImGui::Text("Chatroom name: %s", settings_flags._hide_chat_room_name ? text_box_data.censoredChatRoomName : text_box_data.chatRoomName);
}

void Options::clearChat() {
    text_box_data.outputMsgsVec.clear();
    text_box_data.inputMsgsVec.clear();
    text_box_data.outputBuffer[0] = '\0';
}