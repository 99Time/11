#include "custom_widgets.h"
#include "imgui/imgui_internal.h"
#include <Windows.h>





   


    void DrawHexagram(ImVec2 center, float size, ImColor color, float rotation)
    {
        ImDrawList* draw_list = ImGui::GetWindowDrawList();
        ImVec2 points[6];
        for (int i = 0; i < 6; i++)
        {
            float angle = (IM_PI / 3.0f) * i;
            points[i] = ImVec2(center.x + cos(angle) * size, center.y + sin(angle) * size);
        }
        ImVec2 rotated_points[6];
        for (int i = 0; i < 6; i++)
        {
            float s = sin(rotation);
            float c = cos(rotation);
            float x_new = (points[i].x - center.x) * c - (points[i].y - center.y) * s + center.x;
            float y_new = (points[i].x - center.x) * s + (points[i].y - center.y) * c + center.y;
            rotated_points[i] = ImVec2(x_new, y_new);
        }
        draw_list->AddTriangleFilled(rotated_points[0], rotated_points[2], rotated_points[4], color); // Upward Triangle
        draw_list->AddTriangleFilled(rotated_points[1], rotated_points[3], rotated_points[5], color); // Downward Triangle

    }

    void AddShadowCircle(ImDrawList* draw_list, ImVec2 center, float radius, ImU32 color, int layers = 5) {
        ImVec4 col_f = ImGui::ColorConvertU32ToFloat4(color);
        for (int i = layers; i > 0; --i) {
            float alpha = (float)i / (float)layers * 0.07f; // lower Glow
            float r = radius + i * 2.0f;                    // kleinerer Radius-Offset
            draw_list->AddCircleFilled(center, r, ImColor(col_f.x, col_f.y, col_f.z, alpha));
        }
    }

    void HexagramParticles()
    {
        ImVec2 screen_size = { (float)GetSystemMetrics(SM_CXSCREEN), (float)GetSystemMetrics(SM_CYSCREEN) };

        static ImVec2 particle_pos[100];
        static ImVec2 particle_target_pos[100];
        static float particle_speed[100];
        static float particle_size[100];
        static float particle_rotate[100];
        for (int i = 1; i < 70; i++)
        {
            if (particle_pos[i].x == 0 || particle_pos[i].y == 0)
            {
                particle_pos[i].x = rand() % (int)screen_size.x + 1;
                particle_pos[i].y = 15.f;
                particle_speed[i] = 1 + rand() % 35;
                particle_size[i] = 2 + rand() % 5;                         /// particle size
                particle_target_pos[i].x = rand() % (int)screen_size.x;
                particle_target_pos[i].y = screen_size.y * 2;
                particle_rotate[i] = rand() % 360;
            }
            particle_pos[i] = ImLerp(particle_pos[i], particle_target_pos[i], ImGui::GetIO().DeltaTime * (particle_speed[i] / 60));
            particle_rotate[i] += ImGui::GetIO().DeltaTime * 2.5f;
            if (particle_pos[i].y > screen_size.y)
            {
                particle_pos[i].x = 0;
                particle_pos[i].y = 0;
                particle_rotate[i] = 0;
            }
            DrawHexagram(particle_pos[i], particle_size[i], ImVec4(125 / 255.0f, 120 / 255.0f, 255 / 255.0f, 1.0f), particle_rotate[i]);

            AddShadowCircle(ImGui::GetWindowDrawList(), particle_pos[i], 8.f, ImColor(125, 120, 255));
        }
    }
