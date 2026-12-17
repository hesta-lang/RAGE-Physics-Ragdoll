#include "../src/RagdollPolicy.h"
#include <cassert>

using arp::EvaluateRagdollTrigger;
using arp::PedContext;
using arp::Trigger;

int main()
{
    PedContext ped;
    assert(EvaluateRagdollTrigger(ped) == Trigger::None);

    // Non-lethal hits/ordinary impacts and vehicle ejections are not triggers.
    assert(EvaluateRagdollTrigger(ped) == Trigger::None);

    // A confirmed death activates ragdoll unless a higher-priority game state owns the ped.
    ped.deathConfirmed = true;
    assert(EvaluateRagdollTrigger(ped) == Trigger::DeathConfirmed);

    ped.inVehicle = true;
    assert(EvaluateRagdollTrigger(ped) == Trigger::None);
    ped.inVehicle = false;

    ped.deathConfirmed = false;
    ped.missionExclusiveAnimation = true;
    assert(EvaluateRagdollTrigger(ped) == Trigger::None);
    ped.missionExclusiveAnimation = false;

    ped.missionCriticalTask = true;
    assert(EvaluateRagdollTrigger(ped) == Trigger::None);
    ped.missionCriticalTask = false;

    // The adapter confirms a high fall; policy does not guess a height threshold.
    ped.highFallConfirmed = true;
    assert(EvaluateRagdollTrigger(ped) == Trigger::HighFallConfirmed);

    ped.highFallConfirmed = false;
    assert(EvaluateRagdollTrigger(ped) == Trigger::None);
    return 0;
}
