# Mission-safe ragdoll policy

This document defines the first activation gate. It is intentionally separate from the physics solver.

## Priority order

1. If the ped is in a vehicle, physics pose control is denied.
2. If a mission-exclusive animation or mission-critical task owns the ped, physics pose control is denied.
3. A confirmed lethal impact can request ragdoll only after the mission/vehicle guards pass.
4. A vehicle ejection can request ragdoll only after the ped is out of the vehicle and the captured exit speed is at least 22 m/s (79.2 km/h).

The mission guard is per character, not global. Other nearby pedestrians can remain eligible while one scripted character is protected.

## Important implementation constraint

A mission-specific animation must be identified from the actual active animation/task state, not by guessing from the current mission ID. Mission state alone is too broad: it would unnecessarily disable physics for every pedestrian during every mission.

The policy does not clear tasks, change ped state, or replace the script's animation. The later integration must preserve original task ownership and return pose control to the game after ragdoll recovery.

## Not implemented yet

The current repository contains the policy function and unit tests only. The live GTA SA 2.00 ARM32 event sources (vehicle exit velocity, confirmed lethal collision, animation/task ownership) still need read-only instrumentation and in-game verification before any gameplay hook is enabled.
