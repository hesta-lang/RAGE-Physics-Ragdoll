# Third-party research source

The RenderWare reimplementation used as a research reference is maintained upstream:

- https://github.com/aap/librw
- Pinned revision: `18532c2e13efbc1aa43f0b00b4459831f9414de0`
- License: MIT; see the upstream repository's LICENSE.

This source is intentionally fetched by the ARM32 CI workflow into `third_party/librw` for inspection and future isolated experiments. It is **not compiled into** `libRAGEPhysicsRagdoll.so`.

Reason: librw is a partial reimplementation of RenderWare Graphics, not the Android RWMBR binary shipped with GTA SA. Its structures and ABI must not be treated as compatible with the game's internal structures. It has no GTA SA physics solver and no ragdoll system.

The project remains dependent on verified interfaces from the user's exact GTA SA Android 2.00 ARM32 `libGTASA.so`.
