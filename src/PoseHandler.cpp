#include "PoseHandler.hpp"
#include "VehicleConfig.hpp"
#include "Direction.hpp"

namespace adas {
PoseHandler::PoseHandler(const Pose& pose) noexcept
    : point(pose.x, pose.y)
    , facing(&Direction::GetDirection(pose.heading))
    , fast(false)
    , isBack(false)
{
}

void PoseHandler::Back(void) noexcept {
    isBack = !isBack;
}

bool PoseHandler::IsBack(void) const noexcept {
    return isBack;
}

void PoseHandler::Move(void) noexcept {
    const Point& forwardDelta = facing->Move();
    Point delta = IsBack() ? Point(-forwardDelta.GetX(), -forwardDelta.GetY()) : forwardDelta;
    
    int step = VehicleConfig::GetInstance().GetMoveStep();
    delta = Point(delta.GetX() * step, delta.GetY() * step);
    point += delta;
}

void PoseHandler::TurnLeft(void) noexcept {
    if (IsFast()) {
        // 快速模式转向时基础位移为1格（而非直接使用步长）
        int baseStep = 1;
        int step = baseStep * VehicleConfig::GetInstance().GetMoveStep();
        const Point& forwardDelta = facing->Move();
        Point delta = IsBack() ? Point(-forwardDelta.GetX() * step, -forwardDelta.GetY() * step) : 
                                 Point(forwardDelta.GetX() * step, forwardDelta.GetY() * step);
        point += delta;
    }

    if (IsBack()) {
        facing = &(facing->RightOne());
    } else {
        facing = &(facing->LeftOne());
    }
}

void PoseHandler::TurnRight(void) noexcept {
    if (IsFast()) {
        // 快速模式转向时基础位移为1格（而非直接使用步长）
        int baseStep = 1;
        int step = baseStep * VehicleConfig::GetInstance().GetMoveStep();
        const Point& forwardDelta = facing->Move();
        Point delta = IsBack() ? Point(-forwardDelta.GetX() * step, -forwardDelta.GetY() * step) : 
                                 Point(forwardDelta.GetX() * step, forwardDelta.GetY() * step);
        point += delta;
    }

    if (IsBack()) {
        facing = &(facing->LeftOne());
    } else {
        facing = &(facing->RightOne());
    }
}

void PoseHandler::Fast(void) noexcept {
    fast = !fast;
}

bool PoseHandler::IsFast(void) const noexcept {
    return fast;
}

Pose PoseHandler::Query(void) const noexcept {
    Pose pose;
    pose.x = point.GetX();
    pose.y = point.GetY();
    pose.heading = facing->GetHeading();
    return pose;
}
}  // namespace adas