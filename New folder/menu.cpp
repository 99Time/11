#include "imgui/imgui.h"
#include "imgui/imgui_internal.h"
#include "custom_widgets.h"
#include "menu.h"
#include "customparticles.h"
#include "starlight particles test.h"



bool a = false;
float b = 1.f;
bool aimbot = false;














void RenderMenu() {
    ImGui::SetNextWindowSize(ImVec2(700, 550), ImGuiCond_Always);

    ImGui::Begin("Menu", NULL, ImGuiWindowFlags_NoResize  | ImGuiWindowFlags_NoScrollbar ); //ImGuiWindowFlags_NoTitleBar ImGuiWindowFlags_NoCollapse

  //  HexagramParticles();
    ImVec2 win_pos = ImGui::GetWindowPos();
    ImVec2 win_size = ImGui::GetWindowSize();
    ImDrawList* draw = ImGui::GetWindowDrawList();

    DrawStarlightAnimation(draw, win_pos, win_size);


    ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2(10, 6));  
    ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(8, 6));    
    ImGui::PushStyleVar(ImGuiStyleVar_FrameBorderSize, 1.0f);        

    if (ImGui::BeginTabBar("##tabs", ImGuiTabBarFlags_None)) {
        if (ImGui::BeginTabItem("\xef\x81\xae Visuals")) {
        //    custom::checkbox("Test Checkbox", &a);
           // custom::SliderFloat("Test Slider", &b, 0.f, 100.f);


            if (ImGui::CollapsingHeader("Visuals", ImGuiTreeNodeFlags_DefaultOpen)) 
            {
                custom::checkbox("Enable Skeletons", &a);
                custom::SliderFloat("Test Slider", &b, 0.f, 100.f);


             

            }



            ImGui::EndTabItem();
        }

        if (ImGui::BeginTabItem("\xef\x95\x8c Aim")) {
           // ImGui::Text("Aimbot Settings");
            if (ImGui::CollapsingHeader("Aimbot", ImGuiTreeNodeFlags_DefaultOpen)) 
            {
             
                custom::checkbox("Enable Aimbot", &aimbot);
            }


            ImGui::EndTabItem();
        }

        if (ImGui::BeginTabItem("\xef\x87\xa2 Misc")) {




            if (ImGui::CollapsingHeader("Misc", ImGuiTreeNodeFlags_DefaultOpen)) 
            {
                custom::checkbox("Enable Fly", &a);
                custom::SliderFloat("Fly Speed", &b, 0.f, 100.f);




            }
            ImGui::EndTabItem();
        }

        if (ImGui::BeginTabItem("\xef\x82\x85 Settings")) {



            if (ImGui::CollapsingHeader("Settings", ImGuiTreeNodeFlags_DefaultOpen)) 
            {
                custom::checkbox("Enable Watermark", &a);
                custom::SliderFloat("Test Slider", &b, 0.f, 100.f);




            }



            ImGui::EndTabItem();
        }
        ImGui::EndTabBar();
    }

    ImGui::PopStyleVar(3);

    ImGui::End();
}




