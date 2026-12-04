# RenderWare / GTA SA reverse-engineering research

## Purpose

This document records upstream source references for building a RenderWare-aware pose adapter and a GTA San Andreas ARM32 ragdoll. These are research inputs, not drop-in runtime replacements.

## Reference A: librw

- Repository: https://github.com/aap/librw
- Pinned upstream commit: https://github.com/aap/librw/commit/18532c2e13efbc1aa43f0b00b4459831f9414de0
- License: MIT (upstream LICENSE, copyright 2014 aap)
- Scope: reimplementation of a substantial part of RenderWare Graphics; DFF/TXD support for PS2, D3D8, D3D9 and Xbox; D3D9/OpenGL rendering backends.
- Important limitations stated by upstream: not all pre-instanced PS2 DFFs are supported; BSP is not supported; PS2 rendering is experimental.

Relevant areas to inspect:
- `rw.h` and `src/rwbase.h`: public types and base math/data structures.
- `src/rwobjects.h`: clumps, frames, atomics and object hierarchy.
- `src/rwanim.h`: animation and hierarchy interfaces.
- `src/rwplugins.h`: plugin extension mechanisms.
- `src/`: implementation details.

**Do not link librw into the Android AML plugin yet.** GTA SA Android ships its own RenderWare Mobile (RWMBR) build and game-specific plugins, memory layout, callbacks and ABI. A desktop-oriented reimplementation is not ABI-compatible just because the API names resemble RenderWare. It also does not provide the GTA physical solver or a ragdoll system.

## Reference B: openSA

- Repository: https://github.com/LakoMoor/openSA
- License: MIT.
- Uses librw as the graphics layer and reconstructs parts of the GTA SA runtime.
- Useful areas: DFF/IFP data loading, ped animation, per-bone weighted interpolation, hierarchy viewing and notes about CPed animation behavior.
- Target is the PC 1.0 US executable and the project describes itself as an early-stage data/streaming layer with viewers, not a playable game.

This is a useful second implementation to compare concepts, not a source of Android 2.00 addresses.

## Reference C: GTA SA Android reverse engineering

- Repository: https://github.com/gta-android/gta-reversed-android
- License: MIT.
- Scope: GTA SA Android **2.10**, not the target 2.00 build.
- The project documents Android-specific class layouts and function reconstruction. Its data can help identify likely concepts and naming, but no offsets, structure sizes, vtable slots or function signatures are to be copied into this project without verification against the exact 2.00 ARM32 binary.

The repository is archived. Treat it as a static reference.

## Planned experiment sequence

1. Obtain the user's exact GTA SA 2.00 32-bit `libGTASA.so` (and, if available, matching build ID / APK version details).
2. Record ELF class, ARM machine, build ID, sections, symbols and DWARF availability before making any hook.
3. Map the target build's RenderWare HAnim hierarchy and frame update lifecycle. Confirm the actual Android RWMBR structure layouts rather than assuming librw's layouts.
4. Add a read-only diagnostic that enumerates a single ped's hierarchy and records parent indices, node IDs, local matrices and world matrices without modifying the pose.
5. Compare the captured skeleton with the logical 14-region rig; create a verified bone map only after observing the actual hierarchy.
6. Implement and unit-test a transform adapter independent of RenderWare's binary ABI.
7. Only then connect the adapter to the existing bounded joint controller and the host game's verified physical response APIs.

## Non-goals and safety

- No Jolt Physics.
- No attempt to load GTA IV/V RAGE or NaturalMotion/Euphoria proprietary binaries.
- No copying proprietary Rockstar source or game assets into this repository.
- No unverified offsets or writes to ped matrices.
- No pose override while mission scripts, cutscenes, vehicle state or mission-owned tasks control a ped.
- Keep Weapon Display on Player as owner of its weapon objects; ragdoll work must not delete or recreate them.

## Current blocker

The repository currently has controller mathematics but no verified connection to GTA SA's live ped, animation, collision or physical APIs. The target 2.00 ARM32 `libGTASA.so` is required before writing a live hierarchy reader or hook. The 2.10 reverse-engineering repository cannot fill that version gap.
