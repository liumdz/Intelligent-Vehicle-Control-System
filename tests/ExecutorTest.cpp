#include <gtest/gtest.h>
#include <memory>
#include <tuple>
#include "Executor.hpp"

namespace adas {

// 为Pose定义==运算符重载，便于测试中比较对象
bool operator==(const Pose& lhs, const Pose& rhs) {
    return std::tie(lhs.x, lhs.y, lhs.heading) == std::tie(rhs.x, rhs.y, rhs.heading);
}

// 测试套：ExecutorTest
// 测试用例：当没有命令时，应返回初始姿态
TEST(ExecutorTest, should_return_init_pose_when_without_command) {
    // given - 初始化测试环境
    std::unique_ptr<Executor> executor(Executor::NewExecutor({0, 0, 'E'}));

    // when - 执行测试操作（此处无命令输入）

    // then - 验证结果
    const Pose target({0, 0, 'E'});
    ASSERT_EQ(target, executor->Query());
}
TEST(ExecutorTest, should_return_default_pose_when_without_init_and_command) {
    // given
    std::unique_ptr<Executor> executor(Executor::NewExecutor());

    // when

    // then
    const Pose target({0, 0, 'N'});
    ASSERT_EQ(target, executor->Query());
}

}  // namespace adas