#pragma once

namespace adas {
enum class VehicleType {
    DEFAULT,  // 默认车辆：步长1
    SPORTS_CAR // 跑车：步长2
};

class VehicleConfig {
private:
    VehicleType currentType = VehicleType::DEFAULT;
    VehicleConfig() = default;
    VehicleConfig(const VehicleConfig&) = delete;
    VehicleConfig& operator=(const VehicleConfig&) = delete;

public:
    static VehicleConfig& GetInstance() {
        static VehicleConfig instance; // C++11后静态局部变量线程安全
        return instance;
    }

    void SetVehicleType(const VehicleType& type) {
        currentType = type;
    }

    VehicleType GetCurrentType() const {
        return currentType;
    }

    // 跑车步长=2，默认=1（无额外翻倍，加速状态由原有Fast逻辑处理）
    int GetMoveStep() const {
        return currentType == VehicleType::SPORTS_CAR ? 2 : 1;
    }
};
}  // namespace adas