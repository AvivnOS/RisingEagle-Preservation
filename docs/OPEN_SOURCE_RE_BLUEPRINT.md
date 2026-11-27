# Rising Eagle (2008) — Open-Source Decompilation & Reconstruction Blueprint

> **Purpose:** Complete technical handoff for any developer or team seeking to fully reverse-engineer *Rising Eagle: Futuristic Infantry Warfare* (`RisingEagle.exe`, 2008) into an open-source codebase or C++ proxy-mod SDK, consolidating all verified ABI facts, source-tree mappings, memory structures, network protocols, and existing reverse-engineering artifacts.

---

## 1. Compiler, ABI & PE Binary Fingerprint

Verified directly on untouched `bin/win32/RisingEagle.exe.original` (`6,455,296` bytes):

- **Compiler / Toolchain:** **MSVC 7.1 (`Visual Studio .NET 2003`)** (`Linker 7.10`, timestamp `0x491823CC` = Nov 10, 2008), dynamically linked against `msvcr71.dll` / `msvcp71.dll`.
- **Architecture & Flags:**
  - `x86` 32-bit (`Machine 0x14C`), **NO ASLR, NO DEP** (`DllCharacteristics = 0x0`).
  - Fixed `ImageBase = 0x00400000` — every code VA, `.rdata` vftable, and global singleton is completely static across runs.
  - **`/GR-` (Standard MSVC RTTI Disabled):** Only 10 `.?AV...` descriptors exist (`std::exception` subclasses + SpeedTree `IdvFileError` / `IdvRuntimeError`). Reflection uses **The Nebula Device 2** `nKernelServer` / `nClass` runtime metadata instead.
  - Primary C++ object calling convention: MSVC `__thiscall` (`this` in `ECX`, callee stack cleanup `ret N`).
- **PE Sections (`RisingEagle.exe.original`):**
  - `.text`: `0x00401000`, `VirtualSize = 0x56B5C1` (`~5.42 MB` machine code; slack cave `0x0096C5C1..0x0096CFFF` holds 2,623 bytes of `0x00`/`0xCC` padding)
  - `.rdata`: `0x0096D000`, `VirtualSize = 0x0763EA` (vftables, string literals, import thunks, all 250 original C++ source paths)
  - `.data`: `0x009E4000`, `VirtualSize = 0x0B8F78` (ends at `0x00A9CF78`; OS 4KB page extends RW to `0x00A9D000`)
  - `.rsrc`: `0x00A9D000`, `VirtualSize = 0x005980`
- **Sibling Binaries in `bin/win32/`:** `DedicatedServer.exe` (`6,918,144` bytes, 759 vftables), `AtlasCreationTool.exe` (`1,048,576` bytes, 27 vftables). Cross-comparing `DedicatedServer.exe` vs `RisingEagle.exe` is an immediate cheat code for isolating server/gameplay logic from rendering/UI.

---

## 2. Engine Foundation vs. Custom Code Separation (All 250 Source Paths)

*Rising Eagle* is NOT a custom engine from scratch — roughly **~60% of `.text` is stock open-source *The Nebula Device 2* (Radon Labs)**, whose reference C++ source is available on GitHub (`github.com/n-engine/nebuladevice`). Because `n_assert` / log macros baked all **250** original `.cc`/`.h` paths directly into `.rdata`, you can reconstruct the exact Visual Studio solution tree (`C:\Rising Eagle\code\nebula2\...`) and slice Ghidra functions 1-to-1 by `.rdata` string XREFs.

### A. Stock Nebula 2 Modules (~145 files — Match Against Upstream OSS)
- `src/kernel/` (21): `nclass.cc`, `ncmdproto.cc`, `ncmdprotonative.cc`, `ndefaultloghandler.cc`, `ndirectory.cc`, `nfile.cc`, `nfilenode_main.cc`, `nfileserver2_main.cc`, `nkernel.cc`, `nkernelserver.cc`, `nloghandler.cc`, `npersistserver_*.cc` (3), `nrefcounted.cc`, `nremoteserver_main.cc`, `nroot_cmds.cc`, `nroot_main.cc`, `nthread.cc`, `ntime_main.cc`, `nwin32loghandler.cc`
- `src/gfx2/` (29): `nd3d9*_main.cc`, `nd3d9server_*.cc`, `ndynamic*mesh.cc`, `ngfxserver2_main.cc`, `nmesh2_main.cc`, `nmesh2_fls.cc` *(custom extension)*, `nshaderstate.cc`, `nwin32windowhandler.cc`, `nwireframerenderer.cc`
- `src/scene/` (24), `src/shadow/` (4), `src/resource/` (3), `src/file/` (4 NPK archive VFS), `src/input/` (10 DirectInput 8), `src/anim2/` (2), `src/character/` (2), `src/audio3/` (1), `src/particle/` (2), `src/script/` (3 MicroTcl + `binscriptserver`), `src/microtcl/` (1), `src/variable/` (1), `src/intersect/` (1), `src/misc/` (5 Octree/PrefServer), `src/video/` (2 DShow), `src/map/` (4), `src/tools/` (4)

