# Rising Eagle (2008) — Complete Engineering Session Log & Post-Mortem (`2026-11-22` to `2026-11-27`)

> **Scope:** Full chronological engineering record of this workspace session covering static/dynamic reverse engineering of `RisingEagle.exe`, DXVK Direct3D 9 compatibility, offline GameSpy/AdClient elimination, Menu-First UI restoration, GameSpy-free Direct-IP multiplayer (`UDP 29023`), the WinForms `RisingEagleLauncher.exe`, every crash/failure/false premise encountered, and lessons learned.

---

## 1. Executive Summary & Final Outcome

- **Starting Point (`2026-11-22`):** Preserved 2008 closed-source binary `RisingEagle.exe` failed on Windows 11 (`D3DERR_NOTAVAILABLE` on Direct3D 9 initialization) and deadlocked/blocked on defunct GameSpy (`*.master.reagspy.com`), Massive AdClient, CD-Key/AuthService, and login checks.
- **Final State (`2026-11-27`):**
  1. **Graphics Fixed Zero-Code:** Official **DXVK v3.1.1** (`x32/d3d9.dll` placed at `bin/win32/d3d9.dll`) translates legacy D3D9 calls to Vulkan, passing `nD3D9Server::CreateDevice()` cleanly on Windows 11 (`RTX 4060 Ti`).
  2. **Reproducible Binary Patch Pipeline (`intel/patch_rising_eagle.py`):** Applies targeted patches + 3 `.text` code caves (`Stub A`, `Stub B`, `Stub C`) cleanly against untouched `RisingEagle.exe.original` -> `RisingEagle.exe`.
  3. **Menu-First UX Restored:** Launches cleanly into Main Menu (`m_bIsLoggedIn = 1`, no forced auto-host), unlocking `Options` (resolution, graphics, audio, keybindings) prior to hosting or joining.
  4. **GameSpy-Free Friends Multiplayer (`UDP 29023`):** CLI flags `-nick <name>` and `-connect <ip[:port]>` drive the native 2-phase Nebula2 UDP port-broker handshake without `hosts` hacks, UAC elevation, or Python GameSpy emulators.
  5. **Intuitive WinForms Launcher (`RisingEagleLauncher.exe`, `12,800 bytes`):** Compiled from `intel/Launcher.cs` and launched by `play.bat`; shows local/VPN IPv4 addresses (`:29023`) with Copy IP, persists nickname & friend IP, and launches Host/Join cleanly (`RunAsInvoker`).
  6. **End-to-End Live Proof:** Two simultaneous local instances (`PID 30996` Host listening on `UDP 29023` / `28024` + `PID 30648` Client connecting with `-nick FriendPlayer -connect 127.0.0.1:29023` -> negotiated `28025`) completed full handshake and map load (`Accepted connection from 127.0.0.1:28025` -> `FriendPlayer connected to server (save index:1).` -> `FriendPlayer loaded level.`).

---

## 2. Chronological Engineering Timeline

