#include "Player.h"
#include "RenderManager.h"
#include "Game.h"

void Player::Initialize()
{
	pos = GetStartPos();
	player_score = 0;
}

void Player::Render(RenderManager& renderManager)
{
	renderManager.Render(pos, GetColor());

	for (int i = 0; i < player_score; i++)
	{
		renderManager.Render(parts[i].pos, GetColor());
	}
}

void Player::Update(double dt)
{
	Vector2 prev = pos;

	for (int i = player_score - 1; i > 0; i--)
	{
		parts[i].pos = parts[i - 1].pos;
	}

	if (player_score > 0)
	{
		parts[0].pos = prev;
	}

	pos = Vector2(pos.x + moveDir.x * GetSpeed(), pos.y + moveDir.y * GetSpeed());
}

void Player::OnKeyDown(SDL_Keycode key)
{
	switch (key)
	{
	case SDLK_LEFT:
		if (moveDir.x != 1.f)
			moveDir = { -1.f, 0.f };
		break;
	case SDLK_RIGHT:
		if (moveDir.x != -1.f)
			moveDir = { 1.f, 0.f };
		break;
	case SDLK_UP:
		if (moveDir.y != 1.f)
			moveDir = { 0.f, -1.f };
		break;
	case SDLK_DOWN:
		if (moveDir.y != -1.f)
			moveDir = { 0.f, 1.f };
		break;
	}
}

void Player::Reset()
{
	player_score = 0;
	moveDir = {};

	pos = GetStartPos();
}