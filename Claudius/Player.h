#pragma once

#include "Transform.h"
#include "Color.h"
#include "Rectangle.h"
#include "SDL.h"

struct RenderManager;

struct Player
{
	struct PlayerPart
	{
		Vector2 pos{};
		Color color{};
	};

	static const int player_size = 50;
	PlayerPart parts[player_size];
	
	Vector2 pos{};

	void OnKeyDown(SDL_Keycode key);
	void Initialize();
	void Render(RenderManager& renderManager);
	void Update(double dt);
	void Reset();

	Vector2 moveDir{};

	float x_array_difference[player_size] = {};
	float y_array_difference[player_size] = {};

	int player_score = 0;

private:
	const float SPEED = 10.0f;
	const Vector2 START_POS = { 300.f, 300.f };
	const Color COLOR = { static_cast<unsigned char>(0.f),
		static_cast<unsigned char>(255.f),
		static_cast<unsigned char>(0.f),
		static_cast<unsigned char>(0.f) };
	const int SIZE = 10;

public:
	float GetSpeed() { return SPEED; }
	Vector2 GetStartPos() { return START_POS; }
	Color GetColor() { return COLOR; }
	int GetSize() { return SIZE; }
};