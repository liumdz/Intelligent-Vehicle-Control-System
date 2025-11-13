#include <gtest/gtest.h>
#include "../include/Executor.hpp"
#include "PoseEq.hpp"
#include "../src/VehicleConfig.hpp"

namespace adas {
class BusTest : public ::testing::Test {
protected:
    std::unique_ptr<Executor> executor;
    void SetUp() override {
        VehicleConfig::GetInstance().SetVehicleType(VehicleType::BUS);
        executor = std::unique_ptr<Executor>(Executor::NewExecutor({0, 0, 'E'}));
    }

    void TearDown() override {
        VehicleConfig::GetInstance().SetVehicleType(VehicleType::DEFAULT);
    }
};

// 正常前进
TEST_F(BusTest, Normal_Move) {
    executor->Execute("M");
    Pose expected{1, 0, 'E'};
    ASSERT_EQ(expected, executor->Query());
}

// 正常左转（先移动1格，再转向）
TEST_F(BusTest, Normal_TurnLeft) {
    executor->Execute("L");
    Pose expected{1, 0, 'N'};
    ASSERT_EQ(expected, executor->Query());
}

// 正常右转（先移动1格，再转向）
TEST_F(BusTest, Normal_TurnRight) {
    executor->Execute("R");
    Pose expected{1, 0, 'S'};
    ASSERT_EQ(expected, executor->Query());
}

// 倒车前进
TEST_F(BusTest, Reverse_Move) {
    executor->Execute("B M");
    Pose expected{-1, 0, 'E'};
    ASSERT_EQ(expected, executor->Query());
}

// 倒车左转（先移动1格，再转向S）
TEST_F(BusTest, Reverse_TurnLeft) {
    executor->Execute("B L");
    Pose expected{-1, 0, 'S'};
    ASSERT_EQ(expected, executor->Query());
}

// 倒车右转（先移动1格，再转向N）
TEST_F(BusTest, Reverse_TurnRight) {
    executor->Execute("B R");
    Pose expected{-1, 0, 'N'};
    ASSERT_EQ(expected, executor->Query());
}

// 加速前进（步长翻倍）
TEST_F(BusTest, Fast_Move) {
    executor->Execute("F M");
    Pose expected{2, 0, 'E'};
    ASSERT_EQ(expected, executor->Query());
}

// 加速左转（先移动2格，再转向）
TEST_F(BusTest, Fast_TurnLeft) {
    executor->Execute("F L");
    Pose expected{2, 0, 'N'};
    ASSERT_EQ(expected, executor->Query());
}

// 加速右转（先移动2格，再转向）
TEST_F(BusTest, Fast_TurnRight) {
    executor->Execute("F R");
    Pose expected{2, 0, 'S'};
    ASSERT_EQ(expected, executor->Query());
}

// 加速倒车前进（步长翻倍且反向）
TEST_F(BusTest, Fast_Reverse_Move) {
    executor->Execute("F B M");
    Pose expected{-2, 0, 'E'};
    ASSERT_EQ(expected, executor->Query());
}

// 多指令组合（加速左转后前进）
TEST_F(BusTest, Multi_Command) {
    executor->Execute("FLM");
    // 逻辑：F(快速模式)→L(前进2格+左转N)→M(前进1格)，最终(2,1)朝向N
    Pose expected{2, 1, 'N'};
    ASSERT_EQ(expected, executor->Query());
}
}  // namespace adas