### Phase 1: Environment Setup & Static Decompilation (`2026-11-22`)
- **Boot & Archive Audit:** Inspected existing preservation docs (`GAMESPY_AND_PATCHES.md`, `RISING_EAGLE_INTEL_REPORT.md`, `ARCHITECTURE_AND_CLASSES.md`, `ROADMAP_AND_MODDING_GUIDE.md`), `bin/startup.tcl`, `play.bat`, and `RisingEagle.log`.
- **Headless Ghidra Pipeline:** Installed portable **Eclipse Adoptium Temurin 21.0.13.1+2 LTS** under `E:\developer tools\jdk-21\bin\java.exe`, imported `RisingEagle.exe` into `E:\scratch\ghidra_proj\RisingEagleProj`, and decompiled `nGameSpyServer::Trigger` (`0x0042A120` / `0x0042A2CF`), `natnegotiation.cc` (`0x00446780` / `0x004467D0`), `queryandreporting.cc`, `nGameServer::LoadLevel*`, `nGuiServerConfigScreen`, `nNetServer`, and `nNetNode` into `E:\scratch\ghidra_decompiled.c` (`1,965` lines) and `E:\scratch\ghidra_map_flow.c` (`5,496` lines).
- **Root Causes Uncovered:**
  - `qr2_init_socketA` (`0x004357C3`) stalled querying `*.master.reagspy.com` DNS and failed to invoke `OnQR2InitResult(1, "")` (`0x00954290`).
  - `WS2_32!gethostbyname` (`0x008B17D8`) and Massive Inc. AdClient SDK (`nAdServer::Trigger` `0x0042B5D0`, `nAdServer::Open` `0x0042B6E0`, `0x008B84EB`, `0x008B8530`) blocked startup and network flows.
  - `nNetNode::OnReceived` (`0x005A8660`, Packet `0x22` check at `0x005A870B`) enforced online GameSpy CD-Key validation before sending Packet `0x23` peer authorization (`0x005A7260`).

### Phase 2: Graphics Blocker (`D3DERR_NOTAVAILABLE`) -> DXVK Fix (`2026-11-22`)
- **Failure Observed:** Early patched builds initialized engine logs but failed inside `nD3D9Server::UpdateFeatureSet()` (`0x004110A7` / `0x004110DA`) with `D3DERR_NOTAVAILABLE` (`0x8876086A`) when querying `IDirect3D9::GetDeviceCaps(0, D3DDEVTYPE_HAL)`.
- **Resolution:** Dropped official 32-bit **DXVK v3.1.1** (`x32/d3d9.dll`) into `bin/win32/d3d9.dll`. Immediate live verification passed `nD3D9Server::CreateDevice()` cleanly over Vulkan.

### Phase 3: Offline Auto-Host Reverse Engineering, Crashes & First Full Map Load (`2026-11-23` to `2026-11-27 10:23`)
- **UI Hierarchy Mapped:**
  - `nGuiServer::Instance` = `0x00A6F3E0` (corrected earlier false assumption `0x00A477A0`).
  - `nGuiMainMenuScreen` vtable = `0x00990CB8` (`vt[19]` `0x00601920` `OnShow`, `vt[21]` `0x005FFC10` `OnFrame`), stored at `[nGuiServer+0x1060]` / `[nGuiServer+0x1038]`.
  - `[mm + 0x6A0]` (`Hosttab`, vtable `0x009A3240`) contains `[Hosttab + 0x318]` = `nGuiServerConfigScreen` (`0x006A9760` `Show`, `0x006A7FF0` `OnFrame`).
- **Live Trigger (`PID 28624`):** Toggling `m_bIsLoggedIn` (`mm+0x71D=1`) and `m_bOpenHostGameTab` (`mm+0x717=1`) proved full end-to-end map loading (`TerrainNode::Init() finished`, `981 MB` RAM, `udpserver=0x1B879AA0`, `udpclient=0x4514D1A0`).
- **Cold-Boot Bugs Fixed (`2026-11-27 09:50–10:02`):**
  1. `0x005FFEDF` jump offset initially off by 4 bytes (`e9 b8 14 00 00` vs `e9 bc 14 00 00` needed to land at `0x006013AE`), plus splash timers (`0x005FFD03`, `0x005FFE6F`) needed 6-byte NOPs so splash finished within 2 frames.
  2. `SendCrcList` (`0x008153B0`) called `strlen` on `nGuiServer::GetNickname()` (`0x007C4920`), which dereferenced NULL from `nGuiComboBox::GetSelectedText(-1)` (`0x0079CE00`) when no GameSpy profile existed — causing `ERROR: nGameServer::Run(...): 2 : 1` SEH exceptions. Fixed via NULL guards (`0x0079CE3B`, `0x0079CE43`) and clean nickname string return (`0x0096D67C` `"RisingEagle"`, replacing an initial buggy pointer to `"Operation timed out please"` at `0x00990DB0`).
