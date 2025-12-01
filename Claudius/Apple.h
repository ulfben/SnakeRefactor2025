#pragma once
#include "Constants.hpp"
#include "Vector2.hpp"
#include <cstdlib>
#include <SDL_rect.h>
#include <SDL_render.h>

//TODO: use a C++ prng for random number generation, and seed it...
struct Apple final{
	Vector2 position;	
	Apple() noexcept : position{(rand() % COLUMNS) * TILE_SIZE, (rand() % ROWS) * TILE_SIZE}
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