# GTA SA Android ARM32 binary analysis

## Artifact fingerprint

Analysis input: user-provided `libGTASA.so`.

- File size: 11,707,712 bytes
- SHA-256: `46c1a97f5423520e4965850cc034648e8a2a11c95f55b24788a4fa208506b9db`
- ELF class: ELF32
- Endianness: little-endian
- Machine: ARM (EABI5)
- ELF flags: `0x05000202`
- ARM attributes: ARMv7-A, Thumb-2, VFPv3, NEON
- SONAME: `libGTASA.so`
- Entry point: `0x001a1800`
- Build ID: no GNU build-id note found
- Debug link: `libGTASA.so`
- Compiler comments: GCC 4.9.x and Android clang 5.0.300080
- The binary retains a large dynamic symbol table, although the file is reported as stripped.

The ELF contains Fastman92-specific sections and depends on `libFastman92pluginLoader.so`. Its program-header ordering is unusual and causes GNU readelf to print a PHDR-order warning, but the section table and dynamic symbol table can still be parsed. Treat this as the exact uploaded artifact, not as proof that it is an untouched Rockstar APK library.

**Version caveat:** the ELF itself does not expose a reliable GTA SA app-version string or build ID. The user identifies it as Android 2.00, but that version label is not independently proven by this binary alone. All addresses below are valid only for this exact SHA-256 fingerprint until matched against the running process.

## Verified dynamic symbols

Values below are ELF `st_value` offsets relative to the shared object's image base. ARM Thumb function symbols have bit 0 set. The `code offset` clears that bit for disassembly; a callable Thumb function pointer must retain the Thumb-state bit. Do not pass these values to an AML hook without checking the hook API's expected address convention and the runtime module base.

| Function | ELF symbol value | Code offset | Size |
|---|---:|---:|---:|
| `CPed::ProcessControl()` | `0x004A24D1` | `0x004A24D0` | 2056 |
| `CPed::GetTransformedBonePosition(RwV3d&, unsigned int, bool)` | `0x004A2439` | `0x004A2438` | 152 |
| `CPed::GetBonePosition(RwV3d&, unsigned int, bool)` | `0x004A4A9D` | `0x004A4A9C` | 160 |
| `CEntity::UpdateRpHAnim()` | `0x003EBFF7` | `0x003EBFF6` | 52 |
| `RpHAnimHierarchyGetMatrixArray(RpHAnimHierarchy*)` | `0x001C2C29` | `0x001C2C28` | 4 |
| `RpAnimBlendClumpUpdateAnimations(RpClump*, float, bool)` | `0x0038BF01` | `0x0038BF00` | 732 |
| `CPhysical::ApplyMoveForce(CVector)` | `0x003FD489` | `0x003FD488` | 104 |
| `CPhysical::ApplyTurnForce(CVector, CVector)` | `0x003FD4F1` | `0x003FD4F0` | 216 |
| `CPhysical::ApplyMoveSpeed()` | `0x003FD81D` | `0x003FD81C` | 104 |

Additional useful symbols present in the dynamic table include:
- `CClumpModelInfo::FillFrameArray(RpClump*, RwFrame**)` at `0x003856C9`
- `RpAnimBlendClumpFillFrameArray(RpClump*, AnimBlendFrameData**)` at `0x00390701`
- `CEntity::UpdateRwFrame()` at `0x003EBFE9`
- `CPed::PreRenderAfterTest()` at `0x004A5911`
- `CPed::Render()` at `0x004A68F5`
- `CPedIK::GetWorldMatrix(RwFrame*, RwMatrixTag*)` at `0x004B8DAB`

## Disassembly observations

### HAnim matrix array

The function at code offset `0x001C2C28`, exported as `RpHAnimHierarchyGetMatrixArray`, is only two Thumb instructions:

```asm
ldr r0, [r0, #0x8]
bx  lr
```

For this binary's HAnim implementation, the hierarchy's matrix-array pointer is therefore read from byte offset `0x08` of the `RpHAnimHierarchy` object. This is a fact about this binary, not a reason to assume every RenderWare version uses the same layout.

The `CPed::GetBonePosition` disassembly indexes the matrix array with `boneIndex * 0x40` and reads the translation at matrix byte offsets `0x30`, `0x34`, and `0x38`. This is consistent with a 64-byte `RwMatrix` stride and translation in the final 16-byte vector. The exact node-index mapping and parent relationships still need to be enumerated from a live ped.

### Ped bone access

Both `CPed::GetBonePosition` and `CPed::GetTransformedBonePosition` accept a bone index and a boolean argument. Their disassembly checks a ped flag at offset `0x48C`; when the boolean requests an update and the flag is not set, the function calls an internal routine and sets bit `0x400`. Therefore these helpers are not yet approved for repeated per-frame diagnostics: the update path and flag lifecycle must first be understood.

The safest first experiment is a diagnostic-only reader that:
1. Runs after the game's normal animation/HAnim update for one selected ped.
2. Reads already-populated hierarchy matrices without writing them.
3. Records hierarchy pointer, matrix-array pointer, a bounded set of matrices and their finite/orthonormal checks.
4. Never sets the ped update flag, changes an animation association, or writes a bone matrix.

### Update order

The binary contains distinct functions for:
- `RpAnimBlendClumpUpdateAnimations` — animation association update
- `CEntity::UpdateRpHAnim` — entity HAnim update path
- `CEntity::UpdateRwFrame` — entity RenderWare frame update
- `CPed::PreRenderAfterTest` and `CPed::Render` — later ped render stages

Their presence gives us concrete targets for lifecycle tracing, but symbol presence alone does not prove the complete call order. Do not install a hook on `CPed::ProcessControl` yet; it is large (2056 bytes) and owns substantial ped control behavior.

### Physical response limitation

`CPhysical::ApplyMoveForce` and `CPhysical::ApplyTurnForce` are real exported methods in this binary. Disassembly shows that they update the linear/angular velocity of the single `CPhysical` object (with mass/inertia scaling). They do **not** create separate physical bodies for individual bones.

This means these functions can support root-level impact/balance response, but they do not provide a complete articulated ragdoll by themselves. A real articulated implementation still needs per-limb body state, joint constraints, collision handling and a safe way to publish the resulting bone transforms.

## Implementation decision

1. Do not hook or modify ped pose yet.
2. Build a read-only HAnim diagnostic using only the exact binary's verified symbol map.
3. Determine the live ped clump, hierarchy, node count, node IDs, parent indices and matrix update timing.
4. Compare the observed skeleton against the provisional logical 14-region rig; create a bone map only from observed data.
5. Prototype a single-ped articulated solver in isolated math code before connecting it to game memory.
6. Use the game's physical methods only for verified root-level impulses. Do not pretend they simulate limb physics.
7. Preserve mission/cutscene ownership and leave Weapon Display on Player's CLEO objects untouched.

## Reproducible verification

Run:

```sh
python3 tools/verify_gtasa_binary.py /path/to/libGTASA.so
```

The verifier checks ELF32 ARM identity, SHA-256 and the listed dynamic symbols and sizes. It intentionally does not claim that the binary is version 2.00 or that any offset is safe to hook in a live process.
