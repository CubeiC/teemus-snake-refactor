#include "SDL.h"
#include "RenderManager.h"
#include "Game.h"
#include "Sprite.h"
#include "Transform.h"
#include "Image.h"
#include "main.hpp"

#undef main

int width = 500;
int height = 500;
constexpr int TARGET_FPS = 20;
constexpr float TARGET_FRAME_DURATION = 1000.f / TARGET_FPS;

// We dont need that, use SDLK - Pass the imput in to the player. 
KeyCode TranslateKeyCode(SDL_Keycode code)
{
	switch (code)
	{
	case SDLK_ESCAPE: return KeyCode::ESCAPE; break;
	case SDLK_SPACE: return KeyCode::SPACE; break;
	case SDLK_RETURN: return KeyCode::ENTER; break;
	case SDLK_RETURN2: return KeyCode::ENTER; break;
	case SDLK_a: return KeyCode::A; break;
	case SDLK_b: return KeyCode::B; break;
	case SDLK_c: return KeyCode::C; break;
	case SDLK_d: return KeyCode::D; break;
	case SDLK_e: return KeyCode::E; break;
	case SDLK_f: return KeyCode::F; break;
	case SDLK_g: return KeyCode::G; break;
	case SDLK_h: return KeyCode::H; break;
	case SDLK_i: return KeyCode::I; break;
	case SDLK_j: return KeyCode::J; break;
	case SDLK_k: return KeyCode::K; break;
	case SDLK_l: return KeyCode::L; break;
	case SDLK_m: return KeyCode::M; break;
	case SDLK_n: return KeyCode::N; break;
	case SDLK_o: return KeyCode::O; break;
	case SDLK_p: return KeyCode::P; break;
	case SDLK_q: return KeyCode::Q; break;
	case SDLK_r: return KeyCode::R; break;
	case SDLK_s: return KeyCode::S; break;
	case SDLK_t: return KeyCode::T; break;
	case SDLK_u: return KeyCode::U; break;
	case SDLK_v: return KeyCode::V; break;
	case SDLK_w: return KeyCode::W; break;
	case SDLK_x: return KeyCode::X; break;
	case SDLK_y: return KeyCode::Y; break;
	case SDLK_z: return KeyCode::Z; break;
	case SDLK_LEFT: return KeyCode::LEFT_ARROW; break;
	case SDLK_RIGHT: return KeyCode::RIGHT_ARROW; break;
	case SDLK_UP: return KeyCode::UP_ARROW; break;
	case SDLK_DOWN: return KeyCode::DOWN_ARROW; break;
	default: return KeyCode::INVALID; break;
	}
}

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
			case SDL_QUIT: running = false; break;
			case SDL_KEYDOWN: game.OnKeyDown(TranslateKeyCode(e.key.keysym.sym)); break;
			case SDL_KEYUP: game.OnKeyUp(TranslateKeyCode(e.key.keysym.sym)); break;
			}
		}

        game.Update(dt);
        game.Render(renderManager);

        SDL_SetRenderDrawColor(renderer.GetRenderer(), 0, 0, 0, 0);
        SDL_RenderClear(renderer.GetRenderer());

        for (auto&& entry : renderManager.rectEntries)
        {
            SDL_SetRenderDrawColor(renderer.GetRenderer(), entry.color.r, entry.color.g, entry.color.b, entry.color.a);

            SDL_Rect rect{
				static_cast<int>(entry.trans.position.x),
                static_cast<int>(entry.trans.position.y),
                entry.rect.w,
                entry.rect.h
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