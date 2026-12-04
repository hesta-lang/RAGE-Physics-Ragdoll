#include "RagdollDynamics.h"

#include <algorithm>
#include <cmath>

namespace arp {
namespace {
constexpr float kEpsilon = 1.0e-6f;

bool IsFinite(float value) { return std::isfinite(value); }

void ClampMagnitude(Vec3& value, float maximum)
{
    if (!IsFinite(value.x) || !IsFinite(value.y) || !IsFinite(value.z) ||
        !IsFinite(maximum) || maximum <= 0.0f) {
        value = {};
        return;
    }

    const float lengthSquared = value.x*value.x + value.y*value.y + value.z*value.z;
    if (lengthSquared > maximum*maximum && lengthSquared > kEpsilon) {
        const float scale = maximum / std::sqrt(lengthSquared);
        value.x *= scale;
        value.y *= scale;
        value.z *= scale;
    }
}

Quaternion Normalize(Quaternion q)
{
    const float lengthSquared = q.x*q.x + q.y*q.y + q.z*q.z + q.w*q.w;
    if (!IsFinite(lengthSquared) || lengthSquared <= kEpsilon)
        return {};
    const float inverseLength = 1.0f / std::sqrt(lengthSquared);
    q.x *= inverseLength; q.y *= inverseLength; q.z *= inverseLength; q.w *= inverseLength;
    return q;
}

Quaternion Conjugate(const Quaternion& q) { return {-q.x, -q.y, -q.z, q.w}; }

Quaternion Multiply(const Quaternion& a, const Quaternion& b)
{
    return {
        a.w*b.x + a.x*b.w + a.y*b.z - a.z*b.y,
        a.w*b.y - a.x*b.z + a.y*b.w + a.z*b.x,
        a.w*b.z + a.x*b.y - a.y*b.x + a.z*b.w,
        a.w*b.w - a.x*b.x - a.y*b.y - a.z*b.z
    };
}

Vec3 Subtract(const Vec3& a, const Vec3& b) { return {a.x-b.x, a.y-b.y, a.z-b.z}; }
Vec3 Scale(const Vec3& value, float scalar) { return {value.x*scalar, value.y*scalar, value.z*scalar}; }
} // namespace

Vec3 ComputeJointTorque(const JointFeedback& feedback)
{
    const Quaternion current = Normalize(feedback.currentRelativeOrientation);
    const Quaternion target = Normalize(feedback.targetRelativeOrientation);
    Quaternion error = Normalize(Multiply(target, Conjugate(current)));

    // q and -q encode the same orientation; choose the shortest rotation.
    if (error.w < 0.0f) {
        error.x = -error.x; error.y = -error.y; error.z = -error.z; error.w = -error.w;
    }

    const float vectorLength = std::sqrt(error.x*error.x + error.y*error.y + error.z*error.z);
    Vec3 angularError{};
    if (vectorLength > kEpsilon) {
        const float angle = 2.0f * std::atan2(vectorLength, std::max(0.0f, error.w));
        const float scale = angle / vectorLength;
        angularError = {error.x*scale, error.y*scale, error.z*scale};
    }

    const Vec3 relativeAngularVelocity = Subtract(
        feedback.childAngularVelocity, feedback.parentAngularVelocity);
    const float stiffness = IsFinite(feedback.stiffness) ? std::max(0.0f, feedback.stiffness) : 0.0f;
    const float damping = IsFinite(feedback.damping) ? std::max(0.0f, feedback.damping) : 0.0f;
    Vec3 torque = Subtract(Scale(angularError, stiffness),
                           Scale(relativeAngularVelocity, damping));
    ClampMagnitude(torque, feedback.maximumTorque);
    return torque;
}

Vec3 ComputeBalanceForce(const BalanceFeedback& feedback)
{
    const Vec3 positionError = Subtract(feedback.targetCenterOfMass, feedback.centerOfMass);
    const float stiffness = IsFinite(feedback.stiffness) ? std::max(0.0f, feedback.stiffness) : 0.0f;
    const float damping = IsFinite(feedback.damping) ? std::max(0.0f, feedback.damping) : 0.0f;
    Vec3 force = Subtract(Scale(positionError, stiffness),
                          Scale(feedback.linearVelocity, damping));
    ClampMagnitude(force, feedback.maximumForce);
    return force;
}

} // namespace arp
