# RAGE Physics Ragdoll

Native AndroidModLoader plugin for **GTA San Andreas Android 2.00 (32-bit ARMv7)**.

The project aims to implement an original active-ragdoll system inspired by physically driven character animation. It does not contain Rockstar RAGE or NaturalMotion Euphoria code.

## Target environment

- GTA SA Android 2.00, `armeabi-v7a`
- Android Mod Loader (AML) **1.3.0 or newer**
- Android NDK / C++17
- Initial device target: ARMv7 Android devices with limited CPU and memory budgets

## Current status

**Stage 0/1 — loader foundation and mission-safe activation policy**

- [x] Repository initialized
- [x] AML native plugin metadata and game dependency
- [x] ARM32-only compile guard
- [x] AML / GTA library diagnostics
- [x] GitHub Actions ARMv7 build
- [x] Add a pure, unit-tested activation policy for vehicle, mission, lethal-impact and high-speed-ejection gates
- [ ] Validate the generated shared library in GTA SA 2.00
- [ ] Inspect GTA SA 2.00 ped, task, animation and RenderWare interfaces
- [ ] Read-only skeleton diagnostic
- [ ] Single-character physics prototype
- [ ] Mission-aware pose ownership and recovery
- [ ] Performance profiling and NPC scaling

No gameplay hooks are installed yet. The activation policy is implemented and unit-tested, but it is not wired to live ped events until the GTA SA 2.00 task, animation and vehicle interfaces are verified. This avoids speculative hooks that could break missions.

## Design constraints

1. GTA's task system and script remain authoritative. Physics must never permanently replace mission tasks.
2. A ragdoll may temporarily yield pose control to a mission-critical scripted sequence, then resume automatically when safe.
3. Physics is distance- and activity-budgeted. The design does not assume every ped can run a full articulated simulation simultaneously.
4. Ragdoll is blocked while a ped is in a vehicle, in a mission-exclusive animation, or under a mission-critical task.
5. The only planned activation triggers are confirmed lethal impacts and ejections above 22 m/s (79.2 km/h), after the ped is out of the vehicle.
6. The first physics milestone targets one nearby character and uses a small articulated rig.
7. All game addresses and hooks must be verified against the exact GTA SA Android 2.00 ARM32 binary before use.

## Build

GitHub Actions checks out the official AML source tree for its mod headers and builds only `armeabi-v7a`. The artifact is named:

`libRAGEPhysicsRagdoll.so`

Do not install this diagnostic build as a finished ragdoll mod. It currently validates loading only.

## Installation target

For the user's AML setup, the eventual mod directory is:

`Android_unprotected/data/com.rockstargames.gtasa/mods/`

The mod must be tested with AML Core 1.3.0+ and GTA SA 2.00 32-bit.

## License

Project code: MIT. Third-party SDK/header licenses remain with their respective upstream projects.
