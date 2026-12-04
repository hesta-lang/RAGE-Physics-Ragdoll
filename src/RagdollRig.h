#pragma once

#include <cstdint>

namespace arp {

// Logical regions only. Game bone IDs must be resolved against the exact
// GTA SA 2.00 ARM32 skeleton before any live pose is modified.
enum class BodyPart : uint8_t {
    Pelvis, SpineLower, SpineUpper, Head,
    LeftUpperArm, LeftForearm, RightUpperArm, RightForearm,
    LeftThigh, LeftShin, RightThigh, RightShin, LeftFoot, RightFoot, Count
};

struct JointDefinition {
    BodyPart parent;
    BodyPart child;
    float stiffness;
    float damping;
    float maximumTorque;
};

// Initial 14-region / 13-joint tree. Gains are provisional controller values,
// not measured GTA masses, inertias, or final in-game tuning.
inline constexpr JointDefinition kInitialRigJoints[] = {
    {BodyPart::Pelvis, BodyPart::SpineLower, 42.0f, 6.0f, 85.0f},
    {BodyPart::SpineLower, BodyPart::SpineUpper, 36.0f, 5.5f, 70.0f},
    {BodyPart::SpineUpper, BodyPart::Head, 24.0f, 4.0f, 35.0f},
    {BodyPart::SpineUpper, BodyPart::LeftUpperArm, 20.0f, 3.5f, 30.0f},
    {BodyPart::LeftUpperArm, BodyPart::LeftForearm, 16.0f, 3.0f, 18.0f},
    {BodyPart::SpineUpper, BodyPart::RightUpperArm, 20.0f, 3.5f, 30.0f},
    {BodyPart::RightUpperArm, BodyPart::RightForearm, 16.0f, 3.0f, 18.0f},
    {BodyPart::Pelvis, BodyPart::LeftThigh, 48.0f, 7.0f, 95.0f},
    {BodyPart::LeftThigh, BodyPart::LeftShin, 30.0f, 5.0f, 48.0f},
    {BodyPart::LeftShin, BodyPart::LeftFoot, 14.0f, 2.5f, 14.0f},
    {BodyPart::Pelvis, BodyPart::RightThigh, 48.0f, 7.0f, 95.0f},
    {BodyPart::RightThigh, BodyPart::RightShin, 30.0f, 5.0f, 48.0f},
    {BodyPart::RightShin, BodyPart::RightFoot, 14.0f, 2.5f, 14.0f}
};

inline constexpr uint32_t kInitialRigJointCount =
    static_cast<uint32_t>(sizeof(kInitialRigJoints) / sizeof(kInitialRigJoints[0]));

} // namespace arp
