namespace adas {
enum class VehicleType {
    DEFAULT,  // 默认车辆：步长1
    SPORTS_CAR, // 跑车：步长2
    BUS       // 公交车：步长1（指令逻辑单独适配）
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

    // 跑车步长=2，默认/公交车=1
    int GetMoveStep() const {
        return currentType == VehicleType::SPORTS_CAR ? 2 : 1;
    }
};
}  // namespace adas