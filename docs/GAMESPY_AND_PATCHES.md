# GameSpy Blockers & Verified Binary Patches

## 1. Why the Vanilla Binary Hangs / Fails
`RisingEagle.exe` hardcodes synchronous calls to decommissioned GameSpy domains (`reagspy.com` / `gamespy.net`). Even when login screens are bypassed, the C++ state machine in `nGameSpyServer::Trigger` and `natnegotiation.cc` waits on dead socket/HTTP responses.

## 2. Key GameSpy Endpoints & `.text` Code XREFs (`RisingEagle.exe`)
| Subsystem / Endpoint | String VA | `.text` Code XREFs |
| :--- | :--- | :--- |
| `/sys/servers/gamespyserver` | `0x00973E20` | `0x004241DA` |
| `nGameSpyServer::Trigger(...)` | `0x00974598` | `0x0042A2CF` |
| `ngamespyserver.cc` | `0x00974538` | `0x00429DA6` |
| `natnegotiation.cc` | `0x00976814` | `0x00446850` |
| `sake.cc` | `0x009754CC` | `0x00432917` |
| `%s.master.reagspy.com` | `0x00975590` | `0x004357DD` |
| `natneg1.reagspy.com` .. `natneg3.reagspy.com` | `0x00975538`..`0x00975510` | `0x004338BF`..`0x004338FB` |
| `http://%s.auth.pubsvs.reagspy.com/AuthService/AuthService.asmx` | `0x00976270` | `0x00440FBE` |
| `http://%s.sake.reagspy.com/SakeStorageServer/StorageServer.asmx` | `0x00977928` | `0x00455EAF` |
| `SOAPAction: "http://gamespy.net/AuthService/LoginUniqueNick"` | `0x00976398` | `0x004411B1` |
| `SOAPAction: "http://gamespy.net/competition/CreateSession"` | `0x00976018` | `0x004404A0` |

## 3. Verified Byte Patches (Vanilla `RisingEagle.exe` vs Patched Variants)
Extracted by diffing `RisingEagle.exe` against `RisingEagle_patched_clantag.exe`, `RisingEagle_patched_host.exe`, and `RisingEagle_patched_network_safe.exe`:

| Variant | File Offset | Virtual Address (VA) | Len | Original Hex | Patched Hex |
| :--- | :--- | :--- | ---: | :--- | :--- |
| `clantag` / `host` / `network_safe` | `0x0002F9C0` | `0x0042F9C0` | 1 | `55` | `c3` |
| `network_safe` | `0x004B17D8` | `0x008B17D8` | 6 | `ff2510d49600` | `33c0c2040090` |
| `network_safe` | `0x004B84EB` | `0x008B84EB` | 6 | `ff1510d49600` | `5a33c0909090` |
| `network_safe` | `0x004B8530` | `0x008B8530` | 6 | `ff15f8d39600` | `83c40c83c8ff` |

## 4. Existing Community Server Emulators (Included in Archive)
- `Zenchreal_rising-eagle-master-master/` — `PRMasterServer` (TCP Master Server replacement).
- `rising-eagle-soap/` — HTTP/SOAP XML endpoint emulator for AuthService / Sake.
- `REExtraUtils-master.zip` — Community extraction and utility tools.

## 5. Live Verification Results (2026-11-22, Windows 11)
- **Boot & UAC:** `RisingEagle_patched_network_safe.exe` triggers Windows UAC Installer Detection due to `patched` in the filename. Launching via `Invasion Interactive Ltd/Rising Eagle/play.bat` (`__COMPAT_LAYER=RunAsInvoker -noautoupdate -w 1280 -h 720`) boots cleanly to the Main Menu.
- **Confirmed Hard Boundary:** `Personal Profile -> Update` crashes (null SAKE session), and `Host a Game -> Launch Server` freezes the main thread in a synchronous `nGameSpyServer::Trigger` / `natnegotiation.cc` wait loop. `DedicatedServer.exe` runs as a process but opens no listening ports without a live GameSpy/OpenSpy backend.
- **Hardcoded GameSpy `gamename`:** Binary inspection of `RisingEagle.exe` confirmed the literal `gamename` is `risingeaglepc` (not `risingeagle`).


