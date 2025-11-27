#include "Player.h"
#include "SDL.h"
#include <cmath>

void Player::Initialize(){
	color.SetColor(0, 255, 0, 0);
	rect.SetBounds(0, 0, size, size);
	trans.SetPosition(starting_x, starting_y);
	player_score = 0;

	for(int i = 0; i < player_size; i++){
		parts[i].color.SetColor(255, 0, 0, 0);
		parts[i].rect.SetBounds(0, 0, size, size);
		parts[i].trans.SetPosition(trans.GetX(), trans.GetY());
	}
}

void Player::Render(SDL_Renderer* renderer){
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

void Player::Update(double dt){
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
}

void Player::OnKeyDown(KeyCode key){
	if(key == KeyCode::LEFT_ARROW){
		moving_left = true;
		moving_right = false;
		moving_up = false;
		moving_down = false;
	} else if(key == KeyCode::RIGHT_ARROW){
		moving_left = false;
		moving_right = true;
		moving_up = false;
		moving_down = false;
	} else if(key == KeyCode::UP_ARROW){
		moving_left = false;
		moving_right = false;
		moving_up = true;
		moving_down = false;
	} else if(key == KeyCode::DOWN_ARROW){
		moving_left = false;
		moving_right = false;
		moving_up = false;
		moving_down = true;
	}
}

void Player::ResetPlayer(){
	player_score = 0;
	moving_right = false;
	moving_left = false;
	moving_up = false;
	moving_down = false;

	trans.SetPosition(starting_x, starting_y);
}