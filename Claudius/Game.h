#pragma once

#include <string>
#include <vector>
#include "KeyCode.h"
#include "Apple.h"
#include "Player.h"
#include "SDL.h"

struct RenderManager;
struct ResourceManager;

class Game
{
public:
	Player player;
	Apple apple;

	int width;
	int height;

	Game();
	~Game();
	bool Enter(int& width, int& height, std::string& title);
	void Update(double dt);
	void Render(RenderManager& rendererManager);
	void OnKeyDown(SDL_Keycode key);
};