### B. Proprietary Invasion Interactive Modules (~105 files — Core Reconstruction Targets)
1. **Gameplay & Entities (`src/crowd/`, 18 files):**
   `soldier_main.cc`, `weapon_main.cc`, `weapon_cmds.cc`, `grenade_main.cc`, `airburst_main.cc`, `spidercharge_main.cc`, `battlehacker_main.cc`, `armory_main.cc`, `support_main.cc`, `turret_main.cc`, `victorypoint_main.cc`, `terrainnode_main.cc`, `terrainnode_compile.cc`, `terrainnode_paint.cc`, `adentitynode_main.cc`, `ndynamicnode_main.cc`, `nstaticnode_main.cc`, `nvirtualentitynode_main.cc`.
2. **Game Server, FSM, Crypto & Settings (`src/frontline/`, 14 files):**
   `ngameserver_main.cc`, `nfsm_main.cc`, `nsettings_main.cc`, `crc.cc`, `crypt_blowfish.cc`, `flsbatchnode_main.cc`, `flsoptimalskinrenderer_main.cc`, `ngeometryplaner.cc`, `nlightmaploader.cc`, `nlightmapserver_main.cc`, `nsfxserver_main.cc`, `nsoundbuffer.cc`, `nsoundmanager.cc`, `nsoundnode_main.cc`.
3. **Multiplayer Transport (`src/network/`, 2 files):**
   `nnetnode.cc` + `nnetserver.cc` (built over statically linked **HawkNL** UDP primitives — NOT direct Winsock game packets).
4. **Dead Online SDKs (`src/sdkmodule/`, 8 files — DO NOT Reconstruct, Replace/Stub):**
   `ngamespyserver.cc`, `natnegotiation.cc`, `serverbrowsing.cc`, `queryandreporting.cc`, `gcdkey.cc`, `sake.cc`, `competition.cc`, `nadserver.cc` (Massive Inc. AdClient).
5. **Custom Game UI (`src/gui/`, 73 files):**
   `nguiserver_main.cc`, `nguiserver_cmds.cc`, `nguihostscreen_main.cc`, `nguiserverconfigscreen_main.cc`, `nguioptionsscreen_main.cc`, `nguivideoscreen_main.cc`, `nguiaudioscreen_main.cc`, `nguicontrols*.cc` (3), `nguibriefingscreen_main.cc`, `nguideploy*.cc` (2), `nguibattlehacker_main.cc`, `nguiplatoonleader_main.cc`, `nguisquadleader_main.cc`, `nguitrooper_main.cc`, `nguiabe*.cc` (2), plus core Nebula UI widgets (`nguiwidget_main.cc`, `nguicombobox_main.cc`, `nguislider*.cc`, `nguitext*.cc`).
6. **Misc Engine Integrations:** `src/nopenal/` (3 files: `nopenalserver_*.cc`), `src/physiq/` (1 file: `nphysique_main.cc` / ODE integration), `src/nature/` (1 file: `nswingshapenode_main.cc` / SpeedTree wind), `src/devsvr/` (2 developer test servers: `ndevsvr_dan.cc`, `ndevsvr_vic.cc`).

---

## 3. External DLL & Middleware Boundaries

Keeping external DLLs intact dramatically shrinks decompilation scope:
- **Rendering:** `d3d9.dll` (DXVK v3.1.1 Vulkan shim solves `D3DERR_NOTAVAILABLE` on Win11) + `d3dx9_29.dll`
- **Audio:** `OpenAL32.dll` / `wrap_oal.dll` + `ogg.dll` / `vorbis.dll` / `vorbisfile.dll` / `vorbisenc.dll` + `DSOUND.dll`
- **Images & Foliage:** `FreeImage.dll`, `devil.dll` / `ilu.dll`, `SpeedTreeRT.dll`
- **Statically Linked Middleware:**
  - **HawkNL (UDP transport layer):** Thunks/wrappers identified at `0x00953130` (`nlOpen`), `0x00953190` (`nlPoll`/hint), `0x009531B0` (`nlWrite`), `0x009531C0` (`nlConnect`), `0x009533D0`, `0x00953430` (`nlGetAddress`), `0x00953440`, `0x00953450` (`nlClose`), `0x009534B0`.
  - **GameSpy SDK (`2007/2008` era):** QR2, NAT Negotiation, Server Browsing, CD-Key, SAKE, Competition — completely obsolete (`openspy.x86.dll` ships unused in `bin/win32/`).
  - **Massive Inc. AdClient SDK** & **ODE** (`ODE*` status/error strings present).

