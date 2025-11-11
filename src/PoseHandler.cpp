#include "PoseHandler.hpp"

namespace adas
{
PoseHandler::PoseHandler(const Pose& pose) noexcept
    : point(pose.x, pose.y)
    , facing(&Direction::GetDirection(pose.heading))
{
}

void PoseHandler::Move(void) noexcept
{
    const Point& delta = facing->Move();
    point += delta;  // 只移动1次，不翻倍
}


void PoseHandler::TurnLeft(void) noexcept
{
    facing = &(facing->LeftOne());
}


void PoseHandler::TurnRight(void) noexcept
{
    facing = &(facing->RightOne());
}


void PoseHandler::Fast(void) noexcept
{
    fast = !fast;
}


bool PoseHandler::IsFast(void) const noexcept
{
    return fast;
}

// 查询姿态：组装 Pose 返回
Pose PoseHandler::Query(void) const noexcept
{
    Pose pose;
    pose.x = point.GetX();
    pose.y = point.GetY();
    pose.heading = facing->GetHeading();
    return pose;
}

}  // namespace adas