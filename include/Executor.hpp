#pragma once

#include <string>

namespace adas {

struct Pose {
    int x;
    int y;
    char heading='E';
};

class Executor {
public:
    // 调用者在不再需要时应删除*executor
    static Executor* NewExecutor(const Pose& pose={0,0,'N'}) noexcept;

public:
    Executor() = default;
    virtual ~Executor() = default;

    // 禁用拷贝构造和赋值运算符
    Executor(const Executor&) = delete;
    Executor& operator=(const Executor&) = delete;

public:
    virtual void Execute(const std::string& command) noexcept = 0;
    virtual Pose Query() const noexcept = 0;
};

}  // namespace adas