- **Milestone Verified (`PID 21328`, `2026-11-27 10:02`):** Cold-boot auto-host reached `RisingEagle connected to server (save index:0).` -> `RisingEagle loaded level.`.

### Phase 4: User Design Review, Open-Source Assessment & Pivot (`2026-11-27 10:25–10:49`)
- **Open-Source Feasibility Q&A:** Clarified honestly that binary patching makes `RisingEagle.exe` runnable/distributable without GameSpy, NOT open source — original 2008 C++ engine/game source would require full decompilation/rewriting (`Nebula2`-based hybrid), whereas publishing patches/tools + asset preservation docs IS viable.
- **Gameplay Feedback & Scoping:** Operator critiqued auto-joining straight into a match (locking out `Options`/resolution), lack of mid-match video changes, tight FOV, non-standard bindings (`Ctrl` sprint, scroll zoom/weapons), grenade slot occupancy, and jump-charge gauge feel. Agreed to lock `/plan` onto **two highest-ROI, zero-risk deliverables**:
  1. **Menu-First Boot:** Land on Main Menu so `Options` works freely before hosting/joining.
  2. **GameSpy-Free Friends Multiplayer + Intuitive Launcher:** Direct UDP `host -> join` for LAN/Radmin/ZeroTier without GameSpy or manual CLI flags.

### Phase 5: Launcher Build, `28024` vs `29023` Discovery & Handshake Fix (`2026-11-27 10:50–11:25`)
- **WinMain / `-connect` Audit:** Discovered built-in `-connect` (`0x00401BFD` -> `nSettings 0x00809810`) only saved a server bookmark/favorite and never dialed UDP. Real connect API is `nNetServer::Connect(int port, const char* host)` (`0x005A4180`, `__thiscall`, `ret 8`).
- **Implemented Stub A (`0x0096C5C1`) & Stub B (`0x0096C680`) + `Launcher.cs`:**
  - Initially built Stub B & `RisingEagleLauncher.exe` with default port **`28024`** (`0x6D78`) and `OpenUdpClient(0)`.
  - Live 2-instance test (`PID 23392` Host + `PID 30748` Client) caught **two blockers**:
    1. `netstat` + live memory showed `usvr` actually listens on **UDP `29023` (`0x715F`)**, while `28024` was the host's own loopback client port (`ucli+0xB8`).
    2. Manual `Connect(29023, "127.0.0.1")` timed out in connection state **`0x7`** with `usvr_conns` stuck at `1`.
- **Two-Step Port-Broker Breakthrough (`macro-navigator` + Capstone):**
  - Disassembly of `0x005A8160..0x005A84B0` (`usvr::OnConnectionAttempt`), `0x005A5000` (`OpenUdpClient`), and `0x005A5250..0x005A52D7` (`nNetServer::OnMsg`) revealed the full protocol:
    - **Phase 1:** Client MUST open handshake port **`28023` (`0x6D77`)** via `OpenUdpClient(-1)` so connection string `<localIP>:28023:<serverPort>:<publicIP>` passes `strcmp(localPort, "28023")` at `0x005A829C`. Server registers the peer with an incremented assigned port (`28024`, bumping `28024 -> 28025` automatically for duplicate loopback IPs!) and replies with **`0x0B <assignedPort>`**.
    - **Phase 2 (`0x005A5289`):** Host (`usvr != 0`) handled `0x0B` inline (`OpenUdpClient(assignedPort)` -> `Connect(serverPort, host)`), whereas remote clients (`usvr == 0`) branched to `0x005A52BB` -> `nGameSpyServer::0x437E40`, crashing/returning `0` on the empty GameSpy server browser list!