---

## 4. Verified Singleton Table, Class Offsets & Key Functions

All addresses verified against `RisingEagle.exe.original` (`ImageBase = 0x00400000`):

### Global Pointers & Counters
| Symbol / Singleton | Address | Notes |
| :--- | :--- | :--- |
| `nApp` / Main State | `0x00A21F8C` | `[+0x54]` tracks app state (`1` = Main Menu/Lobby) |
| `nTimeServer::Instance` | `0x00A21F90` | `[ecx] -> 0x004059B0` returns `double` elapsed seconds |
| `nKernelServer::Instance` | `0x00A21F9C` | `0x00404770` = `nKernelServer::New(className, path)` |
| `nGameSpyServer::Instance` | `0x00A224A0` | `[+0x6E3D]` = `m_bOpenHostGameTab` (byte), `[+0x36EC]` = GameSpy browser array |
| `nNetServer::Instance` | `0x00A6D368` | Core multiplayer server/client manager |
| `nGuiServer::Instance` | `0x00A6F3E0` | `[+0x1038]` active screen, `[+0x105C]`, `[+0x1060]` = `nGuiMainMenuScreen*` |
| `nGameServer::Instance` | `0x00A72068` | `[+0x30C]` active server session / level state |
| `World / CRC Config Ptr` | `0x00A72060` | `[+0x14AC..+0x14AF]` 4-byte version/build tag sent in `SendLoadRequest` (`0x20`) |
| `FrameCounter` | `0x009FBF70` | `int32` frame index (`-1` during early precache) |
| `GetCommandLineA` IAT | `0x0096D148` | Win32 CLI pointer (`Stub A`/`B` parser source) |
| Literal `"RisingEagle"` | `0x0096D67C` | Static ASCII fallback nickname |

### Critical Struct Offsets & Virtual Tables
- **`nNetServer` (`[0x00A6D368]`):**
  - `+0x84`: `nNetNode* usvr` (`OpenUdpServer` `0x005A4F10`)
  - `+0x94`: `nNetNode* ucli` (`OpenUdpClient` `0x005A5000`)
- **`nNetNode` (`usvr` / `ucli`):**
  - `+0x60`: `NLsocket` handle
  - `+0x64` (`nArray`, element stride `0x170`): active connections (`+0x6C` count, `+0x74` data buffer ptr)
  - `+0x78` (`nArray`): pending broker-approved peers (`ip`, `localIP`, `publicIP`, `assignedPort` at `+0x2C`)
  - `+0x98`: `isServer` byte (`1` = server, `0` = client)
  - `+0xB8`: configured logical port (`int`)
- **`nGuiMainMenuScreen` (`vtable 0x00990CB8`, `[nGuiServer + 0x1060]`):**
  - `vt[19] (+0x4C)` = `0x00601920` (`OnShow` -> `0x005FA930`)
  - `vt[21] (+0x54)` = `0x005FFC10` (`OnFrame`)
  - `vt[26] (+0x68)` = `0x005FE1D0` (`HandleEvent`)
  - `+0x104`: `isShown` (`nGuiWidget` base)
  - `+0x694` (`nRef` -> `+0x6A0`): `Hosttab` container (`vtable 0x009A3240`) -> `[Hosttab + 0x318]` = `nGuiServerConfigScreen` (`0x006A9760` `Show`, `0x006A7FF0` `OnFrame`, `vtable 0x00998BA0`)
  - `+0x717`: `m_bOpenHostGameTab` (bool) | `+0x71D`: `m_bIsLoggedIn` (bool) | `+0x730`: selected tab index (`4` = Host) | `+0x7A8`: splash finished (bool)
  - `nGuiServerConfigScreen`: `+0x8EC` (bool trigger launch), `+0x8F0` (`int` frame countdown `2 -> 1 -> 0 -> -1`)

