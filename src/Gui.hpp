#pragma once

#include "../Dependencies/imgui/imgui.h"

struct Flags {
    bool _toggle_settings_view{ false };
    bool _show_fps{ false };
};

inline Flags flags;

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

namespace SubMeasurements {
    // Constants
    inline constexpr float settings_pos_x_{ 400.0f };
    inline constexpr float settings_pos_y_{ 100.0f };
    inline constexpr float settings_width_{ 1500.0f };
    inline constexpr float settings_height_{ 1000.0f };

    // Formulas
    static constexpr float fps_pos_x_() { return MainMeasurements::displaySize().x - 75.0f; }
}

namespace Style {
    inline ImFont* staticFontLoader(unsigned char* fontData, const int fontLength, const float size = 25.0f) {
        const ImGuiIO& io = ImGui::GetIO();
        ImFontConfig cfg;
        cfg.FontDataOwnedByAtlas = false;

        return io.Fonts->AddFontFromMemoryTTF(fontData, fontLength, size, &cfg);
    }
}