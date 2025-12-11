#pragma once
#include "imgui/imgui_internal.h"

namespace custom {
    bool checkbox(const char* label, bool* v, float rounding = 4.0f);
    bool SliderFloat(const char* label, float* value, float min, float max, const ImVec2& size = ImVec2(200, 20));

}
