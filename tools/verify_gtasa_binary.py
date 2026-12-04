#!/usr/bin/env python3
"""Verify the known GTA SA Android ARM32 libGTASA.so research fingerprint.

Usage: python3 tools/verify_gtasa_binary.py /path/to/libGTASA.so
This verifies file identity and selected dynamic symbols. It does not prove the
APK version or make the listed offsets safe to hook in a running process.
"""
from __future__ import annotations

import hashlib
import struct
import sys
from pathlib import Path

EXPECTED_SHA256 = "46c1a97f5423520e4965850cc034648e8a2a11c95f55b24788a4fa208506b9db"
EXPECTED_SYMBOLS = {
    "_ZN4CPed14ProcessControlEv": (0x004A24D1, 2056),
    "_ZN4CPed15GetBonePositionER5RwV3djb": (0x004A4A9D, 160),
    "_ZN4CPed26GetTransformedBonePositionER5RwV3djb": (0x004A2439, 152),
    "_ZN7CEntity13UpdateRpHAnimEv": (0x003EBFF7, 52),
    "_Z30RpHAnimHierarchyGetMatrixArrayP16RpHAnimHierarchy": (0x001C2C29, 4),
    "_Z32RpAnimBlendClumpUpdateAnimationsP7RpClumpfb": (0x0038BF01, 732),
    "_ZN9CPhysical14ApplyMoveForceE7CVector": (0x003FD489, 104),
    "_ZN9CPhysical14ApplyTurnForceE7CVectorS0_": (0x003FD4F1, 216),
    "_ZN9CPhysical14ApplyMoveSpeedEv": (0x003FD81D, 104),
}


def fail(message: str) -> None:
    raise SystemExit(f"ERROR: {message}")


def main() -> None:
    if len(sys.argv) != 2:
        fail("usage: verify_gtasa_binary.py /path/to/libGTASA.so")
    path = Path(sys.argv[1])
    data = path.read_bytes()
    digest = hashlib.sha256(data).hexdigest()
    if data[:4] != b"\x7fELF":
        fail("not an ELF file")
    if data[4] != 1 or data[5] != 1:
        fail("expected ELF32 little-endian")

    ehdr = struct.unpack_from("<16sHHIIIIIHHHHHH", data, 0)
    machine, version, entry, phoff, shoff, flags = ehdr[2:8]
    shentsize, shnum, shstrndx = ehdr[11:14]
    if machine != 40:
        fail(f"expected EM_ARM (40), got {machine}")
    if shentsize != 40 or shoff + shentsize * shnum > len(data):
        fail("invalid ELF32 section table")

    sections = [struct.unpack_from("<IIIIIIIIII", data, shoff + i * shentsize)
                for i in range(shnum)]
    shstr = sections[shstrndx]
    shstr_data = data[shstr[4]:shstr[4] + shstr[5]]

    def cstr(blob: bytes, offset: int) -> str:
        if offset >= len(blob):
            return ""
        end = blob.find(b"\0", offset)
        if end < 0:
            end = len(blob)
        return blob[offset:end].decode("utf-8", "replace")

    section_names = {i: cstr(shstr_data, s[0]) for i, s in enumerate(sections)}
    dynsym_index = next((i for i, n in section_names.items() if n == ".dynsym"), None)
    if dynsym_index is None:
        fail(".dynsym not found")
    dynsym = sections[dynsym_index]
    if dynsym[9] != 16 or dynsym[6] >= len(sections):
        fail("unexpected .dynsym layout")
    dynstr = sections[dynsym[6]]
    strings = data[dynstr[4]:dynstr[4] + dynstr[5]]
    symbols = {}
    for off in range(dynsym[4], dynsym[4] + dynsym[5], dynsym[9]):
        name_off, value, size, info, other, shndx = struct.unpack_from("<IIIBBH", data, off)
        name = cstr(strings, name_off)
        if name:
            symbols[name] = (value, size)

    print(f"File: {path}")
    print(f"Size: {len(data)} bytes")
    print(f"SHA-256: {digest}")
    print(f"ELF: 32-bit little-endian, machine=ARM, flags=0x{flags:08x}")
    print(f"Entry point: 0x{entry:08x}")
    if digest != EXPECTED_SHA256:
        print("WARNING: hash differs from the analyzed upload; offsets below are not validated for this file.")
    missing = []
    mismatched = []
    for name, expected in EXPECTED_SYMBOLS.items():
        actual = symbols.get(name)
        if actual is None:
            missing.append(name)
            continue
        print(f"{name}: st_value=0x{actual[0]:08x}, code=0x{actual[0] & ~1:08x}, size={actual[1]}")
        if actual != expected:
            mismatched.append((name, expected, actual))
    if missing:
        print("Missing symbols:")
        for name in missing:
            print(f"  {name}")
    if mismatched:
        print("Mismatched symbols:")
        for name, expected, actual in mismatched:
            print(f"  {name}: expected {expected}, got {actual}")
    if digest == EXPECTED_SHA256 and not missing and not mismatched:
        print("PASS: exact analyzed binary fingerprint and symbol map match.")
    else:
        print("PARTIAL: binary is ARM32, but exact research fingerprint did not fully match.")
        sys.exit(2)


if __name__ == "__main__":
    main()
