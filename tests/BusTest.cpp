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

TEST_F(BusTest, Normal_Move) {
    executor->Execute("M");
    Pose expected{1, 0, 'E'};
    ASSERT_EQ(expected, executor->Query());
}

TEST_F(BusTest, Normal_TurnLeft) {
    executor->Execute("L");
    Pose expected{1, 0, 'N'};
    ASSERT_EQ(expected, executor->Query());
}

TEST_F(BusTest, Normal_TurnRight) {
    executor->Execute("R");
    Pose expected{1, 0, 'S'};
    ASSERT_EQ(expected, executor->Query());
}

TEST_F(BusTest, Reverse_Move) {
    executor->Execute("B M");
    Pose expected{-1, 0, 'E'};
    ASSERT_EQ(expected, executor->Query());
}

TEST_F(BusTest, Reverse_TurnLeft) {
    executor->Execute("B L");
    Pose expected{-1, 0, 'S'};
    ASSERT_EQ(expected, executor->Query());
}

TEST_F(BusTest, Reverse_TurnRight) {
    executor->Execute("B R");
    Pose expected{-1, 0, 'N'};
    ASSERT_EQ(expected, executor->Query());
}

TEST_F(BusTest, Fast_Move) {
    executor->Execute("F M");
    Pose expected{2, 0, 'E'};
    ASSERT_EQ(expected, executor->Query());
}

TEST_F(BusTest, Fast_TurnLeft) {
    executor->Execute("F L");
    Pose expected{3, 0, 'N'}; 
    ASSERT_EQ(expected, executor->Query());
}

TEST_F(BusTest, Fast_TurnRight) {
    executor->Execute("F R");
    Pose expected{3, 0, 'S'}; 
    ASSERT_EQ(expected, executor->Query());
}

TEST_F(BusTest, Fast_Reverse_Move) {
    executor->Execute("F B M");
    Pose expected{-2, 0, 'E'};
    ASSERT_EQ(expected, executor->Query());
}

TEST_F(BusTest, Multi_Command) {
    executor->Execute("FLM");
    Pose expected{3, 2, 'N'}; 
    ASSERT_EQ(expected, executor->Query());
}
}  // namespace adas