- **Final Fix (`Stub C` at `0x0096C7B0`, Port `29023`):**
  - Updated Stub B (`29023` default, saves port to `BUF_PORT` `0x00A9CFE0`, calls `OpenUdpClient(-1)`), added **Stub C** hooked at `0x005A52BB` to complete Phase 2 directly when `BUF_HOST != 0` (preserving original GameSpy branch otherwise), and recompiled `RisingEagleLauncher.exe` on port `29023`.
- **Final Live Proof (`PID 30996` Host + `PID 30648` Client):**
  - Host booted to Main Menu (`Frame=32769`, `loggedIn=1`, `openHost=0`, `usvr=0x0`), then opened `UDP 29023` (`ucli=28024`).
  - Client launched cleanly with `-noautoupdate -nick FriendPlayer -connect 127.0.0.1:29023`, received `28025` via Stub C, bound `UDP 0.0.0.0:28025`, and logged `Accepted connection from 127.0.0.1:28025` -> `FriendPlayer connected to server (save index:1).` -> `FriendPlayer loaded level.` (`1,007 MB` RAM).

---

## 3. Failures, Errors & Obstacles Post-Mortem

| Category | Symptom / Error Observed | Root Cause | Fix / Resolution |
| :--- | :--- | :--- | :--- |
| **D3D9 Compatibility** | `D3DERR_NOTAVAILABLE (0x8876086A)` in `nD3D9Server::UpdateFeatureSet` (`0x004110A7`) | Legacy HAL `GetDeviceCaps(0)` rejected under modern Windows 11 D3D9 runtime | Added official 32-bit **DXVK v3.1.1** (`bin/win32/d3d9.dll`) |
| **Cold-Boot Jump Crash** | Crash on boot around `0x005FFEDF`; skipped `m_bIsLoggedIn` / epilogue misalignment | Off-by-4 `jmp` displacement (`e9 b8 14 00 00` vs `e9 bc 14 00 00`) & splash timers (`0x005FFD03`, `0x005FFE6F`) | Corrected jump to `0x006013AE` and NOP'd splash timers 1 & 2 |
| **SEH Loop / Null Deref** | `ERROR: nGameServer::Run(...): 2 : 1` + `"Operation timed out please connected to server"` | `SendCrcList` runs `strlen(GetNickname())`; `GetSelectedText(-1)` returned `NULL`; first stub pointed at error text `0x00990DB0` | NULL-guarded `0x0079CE3B`/`0x0079CE43`; routed `0x007C4920` to `"RisingEagle"` (`0x0096D67C`), then dynamic `Stub A` |
| **Wrong Offsets** | Guessing `0x00A477A0` and `mm+0x24C` failed UI inspection | `nGuiServer` singleton is `0x00A6F3E0`; `Hosttab` is `[mm+0x6A0]` and config screen is `[Hosttab+0x318]` | Audited vtable `0x00990CB8` + `macro-navigator` |
| **Exclusive Log Lock** | `PermissionError: [Errno 13]` reading `RisingEagle.log` during run | `nFile::Open` (`0x0040B2E2`) opened log with share mode `1` instead of `3` | Patched `bf 01 00 00 00` -> `bf 03 00 00 00` (`FILE_SHARE_READ\|WRITE`) |
| **Wrong Target Port** | `127.0.0.1:28024` ignored / unreachable by second instance | `28024` is host's local loopback *client* port (`ucli+0xB8`); server `usvr+0xB8` listens on **`29023` (`0x715F`)** | Updated `Stub B` and `Launcher.cs` across all defaults/labels to `29023` |
| **State `0x7` Rejections** | Remote `Connect(29023, "127.0.0.1")` timed out in `nl` state `0x7` | `OpenUdpClient(0)` set `ucli+0xB8 = 0`, failing server `0x005A829C` check (`localPort == "28023"` -> sent `0x0D`); Phase 2 (`0x005A52BB`) tried dead GameSpy list `0x00437E40` | Used `OpenUdpClient(-1)` in `Stub B` + built `Stub C` (`0x0096C7B0`) to complete Phase 2 directly |
| **PE `.data` Boundary** | `AssertionError: BUF_PORT exceeds .data VirtualSize!` (`0x00A9CF78`) | `.data` raw/virtual size stops at `0x00A9CF78`, while OS allocates `4KB` page up to `0x00A9D000` | Verified `(data_end + 0xFFF) & ~0xFFF == 0x00A9D000`, keeping `BUF_*` strictly `0x00A9CF78..0x00A9CFE4` |
| **Off-Thread GUI Crash** | Calling `nGuiWidget::Show(1)` (`0x00737AB0`) via `CreateRemoteThread` terminated `PID 20108` | Nebula2 GUI/D3D9 objects are not thread-safe from external `CreateRemoteThread` calls | Triggered `mm+0x717=1` + `cfg+0x8EC=1, +0x8F0=2` flags directly via RPM/WPM on main loop |
| **Env / Scripting Traps** | PS 5.1 `&&` parser errors, `ImageGrab` `OSError: screen grab failed`, 64-bit `ctypes` pointer bugs | PowerShell 5.1 lacks `&&`; non-interactive desktop rejects BitBlt; `ReadProcessMemory` truncates un-typed `int` addresses | Switched to `;` / here-strings (`@' ... '@ | python -`), `ctypes.c_void_p()`, headless/log telemetry |
| **Hook Breakers** | `WRITE-EXPLOSION` (step 737), `MICRO-DRIFT` (steps 1222, 1372, 1429–1431), `PIVOT RED-HERRING` (steps 1260, 1278) | Sequential ad-hoc scripts / micro-tweaks > threshold | Dispatched clean-room `macro-navigator` audits, verified specs before patching |

