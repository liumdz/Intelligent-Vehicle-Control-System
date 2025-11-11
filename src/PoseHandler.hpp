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

    // 原有方法：完全保留（基础移动、转向、快速模式）
    void Move(void) noexcept;       // 基础移动：只移动1次（后续需适配反向）
    void TurnLeft(void) noexcept;   // 基础左转：只转向，不移动（后续需适配反向）
    void TurnRight(void) noexcept;  // 基础右转：只转向，不移动（后续需适配反向）
    void Fast(void) noexcept;       // 切换快速模式状态
    bool IsFast(void) const noexcept;  // 获取快速模式状态
    Pose Query(void) const noexcept;   // 查询当前姿态

    // 新增：反向状态相关方法（支持 B 指令）
    void Back(void) noexcept;       // 切换反向状态（B 指令触发，每次调用翻转状态）
    bool IsBack(void) const noexcept;  // 获取反向状态（供 Move/Turn 方法判断是否反向）

private:
    Point point;          // 原有：坐标（Point 类管理）
    const Direction* facing;  // 原有：方向（Direction 类管理）
    bool fast{false};     // 原有：快速模式状态
    bool isBack{false};   // 新增：反向状态标记（默认 false=正向，true=反向）
};

}  // namespace adas