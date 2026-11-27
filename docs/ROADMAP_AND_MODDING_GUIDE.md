# Modding Capabilities & Community Roadmap

## 1. Realistic Boundaries (Without Full C++ Source Code)
Because `RisingEagle.exe` was compiled with `/GR-` and has no `.pdb` debug symbols, reconstructing a 100% recompilable C++ codebase is a multi-week/month effort. However, **deep runtime manipulation and full multiplayer revival are completely achievable** using the mapped addresses and open-source Nebula 2 reference.

### What CAN Be Done Today:
- **Network & Auth Revival:** Redirect `reagspy.com` endpoints to `rising-eagle-soap` + `PRMasterServer` (included) or bypass them cleanly via memory patches at the mapped `.text` VAs.
- **Runtime C++ Hooking (`d3d9.dll` Proxy + `MinHook`):** Place a custom 32-bit `d3d9.dll` wrapper in `bin/win32/` to intercept `nGameSpyServer::Trigger`, `battlehacker_main.cc`, `armory_main.cc`, or `IDirect3DDevice9::Present` (for custom `ImGui` menus, FOV/weapon tweaks, and bug fixes).
- **Script & Asset Modding:** Modify weapons, soldier loadouts, UI layouts, textures, and maps directly via Nebula 2 `.n2` / MicroTCL scripts (`nTclServer`) and extracted asset pipelines.

### What CANNOT Be Done Easily Without Full Source:
- Porting the engine natively to 64-bit, Linux, or macOS.
- Replacing the DirectX 9 renderer with Vulkan/DX12 or rewriting `ODE` physics from scratch.

## 2. Step-by-Step Roadmap for Contributors
1. **Legal / GitHub Hygiene (BYOA Rule):** If publishing to GitHub, **never commit** `RisingEagle.exe`, `DedicatedServer.exe`, `.wav`, or `.dds` game assets (DMCA risk). Publish only `docs/`, `intel_report/`, clean-room Python scripts, and your `d3d9.dll` proxy source code; require users to supply their own game installation.
2. **Stand Up Local Emulated Backend:** Run `PRMasterServer` + `rising-eagle-soap` locally (or in Docker) and point the client via `hosts` or `d3d9.dll` string/IAT hook.
3. **Build a `d3d9.dll` Proxy Skeleton:** Start with the 4 verified patch VAs in `docs/GAMESPY_AND_PATCHES.md`, then hook `0x0042A2CF` (`nGameSpyServer::Trigger`) and `0x00446850` (`natnegotiation.cc`) with `MinHook` to prevent map-load deadlocks.
4. **Optional Deep Decompilation:** Use `Ghidra` (`JDK 21+` required) with `n-engine/nebuladevice` as reference to label stock Nebula 2 functions first, leaving only `src/crowd/*` and `src/sdkmodule/*` for manual analysis.
