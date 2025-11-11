#pragma once
#include "Executor.hpp"
#include "Point.hpp"
#include "Direction.hpp"

namespace adas
{
class PoseHandler final
{
public:
    PoseHandler(const Pose& pose) noexcept;
    PoseHandler(const PoseHandler&) = delete;
    PoseHandler& operator=(const PoseHandler&) = delete;

    // 基础移动：只移动1次（无快速模式处理，完全由 Command 控制）
    void Move(void) noexcept;
    // 基础左转：只转向，不移动（移动由 Command 控制）
    void TurnLeft(void) noexcept;
    // 基础右转：只转向，不移动（移动由 Command 控制）
    void TurnRight(void) noexcept;
    // 切换快速模式状态
    void Fast(void) noexcept;
    // 获取快速模式状态
    bool IsFast(void) const noexcept;
    // 查询当前姿态
    Pose Query(void) const noexcept;

private:
    Point point;          // 坐标（Point 类管理）
    const Direction* facing;  // 方向（Direction 类管理）
    bool fast{false};     // 快速模式状态
};

}  // namespace adas