#pragma once		// #pragma once == Compile this file once.
#include "SDL.h"
#include "Transform.h"
#include "Color.h"
#include "Rectangle.h"
#include "KeyCode.h"

struct Player
{
	struct PlayerPart
	{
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
	void OnKeyDown(SDL_Keycode key);
	void Initialize();
	void Render(SDL_Renderer* render);
	void Update(double dt);
	void ResetPlayer();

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
};