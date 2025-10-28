#include "ExecutorImpl.hpp"

namespace adas {

Executor* Executor::NewExecutor(const Pose& pose) noexcept {
    return new (std::nothrow) ExecutorImpl(pose);
}

ExecutorImpl::ExecutorImpl(const Pose& pose) noexcept :pose(pose){
}

void ExecutorImpl::Execute(const std::string& commands) noexcept {
    for (char cmd : commands) {
        switch (cmd) {
            case 'M':  // 移动逻辑（已正确，保持不变）
                if (pose.heading == 'E') {
                    pose.x += 1;
                } else if (pose.heading == 'W') {
                    pose.x -= 1;
                } else if (pose.heading == 'N') {
                    pose.y += 1;
                } else if (pose.heading == 'S') {
                    pose.y -= 1;
                }
                break;

            case 'L':  // 左转逻辑：E→N→W→S→E
                switch (pose.heading) {
                    case 'E': pose.heading = 'N'; break;
                    case 'N': pose.heading = 'W'; break;
                    case 'W': pose.heading = 'S'; break;
                    case 'S': pose.heading = 'E'; break;
                }
                break;

            case 'R':  // 右转逻辑：E→S→W→N→E
                switch (pose.heading) {
                    case 'E': pose.heading = 'S'; break;
                    case 'S': pose.heading = 'W'; break;
                    case 'W': pose.heading = 'N'; break;
                    case 'N': pose.heading = 'E'; break;
                }
                break;

            default:  // 忽略无效命令
                break;
        }
    }
}


Pose ExecutorImpl::Query() const noexcept {
    return pose;
}

}  // namespace adas