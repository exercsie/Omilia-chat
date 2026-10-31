#include "SettingsView.hpp"
#include "Gui.hpp"

void Settings::SettingsView() {
    if(!flags._toggle_settings_view) {
        return;
    }

    ImGui::SetNextWindowPos(ImVec2(SubMeasurements::settings_pos_x_, SubMeasurements::settings_pos_y_), ImGuiCond_Once);
    ImGui::SetNextWindowSize(ImVec2(SubMeasurements::settings_width_, SubMeasurements::settings_height_), ImGuiCond_Once);
    ImGui::Begin("Settings", &flags._toggle_settings_view, ImGuiWindowFlags_NoCollapse);
    ImGui::Checkbox("Show Fps", &flags._show_fps);

    ImGui::End();
}

void Settings::showFps() {
    if(!flags._show_fps) {
        return;
    }

    ImGui::SetCursorPosX(SubMeasurements::fps_pos_x_());
    const auto fps = static_cast<int>(ImGui::GetIO().Framerate);
    ImGui::Text("%d fps", fps);
}
