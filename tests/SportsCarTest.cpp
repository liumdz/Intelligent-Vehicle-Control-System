#include <gtest/gtest.h>
#include "../include/Executor.hpp"
#include "PoseEq.hpp"
#include "../src/VehicleConfig.hpp"

namespace adas {
class SportsCarTest : public ::testing::Test {
protected:
    std::unique_ptr<Executor> executor;

    void SetUp() override {
        // 确保设置为跑车类型（关键：必须在NewExecutor前设置）
        VehicleConfig::GetInstance().SetVehicleType(VehicleType::SPORTS_CAR);
        executor = std::unique_ptr<Executor>(Executor::NewExecutor({0, 0, 'E'}));
    }

    void TearDown() override {
        VehicleConfig::GetInstance().SetVehicleType(VehicleType::DEFAULT);
    }
};

// 跑车正常M：步长2 → 预期(2,0,'E')
TEST_F(SportsCarTest, Normal_M) {
    executor->Execute("M");
    Pose expected{2, 0, 'E'};
    ASSERT_EQ(expected, executor->Query());
}

// 跑车正常L：不加速→不移动，直接左转 → 预期(0,0,'N')（之前预期错误，正常L不加速不移动）
TEST_F(SportsCarTest, Normal_L) {
    executor->Execute("L");
    Pose expected{0, 0, 'N'};
    ASSERT_EQ(expected, executor->Query());
}

// 跑车加速M：步长2×加速2 → 预期(4,0,'E')
TEST_F(SportsCarTest, Fast_M) {
    executor->Execute("F M");
    Pose expected{4, 0, 'E'};
    ASSERT_EQ(expected, executor->Query());
}

// 跑车倒车M：步长2×倒车→-2 → 预期(-2,0,'E')
TEST_F(SportsCarTest, Reverse_M) {
    executor->Execute("B M");
    Pose expected{-2, 0, 'E'};
    ASSERT_EQ(expected, executor->Query());
}

// 跑车加速+左转：步长2×加速2 → 移动4格，左转 → 预期(4,0,'N')
TEST_F(SportsCarTest, Fast_TurnLeft) {
    executor->Execute("F L");
    Pose expected{4, 0, 'N'};
    ASSERT_EQ(expected, executor->Query());
}

// 跑车倒车+右转：不加速→不移动，倒车右转=正向左转 → 预期(0,0,'N')（之前预期错误）
TEST_F(SportsCarTest, Reverse_TurnRight) {
    executor->Execute("B R");
    Pose expected{0, 0, 'N'};
    ASSERT_EQ(expected, executor->Query());
}

// 跑车加速+倒车+M：步长2×加速2×倒车→-4 → 预期(-4,0,'E')
TEST_F(SportsCarTest, Fast_Reverse_M) {
    executor->Execute("F B M");
    Pose expected{-4, 0, 'E'};
    ASSERT_EQ(expected, executor->Query());
}
}  // namespace adas