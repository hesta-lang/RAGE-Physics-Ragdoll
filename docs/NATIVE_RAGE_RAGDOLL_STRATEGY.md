# Native RAGE/Euphoria-style ragdoll strategy (GTA SA ARM32)

## Decision
- Jolt Physics is excluded.
- Target: GTA San Andreas Android 2.00, ARM32, AML 1.3.0+.
- Desired behavior reference: Rockstar RAGE/Euphoria active character behavior.
- Runtime host: GTA San Andreas' existing RenderWare-based engine and native ped/physical systems.

## Engine distinction
GTA San Andreas does not run the RAGE engine. GTA IV/V RAGE and NaturalMotion Euphoria components cannot be assumed to exist in `libGTASA.so`; their proprietary runtime and game-specific data cannot simply be loaded into this process.

“Use the RAGE ragdoll” is treated as a behavior/architecture target: study public and reverse-engineered descriptions of Euphoria, then implement a compatible behavior layer using San Andreas' native collision, force, velocity, animation hierarchy and ped update paths. Do not claim this is Rockstar's original Euphoria code.

## Investigation order
1. Verify the exact GTA SA 2.00 ARM32 binary and ELF/Thumb function boundaries.
2. Map the ped update lifecycle, task ownership, animation blending, collision response and physical force functions.
3. Inspect how RenderWare HAnim hierarchy matrices are read and written.
4. Determine whether San Andreas already has native physical responses or partial ragdoll-like facilities that can be extended.
5. Add read-only diagnostics first. Do not overwrite pose state until the lifecycle is understood.
6. Prototype one ped with a minimal articulated body/joint model driven by the host engine's own collision/force integration.
7. Add Euphoria-inspired behavior controllers: balance/recovery, impact anticipation, bracing, stumble and controlled fall. Keep these separate from the underlying physics solver.
8. Add per-ped mission-aware pose ownership so cutscenes and mission tasks retain control, and physics resumes after the scripted sequence.
9. Profile on the target ARM32 device before enabling more than one nearby ped.

## Mission safety invariants
- No ragdoll pose override while a ped is inside a vehicle.
- Mission-exclusive animations and cutscene-owned poses take precedence.
- Do not globally disable ragdoll just because a mission is active.
- Preserve each ped's task/script state; suspend only the physics pose writer when the script owns the pose.
- Restore control automatically when the script releases the ped.
- Test lethal-impact ragdoll against mission-specific death and cutscene transitions.

## Current implementation status
The repository currently contains an AML loader diagnostic and a unit-tested activation policy. It has no live ped hooks, articulated physics solver, Euphoria controller or working in-game ragdoll yet. Previous symbol/address notes are leads only; every address must be revalidated against the exact binary before use.
