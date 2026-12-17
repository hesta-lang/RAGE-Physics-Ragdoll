# Android ARM64 reference analysis

## Uploaded target binary

- File: libGTASA.so
- Size: 54,731,968 bytes
- SHA-256: 92b3714534742cf8e31eba35dbfd5e83871ecb5b936f5519d9b6ef3562234f9e
- ELF: 64-bit, little-endian, AArch64 shared object.
- Debug sections and a full symbol table are present.
- readelf warns: the PHDR segment must occur before any LOAD segment. This may indicate a nonstandard/repacked ELF layout. Verify against the installed game's runtime before treating any RVA as safe to hook.
- The ELF alone does not prove the APK version/package provenance.

## Active Motion reference archive

- 2.10/ActiveMotion3byMetalogic.so: ELF64 AArch64, 3,876,352 bytes, SHA-256 248766aba11c75add5fe4c2a587a23dce51db6d6737cc08e44050c78c1c190c6.
- 2.00/ActiveMotion3byMetalogic.so: ELF32 ARM, 3,807,280 bytes, SHA-256 e9d44caede9465ff9f2ac243e638df6e83b9bf9801eaf965c65e9d52b445690d.
- The ARM64 2.10 binary contains strings/symbol names associated with Jolt, including RagdollSettings, SkeletalAnimation and constraint/solver functions. This is evidence that its implementation embeds or includes Jolt-related code, not proof of its exact internal configuration.
- The 2.00 binary is 32-bit and must not be used as an ARM64 binary reference.

## Useful target symbols discovered

The uploaded game ELF exports RenderWare HAnim and GTA ped symbols. Initial symbol values (ELF virtual addresses/RVAs; not absolute runtime addresses):

| Symbol | ELF value |
|---|---:|
| RpHAnimFrameGetHierarchy | 0x255BA0 |
| RpHAnimHierarchyGetMatrixArray | 0x255B68 |
| RpHAnimHierarchyUpdateMatrices | 0x255C20 |
| CPed::ProcessControl | 0x598730 |
| CPed::GetBonePosition | 0x59AEE4 |
| CPlayerPed::SetInitialState | 0x5C0D50 |

These are research leads only. They are not approved hook points. Confirm runtime base, function behavior, call timing and ABI before use. The HAnim matrix API is promising for a read-only skeleton probe; do not write matrices yet.

## Behavior specification — GTA VI-inspired activation

The desired visible behavior is deliberately not ragdoll on every hit:

- Ordinary non-lethal bullets, punches and collisions: keep normal GTA SA hit reactions/animations.
- Confirmed death: transition to full ragdoll.
- Confirmed high fall: transition to full ragdoll only after the adapter confirms the configured high-fall event, preferably at/after landing.
- Vehicle ejection by itself: no ragdoll trigger.
- Mission-exclusive animation, critical task, cutscene or seated vehicle: retain game ownership and suppress ragdoll.

The minimum fall height is not specified yet. Do not hardcode an arbitrary number; calibrate it against the target game's fall behavior and expose it as a setting.

## Implementation status

- ARM64 NDK configuration and bootstrap diagnostics are in the feature branch.
- Death/high-fall-only policy replaces the previous lethal-impact/high-speed-ejection trigger.
- Unit tests reject ordinary impacts/ejections and preserve mission/vehicle exclusions.
- No gameplay hooks or bone writes have been installed.

## Remaining sequence

1. Verify the uploaded target binary matches the installed game.
2. Build and load the ARM64 diagnostic bootstrap.
3. Add read-only HAnim diagnostics for one ped.
4. Map actual skeleton and parent relationships for CJ and representative NPC models.
5. Determine animation update order and safe pose ownership handoff.
6. Build the articulated constraint solver and collision representation.
7. Connect one test ped to death/high-fall triggers only.
8. Add animation-to-ragdoll transition and grounded/dead-state stabilization.
9. Expand to nearby NPCs with a strict active-ragdoll budget and profile on hardware.

## Release gate

Do not label any artifact as a working ragdoll until in-game tests demonstrate stable bone transforms, collision behavior, mission safety, correct death/high-fall triggers, no activation on non-lethal hits, and acceptable frame time.