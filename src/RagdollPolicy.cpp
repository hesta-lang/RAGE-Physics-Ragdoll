#include "RagdollPolicy.h"

namespace arp {

Trigger EvaluateRagdollTrigger(const PedContext& ped, const PolicyConfig& config)
{
    // Never take pose control from a seated ped.
    if (ped.inVehicle)
        return Trigger::None;

    // Mission-owned animation/task state has priority over physics.
    if (ped.missionExclusiveAnimation || ped.missionCriticalTask)
        return Trigger::None;

    // Only a confirmed lethal impact may activate this path.
    if (ped.lethalImpactConfirmed)
        return Trigger::LethalImpact;

    // Ejection is valid only after leaving the vehicle.
    if (ped.wasEjected &&
        ped.exitSpeedMetersPerSecond >= config.minimumEjectionSpeed)
        return Trigger::HighSpeedEjection;

    return Trigger::None;
}

} // namespace arp
