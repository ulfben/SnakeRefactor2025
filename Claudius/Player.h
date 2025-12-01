#pragma once
#include "Constants.hpp"
#include "Renderer.hpp"
#include "Vector2.hpp"
#include <algorithm>
#include <SDL_keycode.h>
#include <SDL_rect.h>
#include <SDL_render.h>
#include <vector>
constexpr Vector2 LEFT = {-SPEED, 0};
constexpr Vector2 RIGHT = {SPEED, 0};
constexpr Vector2 UP = {0, -SPEED};
constexpr Vector2 DOWN = {0, SPEED};
constexpr Vector2 STILL = {0, 0};

class Player final{
	std::vector<Vector2> parts = {1, {500, 500}};
	Vector2 heading = STILL;

	Vector2& head() noexcept{ return *parts.begin(); }
	const Vector2& head() const noexcept{ return *parts.begin(); }
	Vector2 position() const noexcept{ return parts.front(); }
	bool hasTail() const noexcept{ return parts.size() > 1; }

public:
	void onKeyDown(SDL_Keycode key) noexcept{
		if(key == SDLK_LEFT && heading != RIGHT){
			heading = LEFT;
		} else if(key == SDLK_RIGHT && heading != LEFT){
			heading = RIGHT;
		} else if(key == SDLK_UP && heading != DOWN){
			heading = UP;
		} else if(key == SDLK_DOWN && heading != UP){
			heading = DOWN;
		}
	}

	void update() noexcept{
		std::shift_right(parts.begin(), parts.end(), 1);
		head() += heading;
	}

	void render(const Renderer& renderer) const noexcept{
		SDL_SetRenderDrawColor(renderer.get(), SNAKE_COLOR.r, SNAKE_COLOR.g, SNAKE_COLOR.b, SNAKE_COLOR.a);
		auto r = SDL_Rect{head().x, head().y, TILE_SIZE, TILE_SIZE};
		SDL_RenderFillRect(renderer.get(), &r);
		for(const auto& part : parts){
			r.x = part.x;
			r.y = part.y;
			SDL_RenderFillRect(renderer.get(), &r);
		}
	}

	void grow() noexcept{
		try{
			parts.emplace_back(position());
		} catch(...){
		  /*swallowing exception. The game can keep running, the snake won't grow.*/
		}
	}

	bool isCollidingWith(Vector2 pos) const noexcept{
		return std::ranges::any_of(parts,
			[pos](const auto& piece) constexpr{ return piece == pos; });
	}

	bool isSelfColliding() const noexcept{
		return hasTail() && std::any_of(parts.begin() + 1, parts.end(),
			[pos = head()](const auto& piece) constexpr{ return piece == pos; });
	}

	bool isInside(SDL_Rect bounds) const noexcept{
		bounds.x -= 1;
		bounds.y -= 1;
		return head().x > bounds.x && head().x < bounds.w &&
			head().y > bounds.y && head().y < bounds.h;
	}
};