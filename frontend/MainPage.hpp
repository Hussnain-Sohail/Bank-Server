#include <iostream>
#include <SDL3/SDL.h>
#include "imgui.h"
#include "imgui_impl_sdl3.h"
#include "imgui_impl_sdlrenderer3.h"

class MainPage
{
private:
    const std::string text1{"Welcome.Please Select"};
    const std::string text2{"Enter 1 To Create Account"};
    const std::string text3{"Enter 2 to Log In"};

public:
    void display(size_t width, size_t height)
    {
        static ImGuiIO &io = ImGui::GetIO();

        ImGui::Begin("Main Page");
        ImGui::SetWindowFontScale(3.0f);

        float textWidthX = ImGui::CalcTextSize(text1.c_str()).x * 3.0f;
        ImGui::SetCursorPos(ImVec2{(float)(width - textWidthX / 2) / 2, 100});
        ImGui::TextColored(ImVec4{0, 1, 0, 1}, "%s", text1.c_str());

        ImGui::SetCursorPos(ImVec2{(float)(width - textWidthX / 2) / 2, 200});
        ImGui::TextColored(ImVec4{0, 1, 0, 1}, "%s", text2.c_str());

        ImGui::SetCursorPos(ImVec2{(float)(width - textWidthX / 2) / 2, 300});
        ImGui::TextColored(ImVec4{0, 1, 0, 1}, "%s", text3.c_str());

        ImGui::End();
    }
};