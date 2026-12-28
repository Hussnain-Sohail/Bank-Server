#include <iostream>
#include <SDL3/SDL.h>

#pragma once
class Render
{
private:
    SDL_Renderer *render = nullptr;

public:
    Render() = default;

    bool init(SDL_Window *window)
    {
        if (!window)
        {
            std::cout << "window is null" << std::endl;
            return false;
        }

        render = SDL_CreateRenderer(window, nullptr);
        if (!render)
        {
            std::cout << SDL_GetError() << std::endl;
            return false;
        }

        return true;
    }

    inline SDL_Renderer *giveRender() const noexcept
    {
        return render;
    }

    ~Render()
    {
        SDL_DestroyRenderer(render);
    }
};