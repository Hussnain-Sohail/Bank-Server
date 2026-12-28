#include <iostream>
#include <SDL3/SDL.h>

#pragma once

class Window
{
private:
    SDL_Window *window = nullptr;
    size_t width{0};
    size_t height{0};

public:
    Window() = default;

    bool init()
    {
        const SDL_DisplayMode *dm = SDL_GetDesktopDisplayMode(1);

        if (!dm)
        {
            std::cout << SDL_GetError() << std::endl;
            return false;
        }

        window = SDL_CreateWindow("Window", dm->w, dm->h, SDL_WINDOW_RESIZABLE);
        if (!window)
        {
            std::cout << SDL_GetError() << std::endl;
            return false;
        }
        width = dm->w;
        height = dm->h;

        return true;
    }

    inline SDL_Window *giveWindow() const noexcept
    {
        return window;
    }

    inline size_t giveWidth() const noexcept
    {
        return width;
    }

    inline size_t giveHeight() const noexcept
    {
        return height;
    }

    ~Window()
    {
        SDL_DestroyWindow(window);
    }
};