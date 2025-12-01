#pragma once
#include "SDL.h"
#include "Apple.h"


//Constructor.
Apple::Apple()
{

}

void Apple::Initialize(unsigned int width, unsigned int height)
{
	//this->width = width;
	//this->height = height;
	color.SetColor(0, 255, 0, 0);
	rect.SetBounds(0, 0, width, height);
	trans.SetPosition(100, 200);
	//direction = { -0.05f, 0.05f };
}

void Apple::Render(SDL_Renderer* renderer) const noexcept{
	SDL_SetRenderDrawColor(renderer, color.r, color.g, color.b, color.a);
	SDL_Rect r = {static_cast<int>(trans.position.x),
				   static_cast<int>(trans.position.y),
				   rect.w,
				   rect.h};
	SDL_RenderFillRect(renderer, &r);
}


