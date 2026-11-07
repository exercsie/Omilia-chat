#pragma once

#include "../Dependencies/imgui/imgui.h"

#include <string>

struct SettingsFlags {
    bool _show_fps{ true };
    bool _show_test_text{ false };
    bool _show_number_of_active_windows{ false };
    bool _show_profanity{ true };
};

struct ViewFlags {
    bool _toggle_settings_main_view{ false };
    bool _toggle_settings_statistics_view{ false };
    bool _toggle_settings_miscellaneous_view{ false };
};

struct TextBoxData {
    char outputBuffer[256];
    char inputBuffer[256];
};

inline SettingsFlags settings_flags;
inline ViewFlags view_flags;
inline TextBoxData text_box_data;

namespace MainMeasurements {
    // Constants
    inline constexpr float menu_bar_height_{ 30.0f };

    // Read displaySize live
    inline ImVec2 displaySize() { return ImGui::GetIO().DisplaySize; }

    // Main view formulas
    inline float side_bar_width_() { return 0.15f * displaySize().x; }
    inline float side_bar_height_() { return displaySize().y - menu_bar_height_; }
    inline float text_box_main_view_width_() { return displaySize().x - side_bar_width_(); }
    inline float text_box_main_view_height_() { return side_bar_height_(); }

    inline float text_box_input_height_() { return displaySize().y - 70; }
}

namespace SubMeasurements {
    // Constants
    inline constexpr float settings_main_view_pos_x_{ 400.0f };
    inline constexpr float settings_main_view_pos_y_{ 100.0f };
    inline constexpr float settings_main_view_width_{ 1500.0f };
    inline constexpr float settings_main_view_height_{ 1000.0f };

    // Settings
    static const float fps_pos_x_() { return MainMeasurements::displaySize().x - 75.0f; }
    static const float active_windows_pos_x_() { return MainMeasurements::displaySize().x - 175.0f; }
    static const float active_window_pos_x_without_fps_toggled_() { return fps_pos_x_() - 25.0f; }

    // Views
    static const float settings_sidebar_pos_x_() { return settings_main_view_pos_x_; }
    static const float settings_sidebar_pos_y_() { return settings_main_view_pos_y_; }
    static const float settings_sidebar_width_() { return 0.15f * settings_main_view_width_; }
    static const float settings_sidebar_height_() { return settings_main_view_height_; }

    static const float settings_view_pos_x_() { return settings_sidebar_width_(); }
    static const float settings_view_pos_y_() { return settings_main_view_pos_y_; }
    static const float settings_view_width_() { return settings_main_view_width_ - settings_sidebar_width_(); }
    static const float settings_view_height_() { return settings_main_view_height_; }
}

namespace Style {
    inline ImFont* staticFontLoader(unsigned char* fontData, const int fontLength, const float size = 25.0f) {
        const ImGuiIO& io = ImGui::GetIO();
        ImFontConfig cfg;
        cfg.FontDataOwnedByAtlas = false;

        return io.Fonts->AddFontFromMemoryTTF(fontData, fontLength, size, &cfg);
    }
}