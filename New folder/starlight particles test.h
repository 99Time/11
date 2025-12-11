#pragma once
#include <vector>
#include <cmath>
#include <cstdlib>
#include "imgui/imgui.h"
#include "imgui/imgui_internal.h"

// STARLIGHT ANIM
static float time = 0.0f;


void DrawStarlightAnimation(ImDrawList* draw, ImVec2 window_pos, ImVec2 window_size)
{
    time += ImGui::GetIO().DeltaTime;

    const int star_count = 400; // Change this to your desired star count (the more you use the higher the performance hit)

    static std::vector<ImVec2> star_offsets;
    static std::vector<ImVec2> star_positions;
    static std::vector<float> star_speeds;
    static std::vector<float> star_phases;

    if (star_offsets.empty()) {
        for (int i = 0; i < star_count; ++i) {
            star_offsets.push_back(ImVec2(
                static_cast<float>(rand() % static_cast<int>(window_size.x)),
                static_cast<float>(rand() % static_cast<int>(window_size.y))
            ));
            star_speeds.push_back(10.0f + static_cast<float>(rand() % 20));
            star_phases.push_back(static_cast<float>(rand()) / RAND_MAX * 6.28f);
        }
    }

    for (int i = 0; i < star_count; ++i) {
        ImVec2& offset = star_offsets[i];
        float speed = star_speeds[i];
        float phase = star_phases[i];

        float alpha = 0.3f + 0.7f * fabsf(sinf(time * 2.0f + phase));
        float radius = 1.0f + 1.5f * fabsf(sinf(time * 1.5f + phase));

        offset.y += speed * ImGui::GetIO().DeltaTime;
        if (offset.y > window_size.y) {
            offset.y = 0;
            offset.x = static_cast<float>(rand() % static_cast<int>(window_size.x));
        }

        ImVec2 final_pos = ImVec2(window_pos.x + offset.x,
                                  window_pos.y + offset.y);
        ImU32 star_color = IM_COL32((int)(180 + 75 * sinf(phase)), 100, 255, (int)(255 * alpha));
        draw->AddCircleFilled(final_pos, radius, star_color, 8);
    }
}