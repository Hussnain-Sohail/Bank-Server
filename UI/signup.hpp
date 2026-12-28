#include <iostream>
#include "imgui.h"
#include "misc/cpp/imgui_stdlib.h"
#pragma once
class SignUp
{
    std::string name;
    std::string password;
    int age;

public:
    void display(size_t width)
    {
        static ImGuiIO &io = ImGui::GetIO();
        ImGui::SetWindowFontScale(3.0f);

        ImGui::Begin("signup");

        ImGui::TextColored(ImVec4{0, 1, 0, 1}, "Create Account");

        ImGui::InputText("Enter Name", &name);

        ImGui::InputInt("Enter Age", &age);

        ImGui::InputText("Password", &password);

        ImGui::Button("Send", ImVec2{200, 50});

        ImGui::End();
    }
};