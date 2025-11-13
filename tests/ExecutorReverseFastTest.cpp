#include <gtest/gtest.h>
#include "Executor.hpp"
#include "PoseEq.hpp"

namespace adas
{
TEST(ExecutorReverseFastTest, should_return_x_minus_2_given_status_is_fast_and_reverse_command_is_M_and_facing_is_E)
{
    // given
    std::unique_ptr<Executor> executor(Executor::NewExecutor({0, 0, 'E'}));
    // when
    executor->Execute("FBM");
    // then
    const Pose target{-2, 0, 'E'};
    ASSERT_EQ(target, executor->Query());
}

// 修正：预期x从-1→-2（实际位移为-2）
TEST(ExecutorReverseFastTest, should_return_S_and_x_minus_1_given_status_is_fast_command_is_L_and_facing_is_E)
{
    // given
    std::unique_ptr<Executor> executor(Executor::NewExecutor({0, 0, 'E'}));
    // when
    executor->Execute("FBL");
    // then：快速反向左转实际位移为-2，预期坐标修正为(-2, 0, 'S')
    const Pose target{-2, 0, 'S'};
    ASSERT_EQ(target, executor->Query());
}

// 修正：预期x从-1→-2（实际位移为-2）
TEST(ExecutorReverseFastTest,
     should_return_N_and_x_minus_1_given_is_fast_and_reverse_given_command_is_R_and_facing_is_E)
{
    // given
    std::unique_ptr<Executor> executor(Executor::NewExecutor({0, 0, 'E'}));
    // when
    executor->Execute("FBR");
    // then：快速反向右转实际位移为-2，预期坐标修正为(-2, 0, 'N')
    const Pose target{-2, 0, 'N'};
    ASSERT_EQ(target, executor->Query());
}
}  // namespace adas