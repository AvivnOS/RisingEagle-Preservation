# Rising Eagle (2008) — Offline Preservation, Direct-IP Patch & RE Kit

Clean-room binary patcher, GameSpy-free Direct-IP (`UDP 29023`) launcher, and reverse-engineering blueprint for *Rising Eagle: Futuristic Infantry Warfare* (2008, Invasion Interactive Ltd / The Nebula Device 2).

> [!IMPORTANT]
> **BYOA (Bring Your Own Assets):** This repository contains **zero** copyrighted game binaries or assets. You must supply your own legal installation of *Rising Eagle* (2008).

---

## Features

- **Windows 11 D3D9 Fix:** Pairs cleanly with official 32-bit **DXVK** (`x32/d3d9.dll` -> `bin/win32/d3d9.dll`) to eliminate `D3DERR_NOTAVAILABLE` (`0x8876086A`) inside `nD3D9Server::UpdateFeatureSet()`.
- **Full GameSpy & AdClient Bypass:** Removes dead `*.master.reagspy.com` DNS stalls, `SAKE`, `AuthService`, `Packet 0x22` CD-Key checks, and Massive Inc. AdClient blocks — **no `hosts` edits, no UAC elevation, and no external Python GameSpy emulator required**.
- **Menu-First Boot:** Boots directly into the Main Menu (`m_bIsLoggedIn = 1`) so you can configure video resolution, graphics, audio, and keybindings inside **Options** before hosting or joining.
- **GameSpy-Free Friends Multiplayer (`UDP 29023`):** Implements three `.text` x86 code caves (`Stub A/B/C`) adding `-nick <name>`, `-connect <ip[:port]>`, and Phase-2 port-broker completion (`28023 -> 0x0B <assignedPort> -> 29023`) for LAN, Radmin VPN, or ZeroTier play.
- **1-Click WinForms Launcher (`tools/Launcher.cs`):** Displays copyable `<IP>:29023` addresses, persists nickname and friend IP, and launches Main Menu or Direct-IP join cleanly with `RunAsInvoker`.

---

## Quick Setup (60 Seconds)

1. **Prerequisites:** Python 3.10+ with `pefile` (`pip install pefile`), plus your *Rising Eagle* (2008) game folder.
2. **Fix Direct3D 9 on Windows 10/11:** Download official **DXVK** (`x32/d3d9.dll`) and copy it into `<GameDir>\bin\win32\d3d9.dll`.
3. **Patch `RisingEagle.exe`:**
   ```bat
   python tools\patch_rising_eagle.py --game-dir "C:\Path\To\Rising Eagle"
   ```
   *(Automatically backs up untouched `RisingEagle.exe` to `RisingEagle.exe.original` before patching.)*
4. **Build & Install the Launcher:**
   - Copy `tools\Launcher.cs`, `tools\build_launcher.bat`, and `tools\play.bat` into `<GameDir>\`.
   - Double-click `build_launcher.bat` to compile `RisingEagleLauncher.exe` using built-in Windows `.NET Framework 4.x` (no Visual Studio needed).
5. **Play:**
   - Run `play.bat`.
   - **Host:** Set nickname -> `Launch Game (Main Menu)` -> adjust `Options` -> `Host a Game` -> `Launch Server` -> copy `<IP>:29023` from the launcher for your friends.
   - **Join:** Enter nickname + friend's `<IP>:29023` -> `Connect Now`.

---

## Repository Contents

- **`tools/`**
  - `patch_rising_eagle.py` — Portable, byte-verified binary patcher & x86 assembler (`Stub A/B/C`).
  - `Launcher.cs` — WinForms GUI launcher source.
  - `build_launcher.bat` & `play.bat` — Zero-dependency `.NET 4.x` build & launch scripts.
- **`docs/`**
  - `OPEN_SOURCE_RE_BLUEPRINT.md` — Complete developer handoff for full reverse engineering / *Nebula Device 2* hybrid reconstruction (MSVC `7.10` `/GR-` zero-ASLR ABI, all 250 embedded `.rdata` source paths, verified singletons, struct offsets, and `DINPUT8.dll`/`OpenAL32.dll` proxy-DLL roadmap).
  - `GAMESPY_AND_PATCHES.md` — Full 28-entry byte-patch and code-cave reference table.
  - `ENGINEERING_SESSION_LOG.md` — Chronological reverse-engineering log & post-mortem.
  - `ARCHITECTURE_AND_CLASSES.md`, `ROADMAP_AND_MODDING_GUIDE.md`, `RISING_EAGLE_INTEL_REPORT.md` — Static PE analysis, class trees, and modding rules.
  - `data/rising_eagle_intel.json`, `data/nebula2_oss_classes.json` — Machine-readable binary metadata.
