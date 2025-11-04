#include <gtest/gtest.h>
#include "Executor.hpp"

namespace adas
{

TEST(ExecutorFastTest, should_return_x_plus_2_given_status_is_fast_command_is_M_and_facing_is_E)
{
    // given: 初始状态（位置(0,0)、朝向E、快速模式）
    std::unique_ptr<Executor> executor(Executor::NewExecutor({0, 0, 'E'}));

    // when: 执行命令"FM"（F开启快速模式，M移动）
    executor->Execute("FM");

    // then: 验证结果（x+2，y不变，朝向不变）
    const Pose target{2, 0, 'E'};
    ASSERT_EQ(target, executor->Query());
}


TEST(ExecutorFastTest, should_return_N_and_x_plus_1_given_status_is_fast_command_is_L_and_facing_is_E)
{
    // given: 初始状态(0,0)、朝向E，快速模式未开启（后续通过命令F激活）
    std::unique_ptr<Executor> executor(Executor::NewExecutor({0, 0, 'E'}));

    // when: 执行命令"FL"（F激活快速模式，L左转）
    executor->Execute("FL");

    // then: 验证结果（x+1，朝向转为N）
    const Pose target{1, 0, 'N'};
    ASSERT_EQ(target, executor->Query());
}

TEST(ExecutorFastTest, should_return_S_and_x_plus_1_given_status_is_fast_command_is_R_and_facing_is_E)
{
    // given: 初始状态(0,0)、朝向E，快速模式未开启
    std::unique_ptr<Executor> executor(Executor::NewExecutor({0, 0, 'E'}));

    // when: 执行命令"FR"（F激活快速模式，R右转）
    executor->Execute("FR");

    // then: 验证结果（x+1，朝向转为S）
    const Pose target{1, 0, 'S'};
    ASSERT_EQ(target, executor->Query());
}

TEST(ExecutorFastTest, should_return_y_plus_1_given_command_is_FFM_and_facing_is_N)
{
    // given: 初始状态（默认朝向N，快速模式未开启）
    std::unique_ptr<Executor> executor(Executor::NewExecutor());

    // when: 执行命令"FFM"（两次F激活快速模式？根据业务逻辑，此处假设F是切换快速模式，最终为非快速模式）
    executor->Execute("FFM");

    // then: 验证结果（y+1，朝向保持N）
    const Pose target{0, 1, 'N'};
    ASSERT_EQ(target, executor->Query());
}

} // namespace adas