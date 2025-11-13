#pragma once
#include <functional>
#include "PoseHandler.hpp"
namespace adas
{
class MoveCommand final
{
public:
    const std::function<void(PoseHandler& poseHandler)> operate = [](PoseHandler& poseHandler) noexcept {
        if (poseHandler.IsFast()) {
            poseHandler.Move();
        }
        poseHandler.Move();
    };
};
class TurnLeftCommand final
{
public:
    const std::function<void(PoseHandler& poseHandler)> operate = [](PoseHandler& poseHandler) noexcept {
        if (poseHandler.IsFast()) {
            poseHandler.Move();
        }
        poseHandler.TurnLeft();
    };
};
class TurnRightCommand final
{
public:
    const std::function<void(PoseHandler& poseHandler)> operate = [](PoseHandler& poseHandler) noexcept {
        if (poseHandler.IsFast()) {
            poseHandler.Move();
        }
        poseHandler.TurnRight();
    };
};
class FastCommand final
{
public:
    const std::function<void(PoseHandler& poseHandler)> operate = [](PoseHandler& poseHandler) noexcept {
        poseHandler.Fast();
    };
};
// 新增：BackCommand（B指令，切换反向状态）
class BackCommand final
{
public:
    const std::function<void(PoseHandler& poseHandler)> operate = [](PoseHandler& poseHandler) noexcept {
        poseHandler.Back();
    };
};
// 新增：TurnRoundCommand（TR指令，掉头功能）
class TurnRoundCommand final
{
public:
    const std::function<void(PoseHandler& poseHandler)> operate = [](PoseHandler& poseHandler) noexcept {
        if (poseHandler.IsFast()) {
            // 加速状态：前进1格 → 左转90度 → 前进1格 → 左转90度
            poseHandler.Move();
            poseHandler.TurnLeft();
            poseHandler.Move();
            poseHandler.TurnLeft();
        } else {
            // 正常状态：左转90度 → 前进1格 → 左转90度
            poseHandler.TurnLeft();
            poseHandler.Move();
            poseHandler.TurnLeft();
        }
    };
};
}  // namespace adas