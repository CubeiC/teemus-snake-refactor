#include "SDL.h"
#include "RenderManager.h"
#include "Game.h"
#include "Player.h"
#include "Sprite.h"
#include "Transform.h"
#include "Image.h"
#include "main.hpp"

#undef main

int width = 500;
int height = 500;
constexpr int TARGET_FPS = 20;
constexpr float TARGET_FRAME_DURATION = 1000.f / TARGET_FPS;

int main()
{
    SDL_Init(SDL_INIT_EVERYTHING);

    Window window("Base", 0, 0, 0, 0, SDL_WindowFlags::SDL_WINDOW_RESIZABLE);

    Renderer renderer(window, -1, SDL_RendererFlags::SDL_RENDERER_ACCELERATED);

    bool running = true;
    RenderManager renderManager;
    Game game;

    std::string title = "";
    game.Enter(width, height, title);
    SDL_SetWindowSize(window.GetWindow(), width, height);
    SDL_SetWindowTitle(window.GetWindow(), title.c_str());
    SDL_SetWindowPosition(window.GetWindow(), SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED);

    float dt = 1.f / static_cast<float>(TARGET_FPS);
    while (running)
    {
        Uint32 frameBegin = SDL_GetTicks();

        SDL_Event e;
        while (SDL_PollEvent(&e))
        {
            switch (e.type)
            {
            case SDL_QUIT:
                running = false;
                break;
            case SDL_KEYDOWN:
                if (!e.key.repeat)
                    game.OnKeyDown(e.key.keysym.sym);
                break;
            }
        }

        game.Update(dt);
        game.Render(renderManager);

        SDL_SetRenderDrawColor(renderer.GetRenderer(), 0, 0, 0, 0);
        SDL_RenderClear(renderer.GetRenderer());

        for (auto&& entry : renderManager.rectEntries)
        {
            SDL_SetRenderDrawColor(renderer.GetRenderer(), entry.col.r, entry.col.g, entry.col.b, entry.col.a);

            SDL_Rect rect{
				static_cast<int>(entry.pos.x),
                static_cast<int>(entry.pos.y),
                game.player.GetSize(),
                game.player.GetSize()
			};

            SDL_RenderFillRect(renderer.GetRenderer(), &rect);
        }
        SDL_RenderPresent(renderer.GetRenderer());
        renderManager.Clear();

        Uint32 frameDuration = SDL_GetTicks() - frameBegin;

        if (frameDuration < TARGET_FRAME_DURATION) {
            SDL_Delay(static_cast<Uint32>(TARGET_FRAME_DURATION - frameDuration));
        }
    }

    return 0;
}