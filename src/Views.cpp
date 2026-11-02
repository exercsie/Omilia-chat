#include "Views.hpp"
#include "Gui.hpp"
#include "SettingsView.hpp"

void Views::MenuBarView() {
    if(ImGui::BeginMainMenuBar()) {
        if(ImGui::BeginMenu("More")) {
            if(ImGui::MenuItem("Settings")) {
                view_flags._toggle_settings_main_view = true;
            }

            ImGui::EndMenu();
        }

        Options::showFps();
        Options::showNumberOfActiveWindows();
        ImGui::EndMainMenuBar();
    }
}

void Views::TextBoxView() {
    ImGui::SetNextWindowPos(ImVec2(MainMeasurements::side_bar_width_(), MainMeasurements::menu_bar_height_));
    ImGui::SetNextWindowSize(ImVec2(MainMeasurements::text_box_width_(), MainMeasurements::text_box_height_()));
    ImGui::Begin("Text", nullptr, ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoBringToFrontOnFocus);

    ImGui::End();
}

void Views::SideBarView() {
    ImGui::SetNextWindowPos(ImVec2(0.0f, MainMeasurements::menu_bar_height_));
    ImGui::SetNextWindowSize(ImVec2(MainMeasurements::side_bar_width_(), MainMeasurements::side_bar_height_()));
    ImGui::Begin("Side bar", nullptr, ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoBringToFrontOnFocus);

    ImGui::End();
}