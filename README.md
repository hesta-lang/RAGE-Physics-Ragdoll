# RAGE Physics Ragdoll

Native AndroidModLoader plugin for **GTA San Andreas Android 2.00 (32-bit ARMv7)**.

The goal is to reproduce selected **RAGE/Euphoria-style active-ragdoll behavior** while running inside GTA San Andreas. The project does not use Jolt Physics and does not contain Rockstar or NaturalMotion proprietary code. GTA San Andreas uses RenderWare, not RAGE; this is a behavior/compatibility implementation, not a transplant of GTA IV/V.

## Target environment
- GTA SA Android 2.00, `armeabi-v7a`
- Android Mod Loader (AML) **1.3.0 or newer**
- Android NDK / C++17
- ARMv7 device, 30–40 FPS performance target

## Current implementation
**Stage 2 — portable active-ragdoll controller core**
- [x] AML loader bootstrap and ARM32 build configuration
- [x] Mission-safe activation policy with unit tests
- [x] Quaternion-based joint PD controller with bounded torque output
- [x] Root balance controller with bounded force output
- [x] Initial 14-region / 13-joint logical body layout
- [x] Unit tests for torque direction, damping, force limits and invalid numeric input
- [x] Inspection of Weapon Display on Player archive and compatibility contract
- [x] Documented RenderWare/librw and Android reverse-engineering research sources
- [x] Analyzed the uploaded ARM32 `libGTASA.so` and recorded its exact hash/symbol map
- [x] Added a local verifier for the analyzed binary fingerprint
- [ ] Verify Android NDK workflow artifact
- [ ] Verify the binary's app-version provenance against the installed APK
- [ ] Implement read-only live HAnim hierarchy diagnostics
- [ ] Map actual ped bone IDs, parent indices and matrix update timing
- [ ] Implement the articulated body/constraint adapter
- [ ] Wire one-ped ragdoll activation and mission-aware pose ownership
- [ ] Validate weapon object update order in-game
- [ ] Profile on target device and expand to nearby NPCs

**Important:** the controller core computes torque/force requests, but no GTA gameplay hook currently applies them. This is not yet a working in-game ragdoll and must not be presented as one.

## Binary research
- [Exact uploaded binary analysis](docs/GTASA_ANDROID_ARM32_BINARY_ANALYSIS.md)
- Verify the same file locally with `python3 tools/verify_gtasa_binary.py /path/to/libGTASA.so`
- [RenderWare and Android reverse-engineering research](docs/RENDERWARE_RESEARCH.md)
- [Pinned third-party source notes](third_party/README.md)

The analyzed file is ELF32 ARM EABI5 and retains useful dynamic symbols for ped control, bone position, HAnim, animation and physical response. Its SHA-256 is recorded in the analysis report. The ELF does not independently prove the APK version 2.00; that version provenance remains to be matched. The CI workflow fetches the MIT-licensed [librw](https://github.com/aap/librw) source at a pinned revision into `third_party/librw` for research. It is **not linked into the plugin**: GTA SA Android uses its own RWMBR build, and librw's ABI is not a drop-in match.

## Physics direction — no Jolt
Use GTA San Andreas' existing runtime facilities wherever possible:
1. Read the exact target's RenderWare HAnim hierarchy after the normal animation update.
2. Determine actual node IDs, parent relationships, matrix layout and update order from live peds.
3. Use native physical methods only for verified root-level impulses; they do not provide separate physical bodies for each bone.
4. Build and validate per-limb body state, joint constraints and collision response before writing any bone matrices.
5. Start with one nearby character and scale only after profiling.

RAGE/Euphoria is not present as a drop-in subsystem in GTA SA. Every address and hook must be verified against the exact target binary and runtime module base.

## Mission and weapon compatibility
- Mission scripts and cutscene animations retain pose ownership; ragdoll yields per ped and resumes only after control is released.
- No ragdoll pose override while a ped is inside a vehicle or mission-exclusive task/animation.
- The Weapon Display on Player archive is a compiled CLEO script requiring CLEOMod 2.0.1.10+, CLEO_VisualObject 1.0+ and INIFiles 1.3+. It remains the owner of weapon objects.
- The ragdoll must publish the final skeleton pose before weapon attachments refresh. Full in-game ordering is not yet verified.
- See [weapon compatibility notes](docs/WEAPON_DISPLAY_COMPATIBILITY.md).

## Build and installation
GitHub Actions targets only `armeabi-v7a`. Intended artifact: `libRAGEPhysicsRagdoll.so`.

Do not install an unverified diagnostic build as a finished ragdoll mod.

Target directory:
`Android_unprotected/data/com.rockstargames.gtasa/mods/`

AML Core 1.3.0+ and GTA SA Android 2.00 32-bit are required.

## License
Project code: MIT. Third-party SDK/header licenses remain with their respective upstream projects.
