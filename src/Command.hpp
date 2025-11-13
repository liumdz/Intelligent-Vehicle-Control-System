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
class BackCommand final
{
public:
    const std::function<void(PoseHandler& poseHandler)> operate = [](PoseHandler& poseHandler) noexcept {
        poseHandler.Back();
    };
};
class TurnRoundCommand final
{
public:
    const std::function<void(PoseHandler& poseHandler)> operate = [](PoseHandler& poseHandler) noexcept {
        if (poseHandler.IsFast()) {
            // 快速模式掉头：前进1格（×步长）→ 左转 → 前进1格（×步长）→ 左转
            poseHandler.Move();
            poseHandler.TurnLeft();
            poseHandler.Move();
            poseHandler.TurnLeft();
        } else {
            // 正常模式掉头：左转 → 前进1格（×步长）→ 左转
            poseHandler.TurnLeft();
            poseHandler.Move();
            poseHandler.TurnLeft();
        }
    };
};
}  // namespace ada