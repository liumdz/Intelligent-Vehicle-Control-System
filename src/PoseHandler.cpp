#include "PoseHandler.hpp"

namespace adas
{

PoseHandler::PoseHandler(const Pose& pose) noexcept
    : point(pose.x, pose.y)
    , facing(&Direction::GetDirection(pose.heading))
{
}

// -------------------------- 新增反向状态方法实现 --------------------------
// 实现 Back()：切换反向状态（B指令触发，每次调用翻转状态）
void PoseHandler::Back(void) noexcept
{
    isBack = !isBack;
}

// 实现 IsBack()：返回当前反向状态（供其他方法判断）
bool PoseHandler::IsBack(void) const noexcept
{
    return isBack;
}

// -------------------------- 适配反向的核心方法修改 --------------------------
// 修改 Move()：反向状态下沿当前朝向反方向移动（原有逻辑基础上新增反向判断）
void PoseHandler::Move(void) noexcept
{
    const Point& forwardDelta = facing->Move();  // 原有：获取正向移动增量（如E→(1,0)）
    // 新增：反向状态则增量取反，正向则用原增量
    Point delta = IsBack() ? Point(-forwardDelta.GetX(), -forwardDelta.GetY()) : forwardDelta;
    point += delta;  // 原有：执行移动（增量已适配反向）
}

// 修改 TurnLeft()：反向状态下左转=正向右转（原有逻辑基础上新增反向判断）
void PoseHandler::TurnLeft(void) noexcept
{
    if (IsBack()) {
        facing = &(facing->RightOne());  // 反向左转：等同于正向右转
    } else {
        facing = &(facing->LeftOne());   // 原有：正向左转逻辑
    }
}

// 修改 TurnRight()：反向状态下右转=正向左转（原有逻辑基础上新增反向判断）
void PoseHandler::TurnRight(void) noexcept
{
    if (IsBack()) {
        facing = &(facing->LeftOne());   // 反向右转：等同于正向左转
    } else {
        facing = &(facing->RightOne());  // 原有：正向右转逻辑
    }
}

void PoseHandler::Fast(void) noexcept
{
    fast = !fast;
}

bool PoseHandler::IsFast(void) const noexcept
{
    return fast;
}

Pose PoseHandler::Query(void) const noexcept
{
    Pose pose;
    pose.x = point.GetX();
    pose.y = point.GetY();
    pose.heading = facing->GetHeading();
    return pose;
}

}  // namespace adas