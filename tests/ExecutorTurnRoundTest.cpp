#include <gtest/gtest.h>
#include "../src/ExecutorImpl.hpp"
#include "PoseEq.hpp"
#include "Executor.hpp"

namespace adas
{
TEST(ExecutorTurnRoundTest, should_fast_tr_build_forward_left_forward_left)
{
    std::unique_ptr<Executor> executor(Executor::NewExecutor({0, 0, 'E'}));
    ASSERT_NE(executor, nullptr);
    executor->Execute("FTR");
    // 快速模式掉头逻辑：前进1→左转→前进1→左转（步长1，累计(2,2)）
    const Pose target{2, 2, 'W'};
    ASSERT_EQ(target, executor->Query());
}

TEST(ExecutorTurnRoundTest, in_the_B_state_the_reverse_command_will_be_ignored)
{
    std::unique_ptr<Executor> executor(Executor::NewExecutor({0, 0, 'E'}));
    ASSERT_NE(executor, nullptr);
    executor->Execute("BTR");
    const Pose target{0, 1, 'W'};
    ASSERT_EQ(target, executor->Query());
}

TEST(ExecutorTurnRoundTest, should_normal_tr_build_left_forward_left)
{
    std::unique_ptr<Executor> executor(Executor::NewExecutor({0, 0, 'E'}));
    ASSERT_NE(executor, nullptr);
    executor->Execute("TR");
    const Pose target{0, 1, 'W'};
    ASSERT_EQ(target, executor->Query());
}

TEST(ExecutorTurnRoundTest, single_T_command_should_do_nothing)
{
    std::unique_ptr<Executor> executor(Executor::NewExecutor({0, 0, 'E'}));
    ASSERT_NE(executor, nullptr);
    executor->Execute("T");
    const Pose target{0, 0, 'E'};
    ASSERT_EQ(target, executor->Query());
}
}  // namespace adas

int main(int argc, char **argv)
{
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}