### Key Functions Already Decompiled / Mapped
- `0x00401BFD`: `WinMain` (`-connect` bookmark parsing -> `nSettings` `0x00809810`)
- `0x0040B2E2`: `nFile::Open` share-mode logic (`FILE_SHARE_READ | WRITE`)
- `0x004110A7`: `nD3D9Server::UpdateFeatureSet` (`GetDeviceCaps` HAL check)
- `0x004380E0` / `0x00438260`: `nGameSpyServer::GetPublicIP` / `GetLocalIP`
- `0x005A4180`: `nNetServer::Connect(int port, const char* host)` (`ret 8`) -> `0x005A5670` (`nNetNode::Connect`)
- `0x005A5000`: `nNetServer::OpenUdpClient(int port)` (`-1` maps to `0x6D77` = `28023` via `0x005A5580`)
- `0x005A5250`: `nNetServer::OnMsg` (handles `0x0B <assignedPort>` broker response; `arg2 == 0` invokes `0x005A78A0` `OnConnected`)
- `0x005A74E0`: `SendLoadRequest` (sends Packet `0x20` + `"home:bin/gameserver.tcl"` + nickname via `0x007C53B0` -> `0x005A4550`)
- `0x005A8160`: `nNetNode` Server `OnConnectionAttempt` (`strcmp(localPort, "28023")` at `0x005A829C` -> assigns `28024+` if free, else validates `(addr, localIP, publicIP, assignedPort)` or rejects with `0x0D`)
- `0x005A8660`: `nNetNode::OnReceived` (Packet `0x21`/`0x22` CD-Key auth -> `0x005A7260` emits Packet `0x23`)
- `0x0079CE00`: `nGuiComboBox::GetSelectedText` (NO internal bounds/NULL guard on `-1`)
- `0x007C4920`: `nGuiServer::GetNickname` | `0x008153B0`: `SendCrcList`

---

## 5. Rising Eagle UDP Handshake & Packet Notes

1. **Server Listen Socket:** Host binds `usvr` on **UDP `29023` (`0x715F`)**, NOT `28024`.
2. **Phase 1 (Port-Broker Request):** Client opens UDP **`28023` (`0x6D77`)** (`OpenUdpClient(-1)`) and dials `serverIP:29023`. `nNetNode::Connect` formats `"<GetLocalIP>:28023:<serverPort>:<GetPublicIP>"`. Server (`0x005A829C`) detects `"28023"`, picks an unused logical port starting at `28024` (incrementing `28024 -> 28025` for duplicate peer IPs), stores it in `usvr+0x78`, and replies **`0x0B <uint32 assignedPort>`**. Anything else not in `usvr+0x78` is rejected with **`0x0D`**.
3. **Phase 2 (Authenticated Connect):** Client closes `28023`, calls `OpenUdpClient(assignedPort)`, and reconnects to `serverIP:29023`. Server verifies exact match in `usvr+0x78` (`0x005A849A`), fires `OnConnected`, runs Packet `0x21`/`0x22`/`0x23` peer auth, then client sends Packet **`0x20` (`SendLoadRequest`)** + CRC checks -> `LoadLevel`.

---

## 6. Recommended Open-Source Strategies (Pick Your Scope)

1. **Recommended Open-Source Path — Nebula 2 Hybrid Reconstruction:**
   Start from open-source **The Nebula Device 2** (`github.com/n-engine/nebuladevice`), verify ABI compatibility with MSVC Win32 `nRoot`/`nClass`/`nCmd`, rebuild ONLY the ~105 Invasion Interactive modules (`crowd/`, `frontline/`, `network/`, `gui/`, replacing `sdkmodule/` with direct UDP/LAN browser), and mount the original shipped `data/`, `common/`, and `.tcl` scripts.
2. **Fastest Modding/Feature Path (No Full Decomp) — C++ Proxy DLL SDK (`MinHook` on `DINPUT8.dll` / `OpenAL32.dll` wrapper):**
   Do **NOT** hook `d3d9.dll` (reserved for DXVK). Wrapping `OpenAL32.dll` or `DINPUT8.dll` lets a 32-bit C++ DLL run in-process with full access to `0x00400000` symbols — ideal for FOV sliders, `Shift` sprint / RMB zoom remapping, HUD jump-charge meter (`Soldier` state), or in-game `Options` UI without writing more assembly caves.
3. **Full Matching Decompilation Path (`Ghidra` + MSVC 7.1 `/GR-`):**
   Use the already-analyzed `E:\scratch\ghidra_proj\RisingEagleProj` (`ghidra_decompiled.c` + `ghidra_map_flow.c`), group every function by `.rdata` embedded source path XREFs (`\Rising Eagle\code\nebula2\src\...`), export `n_init_*` symbols from `nKernelServer::AddClass`, and recompile module-by-module against MSVC 7.1 (`Linker 7.10`) targeting function parity.