## 6. Full Offline Local-Map Bypass & Direct3D 9 Fix (2026-11-27, Headless Ghidra Verified)
Full direct-to-local-map offline execution was achieved without `hosts` modifications, UAC workarounds, or Python GameSpy emulators by applying 25 targeted binary patches (`intel/patch_rising_eagle.py`, reproducible against `RisingEagle.exe.original`) alongside official DXVK.

### Direct3D 9 Compatibility
- Placed official **DXVK v3.1.1** (`x32/d3d9.dll`) into `bin/win32/d3d9.dll`.
- Resolves `IDirect3D9::GetDeviceCaps(0, D3DDEVTYPE_HAL)` returning `D3DERR_NOTAVAILABLE` (`0x8876086A`) inside `nD3D9Server::UpdateFeatureSet()` (`0x004110A7`).

### Decompiled Architecture & Root Causes
- **GameSpy & NAT Negotiation (`nGameSpyServer::Trigger` `0x0042A120` / `0x0042A2CF`, `natnegotiation.cc` `0x00446780` / `0x00446850`):** `nGameSpyServer::InitQR2` (`0x00954290`) stalled on `qr2_init_socketA` (`0x004357C3`) DNS queries (`*.master.reagspy.com`) and failed to trigger `OnQR2InitResult(1, "")` (`0x00953470`). Bypassing availability, QR2 DNS, SAKE, AuthService, Massive AdClient, and `GetPublicIP`/`GetLocalIP` (`127.0.0.1`) unblocks server creation cleanly.
- **Loopback Client Authorization (`nNetNode::OnReceived` `0x005A8660`):** Packet `0x22` at `0x005A870B` now unconditionally calls `0x005A7260(connId, 1, 0, -1)` so the local client passes GameSpy CD-key validation (`Packet 0x23`) immediately.
- **Cold-Boot Auto-Host Flow (`nGuiMainMenuScreen::OnFrame` `0x005FFC10` & `nGuiServerConfigScreen::Show` `0x006A9760`):** Skipping splash timers (`0x005FFD03`, `0x005FFE6F`) and setting `m_bIsLoggedIn` (`[ebp+0x71d] = 1`) and `m_bOpenHostGameTab` (`[ebp+0x717] = 1`) at `0x005FFEDF` before jumping to the epilogue (`0x006013AE` via `e9 bc 14 00 00`) routes the next frame into `Hosttab` (`mm+0x694` -> `0x00737AB0(1)`) -> `nGuiServerConfigScreen::Show(1)`, whose tail (`0x006AB01B`) starts the server countdown (`[esi+0x8ec]=1, [esi+0x8f0]=2`).
- **SendCrcList NULL Crash (`0x008153B0` / `0x008156E2`):** `SendCrcList` calls `nGuiServer::GetNickname()` (`0x007C4920`) and runs `strlen` on the result without NULL checks; when no GameSpy profile is selected (`-1`), `nGuiComboBox::GetSelectedText` (`0x0079CE00`) returned `NULL`, throwing an access violation caught by `nGameServer::Run` SEH block 2 (`ERROR: nGameServer::Run(...): 2 : 1`). Returning static `"RisingEagle"` (`0x0096D67C`) from `0x007C4920` and empty string guards in `0x0079CE3B`/`0x0079CE43` completes handshake cleanly.

