#pragma once
#include "Color.h"
#include "Constants.hpp"
#include "Rectangle.h"
#include "SDL.h"
#include "Transform.h"
#include <cmath>
struct Player
{
	struct PlayerPart{
		Transform trans;
		Color color;
		Rectangle rect;
	};

	//Static == belongs to the class, not the object of the class.
	static constexpr int player_size = 50;
	PlayerPart parts[player_size];
	
	Transform trans;
	Color color;
	Rectangle rect;
	int size = 10;
	static constexpr float movement_speed = 10.0f;
	static constexpr float starting_x = 300.0f;
	static constexpr float starting_y = 300.0f;

	bool moving_right = false;
	bool moving_left = false;
	bool moving_up = false;
	bool moving_down = false;
	bool new_snake = false;

	float x_array_difference[player_size] = {};
	float y_array_difference[player_size] = {};

	int player_score = 0;

	Player() noexcept {
		color.SetColor(0, 255, 0, 0);
		rect = {0, 0, size, size};
		trans.SetPosition(starting_x, starting_y);
		player_score = 0;

		for(int i = 0; i < player_size; i++){
			parts[i].color.SetColor(255, 0, 0, 0);
			parts[i].rect = {0, 0, size, size};
			parts[i].trans.SetPosition(trans.GetX(), trans.GetY());
		}
	}

	void render(SDL_Renderer* renderer) const{
		SDL_SetRenderDrawColor(renderer, color.r, color.g, color.b, color.a);
		auto r = SDL_Rect{static_cast<int>(trans.position.x),
					   static_cast<int>(trans.position.y),
					   rect.w,
					   rect.h};
		SDL_RenderFillRect(renderer, &r);
		for(int i = 0; i < player_score; i++){
			auto& pcolor = parts[i].color;
			SDL_SetRenderDrawColor(renderer, pcolor.r, pcolor.g, pcolor.b, pcolor.a);
			r.x = parts[i].trans.position.x;
			r.y = parts[i].trans.position.y;
			SDL_RenderFillRect(renderer, &r);
		}
	}

	void update(double dt){
		x_array_difference[0] = trans.GetX() - parts[0].trans.GetX();
		y_array_difference[0] = trans.GetY() - parts[0].trans.GetY();

		for(int i = 1; i < (player_size - 1); i++){
			x_array_difference[i] = parts[i].trans.GetX() - parts[i + 1].trans.GetX();
			y_array_difference[i] = parts[i].trans.GetY() - parts[i + 1].trans.GetY();
		}

		if(moving_left == true){
			trans.ChangePosition(-movement_speed, 0);
			parts[0].trans.ChangePosition(x_array_difference[0], y_array_difference[0]);

			for(int i = 1; i < player_size; i++){
				parts[i].trans.ChangePosition(x_array_difference[i - 1], y_array_difference[i - 1]);
			}
		} else if(moving_right == true){
			trans.ChangePosition(movement_speed, 0);
			parts[0].trans.ChangePosition(x_array_difference[0], y_array_difference[0]);

			for(int i = 1; i < player_size; i++){
				parts[i].trans.ChangePosition(x_array_difference[i - 1], y_array_difference[i - 1]);
			}
		} else if(moving_up == true){
			trans.ChangePosition(0, -movement_speed);
			parts[0].trans.ChangePosition(x_array_difference[0], y_array_difference[0]);

			for(int i = 1; i < player_size; i++){
				parts[i].trans.ChangePosition(x_array_difference[i - 1], y_array_difference[i - 1]);
			}
		} else if(moving_down == true){
			trans.ChangePosition(0, movement_speed);
			parts[0].trans.ChangePosition(x_array_difference[0], y_array_difference[0]);

			for(int i = 1; i < player_size; i++){
				parts[i].trans.ChangePosition(x_array_difference[i - 1], y_array_difference[i - 1]);
			}
		}

		//collision and bounds-checking
		for(int i = 0; i < player_score; i++){
			if(trans.position == parts[i].trans.position){
				reset();
			}
		}

		if(trans.GetX() > SCREEN_WIDTH || trans.GetX() < 0){
			reset();
		}

		if(trans.GetY() > SCREEN_HEIGHT || trans.GetY() < 0){
			reset();
		}
	}

	void onKeyDown(SDL_Keycode key){
		if(key == SDLK_LEFT){
			moving_left = true;
			moving_right = false;
			moving_up = false;
			moving_down = false;
		} else if(key == SDLK_RIGHT){
			moving_left = false;
			moving_right = true;
			moving_up = false;
			moving_down = false;
		} else if(key == SDLK_UP){
			moving_left = false;
			moving_right = false;
			moving_up = true;
			moving_down = false;
		} else if(key == SDLK_DOWN){
			moving_left = false;
			moving_right = false;
			moving_up = false;
			moving_down = true;
		}
	}

	void reset(){
		player_score = 0;
		moving_right = false;
		moving_left = false;
		moving_up = false;
		moving_down = false;

		trans.SetPosition(starting_x, starting_y);
	}

	
};