---

## 4. Technical Architecture Reference (Active Binary Patches & Code Caves)

- **Static `.data` Alignment Buffers (`0x00A9CF78..0x00A9CFE4`, inside `0x00A9C000..0x00A9D000` RW page):**
  - `BUF_TRIED` (`0x00A9CF78`, 1B): One-shot gate so `-connect` executes once per session.
  - `BUF_NICK` (`0x00A9CF80`, 32B): Dynamic `-nick <name>` string (`<=20` chars null-terminated).
  - `BUF_HOST` (`0x00A9CFA0`, 64B): Parsed `-connect` IP/hostname (`<=62` chars).
  - `BUF_PORT` (`0x00A9CFE0`, 4B): Parsed `-connect` server port (`29023` default).
- **`.text` Slack Code Caves (`0x0096C5C1..0x0096C7E6`):**
  - `Stub A` (`0x0096C5C1`, 177B, hooked `0x007C4920`): Reads `-nick <name>` from `GetCommandLineA`; fallback `"RisingEagle"` (`0x0096D67C`).
  - `Stub B` (`0x0096C680`, 299B, hooked `0x005FFEDF`): Forces `m_bIsLoggedIn = 1`, parses `-connect`, calls `OpenUdpClient(-1)` (`0x005A5000`) + `nNetServer::Connect(port, host)` (`0x005A4180`), jumps to `0x006013AE`.
  - `Stub C` (`0x0096C7B0`, 54B, hooked `0x005A52BB`): On remote `0x0B <assignedPort>`, if `[BUF_HOST] != 0`, calls `OpenUdpClient(assignedPort)` + `nNetServer::Connect([BUF_PORT], BUF_HOST)` -> `pop esi; ret 0x10`; otherwise resumes `0x005A52C1`.
