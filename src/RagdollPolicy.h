#pragma once
#include <cstdint>

namespace arp {

enum class Trigger : uint8_t {
    None = 0,
    HighSpeedEjection = 1,
    LethalImpact = 2
};

struct PedContext {
    bool inVehicle = false;
    bool missionExclusiveAnimation = false;
    bool missionCriticalTask = false;
    bool lethalImpactConfirmed = false;
    bool wasEjected = false;
    float exitSpeedMetersPerSecond = 0.0f;
};

struct PolicyConfig {
    float minimumEjectionSpeed = 22.0f; // 79.2 km/h
};

Trigger EvaluateRagdollTrigger(const PedContext& ped, const PolicyConfig& config);

} // namespace arp
