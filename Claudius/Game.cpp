// 2019-12-05 Teemu Laiho

#include "Game.h"
#include "RenderManager.h"

Game::Game() : width(1250), height(700)
{
	//Player test, moving two players to collide with each other.
	player.Initialize();
	apple.Initialize();
}

Game::~Game()
{
}

bool Game::Enter(int& w, int& h, std::string& title)
{
	w = this->width;	//1250
	h = this->height;	// 700
	title = "Snake";
	return true;
}

void Game::Update(double dt)
{
    player.Update(dt);

    for (int i = 0; i < player.player_score; i++)
    {
        if (player.pos == player.parts[i].pos)
        {
            player.Reset();
        }
    }

    if (player.pos.x > width || player.pos.x < 0)
    {
        player.Reset();
    }

    if (player.pos.y > height || player.pos.y < 0)
    {
        player.Reset();
    }

    if (player.pos == apple.pos)
    {
        int newIndex = player.player_score;

        if (newIndex >= 0 && newIndex < Player::player_size)
        {
            Vector2 newPartPos = player.pos;

            if (newIndex > 0)
            {
                newPartPos = player.parts[newIndex - 1].pos;
            }

            player.parts[newIndex].pos = newPartPos;

            player.player_score++;
        }

        apple.pos = Vector2((rand() % 125) * 10.0f, (rand() % 70) * 10.0f);
    }
}

void Game::Render(RenderManager& renderManager)
{
	player.Render(renderManager);
	apple.Render(renderManager);
}

void Game::OnKeyDown(SDL_Keycode key)
{
	player.OnKeyDown(key);
}