- **Byte-Level Offline/UI Bypasses:** `0x0040B2E2` (log sharing), `0x00429BC6` (GS open), `0x0042B5D0`/`0x0042B6E0`/`0x008B84EB`/`0x008B8530` (AdClient), `0x0042F9C0` (SAKE), `0x004357C3` (QR2 DNS), `0x004380E0`/`0x00438286` (GetPublicIP/LocalIP), `0x00441C6A` (AuthService), `0x005A870B` (Packet `0x22` peer auth), `0x005FA937` (`m_bIsLoggedIn=1`), `0x006005DF`/`0x00600676`/`0x006008DE` (tab login bypasses), `0x008B17D8` (`gethostbyname` fast-fail), `0x00954290` (`InitQR2` callback), `0x005FFD03`/`0x005FFE6F` (splash skips), `0x0079CE3B`/`0x0079CE43` (combobox NULL guards).

---

## 5. Key Engineering Lessons Learned

1. **Always Separate Server Listen Ports from Peer/Broker Ports via Live Telemetry:** Assuming `28024` from early logs cost an extra test cycle because `netstat` showed the server's *listener* (`usvr+0xB8 = 29023`) differed from the host's *loopback client* (`ucli+0xB8 = 28024`).
2. **Protocol State Machines Beat Function Signature Guessing:** Calling `nNetServer::Connect(29023, host)` alone was never enough; disassembling `0x005A8160` and `0x005A5250` proved the server acts as a stateful 2-phase port-broker (`28023` -> `0x0B <assignedPort>` -> `assignedPort`).
3. **Never Call Legacy Engine UI Methods from `CreateRemoteThread`:** Manipulating simple state flags via WPM lets the game's own render loop execute safely; foreign threads crash Nebula2/D3D9 internals.
4. **In-Process `FILE_SHARE_READ | WRITE` Eliminates Blind Telemetry:** Patching `nFile::Open` (`0x0040B2E2`) unlocked real-time log inspection without terminating processes.
5. **Reproducible Patchers + Untouched `.original` Backups Make Iteration Risk-Free:** Every binary edit lives declaratively in `intel/patch_rising_eagle.py` with byte-level `assert` guards, enabling instant zero-corruption regeneration.
6. **Macro Audits (`macro-navigator`) Catch Sunk-Cost Tunnel Vision Early:** Fresh clean-room disassembly audits solved both `mm+0x6A0` (`Hosttab`) and the `0x005A829C` `"28023"` handshake in minutes instead of trial-and-error memory probing.

---

## 6. Artifact & Deliverable Manifest

