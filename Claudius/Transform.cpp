#include "Transform.h"

Transform::Transform() : position()
{
}

Transform::Transform(const Transform& rhs) : position(rhs.position)
{
}

void Transform::SetPosition(int x, int y)
{
	position.x = x;
	position.y = y;
}

void Transform::ChangePosition(int x, int y)
{
	position.x += x;
	position.y += y;
}




int Transform::GetX()
{
	return position.x;
}

int Transform::GetY()
{
	return position.y;
}
