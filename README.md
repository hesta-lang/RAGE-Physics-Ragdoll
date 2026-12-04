# RAGE Physics Ragdoll

Native AndroidModLoader plugin for **GTA San Andreas Android 2.00 (32-bit ARMv7)**.

The goal is to reproduce selected **RAGE/Euphoria-style active-ragdoll behavior** while running inside GTA San Andreas. The project does not use Jolt Physics and does not contain Rockstar or NaturalMotion proprietary code. GTA San Andreas uses RenderWare, not RAGE; therefore, this is a compatibility/behavior port, not loading the GTA IV/V engine into San Andreas.

## Target environment
- GTA SA Android 2.00, `armeabi-v7a`
- Android Mod Loader (AML) **1.3.0 or newer**
- Android NDK / C++17
- ARMv7 device, with a 30–40 FPS performance target

## Current status
**Stage 0/1 — loader foundation and mission-safe activation policy**
- [x] AML plugin metadata, ARM32 guard and loader diagnostics
- [x] Unit-tested policy for vehicle, mission, lethal-impact and high-speed-ejection gates
- [ ] Validate generated library in GTA SA 2.00
- [ ] Inspect ped, task, animation, collision and RenderWare interfaces
- [ ] Read-only skeleton/physics diagnostics
- [ ] Native-engine single-character ragdoll prototype
- [ ] RAGE/Euphoria behavior research and compatibility layer
- [ ] Mission-aware pose ownership and recovery
- [ ] Performance profiling and NPC scaling

No gameplay hooks are installed yet. The activation policy is not wired to live ped events. This avoids speculative hooks that could break missions.

## Physics direction — no Jolt
Use GTA San Andreas' existing runtime facilities wherever possible:
1. Inspect native `CPed`, `CPhysical`, collision and RenderWare hierarchy paths in the exact GTA SA 2.00 ARM32 binary.
2. Determine which native force, velocity, collision and bone-transform operations can safely drive a ragdoll.
3. Study public/reconstructed RAGE/Euphoria behavior as a reference for active balance, impact response, bracing, stumbling and recovery.
4. Implement the required behavior layer against San Andreas' own runtime. Do not link Jolt or assume GTA IV's proprietary Euphoria runtime/data can be transplanted.
5. Validate one ped first, then add NPC scaling and CJ support.

RAGE/Euphoria is not present as a drop-in subsystem in GTA SA. Direct calls into GTA IV/V ragdoll functions are not a viable assumption. Every address and hook must be verified against the exact target binary.

## Mission and performance constraints
1. GTA's task system and script remain authoritative; physics must never permanently replace mission tasks.
2. Yield pose control to mission-owned animations/cutscenes, then resume automatically when safe.
3. Mission protection is per ped, not a global “mission active” switch.
4. Block ragdoll while a ped is in a vehicle or a mission-exclusive animation/task owns its pose.
5. Planned triggers: confirmed lethal impacts and ejections above 22 m/s (79.2 km/h), after leaving the vehicle.
6. Start with one nearby character; budget simulation by distance/activity.
7. Verify all addresses/hooks against GTA SA Android 2.00 ARM32.

## Build and installation
GitHub Actions targets only `armeabi-v7a`. Intended artifact: `libRAGEPhysicsRagdoll.so`.

Do not install a diagnostic build as a finished ragdoll mod. Current code validates loader initialization only; it does not implement physical ragdoll.

Target directory:
`Android_unprotected/data/com.rockstargames.gtasa/mods/`

AML Core 1.3.0+ and GTA SA 2.00 32-bit are required.

## License
Project code: MIT. Third-party SDK/header licenses remain with their respective upstream projects.
