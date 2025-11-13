#include "ExecutorImpl.hpp"
#include "Command.hpp"
#include "PoseHandler.hpp"
#include <memory>
#include <unordered_map>
namespace adas
{
Executor* Executor::NewExecutor(const Pose& pose) noexcept
{
    return new (std::nothrow) ExecutorImpl(pose);
}
ExecutorImpl::ExecutorImpl(const Pose& pose) noexcept : poseHandler(pose)
{
}
void ExecutorImpl::Execute(const std::string& commands) noexcept
{
    std::unordered_map<char, std::function<void(PoseHandler& poseHandler)>> cmderMap;
    MoveCommand moveCommand;
    cmderMap.emplace('M', moveCommand.operate);
    TurnLeftCommand turnLeftCommand;
    cmderMap.emplace('L', turnLeftCommand.operate);
    TurnRightCommand turnRightCommand;
    cmderMap.emplace('R', turnRightCommand.operate);
    FastCommand fastCommand;
    cmderMap.emplace('F', fastCommand.operate);
    BackCommand backCommand;
    cmderMap.emplace('B', backCommand.operate);
    // 初始化掉头指令
    TurnRoundCommand turnRoundCommand;

    size_t i = 0;
    const size_t len = commands.size();
    while (i < len) {
        // 优先匹配双字符TR指令
        if (i + 1 < len && commands[i] == 'T' && commands[i + 1] == 'R') {
            turnRoundCommand.operate(poseHandler);
            i += 2; // 跳过TR两个字符
        } else {
            // 处理单字符指令
            const auto cmd = commands[i];
            const auto it = cmderMap.find(cmd);
            if (it != cmderMap.end()) {
                it->second(poseHandler);
            }
            i += 1;
        }
    }
}
void ExecutorImpl::Fast() noexcept
{
    fast = !fast;
}
bool ExecutorImpl::IsFast() const noexcept
{
    return fast;
}
Pose ExecutorImpl::Query() const noexcept
{
    return poseHandler.Query();
}
}  // namespace adas