#pragma once
#include "SDL.h"
#include "Vector2.hpp"
#include "Constants.hpp"

struct Apple{	
	Vector2 position;	
	
	Apple(int x, int y) noexcept : position{x, y}
	{}	

	void render(SDL_Renderer* renderer) const noexcept{
		SDL_SetRenderDrawColor(renderer, APPLE_COLOR.r, APPLE_COLOR.g, APPLE_COLOR.b, APPLE_COLOR.a);		
		SDL_Rect r = {position.x,
					   position.y,
					   TILE_SIZE,
					   TILE_SIZE};
		SDL_RenderFillRect(renderer, &r);
	}
};