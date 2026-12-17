# RAGE Physics Ragdoll

Native Android Mod Loader plugin for GTA San Andreas Android. Active target: **ARM64 (arm64-v8a)**, with a hybrid animation + dynamic-ragdoll design for CJ and pedestrians.

The gameplay target is GTA VI-inspired: ordinary non-lethal hits keep the normal animation/response system. Full ragdoll activates only after confirmed death or a confirmed high fall. This reproduces the requested activation behavior, not Rockstar's proprietary Euphoria implementation. GTA SA uses RenderWare.

## Target environment

- GTA SA Android 2.00, ARM64 (arm64-v8a) — pending package/runtime provenance confirmation
- Android Mod Loader (AML) 1.3.0 or newer
- Android NDK r26d / C++17
- Initial validation: ARM64 bootstrap load, followed by read-only skeleton diagnostics

## Current implementation

**Stage 2 — portable active-ragdoll controller core; ARM64 bootstrap port in progress**

- [x] AML loader bootstrap
- [x] ARM64 NDK configuration and ELF64 CI check (workflow added; build result not yet verified)
- [x] Mission-safe activation policy: confirmed death or confirmed high fall only
- [x] Explicitly reject non-lethal hits, ordinary impacts and vehicle ejections as ragdoll triggers
- [x] Quaternion-based joint PD controller with bounded torque output
- [x] Root balance controller with bounded force output
- [x] Initial 14-region / 13-joint logical body layout
- [x] Unit tests for torque direction, damping, force limits, invalid numeric input and trigger policy
- [x] Initial inspection of uploaded ARM64 game ELF and Active Motion reference binaries
- [ ] Verify ARM64 GitHub Actions artifact and AML load on target device
- [ ] Confirm exact package/game build provenance for the uploaded libGTASA.so
- [ ] Implement read-only live HAnim hierarchy diagnostics
- [ ] Map actual ped bone IDs, parent indices and matrix update timing
- [ ] Implement articulated body/constraint adapter
- [ ] Wire death/high-fall ragdoll activation and mission-aware pose ownership
- [ ] Implement stable ragdoll-to-death/grounded pose handling
- [ ] Expand to nearby NPCs and profile on target hardware

**Important:** the controller core computes torque/force requests, but no GTA gameplay hook currently applies them. The ARM64 bootstrap is not yet a working in-game ragdoll.

## Trigger policy

Ragdoll must not activate for every bullet, punch, collision or vehicle ejection.

1. **Confirmed death:** switch from animation control to full ragdoll.
2. **Confirmed high fall:** activate only when the game adapter confirms the configured high-fall condition (preferably after landing/impact, to avoid ragdoll on ordinary jumps).
3. **Non-lethal damage:** keep the game's normal hit reactions and animations.
4. **Mission/cutscene ownership:** do not override mission-exclusive animations or critical tasks.
5. **Vehicle state:** do not simulate while the ped is still seated. An ejection alone is not a trigger.

The exact fall-height threshold is not guessed in the policy layer. It must be calibrated against GTA SA's fall/damage behavior and exposed as a setting after in-game tests.

## ARM64 binary research

See docs/ARM64_REFERENCE_ANALYSIS.md and docs/ARM64_PORT_STATUS.md.

The uploaded libGTASA.so is ELF64 AArch64 and contains debug sections and a large dynamic symbol table. readelf reports an unusual program-header ordering warning; the file must be verified against the installed game's runtime before treating any RVA as safe to hook.

The Active Motion archive contains two distinct binaries:
- 2.10/ActiveMotion3byMetalogic.so: ELF64 AArch64 reference.
- 2.00/ActiveMotion3byMetalogic.so: ELF32 ARMv7 reference.

Use only the 2.10 reference binary for architectural comparisons with an ARM64 target. Neither reference binary is a drop-in implementation or permission to copy its proprietary code.

## Physics direction

Use GTA San Andreas' existing runtime facilities wherever possible:

1. Read the exact target's RenderWare HAnim hierarchy after the normal animation update.
2. Determine actual node IDs, parent relationships, matrix layout and update order from live peds.
3. Build and validate per-limb body state, joint constraints and collision response before writing any bone matrices.
4. Start with one test ped and expand only after mission safety and frame-time profiling.

RAGE/Euphoria is not present as a drop-in subsystem in GTA SA. Jolt or another solver can provide rigid-body constraints, but the game adapter, body collision shapes, joint limits, pose blending and recovery logic are our own work.

## Weapon and mission compatibility

- Mission scripts and cutscene animations retain pose ownership; ragdoll yields per ped.
- Do not modify weapon attachments or take ownership away from Weapon Display on Player.
- Keep weapon attachment refresh after the final skeleton pose; verify update ordering in-game.
- Do not activate ragdoll in vehicles or during mission-exclusive tasks.

## Build and installation

GitHub Actions targets ARM64. Intended artifact: libRAGEPhysicsRagdoll.so.

Do not install an unverified diagnostic build as a finished ragdoll mod.

Target directory: Android_unprotected/data/com.rockstargames.gtasa/mods/

AML Core 1.3.0+ and a matching GTA SA Android ARM64 installation are required.

## License

Project code: MIT. Third-party SDK/header licenses remain with their respective upstream projects.