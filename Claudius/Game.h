#pragma once
#include "SDL.h"
#include <string>
#include <vector>
#include "KeyCode.h"
#include "Apple.h"
#include "Player.h"

struct RenderManager;

class Game
{
	Player playerOne;
	Apple apple;	
public:
	int width;
	int height;

	Game();
	~Game();
	bool Enter(int& width, int& height, std::string& title);
	void Update(double dt);
	void Render(SDL_Renderer* renderer);
	void OnKeyDown(KeyCode key);
	void OnKeyUp(KeyCode key);
};