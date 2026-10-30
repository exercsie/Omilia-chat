#pragma once

#include "../Dependencies/imgui/imgui.h"

namespace MainMeasurements {
    // Constants
    inline constexpr float menu_bar_height_{ 30.0f };

    // Read displaySize live
    inline ImVec2 displaySize() { return ImGui::GetIO().DisplaySize; }

    // Main view formulas
    inline float menu_bar_width_() { return displaySize().x; }
    inline float side_bar_width_() { return 0.15f * displaySize().x; }
    inline float side_bar_height_() { return displaySize().y - menu_bar_height_; }
    inline float text_box_width_() { return displaySize().x - side_bar_width_(); }
    inline float text_box_height_() { return side_bar_height_(); }
}

namespace Style {
    inline ImFont* staticFontLoader(unsigned char* fontData, const int fontLength, const float size = 25.0f) {
        const ImGuiIO& io = ImGui::GetIO();
        ImFontConfig cfg;
        cfg.FontDataOwnedByAtlas = false;

        return io.Fonts->AddFontFromMemoryTTF(fontData, fontLength, size, &cfg);
    }
}