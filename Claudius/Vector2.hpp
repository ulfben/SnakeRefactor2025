#pragma once

//... used more as a position or a cell than a mathematical vector
//consider renaming.
struct Vector2 final{
    int x{};
    int y{};
   
    constexpr bool operator==(const Vector2& rhs) const noexcept{
        return (this->x == rhs.x && this->y == rhs.y);
    }
    constexpr Vector2& operator+=(const Vector2& rhs) noexcept{
        x += rhs.x;
        y += rhs.y;
        return *this;
    }
};