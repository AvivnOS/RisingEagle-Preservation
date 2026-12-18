# Rising Eagle (2008) — Autonomous RE & Reconstruction Handoff (v2 — Post-Run #1)

## 1. Mission & Autonomy
Reconstruct *Rising Eagle: Futuristic Infantry Warfare* (`2008`, 32-bit x86 MSVC `7.1`, `/GR-`, fixed `ImageBase = 0x00400000`, `__thiscall`, Nebula2 engine) into clean, compilable C++ under `src_reconstructed\`.

Resume directly from `RE_EXECUTION_PLAN.md` (do NOT redo Phase 0).

## 2. Pre-Built Tooling & Ground-Truth on Disk (0-Setup)
- **Headless Ghidra Pipeline (Already Built — Use Directly):**
  - `E:\scratch\agent\RisingEagle.exe` + project `E:\scratch\agent\proj`
  - `E:\scratch\agent\functions.tsv` (`13,675` functions mapped)
  - `E:\scratch\agent\source_path_xrefs.tsv` (`342` source-path strings mapped)
  - `E:\scratch\agent\scripts\DecompFuncs.java` (address list in -> `.c` files in `E:\scratch\agent\out\`)
- **Stock Engine Baseline (~60% of `.text`):** `vendor\nebuladevice\` is already cloned.
- **Intel & Blueprints:** `intel\OPEN_SOURCE_RE_BLUEPRINT.md`, `intel\GAMESPY_AND_PATCHES.md`, `intel\rising_eagle_intel.json`, `intel\nebula2_oss_classes.json`.
- **Completed / In-Progress Reconstruction:**
  - `src_reconstructed\network\` — core reconstructed (`23/102` functions; `Connect` & `OnConnectionAttempt` bodies still stubbed).
  - `src_reconstructed\frontline\crc.cc` — done & verified; `blowfish_tables.h` extracted.
- **Compile Gate (Verified Working):** `i686-w64-mingw32-g++ -fsyntax-only` in `E:\developer tools\w64devkit\llvm-mingw-20260616-msvcrt-x86_64\bin` (note: `w64devkit32` has no `i686` g++).

## 3. Anti-Waste Rules (Lessons from Run #1)
1. **Zero Commodity RE:** Do NOT waste tokens decompiling/verifying standard algorithms (`crypt_blowfish.cc`, `CRC`, etc.) or stock Nebula2 containers (`nString`, `nArray`). Use minimal standard implementations or `vendor\nebuladevice\` headers directly; spend tokens exclusively on proprietary game logic (`nsettings`, `nfsm`, `ngameserver`, `crowd/`).
2. **Zero Side-Tooling:** Do NOT build coverage trackers (`tools\coverage.py`) or test suites for standard tables (`tools\test_crc.cpp`). Only run `-fsyntax-only` per module.
3. **Scope Discipline:** Do NOT touch `proxy_sdk\`, `C:\`, or `E:\STORAGE\`. Stub `sdkmodule/` and `gui/` until `frontline/` + `crowd/` are reconstructed. Update `RE_EXECUTION_PLAN.md` status after each module.

## 4. Next Action
Read `RE_EXECUTION_PLAN.md`, skip `crypt_blowfish.cc` deep RE (wrap `blowfish_tables.h` minimally or use standard Blowfish), and move straight to `frontline/nsettings_main.cc` -> `nfsm_main.cc` -> `ngameserver_main.cc`, then `crowd/`.
