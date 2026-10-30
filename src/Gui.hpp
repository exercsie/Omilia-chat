#pragma once

#include "../Dependencies/imgui/imgui.h"

namespace Style {
    inline ImFont* staticFontLoader(unsigned char* fontData, const int fontLength, const float size = 25.0f) {
        const ImGuiIO& io = ImGui::GetIO();
        ImFontConfig cfg;
        cfg.FontDataOwnedByAtlas = false;

        return io.Fonts->AddFontFromMemoryTTF(fontData, fontLength, size, &cfg);
    }
}