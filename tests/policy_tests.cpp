#include "../src/RagdollPolicy.h"
#include <cassert>

using arp::EvaluateRagdollTrigger;
using arp::PedContext;
using arp::PolicyConfig;
using arp::Trigger;

int main()
{
    PolicyConfig cfg;

    PedContext ped;
    assert(EvaluateRagdollTrigger(ped, cfg) == Trigger::None);

    ped.inVehicle = true;
    ped.lethalImpactConfirmed = true;
    assert(EvaluateRagdollTrigger(ped, cfg) == Trigger::None);

    ped.inVehicle = false;
    ped.missionExclusiveAnimation = true;
    assert(EvaluateRagdollTrigger(ped, cfg) == Trigger::None);

    ped.missionExclusiveAnimation = false;
    ped.missionCriticalTask = true;
    assert(EvaluateRagdollTrigger(ped, cfg) == Trigger::None);

    ped.missionCriticalTask = false;
    ped.lethalImpactConfirmed = true;
    assert(EvaluateRagdollTrigger(ped, cfg) == Trigger::LethalImpact);

    ped.lethalImpactConfirmed = false;
    ped.wasEjected = true;
    ped.exitSpeedMetersPerSecond = 21.9f;
    assert(EvaluateRagdollTrigger(ped, cfg) == Trigger::None);

    ped.exitSpeedMetersPerSecond = 22.0f;
    assert(EvaluateRagdollTrigger(ped, cfg) == Trigger::HighSpeedEjection);
    return 0;
}
