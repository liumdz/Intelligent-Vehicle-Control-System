#include <gtest/gtest.h>
#include "../include/Executor.hpp"
#include "PoseEq.hpp"
#include "../src/VehicleConfig.hpp"

namespace adas {
class SportsCarTest : public ::testing::Test {
protected:
    std::unique_ptr<Executor> executor;

    void SetUp() override {
        VehicleConfig::GetInstance().SetVehicleType(VehicleType::SPORTS_CAR); 
        executor = std::unique_ptr<Executor>(Executor::NewExecutor({0, 0, 'E'}));
    }

    void TearDown() override {
        VehicleConfig::GetInstance().SetVehicleType(VehicleType::DEFAULT); 
    }
};

TEST_F(SportsCarTest, Normal_M) {
    executor->Execute("M");
    Pose expected{2, 0, 'E'};
    ASSERT_EQ(expected, executor->Query());
}

TEST_F(SportsCarTest, Normal_L) {
    executor->Execute("L");
    Pose expected{0, 0, 'N'}; 
    ASSERT_EQ(expected, executor->Query());
}

TEST_F(SportsCarTest, Fast_M) {
    executor->Execute("FM");
    Pose expected{4, 0, 'E'}; 
    ASSERT_EQ(expected, executor->Query());
}

TEST_F(SportsCarTest, Reverse_M) {
    executor->Execute("BM");
    Pose expected{-2, 0, 'E'}; 
    ASSERT_EQ(expected, executor->Query());
}

TEST_F(SportsCarTest, Fast_TurnLeft) {
    executor->Execute("FL");
    Pose expected{4, 0, 'N'}; 
    ASSERT_EQ(expected, executor->Query());
}

TEST_F(SportsCarTest, Reverse_TurnRight) {
    executor->Execute("BR");
    Pose expected{0, 0, 'N'}; 
    ASSERT_EQ(expected, executor->Query());
}

TEST_F(SportsCarTest, Fast_Reverse_M) {
    executor->Execute("FBM");
    Pose expected{-4, 0, 'E'};
    ASSERT_EQ(expected, executor->Query());
}

TEST_F(SportsCarTest, Fast_TurnRight) {
    executor->Execute("FR");
    Pose expected{4, 0, 'S'}; 
    ASSERT_EQ(expected, executor->Query());
}

TEST_F(SportsCarTest, Fast_Reverse_Move) {
    executor->Execute("FBM");
    Pose expected{-4, 0, 'E'};
    ASSERT_EQ(expected, executor->Query());
}

TEST_F(SportsCarTest, TurnRound) {
    executor->Execute("TR");
    Pose expected{0, 2, 'W'};
    ASSERT_EQ(expected, executor->Query());
}

TEST_F(SportsCarTest, Fast_Reverse_TurnLeft) {
    executor->Execute("FBL");
    Pose expected{-4, 0, 'S'};
    ASSERT_EQ(expected, executor->Query());
}

}  // namespace adas