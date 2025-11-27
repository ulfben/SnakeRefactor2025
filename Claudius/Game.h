#pragma once
#include "SDL.h"
#include <string>
#include <vector>
#include "Apple.h"
#include "Player.h"

class Game
{
	Player playerOne;
	Apple apple;	
public:
	int width;
	int height;

	Game(int width, int height);		
	void Update(double dt);
	void Render(SDL_Renderer* renderer);
	void OnKeyDown(SDL_Keycode key);	
};