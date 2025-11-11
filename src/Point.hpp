#pragma once

namespace adas
{

class Point final
{
public:
    // 构造函数（带坐标参数）
    Point(const int x, const int y) noexcept;

    // 拷贝构造函数
    Point(const Point& rhs) noexcept;

    // 拷贝赋值运算符
    Point& operator=(const Point& rhs) noexcept;

    // += 运算符重载
    Point& operator+=(const Point& rhs) noexcept;

public:
    // 坐标访问器
    int GetX(void) const noexcept;
    int GetY(void) const noexcept;

private:
    int x;
    int y;
};

}  // namespace adas