### Complete 25-Byte-Site Patch Table (`intel/patch_rising_eagle.py`)
| Group | VA | File Offset | Orig Hex | Patched Hex | Description |
| :--- | :--- | :--- | :--- | :--- | :--- |
| 0 | `0x0040B2E2` | `0x00B2E2` | `eb 0a b9 03 00 00 00 bf 01 00 00 00` | `eb 05 b9 03 00 00 00 bf 03 00 00 00` | `nFile::Open` `FILE_SHARE_READ\|WRITE` on logs |
| 1 | `0x00429BC6` | `0x029BC6` | `e8 35 f8 ff ff` | `90 90 90 90 90` | `nGameSpyServer::Open` skip availability check |
| 2a | `0x0042B5D0` | `0x02B5D0` | `55` | `c3` | `nAdServer::Trigger` immediate `ret` |
| 2b | `0x0042B6E0` | `0x02B6E0` | `83` | `c3` | `nAdServer::Open` immediate `ret` |
| 3 | `0x0042F9C0` | `0x02F9C0` | `8d` | `c3` | `SAKE` check immediate `ret` |
| 4 | `0x004357C3` | `0x0357C3` | `0f 84 9c 00 00 00` | `e9 9d 00 00 00 90` | `qr2_init_socketA` skip master server DNS lookup |
| 5 | `0x004380E0` | `0x0380E0` | `55 8b ec 83 e4` | `e9 7b 01 00 00` | `nGameSpyServer::GetPublicIP` -> `jmp GetLocalIP` |
| 6 | `0x00438286` | `0x038286` | `68 00 01 ...` (45B) | `ba 7f 00 00 01 89 97 28 61 00 00` + 34x`90` | `nGameSpyServer::GetLocalIP` return `127.0.0.1` |
| 7 | `0x00441C6A` | `0x041C6A` | `74 05 1b c0 83 d8 ff` | `33 c0 90 90 90 90 90` | `AuthService` check bypass |
| 8 | `0x005A870B` | `0x1A870B` | `83 f8 01 0f 86 c5 00 00 00` | `33 c0 e9 93 00 00 00 90 90` | `nNetNode::OnReceived` Packet `0x22` force auth |
| 9 | `0x005FA937` | `0x1FA937` | `8a 86 1d 07 00 00 33 db 3a c3 0f 84 80 0c 00 00` | `c6 86 1d 07 00 00 01 33 db c6 86 17 07 00 00 01` | `nGuiMainMenuScreen::OnShow` logged-in + host tab |
| 10a | `0x006005DF` | `0x2005DF` | `75` | `eb` | `Join a Game` login bypass |
| 10b | `0x00600676` | `0x200676` | `0f 85 f0 00 00 00` | `e9 f1 00 00 00 90` | Tab 2 login bypass |
| 10c | `0x006008DE` | `0x2008DE` | `75` | `eb` | `Host a Game` login bypass |
| 11 | `0x006AB01B` | `0x2AB01B` | `3b c5 75 1c ...` (32B) | `c6 86 ec 08 00 00 01 c7 86 f0 08 00 00 02 00 00 00` + 15x`90` | `nGuiServerConfigScreen::Show(1)` auto-launch server |
| 12a | `0x008B17D8` | `0x4B17D8` | `ff 25 10 d4 96 00` | `33 c0 c2 04 00 90` | `WS2_32!gethostbyname` thunk fast-fail |
| 12b | `0x008B84EB` | `0x4B84EB` | `ff 15 10 d4 96 00` | `5a 33 c0 90 90 90` | Massive AdClient `gethostbyname` fast-fail |
| 12c | `0x008B8530` | `0x4B8530` | `ff 15 f8 d3 96 00` | `83 c4 0c 83 c8 ff` | Massive AdClient `connect` fast-fail |
| 13 | `0x00954290` | `0x554290` | `76 0e` | `90 90` | `nGameSpyServer::InitQR2` always succeed |
| 14a | `0x005FFD03` | `0x1FFD03` | `0f 85 16 01 00 00` | `90 90 90 90 90 90` | `OnFrame` skip intro splash timer 1 |
| 14b | `0x005FFE6F` | `0x1FFE6F` | `0f 85 39 15 00 00` | `90 90 90 90 90 90` | `OnFrame` skip intro splash timer 2 |
| 14c | `0x005FFEDF` | `0x1FFEDF` | `a1 a0 24 a2 00 80 b8 3d 6e 00 00 01 75 08 8b 80 b0 62 00` | `c6 85 1d 07 00 00 01 c6 85 17 07 00 00 01 e9 bc 14 00 00` | `OnFrame` set login/host flags & jmp `0x006013AE` |
| 15a | `0x007C4920` | `0x3C4920` | `8b 89 60 10 00 00` | `b8 7c d6 96 00 c3` | `nGuiServer::GetNickname` return `"RisingEagle"` |
| 15b | `0x0079CE3B` | `0x39CE3B` | `7c 2f` | `7c 28` | `nGuiComboBox::GetSelectedText` `<0` -> `""` |
| 15c | `0x0079CE43` | `0x39CE43` | `7d 27` | `7d 20` | `nGuiComboBox::GetSelectedText` `>=size` -> `""` |

