#include <iostream>
#include <utility>
#include "imgui.h"
#include "misc/cpp/imgui_stdlib.h"
#pragma once
class SignUp
{
    std::string name;
    std::string password;
    int age;

public:
    void display()
    {
        static ImGuiIO &io = ImGui::GetIO();

        ImGui::Begin("signup");
        ImGui::SetWindowFontScale(3.0f);

        ImGui::TextColored(ImVec4{0, 1, 0, 1}, "Create Account");

        ImGui::InputText("Enter Name", &name);

        ImGui::InputInt("Enter Age", &age);

        ImGui::InputText("Password", &password);

        ImGui::End();
    }

    std::tuple<std::string, std::string, int> giveAccountInfo()
    {
        return {name, password, age};
    }
};