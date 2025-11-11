// src/Point.cpp
#include "Point.hpp"

namespace adas
{
// 构造函数实现
Point::Point(const int x, const int y) noexcept
    : x(x), y(y)
{
}

// 拷贝构造函数实现
Point::Point(const Point& rhs) noexcept
    : x(rhs.x), y(rhs.y)
{
}

// 拷贝赋值运算符实现
Point& Point::operator=(const Point& rhs) noexcept
{
    if (this != &rhs)  // 防止自赋值
    {
        x = rhs.x;
        y = rhs.y;
    }
    return *this;
}

// += 运算符重载实现
Point& Point::operator+=(const Point& rhs) noexcept
{
    x += rhs.x;
    y += rhs.y;
    return *this;
}

// GetX() 访问器实现
int Point::GetX(void) const noexcept
{
    return x;
}

// GetY() 访问器实现
int Point::GetY(void) const noexcept
{
    return y;
}
}  // namespace adas