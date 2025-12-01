#pragma once
#include "SDL.h"
#include "Rectangle.h"
#include "Color.h"
#include "Transform.h"

struct Apple{

	Apple();
	void Render(SDL_Renderer* renderer) const noexcept;
	void Initialize(unsigned int width, unsigned int height);

	Rectangle rect;
	Color color;
	Transform trans;

	bool new_apple = false;
};