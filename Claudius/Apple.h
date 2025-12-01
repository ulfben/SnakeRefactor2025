#pragma once
#include "SDL.h"
#include "Rectangle.h"
#include "Color.h"
#include "Transform.h"

static constexpr unsigned ALPHA_OPAQUE = 255;
static constexpr int TILE_SIZE = 10;
static constexpr SDL_Color APPLE_COLOR = {255, 0, 0, ALPHA_OPAQUE};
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