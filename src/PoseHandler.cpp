#include "PoseHandler.hpp"
#include "VehicleConfig.hpp"
#include "Direction.hpp"

namespace adas {
// 修正：初始化列表顺序与成员变量声明顺序一致（point → facing → fast → isBack）
PoseHandler::PoseHandler(const Pose& pose) noexcept
    : point(pose.x, pose.y)
    , facing(&Direction::GetDirection(pose.heading))
    , fast(false)  // 先初始化 fast（声明在第30行）
    , isBack(false) // 后初始化 isBack（声明在第31行）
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
        int step = VehicleConfig::GetInstance().GetMoveStep();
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
        int step = VehicleConfig::GetInstance().GetMoveStep();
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