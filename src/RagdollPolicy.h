#pragma once
#include <cstdint>

namespace arp {

// GTA VI-inspired activation policy: ragdoll is a terminal/major-fall state,
// not a reaction to every hit. The game adapter must confirm these conditions.
enum class Trigger : uint8_t {
    None = 0,
    DeathConfirmed = 1,
    HighFallConfirmed = 2
};

struct PedContext {
    bool inVehicle = false;
    bool missionExclusiveAnimation = false;
    bool missionCriticalTask = false;
    bool deathConfirmed = false;
    bool highFallConfirmed = false;
};

Trigger EvaluateRagdollTrigger(const PedContext& ped);

} // namespace arp
