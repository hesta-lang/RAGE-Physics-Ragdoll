# Weapon Display on Player — compatibility notes

## Archive inspected
The supplied archive contains:
- `cleo/WeaponOnThePlayer.csa` — compiled CLEO script (4,256 bytes; no editable source included).
- `com.rockstargames.gtasa/files/cleo/WeaponOnPlayer.ini` — display settings.
- `readme.txt` — author/porter notes and dependency list.

The script's compiled header identifies CLEOMod `2.0.1.10`. The archive readme requires:
- CLEOMod 2.0.1.10 or newer
- CLEO_VisualObject 1.0 or newer
- INIFiles 1.3 or newer

This is a CLEO script package, not an AML native ragdoll plugin. The archive does not include its source code, so the exact attachment opcodes, bone IDs, update phase and object ownership cannot yet be verified by source inspection.

## Integration contract for RAGE Physics Ragdoll
1. The weapon script remains the owner of its weapon/goggle/brass-knuckle objects.
2. Ragdoll code must not delete, recreate, hide, or independently reposition those objects.
3. The ragdoll pose writer must publish the final character hierarchy before a compatible attachment refresh is requested.
4. Weapon attachments must be refreshed from the final bone/world transforms, not from the pre-ragdoll animation pose.
5. If the CLEO script updates earlier in the frame, a verified post-pose refresh bridge may be needed. Do not patch compiled opcodes or guess bone IDs.
6. During mission/cutscene pose ownership, ragdoll yields and the CLEO script continues to operate normally.

## Current compatibility status
The current physics-core commit does not write RenderWare hierarchy matrices and does not touch CLEO objects, so it does not introduce a direct object-transform conflict. Full visual compatibility is **not yet proven**: the compiled script's runtime attachment behavior and frame order still need validation in GTA SA 2.00 ARM32 with the listed CLEO dependencies.

The INI options observed in the archive are preserved as user settings: back/left display, parachute visibility, rifle and pistol position modes, brass-knuckle visibility, goggles-on-head, and katana visibility.
