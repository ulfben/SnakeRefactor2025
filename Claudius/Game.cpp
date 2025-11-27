// 2019-12-05 Teemu Laiho
#include "SDL.h"
#include "Game.h"

Game::Game() : width(1250), height(700)
{
	//Player test, moving two players to collide with each other.
	playerOne.Initialize();
	apple.Initialize(10, 10);
}

bool Game::Enter(int& width, int& height, std::string& title)
{
	width = this->width;	//1250
	height = this->height;	// 700
	title = "Snake";
	return true;
}

void Game::Update(double dt)
{
	playerOne.Update(dt);

	// Player colliding on theirself.
	for (int i = 0; i < playerOne.player_score; i++)
	{
		if (playerOne.trans.position == playerOne.parts[i].trans.position)
		{
			playerOne.ResetPlayer();
		}
	}

	// Player going out of X bounds.
	if (playerOne.trans.GetX() > width || playerOne.trans.GetX() < 0)
	{
		playerOne.ResetPlayer();
	}

	// Player going out of Y bounds.
	if (playerOne.trans.GetY() > height || playerOne.trans.GetY() < 0)
	{
		playerOne.ResetPlayer();
	}

	// Player collide on apple.
	if (playerOne.trans.position == apple.trans.position)
	{
		playerOne.player_score++;
		apple.trans.SetPosition((rand() % 125) * 10.0f, (rand() % 70) * 10.0f);
	}
}

void Game::Render(SDL_Renderer* render)
{
	playerOne.Render(render);
	apple.Render(render);
}

void Game::OnKeyDown(SDL_Keycode key){
	playerOne.OnKeyDown(key);
}
