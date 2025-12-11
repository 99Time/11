#include "custom_widgets.h"
#include "imgui/imgui_internal.h"

namespace custom {
    bool checkbox(const char* label, bool* v, float rounding)
    {
        ImGui::PushStyleVar(ImGuiStyleVar_FrameBorderSize, 0.1f);
        ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(180.f / 255.f, 180.f / 255.f, 180.f / 255.f, 1.0f));
        ImGui::PushStyleColor(ImGuiCol_FrameBg, ImVec4(0.15f, 0.15f, 0.15f, 1.0f));

        ImGuiWindow* window = ImGui::GetCurrentWindow();
        if (window->SkipItems)
            return false;

        ImGuiContext& g = *GImGui;
        const ImGuiStyle& style = g.Style;
        const ImGuiID id = window->GetID(label);
        const ImVec2 label_size = ImGui::CalcTextSize(label, NULL, true);

      //  const float square_sz = ImGui::GetFrameHeight();
        const float square_sz = ImGui::GetFrameHeight() * 0.6f; // smaller checkbox size

        const ImVec2 pos = window->DC.CursorPos;
        const ImRect total_bb(
            pos,
            ImVec2(
                pos.x + square_sz + (label_size.x > 0.0f ? style.ItemInnerSpacing.x + label_size.x : 0.0f),
                pos.y + square_sz
            )
        );
        ImGui::ItemSize(total_bb, style.FramePadding.y);
        const bool is_visible = ImGui::ItemAdd(total_bb, id);
        const bool is_multi_select = (g.LastItemData.ItemFlags & ImGuiItemFlags_IsMultiSelect) != 0;

        if (!is_visible)
        {
            ImGui::PopStyleVar();
            ImGui::PopStyleColor(2);
            return false;
        }

        bool checked = *v;
        if (is_multi_select)
            ImGui::MultiSelectItemHeader(id, &checked, NULL);

        bool hovered, held;
        bool pressed = ImGui::ButtonBehavior(total_bb, id, &hovered, &held);

        if (is_multi_select)
            ImGui::MultiSelectItemFooter(id, &checked, &pressed);
        else if (pressed)
            checked = !checked;

        if (*v != checked)
        {
            *v = checked;
            pressed = true;
            ImGui::MarkItemEdited(id);
        }

        const ImRect check_bb(pos, ImVec2(pos.x + square_sz, pos.y + square_sz));
        const bool mixed_value = (g.LastItemData.ItemFlags & ImGuiItemFlags_MixedValue) != 0;

        if (is_visible)
        {
            ImGui::RenderNavCursor(total_bb, id);
            ImGui::RenderFrame(
                check_bb.Min,
                check_bb.Max,
                ImGui::GetColorU32((held && hovered) ? ImGuiCol_FrameBgActive : hovered ? ImGuiCol_FrameBgHovered : ImGuiCol_FrameBg),
                true,
                rounding
            );

            ImU32 check_col = ImColor(1, 1, 1);

            if (mixed_value)
            {
                ImVec2 pad(ImMax(1.0f, IM_TRUNC(square_sz / 3.6f)), ImMax(1.0f, IM_TRUNC(square_sz / 3.6f)));
                ImVec2 min = ImVec2(check_bb.Min.x + pad.x, check_bb.Min.y + pad.y);
                ImVec2 max = ImVec2(check_bb.Max.x - pad.x, check_bb.Max.y - pad.y);
                window->DrawList->AddRectFilled(min, max, check_col, rounding);
            }
            else if (*v)
            {
                const float pad = ImMax(1.0f, IM_TRUNC(square_sz / 4.0f));
                window->DrawList->AddRectFilled(check_bb.Min, check_bb.Max, ImColor(115, 115, 255), rounding);
                ImGui::RenderCheckMark(
                    window->DrawList,
                    ImVec2(check_bb.Min.x + pad, check_bb.Min.y + pad),
                    check_col,
                    square_sz - pad * 2.0f
                );
            }
        }

        const float label_offset_x = style.ItemInnerSpacing.x;
        const ImVec2 label_pos = ImVec2(
            check_bb.Max.x + label_offset_x,
            pos.y + (square_sz - label_size.y) * 0.5f
        );

        if (is_visible && label_size.x > 0.0f)
            ImGui::RenderText(label_pos, label);

        ImGui::PopStyleVar();
        ImGui::PopStyleColor(2);

        return pressed;
    }

    bool SliderFloat(const char* label, float* value, float min, float max, const ImVec2& size)
    {
        ImGui::PushStyleColor(ImGuiCol_FrameBg, ImVec4(0.15f, 0.15f, 0.15f, 1.0f));

        ImGui::TextUnformatted(label);
        ImGui::PushID(label);

        ImVec2 pos = ImGui::GetCursorScreenPos();
        ImVec2 fullSize = size;
        ImGui::InvisibleButton("slider", fullSize);
        bool hovered = ImGui::IsItemHovered();
        bool active = ImGui::IsItemActive();

        ImDrawList* drawList = ImGui::GetWindowDrawList();

        ImU32 bg = ImGui::GetColorU32(ImGuiCol_FrameBg);
        ImU32 accent = ImGui::ColorConvertFloat4ToU32(ImVec4(125 / 255.0f, 120 / 255.0f, 255 / 255.0f, 1.0f));

        float t = (*value - min) / (max - min);
        t = ImClamp(t, 0.0f, 1.0f);

        float trackY = pos.y + size.y * 0.5f;
        float knobX = pos.x + t * size.x;
        float knobRadius = size.y * 0.3f;

        drawList->AddLine(ImVec2(pos.x, trackY), ImVec2(pos.x + size.x, trackY), bg, 3.0f);
        drawList->AddLine(ImVec2(pos.x, trackY), ImVec2(knobX, trackY), accent, 3.0f);
        drawList->AddCircleFilled(ImVec2(knobX, trackY), knobRadius, accent);

        if (active || hovered) {
            if (ImGui::IsMouseDown(0)) {
                float mouseX = ImGui::GetIO().MousePos.x;
                float newT = ImClamp((mouseX - pos.x) / size.x, 0.0f, 1.0f);
                *value = min + newT * (max - min);
            }
        }

        ImVec2 valueTextPos = ImVec2(pos.x + size.x + 8.0f, pos.y);
        ImGui::SetCursorScreenPos(valueTextPos);
        ImGui::Text("%.3f", *value);

        ImGui::Dummy(ImVec2(size.x + 60.0f, size.y));

        ImGui::SetCursorScreenPos(ImVec2(pos.x, pos.y + size.y + ImGui::GetStyle().ItemSpacing.y));
        ImGui::PopID();

        ImGui::PopStyleColor();

        return active;
    }





















}