#include "Views.hpp"
#include "Gui.hpp"
#include "SettingsView.hpp"

void Views::MenuBarView() {
    ImGui::SetNextWindowPos(ImVec2(0.0f, 0.0f));
    ImGui::SetNextWindowSize(ImVec2(MainMeasurements::menu_bar_width_(), MainMeasurements::menu_bar_height_));
    ImGui::Begin("Menu bar");
    if(ImGui::BeginMainMenuBar()) {
        if(ImGui::BeginMenu("More")) {
            if(ImGui::MenuItem("Settings")) {
                flags._toggle_settings_view = true;
            }

            ImGui::EndMenu();
        }

        Settings::showFps();
        ImGui::EndMainMenuBar();
    }

    ImGui::End();
}

void Views::TextBoxView() {
    ImGui::SetNextWindowPos(ImVec2(MainMeasurements::side_bar_width_(), MainMeasurements::menu_bar_height_));
    ImGui::SetNextWindowSize(ImVec2(MainMeasurements::text_box_width_(), MainMeasurements::text_box_height_()));
    ImGui::Begin("Text", nullptr, ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoScrollbar);

    ImGui::End();
}

void Views::SideBarView() {
    ImGui::SetNextWindowPos(ImVec2(0.0f, MainMeasurements::menu_bar_height_));
    ImGui::SetNextWindowSize(ImVec2(MainMeasurements::side_bar_width_(), MainMeasurements::side_bar_height_()));
    ImGui::Begin("Side bar", nullptr, ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoScrollbar);

    ImGui::End();
}