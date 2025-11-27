#pragma once

struct Vector2 final {
	int x = 0; 
	int y = 0;
};
constexpr inline bool operator==(const Vector2& lhs, const Vector2& rhs) noexcept {
	return (lhs.x == rhs.x && lhs.y == rhs.y);
}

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

	int GetX(){
		return position.x;
	}

	int GetY(){
		return position.y;
	}	
};