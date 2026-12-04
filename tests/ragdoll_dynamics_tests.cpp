#include "../src/RagdollDynamics.h"
#include "../src/RagdollRig.h"

#include <cassert>
#include <cmath>
#include <limits>

int main()
{
    using namespace arp;
    static_assert(static_cast<unsigned>(BodyPart::Count) == 14, "14 body regions expected");
    static_assert(kInitialRigJointCount == 13, "13 joints expected");

    JointFeedback joint;
    joint.currentRelativeOrientation = {0.0f, 0.0f, 0.247404f, 0.968912f};
    joint.targetRelativeOrientation = {};
    joint.stiffness = 20.0f;
    joint.damping = 0.0f;
    joint.maximumTorque = 100.0f;
    const Vec3 correction = ComputeJointTorque(joint);
    assert(correction.z < -9.0f && correction.z > -11.0f);

    joint.maximumTorque = 2.0f;
    const Vec3 limited = ComputeJointTorque(joint);
    assert(std::fabs(limited.z) <= 2.001f);

    joint.currentRelativeOrientation = {};
    joint.targetRelativeOrientation = {};
    joint.parentAngularVelocity = {};
    joint.childAngularVelocity = {0.0f, 0.0f, 2.0f};
    joint.stiffness = 0.0f;
    joint.damping = 3.0f;
    joint.maximumTorque = 100.0f;
    const Vec3 damped = ComputeJointTorque(joint);
    assert(std::fabs(damped.z + 6.0f) < 0.001f);

    BalanceFeedback balance;
    balance.centerOfMass = {1.0f, 0.0f, 0.0f};
    balance.targetCenterOfMass = {};
    balance.linearVelocity = {};
    balance.stiffness = 10.0f;
    balance.damping = 0.0f;
    balance.maximumForce = 100.0f;
    const Vec3 force = ComputeBalanceForce(balance);
    assert(std::fabs(force.x + 10.0f) < 0.001f);

    balance.maximumForce = 3.0f;
    const Vec3 bounded = ComputeBalanceForce(balance);
    assert(std::fabs(bounded.x + 3.0f) < 0.001f);

    joint.currentRelativeOrientation.x = std::numeric_limits<float>::quiet_NaN();
    const Vec3 safe = ComputeJointTorque(joint);
    assert(std::isfinite(safe.x) && std::isfinite(safe.y) && std::isfinite(safe.z));
    return 0;
}
