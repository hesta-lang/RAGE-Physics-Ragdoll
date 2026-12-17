# RAGE Physics Ragdoll

Native Android Mod Loader plugin for GTA San Andreas Android. The active development target is **ARM64 (arm64-v8a)**, with a hybrid animation + dynamic-ragdoll design for CJ and pedestrians.

The goal is to reproduce selected RAGE/Euphoria-style active-ragdoll behavior. GTA San Andreas uses RenderWare, not RAGE; this is a behavior/compatibility implementation, not a transplant of GTA IV/VI or NaturalMotion proprietary technology.

## Target environment

- GTA SA Android 2.00, ARM64 (arm64-v8a)
- Android Mod Loader (AML) 1.3.0 or newer
- Android NDK r26d / C++17
- Initial validation: ARM64 bootstrap load, followed by read-only skeleton diagnostics

## Current implementation

**Stage 2 — portable active-ragdoll controller core; ARM64 bootstrap port in progress**

- [x] AML loader bootstrap
- [x] ARM64 NDK configuration and ELF64 CI check (initial port)
- [x] Mission-safe activation policy with unit tests
- [x] Quaternion-based joint PD controller with bounded torque output
- [x] Root balance controller with bounded force output
- [x] Initial 14-region / 13-joint logical body layout
- [x] Unit tests for torque direction, damping, force limits and invalid numeric input
- [x] Documented RenderWare/librw and Android reverse-engineering research sources
- [x] Analyzed an uploaded ARM32 libGTASA.so as historical research
- [ ] Verify ARM64 GitHub Actions artifact and AML load on target device
- [ ] Analyze the exact target ARM64 libGTASA.so
- [ ] Implement read-only live HAnim hierarchy diagnostics
- [ ] Map actual ped bone IDs, parent indices and matrix update timing
- [ ] Implement the articulated body/constraint adapter
- [ ] Wire one-ped ragdoll activation and mission-aware pose ownership
- [ ] Validate weapon object update order in-game
- [ ] Expand to nearby NPCs and profile on target hardware

**Important:** the controller core computes torque/force requests, but no GTA gameplay hook currently applies them. The ARM64 bootstrap is not yet a working in-game ragdoll and must not be presented as one.

## ARM64 port

See [ARM64 port status](docs/ARM64_PORT_STATUS.md).

The old binary analysis at [GTASA Android ARM32 binary analysis](docs/GTASA_ANDROID_ARM32_BINARY_ANALYSIS.md) describes an ELF32 ARMv7 library only. Its offsets, structures and signatures must not be reused for ARM64.

## Binary research

- [RenderWare and Android reverse-engineering research](docs/RENDERWARE_RESEARCH.md)
- [Pinned third-party source notes](third_party/README.md)

The CI workflow fetches the MIT-licensed librw source at a pinned revision for research. It is **not linked into the plugin**: GTA SA Android uses its own RWMBR build, and librw's ABI is not a drop-in match.

## Physics direction

Use GTA San Andreas' existing runtime facilities wherever possible:

1. Read the exact target's RenderWare HAnim hierarchy after the normal animation update.
2. Determine actual node IDs, parent relationships, matrix layout and update order from live peds.
3. Use native physical methods only for verified root-level impulses; they do not provide separate physical bodies for each bone.
4. Build and validate per-limb body state, joint constraints and collision response before writing any bone matrices.
5. Start with one nearby character and scale only after profiling.

RAGE/Euphoria is not present as a drop-in subsystem in GTA SA. Every address and hook must be verified against the exact target ARM64 binary and runtime module base.

## Mission and weapon compatibility

- Mission scripts and cutscene animations retain pose ownership; ragdoll yields per ped and resumes only after control is released.
- No ragdoll pose override while a ped is inside a vehicle or mission-exclusive task/animation.
- Preserve the existing high-speed ejection threshold of 22 m/s, only after the ped has left the vehicle.
- Require confirmed lethal impact for the death-triggered path.
- The Weapon Display on Player archive remains the owner of its weapon objects. Ragdoll must publish its final skeleton pose before weapon attachments refresh; in-game ordering is not yet verified.

## Build and installation

GitHub Actions currently targets ARM64. Intended artifact: libRAGEPhysicsRagdoll.so.

Do not install an unverified diagnostic build as a finished ragdoll mod.

Target directory:
Android_unprotected/data/com.rockstargames.gtasa/mods/

AML Core 1.3.0+ and a matching GTA SA Android 2.00 ARM64 installation are required.

## License

Project code: MIT. Third-party SDK/header licenses remain with their respective upstream projects.
