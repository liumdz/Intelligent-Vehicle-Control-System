#include "Direction.hpp"

namespace adas
{
const Point Direction::points[4] = {{1, 0}, {0, -1}, {-1, 0}, {0, 1}};
const Direction Direction::directions[4] = {
    Direction(0, 'E'),
    Direction(1, 'S'),
    Direction(2, 'W'),
    Direction(3, 'N')
};

const Direction& Direction::GetDirection(const char heading) noexcept
{
    for (const auto& direction : directions) {
        if (direction.heading == heading) {
            return direction;
        }
    }
    return directions[3]; // 兜底返回N
}

Direction::Direction(const unsigned index, const char heading) noexcept
    : index(index), heading(heading)
{
}

const Point& Direction::Move(void) const noexcept
{
    return points[index];
}

const Direction& Direction::LeftOne(void) const noexcept
{
    return directions[(index + 3) % 4];
}

const Direction& Direction::RightOne(void) const noexcept
{
    return directions[(index + 1) % 4];
}

const char Direction::GetHeading(void) const noexcept
{
    return heading;
}
}  // namespace adas