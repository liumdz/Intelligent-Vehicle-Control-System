#include <gtest/gtest.h>
#include "Executor.hpp"
#include "PoseEq.hpp"

namespace adas {
TEST(ExecutorReverseTest, should_return_x_minus_1_given_status_is_back_command_is_M_and_facing_is_E) {
    auto executor = std::unique_ptr<Executor>(Executor::NewExecutor({0, 0, 'E'}));
    executor->Execute("B M");
    Pose expected{-1, 0, 'E'}; // 倒车步长=1，正确
    ASSERT_EQ(expected, executor->Query());
}

TEST(ExecutorReverseTest, should_return_S_given_status_is_reverse_command_is_L_and_facing_is_E) {
    auto executor = std::unique_ptr<Executor>(Executor::NewExecutor({0, 0, 'E'}));
    executor->Execute("B L");
    Pose expected{0, 0, 'S'}; // 倒车左转，正确
    ASSERT_EQ(expected, executor->Query());
}

TEST(ExecutorReverseTest, should_return_N_given_status_is_reverse_command_is_R_and_facing_is_E) {
    auto executor = std::unique_ptr<Executor>(Executor::NewExecutor({0, 0, 'E'}));
    executor->Execute("B R");
    Pose expected{0, 0, 'N'}; // 倒车右转，正确
    ASSERT_EQ(expected, executor->Query());
}

TEST(ExecutorReverseTest, should_return_y_plus_1_given_command_is_BBM_and_facing_is_N) {
    auto executor = std::unique_ptr<Executor>(Executor::NewExecutor({0, 0, 'N'}));
    executor->Execute("BB M"); // 取消倒车后前进，步长=1
    Pose expected{0, 1, 'N'};
    ASSERT_EQ(expected, executor->Query());
}
}  // namespace adas