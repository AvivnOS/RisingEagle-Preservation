<p align="center">
  <img src="assets/hero-banner.png" alt="Rising Eagle (2008) Preservation Banner" width="100%" />
</p>

# Rising Eagle (2008) — Offline Preservation, Direct-IP & Reconstructed C++ Kit

Clean-room binary patcher, GameSpy-free Direct-IP (`UDP 29023`) launcher, reverse-engineering documentation, and partial C++ source reconstruction for *Rising Eagle: Futuristic Infantry Warfare* (2008, Invasion Interactive Ltd / The Nebula Device 2).

> [!IMPORTANT]
> **BYOA (Bring Your Own Assets):** This repository contains **zero** copyrighted game binaries, maps, textures, audio, or Ghidra project databases. You must supply your own legal installation of *Rising Eagle* (2008).

<p align="center">
  <img src="assets/architecture.svg" alt="Dual-Track Preservation Architecture" width="100%" />
</p>

---

## Project Status (Honest Overview)

| Track | Path | Status | What It Does |
| :--- | :--- | :--- | :--- |
| **Playable Today** | [`tools/`](tools/) | **Working** | Runs the original 2008 game on Windows 10/11 via DXVK, bypasses dead GameSpy/AdClient calls, restores Menu-First boot, and enables Direct-IP multiplayer (`UDP 29023`). |
| **Source Reconstruction** | [`src_reconstructed/`](src_reconstructed/) | **Compiles (`SMOKE_PASS`)** | `156` reconstructed C++ files (`~25,600` non-comment lines) + `89` stock Nebula2 core TUs linking cleanly into `libRisingEagle.a` (`0` ODR duplicates). **Not yet a standalone playable client** (`730` link-closure stubs remain in `re_unresolved_stubs.cc`, plus `588` `UNVERIFIED` markers). |

---

## Track 1: Quick Setup for Players (1-Click)

1. Download **`RisingEagleLauncher.exe`**, **`install_patch.ps1`**, **`patch_rising_eagle.py`**, and **`play.bat`** from the [latest Release](../../releases/latest) (or clone `tools/`).
2. Right-click **`install_patch.ps1`** -> **Run with PowerShell** (or run `powershell -ExecutionPolicy Bypass -File tools\install_patch.ps1 -GameDir "C:\Path\To\Rising Eagle"`).
   - Automatically downloads official 32-bit **DXVK** (`x32/d3d9.dll`) into `bin\win32\d3d9.dll`.
   - Backs up untouched `RisingEagle.exe` -> `RisingEagle.exe.original` and applies byte-verified patches + x86 code caves (`Stub A/B/C`).
   - Installs **`RisingEagleLauncher.exe`** and **`play.bat`** into your game folder.
3. Launch **`play.bat`**:
   - **Host:** Enter nickname -> **Launch Game (Main Menu)** -> configure `Options` -> **Host a Game -> Launch Server** -> share your `<IP>:29023` (LAN, Radmin VPN, or ZeroTier).
   - **Join:** Enter nickname + host's `<IP>:29023` -> **Connect Now**.

*Note: Two-instance loopback multiplayer (`127.0.0.1:29023`) is verified end-to-end. External WAN/VPN multi-PC play has not been field-tested yet.*

---

## Track 2: Reconstructed C++ Source & RE Kit (`src_reconstructed/`)

<p align="center">
  <img src="assets/re-blueprint-art.png" alt="Reverse Engineering & Source Reconstruction Concept Art" width="100%" />
</p>

### What Is Reconstructed

| Module | Files | Non-Comment Lines | Notes |
| :--- | ---: | ---: | :--- |
| `gui/` | 79 | 10,138 | 73/73 menus, widgets, and HUD screens (`357` `UNVERIFIED` layout loops) |
| `crowd/` | 23 | 5,361 | Soldiers, weapons, ordnance, entities, `TerrainNode` (`134` `UNVERIFIED`) |
| `frontline/` | 14 | 4,775 | `ngameserver` (60+ opcodes), `nsettings`, `nfsm`, `crc`, `crypt_blowfish` (`71` `UNVERIFIED`) |
| `nebula2/` | 13 | 2,738 | 9 custom Nebula2 extensions, `re_nebula_bridge.cc`, `re_smoke_main.cc`, `re_unresolved_stubs.cc` |
| `network/` | 7 | 626 | `nnetnode`, `nnetserver` (`23` `UNVERIFIED`) |
| `devsvr/` | 3 | 626 | Development/atlas utilities |
| `nopenal/` | 4 | 491 | OpenAL server wrapper |
| `physiq/` | 2 | 442 | Physique server wrapper |
| `sdkmodule/` | 9 | 221 | GameSpy / AdClient stub boundaries |
| `nature/` | 2 | 185 | `nSwingShapeNode` |
| **Total** | **156** | **~25,600** | Archived with `89` stock Nebula2 core TUs -> `build/libRisingEagle.a` |

### Remaining Gap to a Standalone Executable

`src_reconstructed/nebula2/re_unresolved_stubs.cc` transparently isolates **`730` link-closure stubs**:
- `569` `UNVERIFIED_PROPRIETARY_THUNK`
- `59` `EXTERN_DATA_GLOBALS`
- `41` `EXT_KARMA_OPCODE`
- `22` `NEBULA2_UNCOMPILED_SUBSYSTEM`
- `15` `EXT_OPENAL`
- `14` `EXT_D3D9_DSOUND`
- `10` `EXT_HAWKNL`

`build/RisingEagle_re_smoke.exe` verifies `nKernelServer` boot/teardown, `nCrc16`/`nCrc32`/`nCrc16File`, `CCryptBlowfish` round-trip, and construction of the 6 custom Nebula2 extensions (`SMOKE_PASS`). It does not open a game window or load maps yet.

### Building `src_reconstructed/` Locally

1. Clone the pinned Radon Labs Nebula2 baseline:
   ```bat
   git clone https://github.com/Teivaz/nebula2.git vendor\nebuladevice2
   git -C vendor\nebuladevice2 checkout 7485dd43209183c9b10fad026049498fe770549a
   ```
2. Install 32-bit `llvm-mingw` (`i686-w64-mingw32-g++`) and add its `bin\` directory to `PATH` (or set `$env:MINGW_BIN`).
3. Run:
   ```powershell
   ./build_reconstructed.ps1
   ./build/RisingEagle_re_smoke.exe
   ```

*(Automated builds run on every push via [`.github/workflows/build.yml`](.github/workflows/build.yml) on `windows-latest`.)*

---

## Repository Structure

- **`assets/`** — Original artwork (`hero-banner.png`, `re-blueprint-art.png`) and vector diagram (`architecture.svg`).
- **`tools/`** — `install_patch.ps1`, `patch_rising_eagle.py`, `Launcher.cs`, `build_launcher.bat`, `play.bat`.
- **`src_reconstructed/`** — 156 reconstructed C++ files across 10 modules + smoke test & transparent stub boundary.
- **`docs/`** — `OPEN_SOURCE_RE_BLUEPRINT.md`, `GAMESPY_AND_PATCHES.md`, `ENGINEERING_SESSION_LOG.md`, `ARCHITECTURE_AND_CLASSES.md`, `ROADMAP_AND_MODDING_GUIDE.md`, `RISING_EAGLE_INTEL_REPORT.md`, and `data/`.
- **`docs/re/`** — `NEBULA_DELTAS.md` (full diff audit vs stock Nebula2), `RE_EXECUTION_PLAN.md`, and `CLAUDE_RE_HANDOFF.md`.
- **`.github/workflows/build.yml`** — CI build & headless smoke test on `windows-latest`.
