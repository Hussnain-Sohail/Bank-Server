#include <iostream>
#include "imgui.h"
#include "misc/cpp/imgui_stdlib.h"
#pragma once
class LogIn
{
    std::string accountID;
    std::string password;

public:
    void display()
    {
        static ImGuiIO &io = ImGui::GetIO();

        ImGui::Begin("login");
        ImGui::SetWindowFontScale(3.0f);

        ImGui::TextColored(ImVec4{0, 1, 0, 1}, "Create Account");

        ImGui::InputText("Enter Account ID", &accountID);

        ImGui::InputText("Password", &password);

        ImGui::Button("Send", ImVec2{200, 50});

        ImGui::End();
    }
};