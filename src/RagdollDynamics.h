#pragma once

namespace arp {

struct Vec3 {
    float x = 0.0f;
    float y = 0.0f;
    float z = 0.0f;
};

struct Quaternion {
    float x = 0.0f;
    float y = 0.0f;
    float z = 0.0f;
    float w = 1.0f;
};

struct JointFeedback {
    Quaternion currentRelativeOrientation;
    Quaternion targetRelativeOrientation;
    Vec3 parentAngularVelocity;
    Vec3 childAngularVelocity;
    float stiffness = 28.0f;
    float damping = 4.5f;
    float maximumTorque = 65.0f;
};

struct BalanceFeedback {
    Vec3 centerOfMass;
    Vec3 targetCenterOfMass;
    Vec3 linearVelocity;
    float stiffness = 18.0f;
    float damping = 7.0f;
    float maximumForce = 120.0f;
};

// Torque request for the child body. Apply its opposite to the parent.
Vec3 ComputeJointTorque(const JointFeedback& feedback);

// Bounded root-force request. A verified GTA physical adapter must apply it.
Vec3 ComputeBalanceForce(const BalanceFeedback& feedback);

} // namespace arp
