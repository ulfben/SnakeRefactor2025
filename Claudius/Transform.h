#pragma once

struct Vector2 final {
	int x = 0; 
	int y = 0;
};
constexpr inline bool operator==(const Vector2& lhs, const Vector2& rhs) noexcept {
	return (lhs.x == rhs.x && lhs.y == rhs.y);
}

struct Transform
{
	Transform();
	Transform(const Transform& rhs);	
	
	void SetPosition(int x, int y);
	void ChangePosition(int x, int y);
		
	int GetX();
	int GetY();	

	Vector2 position;	
};