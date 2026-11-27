# Architecture & Class Separation (`Client` vs `Server` vs `Nebula 2`)

## 1. Binary Overview
*Rising Eagle: Futuristic Infantry Warfare* (2008, Invasion Interactive Ltd) is built on **The Nebula Device 2** (Radon Labs) compiled as 32-bit x86 `MSVC` binaries with `/GR-` (standard MSVC RTTI disabled for game classes). Instead of MSVC RTTI, the engine uses Nebula 2's built-in `nKernelServer` / `nClass` reflection system and embeds original `.cc`/`.h` paths directly in `.rdata`.

| Binary | Size (bytes) | Entry VA | Imported DLLs | Detected `vftables` | `n*` Classes |
| :--- | ---: | :--- | ---: | ---: | ---: |
| `RisingEagle.exe` | 6,455,296 | `0x008ECD78` | 13 | 638 | 173 |
| `DedicatedServer.exe` | 6,918,144 | `0x0096C7FA` | 21 | 759 | 170 |
| `AtlasCreationTool.exe` | 1,048,576 | `0x004D310E` | 9 | 27 | 0 |

## 2. Client vs Server Diff
- **Shared DLLs (13):** `ADVAPI32.dll`, `DINPUT8.dll`, `DSOUND.dll`, `FreeImage.dll`, `GDI32.dll`, `KERNEL32.dll`, `OpenAL32.dll`, `USER32.dll`, `WS2_32.dll`, `d3d9.dll`, `d3dx9_29.dll`, `ogg.dll`, `ole32.dll`.
- **Server-Only DLLs (8):** `COMCTL32.dll`, `OLEAUT32.dll`, `SHELL32.dll`, `SHLWAPI.dll`, `WINSPOOL.DRV`, `WSOCK32.dll`, `comdlg32.dll`, `oledlg.dll`.
- **Client-Only `n*` Classes (3):** `nAdServer`, `nD3D9RenderToTexture`, `nTclServer`.
- **Shared Core & Game `n*` Classes (170):** Includes both the Nebula 2 core (`nGfxServer2`, `nD3D9Server`, `nAudioServer3`, `nSceneServer`, `nFileServer2`, `nOctree`, `nInputServer`, `nNetServer2`) and Invasion Interactive's custom subsystems (`nGameServer`, `nGameSpyServer`, `nSecurityServer`, `nArmServer`, `nAdEntityNode`, `nDevelopersServer`, `nPlayer`, `nMission`, `nMissionEntityNode`, `nVirtualEntityNode`, and all `nGui*` screens).

## 3. Runtime `/sys/servers/*` Object Tree
Nebula 2 mounts its subsystems under `/sys/servers/`. Key custom mounts in `RisingEagle.exe` include:
- `/sys/servers/gameserver` (`nGameServer`)
- `/sys/servers/gamespyserver` (`nGameSpyServer`, `0x004241DA`)
- `/sys/servers/securityserver` (`nSecurityServer`, `0x00424193`)
- `/sys/servers/armserver` (`nArmServer`, `0x0042414C`)
- `/sys/servers/adserver` (`nAdServer`, `0x00424266`)
- `/sys/servers/netserver2` (`nNetServer2`)
- `/sys/servers/physiq` (`nPhysiqueServer`)
- `/sys/servers/lightmapserver` (`nLightMapServer`)

## 4. Embedded Original Source Tree
Full `.text` XREF addresses for all embedded source paths are recorded in `intel_report/RISING_EAGLE_INTEL_REPORT.md` (Section 7). Key Invasion Interactive gameplay & SDK modules:
- **Gameplay (`src/crowd/`):** `airburst_main.cc` (`0x00477554`), `armory_main.cc` (`0x004B96C8`), `battlehacker_main.cc` (`0x0046A6F7`), `grenade_main.cc` (`0x00477064`), `adentitynode_main.cc` (`0x004B1E0F`), `ndynamicnode_main.cc` (`0x004AF932`), `nstaticnode_main.cc` (`0x004AEC65`), `nvirtualentitynode_main.cc` (`0x004B41DE`).
- **Networking / GameSpy (`src/sdkmodule/`):** `ngamespyserver.cc` (`0x00429DA6`), `natnegotiation.cc` (`0x00446850`), `sake.cc` (`0x00432917`), `serverbrowsing.cc` (`0x004379D9`), `competition.cc` (`0x00442562`), `nadserver.cc` (`0x0042AEBC`), `gcdkey.cc`, `queryandreporting.cc`.
- **Open-Source Engine Reference:** Compare against `https://github.com/n-engine/nebuladevice` (Nebula 2) to separate stock engine code from custom game logic.
