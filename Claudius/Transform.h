#pragma once
#include "Vector2.hpp"

struct Transform final{
	Vector2 position;

	void SetPosition(int x, int y){
		position.x = x;
		position.y = y;
	}

	void ChangePosition(int x, int y){
		position.x += x;
		position.y += y;
	}

	int GetX() const{
		return position.x;
	}

	int GetY() const{
		return position.y;
	}	
};