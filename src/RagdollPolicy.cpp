#include "RagdollPolicy.h"

namespace arp {

Trigger EvaluateRagdollTrigger(const PedContext& ped)
{
    // Never take pose control from a seated ped.
    if (ped.inVehicle)
        return Trigger::None;

    // Mission-owned animation/task state has priority over physics.
    if (ped.missionExclusiveAnimation || ped.missionCriticalTask)
        return Trigger::None;

    // Death is a valid terminal ragdoll trigger.
    if (ped.deathConfirmed)
        return Trigger::DeathConfirmed;

    // A high fall is valid only after the game adapter confirms the fall
    // threshold/landing condition. The threshold is intentionally not guessed here.
    if (ped.highFallConfirmed)
        return Trigger::HighFallConfirmed;

    // Non-lethal bullets, ordinary impacts and vehicle ejections do not trigger.
    return Trigger::None;
}

} // namespace arp
