# Android ARM64 port status

## Selected configuration

- Game target: GTA San Andreas Android 2.00, arm64-v8a.
- Loader: Android Mod Loader (AML) 1.3.0+.
- Physics behavior: hybrid animation + dynamic articulated response.
- Initial character scope: CJ and pedestrians, introduced in stages.
- Runtime direction: use verified GTA/RenderWare facilities; no Jolt dependency.

## What this first port changes

- Selects arm64-v8a in the NDK application configuration.
- Removes the ARM32-only floating-point compiler flag.
- Removes the ARM32 compile-time guard from the AML bootstrap.
- Logs the actual compiler ABI at load time.
- Adds an ARM64 GitHub Actions build and checks the produced shared object is ELF64.
- Keeps portable joint-controller and mission-policy unit tests in CI.

## Important limitation

This is an ARM64 bootstrap port, not an in-game ragdoll release. The existing binary research document describes an ELF32 ARMv7 libGTASA.so; its offsets, function signatures, class layouts and hook assumptions must never be reused for ARM64.

No gameplay hooks, bone writes, or physical impulses are installed by this stage. The current controller math produces bounded torque/force requests but has no articulated solver or verified GTA adapter.

## Required ARM64 input

Before implementing live ped access, obtain the exact target libGTASA.so from the user's ARM64 GTA SA 2.00 installation and record:

1. SHA-256 and file size.
2. ELF class, machine, ABI attributes, build ID and dynamic symbols.
3. Matching app/package version provenance.
4. Verified function signatures and runtime module base.
5. HAnim hierarchy and matrix update timing from a live ped.

The ARM32 binary report remains historical research only.

## Implementation sequence

1. Build and load the ARM64 diagnostic bootstrap without gameplay hooks.
2. Verify the exact ARM64 game binary and create a separate symbol/ABI report.
3. Add read-only HAnim diagnostics for one ped; do not modify matrices.
4. Map the real skeleton and parent relationships for CJ and representative pedestrian models.
5. Implement a solver-independent transform adapter and test it off-device.
6. Add a small articulated constraint solver with bounded work per frame.
7. Connect one test ped only after pose ownership, mission state and update order are verified.
8. Add animation-to-ragdoll and ragdoll-to-animation blending.
9. Expand to nearby peds with a strict active-ragdoll budget and profile on hardware.

## Mission safety invariants

- Never override a ped while in a vehicle.
- Never override mission-exclusive animations, cutscenes or mission-critical tasks.
- Preserve mission-owned task/pose control and yield immediately when it takes ownership.
- Keep the existing high-speed ejection threshold at 22 m/s after the ped has left the vehicle.
- Require a confirmed lethal impact for the death-triggered path.
- Do not modify weapon attachments or take ownership away from Weapon Display on Player.

## Release gate

Do not label any artifact as a working ragdoll until an in-game test demonstrates stable bone transforms, collision behavior, mission safety, recovery transitions and acceptable frame time on the target device.