### Cold-Boot Live Verification (2026-11-27)
Launching `RisingEagle.exe -noautoupdate -w 1280 -h 720` directly completed offline initialization (`PID=21328`, `985,200 K` RAM, `FrameCounter = 13778`, `nNetServer->udpserver = 0x1DCDC6F0`, `nNetServer->udpclient = 0x47AB2940`) with log sequence:
- `nD3D9Server: CreateDevice() passed`
- `Thread Started (nGameServer::LoadLevel).` -> `TerrainNode::Init() started` -> `TerrainNode::Init() finished` -> `Thread Ended.`
- `Accepted connection from 127.0.0.1:28024` -> `Connection established.` -> `Load request sent to server.` -> `SendCrcList -> sending crc data.` -> `RisingEagle connected to server (save index:0).` -> `RisingEagle loaded level.`


---

## 7. Menu-First Boot, Direct-IP Multiplayer & WinForms Launcher (2026-11-27)
Building on the offline bypasses in Section 6, `RisingEagle.exe` was updated to boot cleanly into the Main Menu (preserving `Options` access for resolution/graphics/controls before hosting or joining) and support GameSpy-free friends multiplayer over UDP `29023` via CLI flags and a lightweight launcher.

### Key Findings & Code Caves (`intel/patch_rising_eagle.py`)
- **Removed Auto-Host:** Dropped forced `Launch Server` patch (`0x006AB01B`) and restricted `0x005FA937` to `m_bIsLoggedIn = 1` only so `Host a Game` does not auto-launch.
- **Port-Broker Handshake (`0x005A8160` & `0x005A52BB`):** `usvr` listens on UDP **`29023`** (`0x715F`) and requires connecting clients to initiate with `OpenUdpClient(-1)` (`28023`, `0x6D77`), reply with `0x0B <assignedPort>` (`28024`, `28025`, ...), and reconnect via `OpenUdpClient(assignedPort)`. Original `0x005A52BB` (`usvr == 0`) routed remote clients through `nGameSpyServer::0x437E40` (broken/empty GameSpy browser index).
- **Stub A (`0x0096C5C1`, hooked `0x007C4920`):** Reads `-nick <name>` into `.data` `BUF_NICK` (`0x00A9CF80`), falling back to `"RisingEagle"` (`0x0096D67C`).
- **Stub B (`0x0096C680`, hooked `0x005FFEDF`):** Sets `m_bIsLoggedIn = 1`, parses `-connect <ip[:port]>` into `BUF_HOST` (`0x00A9CFA0`) and `BUF_PORT` (`0x00A9CFE0`, default `29023`), opens `OpenUdpClient(-1)` (`0x005A5000`), and calls `nNetServer::Connect(port, host)` (`0x005A4180`).
- **Stub C (`0x0096C7B0`, hooked `0x005A52BB`):** When `BUF_HOST` is non-empty on a remote client (`usvr == 0`), completes Phase 2 directly via `OpenUdpClient(assignedPort)` + `nNetServer::Connect([BUF_PORT], BUF_HOST)`.

### User-Facing Launcher (`RisingEagleLauncher.exe`)
- Source: `intel/Launcher.cs` -> compiled via `E:\Scripts\build_exe.py compile` (`12,800 bytes`), invoked by `play.bat`.
- Displays active non-loopback IPv4 addresses (`<IP>:29023`) with a Copy button, Nickname input, `Launch Game (Main Menu)`, and `Connect Now` (`-noautoupdate -nick <name> -connect <ip:29023>` with `RunAsInvoker`).

### End-to-End Live Verification (2026-11-27)
- **Menu-First Boot (`HostTester`, `-w 1280 -h 720`):** `PID=30996` stayed in Main Menu (`Frame=32769`, `loggedIn=1`, `openHost=0`, `usvr=0x00000000`).
- **Host + Direct-IP Client (`FriendPlayer`, `-connect 127.0.0.1:29023 -w 800 -h 600`):** Host bound `UDP 0.0.0.0:29023` (`ucli` on `28024`); Client `PID=30648` negotiated port `28025` via Stub C, reached `nl_state=0x5`, `Host usvr_conns=2`, and logged `Accepted connection from 127.0.0.1:28025` -> `FriendPlayer connected to server (save index:1).` -> `FriendPlayer loaded level.`.