- [RisingEagle.exe](file:///E:/STORAGE/Heavy_Archives/Rising%20Eagle%20(2008)%20Preservation/Invasion%20Interactive%20Ltd/Rising%20Eagle/bin/win32/RisingEagle.exe) — Active patched executable (`RisingEagle.exe.original` & `.bak_login` preserved alongside).
- [d3d9.dll](file:///E:/STORAGE/Heavy_Archives/Rising%20Eagle%20(2008)%20Preservation/Invasion%20Interactive%20Ltd/Rising%20Eagle/bin/win32/d3d9.dll) — Official DXVK v3.1.1 x32 translation layer.
- [RisingEagleLauncher.exe](file:///E:/STORAGE/Heavy_Archives/Rising%20Eagle%20(2008)%20Preservation/Invasion%20Interactive%20Ltd/Rising%20Eagle/RisingEagleLauncher.exe) & [Launcher.cs](file:///E:/STORAGE/Heavy_Archives/Rising%20Eagle%20(2008)%20Preservation/intel/Launcher.cs) — WinForms launcher (`12,800 bytes`) built via `E:\Scripts\build_exe.py`.
- [play.bat](file:///E:/STORAGE/Heavy_Archives/Rising%20Eagle%20(2008)%20Preservation/Invasion%20Interactive%20Ltd/Rising%20Eagle/play.bat) — 1-click entrypoint opening `RisingEagleLauncher.exe`.
- [patch_rising_eagle.py](file:///E:/STORAGE/Heavy_Archives/Rising%20Eagle%20(2008)%20Preservation/intel/patch_rising_eagle.py) (mirrored at `E:\scratch\patch_rising_eagle.py`) — Single reproducible binary patch & code-cave generator.
- [GAMESPY_AND_PATCHES.md](file:///E:/STORAGE/Heavy_Archives/Rising%20Eagle%20(2008)%20Preservation/intel/GAMESPY_AND_PATCHES.md) — Technical patch reference.
- [project-rising-eagle.md](file:///E:/Obsidian%20Vault/Wiki/entities/project-rising-eagle.md) & [log.md](file:///E:/Obsidian%20Vault/Wiki/log.md) — Obsidian Knowledge Vault entity & append-only audit trail.
- Scratch diagnostics left on `E:\scratch\`: `ghidra_decompiled.c`, `ghidra_map_flow.c`, `verify_live_launch.py`, `inspect_game_state.py`, `inspect_live_guiserver.py`, `trace_flow.py`.

---

## 7. C++ Source Reconstruction & Integration Build (`src_reconstructed/`, Phases 0–7)

Full phase-by-phase breakdown lives in `RE_EXECUTION_PLAN.md` and `NEBULA_DELTAS.md`.

- **Phase 0 (Binary Map):** Exported `13,675` functions and `342` embedded source-path strings via headless Ghidra 12.1.4 (`E:\scratch\agent\functions.tsv`, `source_path_xrefs.tsv`).
- **Phases 1–5 (`116` Proprietary TUs):** Reconstructed `network/` (`nnetnode`, `nnetserver`), `frontline/` (`crc`, `crypt_blowfish`, `nsettings`, `nfsm`, `ngameserver`), `crowd/` (`18/18` gameplay/terrain files), `gui/` (`73/73` widgets, menus, and HUD screens), `nopenal/`, `physiq/`, `nature/`, `devsvr/`, and `sdkmodule/` stubs — all with compile-time `sizeof`/`offsetof` assertions verified against decompiles.
- **Phase 6 (`NEBULA_DELTAS.md`):** Vendored Radon Labs Nebula2 (`vendor\nebuladevice2\`, `3,369` files) and diffed all `123` `src/` and `79` unique `inc/` files (`0` `STOCK_CANDIDATE_UNDIFFED` remaining). Reconstructed all `9` custom Nebula2 extension/delta TUs under `src_reconstructed\nebula2\`.
- **Phase 7 (`build_reconstructed.ps1`):** Archived `216` object files (`116` proprietary + `9` custom Nebula2 ext + `89` stock Nebula2 core + `2` bridge/stub TUs) into `build\libRisingEagle.a` and statically linked `build\RisingEagle_re_smoke.exe` (`i686-w64-mingw32-g++`, `0` ODR duplicates, `0` unresolved symbols).
  - **Smoke Verification (`SMOKE_PASS`):** Verified `nKernelServer` boot/teardown, `nCrc16==0x914B` / `nCrc32==0xCBF43926` / `nCrc16File`, `CCryptBlowfish` 16->24->16 round-trip, and all 6 custom Nebula2 extensions.
  - **Remaining Link-Closure Stubs (`re_unresolved_stubs.cc`):** `730` total (`569` `UNVERIFIED_PROPRIETARY_THUNK`, `59` `EXTERN_DATA_GLOBALS`, `41` `EXT_KARMA_OPCODE`, `22` `NEBULA2_UNCOMPILED_SUBSYSTEM`, `15` `EXT_OPENAL`, `14` `EXT_D3D9_DSOUND`, `10` `EXT_HAWKNL`).
- **Publishing Decision (`2026-12-19`):** Keep `AvivnOS/RisingEagle-Preservation` as a single **BYOA** repository (do not split prematurely while stars/forks are `0`): `tools/` + 1-click GitHub Release (pre-built launcher + automatic `DXVK` fetch) remains the playable path for users, while `src_reconstructed/` joins the same repo with `vendor/nebuladevice2` as a pinned git submodule + `nstring.h` patch + `windows-latest` CI smoke test.
