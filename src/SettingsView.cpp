#include "SettingsView.hpp"
#include "Gui.hpp"

void Settings::SettingsMainView() {
    if(!flags._toggle_settings_view) {
        return;
    }

    ImGui::SetNextWindowPos(ImVec2(SubMeasurements::settings_main_view_pos_x_, SubMeasurements::settings_main_view_pos_y_), ImGuiCond_Once);
    ImGui::SetNextWindowSize(ImVec2(SubMeasurements::settings_main_view_width_, SubMeasurements::settings_main_view_height_), ImGuiCond_Once);
    ImGui::Begin("Settings Main View", &flags._toggle_settings_view, ImGuiWindowFlags_NoCollapse);

    Settings::SettingsSideBar();
    ImGui::SameLine();
    Settings::SettingsView();

    ImGui::End();
}

void Settings::SettingsSideBar() {
    ImGui::BeginChild("Settings Sidebar", ImVec2(SubMeasurements::settings_sidebar_width_(), SubMeasurements::settings_sidebar_height_()));
    if(ImGui::CollapsingHeader("General")) {
        ImGui::Checkbox("Show FPS", &flags._show_fps);
    }

    if(ImGui::CollapsingHeader("Miscellaneous")) {
        ImGui::Checkbox("Show text", &flags._show_test_text);
    }


    ImGui::EndChild();
}

void Settings::SettingsView() {
    ImGui::BeginChild("Settings View", ImVec2(SubMeasurements::settings_view_width_(), SubMeasurements::settings_view_height_()));
    if(flags._show_test_text) {
        ImGui::Text("LOL");
    }

    ImGui::EndChild();
}


// SETTINGS OPTIONS
void Options::showFps() {
    if(!flags._show_fps) {
        return;
    }

    ImGui::SetCursorPosX(SubMeasurements::fps_pos_x_());
    const auto fps = static_cast<int>(ImGui::GetIO().Framerate);
    ImGui::Text("%d fps", fps);
}
