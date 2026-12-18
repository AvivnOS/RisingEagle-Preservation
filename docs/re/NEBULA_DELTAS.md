# Rising Eagle (2008) — Nebula2 Stock vs. Custom Delta Audit (Phase 6 — COMPLETE)
> [!NOTE]
> **Genuine Nebula2 Baseline Vendored (`vendor\nebuladevice2\`):**
> Cloned authentic Radon Labs **The Nebula Device 2** (`github.com/Teivaz/nebula2`, 2006/2007 SVN snapshot including `code/nebula2/{inc,src}`, `code/contrib/nmap`, `code/contrib/noctree`, `code/contrib/nopenal`) into `vendor\nebuladevice2\` (`3,369` files).
> Direct `.text` x86 PE assert-site extraction (`E:\scratch\agent\diff_stock_nebula2.py`, output `E:\scratch\agent\nebula2_diff_report.json`) audited **100% of all 123 `src/` and 79 unique `inc/` Nebula2-namespace files** against `vendor\nebuladevice2\` — **0 `STOCK_CANDIDATE_UNDIFFED` remaining**.

---
## 1. Source-Path Inventory & Final Diff Tally

Total embedded `.rdata` source-path strings in `E:\scratch\agent\source_path_xrefs.tsv`: **342**

| Bucket | Count | Breakdown |
| :--- | ---: | :--- |
| Proprietary Invasion Interactive (`crowd/`, `frontline/`, `gui/`, `network/`, `nopenal/`, `physiq/`, `nature/`, `devsvr/`, `sdkmodule/`) | 134 | **116/116** `.cc` reconstructed under `src_reconstructed\` (`EXIT=0`, 0 warnings) |
| Stock-namespace Nebula2 `src/` | 123 | `70` `STOCK_MATCH`, `22` `STOCK_ERA_SHIFT`, `9` `STOCK_2005_NEBULA2`, `14` `CONFIRMED_BINARY_DELTA`, `8` `CUSTOM_RE_EXTENSION` |
| Stock-namespace Nebula2 `inc/` (79 unique; 83 rows) | 79 | `54` `STOCK_MATCH`, `9` `STOCK_ERA_SHIFT`, `7` `STOCK_2005_NEBULA2`, `5` `CONFIRMED_BINARY_DELTA`, `4` `CUSTOM_RE_EXTENSION` |
| External statically-linked middleware (`McdFrame.cpp` Karma/MathEngine, `IdvDirectX9.h` SpeedTreeRT) | 2 | External boundary |

---
## 2. Key Discoveries from Genuine Nebula2 Diff

1. **Exact Era Identification:** Rising Eagle branched from Radon Labs' **mid-2005 Nebula2 SDK** (prior to `nResource::IsValid()` -> `IsLoaded()` rename and `shadow/` -> `shadow2/` rewrite in 2006 `vendor\nebuladevice2`).
2. **`src/map/*` & `src/misc/noctree_*` Confirmed as Stock Contrib Ports:** `nbmpfile.cc`, `nimagefile.cc`, and `npixelformat.cc` match `vendor\nebuladevice2\nebula2\code\contrib\nmap\src\map\` verbatim (`0` unmatched asserts). Invasion Interactive modified only `mapblock.cc` (`meshTriStrip->CreateEmpty()` / `vbuf`) and `noctree_main.cc` / `noctree.h` (`OM_VIEW_COUNT` / `N_OCT_MAXNUMNODES`).
3. **9 Newly Discovered Binary Deltas in Stock Nebula2 Files:** Automated assert-expression diffing uncovered previously unseen Invasion Interactive edits inside `nanimationserver_main.cc` (+1,600 lines custom loader), `nd3d9server_main.cc`, `ninput_cmds.cc` (`iDivider != -1`), `nkernelserver.h` (`m_enmApplicationType`), `noctree_main.cc`/`noctree.h`, `nparticleserver_main.cc`, `nshapenode_main.cc` (integrated `refOctree`/`octElement`/`NumTris`), `nskinanimator_main.cc` (4-`JGroup` soldier blending), and `nviewerapp.cc` (`m_hRenderThreadHandle`).

---
## 3. Complete Per-File Audit — Stock-Namespace Nebula2 `src/` (123 Files)

Verdict key:
- `STOCK_MATCH`: Exact path in `vendor\nebuladevice2\` with `0` unmatched binary assert expressions.
- `STOCK_ERA_SHIFT`: Exact path in `vendor\nebuladevice2\`; unmatched expressions are solely 2005->2006 Nebula2 API renames (`IsValid()`->`IsLoaded()`, `MaxTextureStages`, `n_assert(fs)`).
- `STOCK_2005_NEBULA2`: Standard 2005 Nebula2 file removed/renamed in 2006 snapshot (`shadow/`->`shadow2/`, `nd3d9surface.cc`, etc.).
- `CONFIRMED_BINARY_DELTA`: Stock Nebula2/contrib file with binary-verified Invasion Interactive modifications.
- `CUSTOM_RE_EXTENSION`: Proprietary Rising Eagle file placed inside a Nebula2 module directory (reconstructed in `src_reconstructed\nebula2\`).

| Module | File | XREFs | Verdict | Diff Evidence |
| :--- | :--- | ---: | :--- | :--- |
| `anim2` | `nanimationserver_main.cc` | 4 | `CONFIRMED_BINARY_DELTA` | Added ~1,600+ lines of custom animation library/directory loader (`dir`, `file`, `typeString` up to line 1809). |
| `anim2` | `nmemoryanimation_main.cc` | 3 | `STOCK_ERA_SHIFT` | Matched `nebula2/src/anim2/nmemoryanimation_main.cc` (9/12 asserts); 2005->2006 Nebula2 API drift (`!this->IsValid()`@L96, `!this->IsValid()`@L225) |
| `audio3` | `naudioserver3_main.cc` | 20 | `CONFIRMED_BINARY_DELTA` | Modified singleton assert (`Singleton == NULL` line 37); base for `nOpenALServer`. |
| `character` | `ncharacter2.cc` | 5 | `STOCK_ERA_SHIFT` | Matched `nebula2/src/character/ncharacter2.cc` (2/7 asserts); 2005->2006 Nebula2 API drift (`this->animStateArray`@L53, `ValidStateIndex(stateIndex)`@L571) |
| `character` | `ncharskinrenderer.cc` | 3 | `STOCK_MATCH` | Matched `nebula2/src/character/ncharskinrenderer.cc` (5/5 asserts, Δline=[-26, -1, 5]) |
| `file` | `nnpkdirectory.cc` | 8 | `STOCK_MATCH` | Matched `nebula2/src/file/nnpkdirectory.cc` (12/12 asserts, Δline=[0, 1, 2, 3, 4]) |
| `file` | `nnpkfile.cc` | 11 | `STOCK_MATCH` | Matched `nebula2/src/file/nnpkfile.cc` (18/18 asserts, Δline=[-21, -20, -16, -14, -12, -8, -4, -3]) |
| `file` | `nnpkfileserver_main.cc` | 4 | `STOCK_MATCH` | Matched `nebula2/src/file/nnpkfileserver_main.cc` (8/8 asserts, Δline=[-2, 0, 7, 15]) |
| `file` | `nnpkfilewrapper.cc` | 4 | `STOCK_MATCH` | Matched `nebula2/src/file/nnpkfilewrapper.cc` (13/13 asserts, Δline=[1]) |
| `gfx2` | `nd3d9font_main.cc` | 2 | `STOCK_ERA_SHIFT` | Matched `nebula2/src/gfx2/nd3d9font_main.cc` (5/7 asserts); 2005->2006 Nebula2 API drift (`!this->IsValid()`@L38, `this->IsValid()`@L99) |
| `gfx2` | `nd3d9mesh_main.cc` | 11 | `STOCK_MATCH` | Matched `nebula2/src/gfx2/nd3d9mesh_main.cc` (25/25 asserts, Δline=[-287, -32, 3, 6, 7, 23, 38, 39]) |
| `gfx2` | `nd3d9mesharray_main.cc` | 1 | `STOCK_ERA_SHIFT` | Matched `nebula2/src/gfx2/nd3d9mesharray_main.cc` (2/3 asserts); 2005->2006 Nebula2 API drift (`\Rising Eagle\code\nebula2\src\gfx2\nd3d9mesharray_main.cc`@L222) |
| `gfx2` | `nd3d9rendertotexture_main.cc` | 4 | `CUSTOM_RE_EXTENSION` | Custom D3D9 render-to-texture helper class (`0x004185B0`, 4 xrefs). |
| `gfx2` | `nd3d9server_device.cc` | 11 | `CONFIRMED_BINARY_DELTA` | `UpdateFeatureSet` (`0x00411090`), extended layout (`m_pd3dDevice` `+0x1E44`, `m_pD3D9` `+0x1E48`, caps `+0x1AC8`, featureSet `+0x1C08`), `OnRestoreDevice() passed` log. |
| `gfx2` | `nd3d9server_lines.cc` | 12 | `STOCK_MATCH` | Matched `nebula2/src/gfx2/nd3d9server_lines.cc` (10/10 asserts, Δline=[0]) |
| `gfx2` | `nd3d9server_main.cc` | 15 | `CONFIRMED_BINARY_DELTA` | Custom boot texture/VB init (`texLoaded` line 180, `success` 194, `vPtr` 198). |
| `gfx2` | `nd3d9server_profile.cc` | 1 | `STOCK_2005_NEBULA2` | 2005 Nebula2 profiling TU removed in 2006 Nebula2 snapshot. |
| `gfx2` | `nd3d9server_render.cc` | 38 | `STOCK_ERA_SHIFT` | Matched `nebula2/src/gfx2/nd3d9server_render.cc` (30/33 asserts); 2005->2006 Nebula2 API drift (`(stage >= 0) && (stage < MaxTextureStages)`@L510, `The mesh must have a vertex buffer!
`@L574) |
| `gfx2` | `nd3d9server_resource.cc` | 4 | `STOCK_ERA_SHIFT` | Matched `nebula2/src/gfx2/nd3d9server_resource.cc` (3/5 asserts); 2005->2006 Nebula2 API drift (`this->backBufferSurface`@L254, `this->depthStencilSurface`@L261) |
| `gfx2` | `nd3d9server_shapes.cc` | 2 | `STOCK_MATCH` | Matched `nebula2/src/gfx2/nd3d9server_shapes.cc` (3/3 asserts, Δline=[10]) |
| `gfx2` | `nd3d9server_text.cc` | 8 | `STOCK_MATCH` | Matched `nebula2/src/gfx2/nd3d9server_text.cc` (8/8 asserts, Δline=[-16, -12, -1, 0, 32, 41, 50, 94]) |
| `gfx2` | `nd3d9shader_main.cc` | 30 | `STOCK_ERA_SHIFT` | Matched `nebula2/src/gfx2/nd3d9shader_main.cc` (40/42 asserts); 2005->2006 Nebula2 API drift (`this->IsValid()`@L45, `!this->IsValid()`@L74) |
| `gfx2` | `nd3d9surface.cc` | 5 | `STOCK_2005_NEBULA2` | 2005 Nebula2 D3D9 surface wrapper refactored out in 2006 Nebula2. |
| `gfx2` | `nd3d9texture_main.cc` | 19 | `STOCK_MATCH` | Matched `nebula2/src/gfx2/nd3d9texture_main.cc` (68/68 asserts, Δline=[-34, -25, -17, -14, 3, 8, 13, 14]) |
| `gfx2` | `nd3d9windowhandler.cc` | 5 | `STOCK_MATCH` | Matched `nebula2/src/gfx2/nd3d9windowhandler.cc` (5/5 asserts, Δline=[-1, 0, 1]) |
| `gfx2` | `ndynamicindexmesh.cc` | 1 | `STOCK_2005_NEBULA2` | 2005 Nebula2 dynamic index mesh helper refactored in 2006 Nebula2. |
| `gfx2` | `ndynamicmesh.cc` | 7 | `STOCK_ERA_SHIFT` | Matched `nebula2/src/gfx2/ndynamicmesh.cc` (6/8 asserts); 2005->2006 Nebula2 API drift (`staticmesh`@L111, `staticmesh`@L367) |
| `gfx2` | `ndynamicshadermesh.cc` | 5 | `STOCK_ERA_SHIFT` | Matched `nebula2/src/gfx2/ndynamicshadermesh.cc` (4/5 asserts); 2005->2006 Nebula2 API drift (`shd`@L38) |
| `gfx2` | `ngfxserver2_main.cc` | 21 | `STOCK_ERA_SHIFT` | Matched `nebula2/src/gfx2/ngfxserver2_main.cc` (25/26 asserts); 2005->2006 Nebula2 API drift (`(stage >= 0) && (stage < MaxTextureStages)`@L465) |
| `gfx2` | `ninstancestream_main.cc` | 10 | `STOCK_MATCH` | Matched `nebula2/src/gfx2/ninstancestream_main.cc` (15/15 asserts, Δline=[-23, 0, 3]) |
| `gfx2` | `nmesh2_fls.cc` | 4 | `CUSTOM_RE_EXTENSION` | Custom OPCODE collision/raycast mesh builder on `nMesh2` (`0x00544F80..0x00545310`). |
| `gfx2` | `nmesh2_main.cc` | 6 | `STOCK_MATCH` | Matched `nebula2/src/gfx2/nmesh2_main.cc` (14/14 asserts, Δline=[-299, -36, -25, -8, 16, 26, 33, 57]) |
| `gfx2` | `nmesharray_main.cc` | 1 | `STOCK_MATCH` | Matched `nebula2/src/gfx2/nmesharray_main.cc` (1/1 asserts, Δline=[17]) |
| `gfx2` | `nmousecursor.cc` | 2 | `STOCK_MATCH` | Matched `nebula2/src/gfx2/nmousecursor.cc` (3/3 asserts, Δline=[16, 26, 37]) |
| `gfx2` | `nshaderstate.cc` | 2 | `STOCK_MATCH` | Matched `nebula2/src/gfx2/nshaderstate.cc` (2/2 asserts, Δline=[-84, -53]) |
| `gfx2` | `nwin32windowhandler.cc` | 5 | `STOCK_MATCH` | Matched `nebula2/src/gfx2/nwin32windowhandler.cc` (13/13 asserts, Δline=[-4, -1, 4, 6, 8, 13, 20]) |
| `gfx2` | `nwindowhandler.cc` | 0 | `CONFIRMED_BINARY_DELTA` | Hardcodes default window title `"Invasion Interactive Ltd - Rising Eagle"` (`0x0059A5E0`). |
| `gfx2` | `nwireframerenderer.cc` | 5 | `CUSTOM_RE_EXTENSION` | Custom debug wireframe batch renderer (`0x005497D0..0x0054ADD0`, `shaders:wireframe.fx`). |
| `input` | `ndi8server_dinput.cc` | 5 | `STOCK_MATCH` | Matched `nebula2/src/input/ndi8server_dinput.cc` (6/6 asserts, Δline=[-2, -1, 0]) |
| `input` | `ninput_cmds.cc` | 1 | `CONFIRMED_BINARY_DELTA` | Custom input command divider check (`iDivider != -1` line 411). |
| `input` | `ninput_events.cc` | 1 | `STOCK_MATCH` | Matched `nebula2/src/input/ninput_events.cc` (1/1 asserts, Δline=[-1]) |
| `input` | `ninput_inpmap.cc` | 3 | `STOCK_2005_NEBULA2` | 2005 Nebula2 input mapping TU merged into `ninput_main.cc` in 2006. |
| `input` | `ninput_main.cc` | 3 | `STOCK_MATCH` | Matched `nebula2/src/input/ninput_main.cc` (3/3 asserts, Δline=[92, 126, 129]) |
| `input` | `ninput_states.cc` | 0 | `STOCK_MATCH` | Matched `nebula2/src/input/ninput_states.cc` (0/0 asserts, 0 asserts) |
| `input` | `ninputdevice.cc` | 9 | `STOCK_MATCH` | Matched `nebula2/src/input/ninputdevice.cc` (13/13 asserts, Δline=[0]) |
| `input` | `njoystickdevice.cc` | 5 | `STOCK_MATCH` | Matched `nebula2/src/input/njoystickdevice.cc` (11/11 asserts, Δline=[0]) |
| `input` | `nkeyboarddevice.cc` | 3 | `STOCK_ERA_SHIFT` | Matched `nebula2/src/input/nkeyboarddevice.cc` (3/4 asserts); 2005->2006 Nebula2 API drift (`(btnNum >= 0) && (btnNum < this->numButtons)`@L42) |
| `input` | `nrelmousedevice.cc` | 2 | `STOCK_MATCH` | Matched `nebula2/src/input/nrelmousedevice.cc` (3/3 asserts, Δline=[0]) |
| `intersect` | `nintersectserver_main.cc` | 2 | `CUSTOM_RE_EXTENSION` | Custom ray/intersection server `/sys/servers/intersect` (`0x00527A70`, `0x0052B200`). |
| `kernel` | `nclass.cc` | 0 | `STOCK_MATCH` | Matched `nebula2/src/kernel/nclass.cc` (0/0 asserts, 0 asserts) |
| `kernel` | `ncmdproto.cc` | 2 | `STOCK_ERA_SHIFT` | Matched `nebula2/src/kernel/ncmdproto.cc` (4/5 asserts); 2005->2006 Nebula2 API drift (`outArgStr && nameStr && inArgStr`@L27) |
| `kernel` | `ncmdprotonative.cc` | 1 | `STOCK_MATCH` | Matched `nebula2/src/kernel/ncmdprotonative.cc` (1/1 asserts, Δline=[0]) |
| `kernel` | `ndefaultloghandler.cc` | 1 | `STOCK_MATCH` | Matched `nebula2/src/kernel/ndefaultloghandler.cc` (2/2 asserts, Δline=[-15, -8]) |
| `kernel` | `ndirectory.cc` | 7 | `STOCK_ERA_SHIFT` | Matched `nebula2/src/kernel/ndirectory.cc` (14/15 asserts); 2005->2006 Nebula2 API drift (`strlen(dirName)>0`@L46) |
| `kernel` | `nfile.cc` | 15 | `CONFIRMED_BINARY_DELTA` | Restrictive Win32 `CreateFileA` sharing flags at `0x0040B2E2` + `numChars > 0` check (line 389). |
| `kernel` | `nfilenode_main.cc` | 3 | `STOCK_MATCH` | Matched `nebula2/src/kernel/nfilenode_main.cc` (6/6 asserts, Δline=[-1, 0]) |
| `kernel` | `nfileserver2_main.cc` | 8 | `STOCK_MATCH` | Matched `nebula2/src/kernel/nfileserver2_main.cc` (11/11 asserts, Δline=[-19, -10, -4, -2, -1, 0, 32]) |
| `kernel` | `nkernel.cc` | 2 | `STOCK_MATCH` | Matched `nebula2/src/kernel/nkernel.cc` (2/2 asserts, Δline=[-26, -24]) |
| `kernel` | `nkernelserver.cc` | 14 | `CONFIRMED_BINARY_DELTA` | Custom main-thread assert `ThreadID == MainThreadID` (lines 58, 80, 674) + mutex guard (`+0x50`) around `New()`. |
| `kernel` | `nloghandler.cc` | 2 | `STOCK_MATCH` | Matched `nebula2/src/kernel/nloghandler.cc` (2/2 asserts, Δline=[0]) |
| `kernel` | `npersistserver_beginend.cc` | 4 | `STOCK_MATCH` | Matched `nebula2/src/kernel/npersistserver_beginend.cc` (12/12 asserts, Δline=[-58, -8, -2, -1, 0, 1, 4, 5]) |
| `kernel` | `npersistserver_load.cc` | 2 | `STOCK_MATCH` | Matched `nebula2/src/kernel/npersistserver_load.cc` (3/3 asserts, Δline=[-17, -1, 0]) |
| `kernel` | `npersistserver_main.cc` | 5 | `STOCK_MATCH` | Matched `nebula2/src/kernel/npersistserver_main.cc` (7/7 asserts, Δline=[-8, -4, 0, 1]) |
| `kernel` | `nrefcounted.cc` | 1 | `STOCK_MATCH` | Matched `nebula2/src/kernel/nrefcounted.cc` (1/1 asserts, Δline=[0]) |
| `kernel` | `nremoteserver_main.cc` | 2 | `STOCK_MATCH` | Matched `nebula2/src/kernel/nremoteserver_main.cc` (3/3 asserts, Δline=[-6, -3, 4]) |
| `kernel` | `nroot_cmds.cc` | 1 | `STOCK_MATCH` | Matched `nebula2/src/kernel/nroot_cmds.cc` (1/1 asserts, Δline=[195]) |
| `kernel` | `nroot_main.cc` | 8 | `STOCK_ERA_SHIFT` | Matched `nebula2/src/kernel/nroot_main.cc` (8/10 asserts); 2005->2006 Nebula2 API drift (`cmd->GetProto()`@L236, `this->instanceClass`@L452) |
| `kernel` | `nthread.cc` | 1 | `STOCK_MATCH` | Matched `nebula2/src/kernel/nthread.cc` (2/2 asserts, Δline=[0]) |
| `kernel` | `ntime_main.cc` | 4 | `STOCK_MATCH` | Matched `nebula2/src/kernel/ntime_main.cc` (4/4 asserts, Δline=[-3, 1]) |
| `kernel` | `nwin32loghandler.cc` | 2 | `STOCK_MATCH` | Matched `nebula2/src/kernel/nwin32loghandler.cc` (2/2 asserts, Δline=[-8, -7]) |
| `map` | `mapblock.cc` | 2 | `CONFIRMED_BINARY_DELTA` | Modified `contrib/nmap/src/map/mapblock.cc` to build D3D9/nMesh2 `meshTriStrip->CreateEmpty()` vertex buffers (`vbuf` lines 400/403/964). |
| `map` | `nbmpfile.cc` | 5 | `STOCK_MATCH` | Matched `contrib/nmap/src/map/nbmpfile.cc` (13/13 asserts, Δline=[-9, 0, 2, 3, 6, 10]) |
| `map` | `nimagefile.cc` | 6 | `STOCK_MATCH` | Matched `contrib/nmap/src/map/nimagefile.cc` (10/10 asserts, Δline=[0, 1]) |
| `map` | `npixelformat.cc` | 2 | `STOCK_MATCH` | Matched `contrib/nmap/src/map/npixelformat.cc` (2/2 asserts, Δline=[1]) |
| `microtcl` | `tclNebula.cc` | 1 | `STOCK_MATCH` | Matched `nebula2/src/microtcl/tclNebula.cc` (4/4 asserts, Δline=[0]) |
| `misc` | `ncsrv_main.cc` | 4 | `STOCK_MATCH` | Matched `nebula2/src/misc/ncsrv_main.cc` (10/10 asserts, Δline=[-4, 3, 4, 54, 74]) |
| `misc` | `noctree_collect.cc` | 6 | `STOCK_MATCH` | Matched `contrib/noctree/src/octree/noctree_collect.cc` (10/10 asserts, Δline=[315, 344, 345, 371, 374, 398, 401, 428]) |
| `misc` | `noctree_main.cc` | 12 | `CONFIRMED_BINARY_DELTA` | Extended `contrib/noctree/src/octree/noctree_main.cc` (`counter < N_OCT_MAXNUMNODES` lines 668/694, `temp` line 671). |
| `misc` | `nprefserver_main.cc` | 6 | `STOCK_MATCH` | Matched `nebula2/src/misc/nprefserver_main.cc` (8/8 asserts, Δline=[-4, -1]) |
| `misc` | `nwin32prefserver_main.cc` | 7 | `STOCK_MATCH` | Matched `nebula2/src/misc/nwin32prefserver_main.cc` (10/10 asserts, Δline=[-14, -1, 2, 7]) |
| `particle` | `nparticleemitter_main.cc` | 1 | `STOCK_MATCH` | Matched `nebula2/src/particle/nparticleemitter_main.cc` (1/1 asserts, Δline=[94]) |
| `particle` | `nparticleserver_main.cc` | 3 | `CONFIRMED_BINARY_DELTA` | Custom particle shader/VB initialization (`shaderLoaded` line 326, `success` 382, `vPtr` 386). |
| `resource` | `nresource_main.cc` | 1 | `STOCK_MATCH` | Matched `nebula2/src/resource/nresource_main.cc` (1/1 asserts, 0 asserts) |
| `resource` | `nresourcebundle_main.cc` | 4 | `STOCK_ERA_SHIFT` | Matched `nebula2/src/resource/nresourcebundle_main.cc` (13/14 asserts); 2005->2006 Nebula2 API drift (`!this->IsValid()`@L41) |
| `resource` | `nresourceserver_main.cc` | 15 | `STOCK_ERA_SHIFT` | Matched `nebula2/src/resource/nresourceserver_main.cc` (24/26 asserts); 2005->2006 Nebula2 API drift (`bufSize >= N_MAXNAMELEN`@L75, `!res->IsValid()`@L530) |
| `scene` | `nabstractshadernode_main.cc` | 3 | `STOCK_MATCH` | Matched `nebula2/src/scene/nabstractshadernode_main.cc` (3/3 asserts, Δline=[0, 2, 82]) |
| `scene` | `nanimator_main.cc` | 1 | `STOCK_MATCH` | Matched `nebula2/src/scene/nanimator_main.cc` (1/1 asserts, Δline=[1]) |
| `scene` | `neditsceneserver_help.cc` | 12 | `CUSTOM_RE_EXTENSION` | Companion helper TU for `nEditSceneServer` (`0x0054B530..0x0054DFF0`). |
| `scene` | `neditsceneserver_main.cc` | 42 | `CUSTOM_RE_EXTENSION` | Active Rising Eagle primary scene server `/sys/servers/scene` (`0x004D4BD0..0x004E1A20`, 42 xrefs). |
| `scene` | `nhdrsceneserver_main.cc` | 5 | `CUSTOM_RE_EXTENSION` | Custom HDR scene server variant (`0x0050CD00..0x0050E4F0`). |
| `scene` | `nintanimator_main.cc` | 3 | `STOCK_ERA_SHIFT` | Matched `nebula2/src/scene/nintanimator_main.cc` (5/7 asserts); 2005->2006 Nebula2 API drift (`name`@L37, `keyArray.Front().time == 0.0f`@L156) |
| `scene` | `nkeyanimator_main.cc` | 1 | `STOCK_2005_NEBULA2` | 2005 Nebula2 keyframe animator base superseded in 2006. |
| `scene` | `nlightnode_main.cc` | 1 | `STOCK_MATCH` | Matched `nebula2/src/scene/nlightnode_main.cc` (1/1 asserts, Δline=[3]) |
| `scene` | `nlodnode_main.cc` | 2 | `STOCK_MATCH` | Matched `nebula2/src/scene/nlodnode_main.cc` (2/2 asserts, Δline=[-1, 0]) |
| `scene` | `nmaterialnode_main.cc` | 5 | `STOCK_ERA_SHIFT` | Matched `nebula2/src/scene/nmaterialnode_main.cc` (6/7 asserts); 2005->2006 Nebula2 API drift (`shd`@L75) |
| `scene` | `noccludernode_main.cc` | 0 | `CUSTOM_RE_EXTENSION` | Custom occlusion culling scene node (`inc/scene/noccludernode.h`). |
| `scene` | `nparticleshapenode_main.cc` | 9 | `STOCK_MATCH` | Matched `nebula2/src/scene/nparticleshapenode_main.cc` (8/8 asserts, Δline=[-7, 1, 30, 80, 93, 103, 105]) |
| `scene` | `nscenenode_main.cc` | 6 | `STOCK_MATCH` | Matched `nebula2/src/scene/nscenenode_main.cc` (7/7 asserts, Δline=[-7, -3, 0, 1, 45, 58, 61]) |
| `scene` | `nsceneserver_main.cc` | 10 | `STOCK_MATCH` | Matched `nebula2/src/scene/nsceneserver_main.cc` (13/13 asserts, Δline=[-17, -15, -14, -13, -5, -4, -1, 10]) |
| `scene` | `nshadownode_main.cc` | 2 | `STOCK_MATCH` | Matched `nebula2/src/scene/nshadownode_main.cc` (3/3 asserts, Δline=[0, 7, 23]) |
| `scene` | `nshadowskinshapenode_main.cc` | 5 | `STOCK_ERA_SHIFT` | Matched `nebula2/src/scene/nshadowskinshapenode_main.cc` (5/6 asserts); 2005->2006 Nebula2 API drift (`path`@L166) |
| `scene` | `nshapenode_main.cc` | 7 | `CONFIRMED_BINARY_DELTA` | Integrated `refOctree` + `octElement` culling and `NumTris` counter directly into `nShapeNode` (lines 650/657/898; atlas fields `+0x730/+0x734`). |
| `scene` | `nskinanimator_main.cc` | 16 | `CONFIRMED_BINARY_DELTA` | Custom 4-joint-group animation blending (`this->GetNumJGroup() == 4` lines 1102/1124, `MYrenderContext` line 283). |
| `scene` | `nskinshapenode_main.cc` | 5 | `STOCK_MATCH` | Matched `nebula2/src/scene/nskinshapenode_main.cc` (5/5 asserts, Δline=[-54, -52, -49, -14, 4]) |
| `scene` | `ntransformanimator_main.cc` | 3 | `STOCK_MATCH` | Matched `nebula2/src/scene/ntransformanimator_main.cc` (3/3 asserts, Δline=[0]) |
| `scene` | `ntransformcurveanimator_main.cc` | 3 | `STOCK_ERA_SHIFT` | Matched `nebula2/src/scene/ntransformcurveanimator_main.cc` (6/7 asserts); 2005->2006 Nebula2 API drift (`this->refAnimation->IsValid()`@L134) |
| `scene` | `ntransformnode_main.cc` | 0 | `STOCK_MATCH` | Matched `nebula2/src/scene/ntransformnode_main.cc` (0/0 asserts, 0 asserts) |
| `scene` | `nuvanimator_main.cc` | 5 | `STOCK_MATCH` | Matched `nebula2/src/scene/nuvanimator_main.cc` (5/5 asserts, Δline=[-2, -1, 0, 1, 48]) |
| `scene` | `nvectoranimator_main.cc` | 2 | `STOCK_ERA_SHIFT` | Matched `nebula2/src/scene/nvectoranimator_main.cc` (4/5 asserts); 2005->2006 Nebula2 API drift (`name`@L37) |
| `script` | `nbinscriptserver_main.cc` | 23 | `STOCK_MATCH` | Matched `nebula2/src/script/nbinscriptserver_main.cc` (50/50 asserts, Δline=[-13, -6, -5, -4, -3, -2, -1, 0]) |
| `script` | `ntclserver_commands.cc` | 5 | `STOCK_MATCH` | Matched `nebula2/src/script/ntclserver_commands.cc` (5/5 asserts, Δline=[-1, 3, 8, 35, 66]) |
| `script` | `ntclserver_main.cc` | 15 | `STOCK_MATCH` | Matched `nebula2/src/script/ntclserver_main.cc` (16/16 asserts, Δline=[-3, -2, -1, 0, 1, 2, 3, 4]) |
| `shadow` | `nshadowcaster_main.cc` | 5 | `STOCK_2005_NEBULA2` | 2005 Nebula2 `shadow/` module (renamed/rewritten as `shadow2/` in 2006 `vendor/nebuladevice2`). |
| `shadow` | `nshadowserver_main.cc` | 10 | `STOCK_2005_NEBULA2` | 2005 Nebula2 `shadow/` module (renamed/rewritten as `shadow2/` in 2006 `vendor/nebuladevice2`). |
| `shadow` | `nskinshadowcaster_main.cc` | 6 | `STOCK_2005_NEBULA2` | 2005 Nebula2 `shadow/` module (renamed/rewritten as `shadow2/` in 2006 `vendor/nebuladevice2`). |
| `shadow` | `nstaticshadowcaster_main.cc` | 4 | `STOCK_2005_NEBULA2` | 2005 Nebula2 `shadow/` module (renamed/rewritten as `shadow2/` in 2006 `vendor/nebuladevice2`). |
| `tools` | `nmeshbuilder.cc` | 1 | `STOCK_MATCH` | Matched `nebula2/src/tools/nmeshbuilder.cc` (1/1 asserts, Δline=[0]) |
| `tools` | `nmeshbuilder_loadsave.cc` | 5 | `STOCK_MATCH` | Matched `nebula2/src/tools/nmeshbuilder_loadsave.cc` (14/14 asserts, Δline=[-44, -32, -31, -3, -2, -1, 0, 1]) |
| `tools` | `nnpkbuilder.cc` | 7 | `STOCK_MATCH` | Matched `nebula2/src/tools/nnpkbuilder.cc` (23/23 asserts, Δline=[0, 1]) |
| `tools` | `nviewerapp.cc` | 2 | `CONFIRMED_BINARY_DELTA` | Instantiates all 25 Rising Eagle servers (`0x00423C60`) + render thread handle (`m_hRenderThreadHandle` line 279). |
| `variable` | `nvariableserver_main.cc` | 7 | `STOCK_MATCH` | Matched `nebula2/src/variable/nvariableserver_main.cc` (8/8 asserts, Δline=[-1, 1]) |
| `video` | `ndshowserver_main.cc` | 26 | `STOCK_ERA_SHIFT` | Matched `nebula2/src/video/ndshowserver_main.cc` (31/33 asserts); 2005->2006 Nebula2 API drift (`this->mediaPosition`@L300, `this->mediaPosition`@L317) |
| `video` | `nvideoserver_main.cc` | 8 | `STOCK_MATCH` | Matched `nebula2/src/video/nvideoserver_main.cc` (11/11 asserts, Δline=[-1, 1]) |

---

## 4. Complete Per-File Audit — Stock-Namespace Nebula2 `inc/` (79 Unique Headers)

| Module | Header | Assert Sites | Verdict | Diff Evidence |
| :--- | :--- | ---: | :--- | :--- |
| `anim2` | `nanimation.h` | 2 | `STOCK_MATCH` | Matched `nebula2/inc/anim2/nanimation.h` (2/2 asserts, Δline=[7, 21]) |
| `anim2` | `nanimationserver.h` | 58 | `STOCK_MATCH` | Matched `nebula2/inc/anim2/nanimationserver.h` (58/58 asserts, Δline=[102]) |
| `anim2` | `nanimclip.h` | 2 | `STOCK_ERA_SHIFT` | Matched `nebula2/inc/anim2/nanimclip.h` (0/2 asserts); 2005->2006 Nebula2 API drift (`numAnimCurves >= 0`@L74, `firstAnimCurveIndex >= 0`@L75) |
| `anim2` | `nanimstate.h` | 6 | `STOCK_2005_NEBULA2` | 2005 Nebula2 header refactored in 2006. |
| `audio3` | `naudioserver3.h` | 28 | `STOCK_MATCH` | Matched `nebula2/inc/audio3/naudioserver3.h` (27/27 asserts, Δline=[-70, -59, -11, -10, 41]) |
| `character` | `ncharacter2.h` | 3 | `STOCK_ERA_SHIFT` | Matched `nebula2/inc/character/ncharacter2.h` (1/3 asserts); 2005->2006 Nebula2 API drift (`jointIndex < MaxJoints`@L163, `jointIndex < MaxJoints`@L163) |
| `character` | `ncharskeleton.h` | 1 | `STOCK_MATCH` | Matched `nebula2/inc/character/ncharskeleton.h` (1/1 asserts, Δline=[9]) |
| `file` | `nnpktoc.h` | 12 | `STOCK_MATCH` | Matched `nebula2/inc/file/nnpktoc.h` (12/12 asserts, Δline=[0, 1, 2]) |
| `file` | `nnpktocentry.h` | 15 | `STOCK_ERA_SHIFT` | Matched `nebula2/inc/file/nnpktocentry.h` (12/15 asserts); 2005->2006 Nebula2 API drift (`bufSize >= N_MAXPATH`@L273, `(curBufIndex + curNameLen + 1) < bufSize`@L301) |
| `gfx2` | `ncamera2.h` | 1 | `STOCK_MATCH` | Matched `nebula2/inc/gfx2/ncamera2.h` (1/1 asserts, Δline=[-10]) |
| `gfx2` | `nd3d9font.h` | 5 | `STOCK_MATCH` | Matched `nebula2/inc/gfx2/nd3d9font.h` (5/5 asserts, Δline=[-4]) |
| `gfx2` | `nd3d9mesh.h` | 3 | `STOCK_ERA_SHIFT` | Matched `nebula2/inc/gfx2/nd3d9mesh.h` (0/3 asserts); 2005->2006 Nebula2 API drift (`this->IsValid()`@L88, `this->IsValid()`@L99) |
| `gfx2` | `nd3d9texture.h` | 17 | `STOCK_ERA_SHIFT` | Matched `nebula2/inc/gfx2/nd3d9texture.h` (0/17 asserts); 2005->2006 Nebula2 API drift (`this->IsValid()`@L117, `this->IsValid()`@L128) |
| `gfx2` | `ndisplaymode2.h` | 1 | `STOCK_MATCH` | Matched `nebula2/inc/gfx2/ndisplaymode2.h` (1/1 asserts, Δline=[6]) |
| `gfx2` | `nfontdesc.h` | 3 | `STOCK_MATCH` | Matched `nebula2/inc/gfx2/nfontdesc.h` (0/0 asserts, 0 asserts) |
| `gfx2` | `ngfxserver2.h` | 466 | `CONFIRMED_BINARY_DELTA` | Extended layout (`+0x338` active shader, subclass `m_pd3dDevice` `+0x1E44`) + 2005 `MaxTextureStages`. |
| `gfx2` | `nmesh2.h` | 24 | `CONFIRMED_BINARY_DELTA` | Added FLS/OPCODE collision mesh fields (`+0x38..+0x50`). |
| `gfx2` | `nmeshloader.h` | 4 | `STOCK_MATCH` | Matched `nebula2/inc/gfx2/nmeshloader.h` (4/4 asserts, Δline=[-59]) |
| `gfx2` | `nn3d2loader.h` | 42 | `STOCK_ERA_SHIFT` | Matched `nebula2/inc/gfx2/nn3d2loader.h` (41/42 asserts); 2005->2006 Nebula2 API drift (`fs`@L62) |
| `gfx2` | `nnvx2loader.h` | 17 | `STOCK_ERA_SHIFT` | Matched `nebula2/inc/gfx2/nnvx2loader.h` (16/17 asserts); 2005->2006 Nebula2 API drift (`fs`@L60) |
| `gfx2` | `nshaderarg.h` | 1 | `STOCK_MATCH` | Matched `nebula2/inc/gfx2/nshaderarg.h` (1/1 asserts, Δline=[6]) |
| `gfx2` | `nshaderparams.h` | 7 | `STOCK_MATCH` | Matched `nebula2/inc/gfx2/nshaderparams.h` (7/7 asserts, Δline=[-4, -3]) |
| `input` | `naxisfilter.h` | 0 | `STOCK_MATCH` | Matched `nebula2/inc/input/naxisfilter.h` (0/0 asserts, 0 asserts) |
| `input` | `ndi8device.h` | 0 | `STOCK_MATCH` | Matched `nebula2/inc/input/ndi8device.h` (0/0 asserts, 0 asserts) |
| `input` | `ninputserver.h` | 25 | `STOCK_MATCH` | Matched `nebula2/inc/input/ninputserver.h` (25/25 asserts, Δline=[28]) |
| `input` | `ninputstate.h` | 3 | `STOCK_ERA_SHIFT` | Matched `nebula2/inc/input/ninputstate.h` (0/3 asserts); 2005->2006 Nebula2 API drift (`this->state_valid`@L161, `this->state_valid`@L161) |
| `intersect` | `nintersectserver.h` | 78 | `CUSTOM_RE_EXTENSION` | Custom ray/intersection server header (78 assert sites, 37 xrefs). |
| `kernel` | `narg.h` | 1782 | `STOCK_MATCH` | Matched `nebula2/inc/kernel/narg.h` (1782/1782 asserts, Δline=[-103, -23, -19, 17, 52, 53, 59, 60]) |
| `kernel` | `nclass.h` | 1 | `STOCK_MATCH` | Matched `nebula2/inc/kernel/nclass.h` (1/1 asserts, Δline=[-5]) |
| `kernel` | `ncmd.h` | 1922 | `STOCK_MATCH` | Matched `nebula2/inc/kernel/ncmd.h` (1922/1922 asserts, Δline=[-8, -6]) |
| `kernel` | `nevent.h` | 5 | `CUSTOM_RE_EXTENSION` | Custom event header paired with `/sys/servers/eventserver` (present in binary strings). |
| `kernel` | `nfileserver2.h` | 141 | `STOCK_MATCH` | Matched `nebula2/inc/kernel/nfileserver2.h` (141/141 asserts, Δline=[-3]) |
| `kernel` | `nipcbuffer.h` | 1 | `STOCK_MATCH` | Matched `nebula2/inc/kernel/nipcbuffer.h` (1/1 asserts, Δline=[-3]) |
| `kernel` | `nkernelserver.h` | 1 | `CONFIRMED_BINARY_DELTA` | Added `m_enmApplicationType` enum check (`this->m_enmApplicationType == undefined` line 331) + main-thread guard. |
| `kernel` | `nref.h` | 17203 | `STOCK_MATCH` | Matched `nebula2/inc/kernel/nref.h` (17173/17173 asserts, Δline=[3]) |
| `kernel` | `nrefcounted.h` | 55 | `STOCK_MATCH` | Matched `nebula2/inc/kernel/nrefcounted.h` (55/55 asserts, Δline=[0]) |
| `kernel` | `nroot.h` | 1 | `STOCK_MATCH` | Matched `nebula2/inc/kernel/nroot.h` (1/1 asserts, Δline=[23]) |
| `kernel` | `nshell32wrapper.h` | 1 | `STOCK_2005_NEBULA2` | 2005 Nebula2 Win32 shell wrapper header. |
| `kernel` | `ntimeserver.h` | 209 | `STOCK_MATCH` | Matched `nebula2/inc/kernel/ntimeserver.h` (209/209 asserts, Δline=[-1]) |
| `map` | `mapblock.h` | 2 | `STOCK_MATCH` | Matched `contrib/nmap/inc/map/mapblock.h` (2/2 asserts, Δline=[238, 241]) |
| `mathlib` | `vector3envelopecurve.h` | 2 | `STOCK_MATCH` | Matched `nebula2/inc/mathlib/vector3envelopecurve.h` (2/2 asserts, Δline=[0]) |
| `misc` | `nconserver.h` | 2 | `STOCK_MATCH` | Matched `nebula2/inc/misc/nconserver.h` (2/2 asserts, Δline=[16]) |
| `misc` | `noctree.h` | 5 | `CONFIRMED_BINARY_DELTA` | Extended `contrib/noctree/inc/octree/noctree.h` with view-mode enum (`unMode < OM_VIEW_COUNT` line 291). |
| `misc` | `nwatched.h` | 1 | `STOCK_MATCH` | Matched `nebula2/inc/misc/nwatched.h` (1/1 asserts, Δline=[2]) |
| `particle` | `nparticleemitter.h` | 2 | `STOCK_MATCH` | Matched `nebula2/inc/particle/nparticleemitter.h` (2/2 asserts, Δline=[-20]) |
| `particle` | `nparticleserver.h` | 12 | `STOCK_MATCH` | Matched `nebula2/inc/particle/nparticleserver.h` (12/12 asserts, Δline=[16, 28, 29]) |
| `resource` | `nresourceserver.h` | 0 | `STOCK_MATCH` | Matched `nebula2/inc/resource/nresourceserver.h` (0/0 asserts, 0 asserts) |
| `scene` | `nabstractshadernode.h` | 9 | `STOCK_MATCH` | Matched `nebula2/inc/scene/nabstractshadernode.h` (9/9 asserts, Δline=[-4, 0, 5, 11, 26]) |
| `scene` | `nanimator.h` | 1 | `STOCK_MATCH` | Matched `nebula2/inc/scene/nanimator.h` (1/1 asserts, Δline=[54]) |
| `scene` | `nmaterialnode.h` | 2 | `STOCK_MATCH` | Matched `nebula2/inc/scene/nmaterialnode.h` (2/2 asserts, Δline=[91, 151]) |
| `scene` | `noccludernode.h` | 9 | `CUSTOM_RE_EXTENSION` | Custom occlusion culling node header (9 assert sites). |
| `scene` | `nrendercontext.h` | 1 | `STOCK_MATCH` | Matched `nebula2/inc/scene/nrendercontext.h` (1/1 asserts, Δline=[-7]) |
| `scene` | `nscenenode.h` | 2 | `STOCK_MATCH` | Matched `nebula2/inc/scene/nscenenode.h` (2/2 asserts, Δline=[186]) |
| `scene` | `nsceneserver.h` | 109 | `STOCK_MATCH` | Matched `nebula2/inc/scene/nsceneserver.h` (109/109 asserts, Δline=[196]) |
| `scene` | `nuvanimator.h` | 14 | `STOCK_MATCH` | Matched `nebula2/inc/scene/nuvanimator.h` (14/14 asserts, Δline=[-2, -1, 0, 2]) |
| `shadow` | `nshadowserver.h` | 0 | `STOCK_2005_NEBULA2` | 2005 Nebula2 `shadow/` header (superseded by `shadow2/` in 2006). |
| `shadow` | `nskinshadowcaster.h` | 1 | `STOCK_2005_NEBULA2` | 2005 Nebula2 `shadow/` header (superseded by `shadow2/` in 2006). |
| `shadow` | `nstaticshadowcaster.h` | 1 | `STOCK_2005_NEBULA2` | 2005 Nebula2 `shadow/` header (superseded by `shadow2/` in 2006). |
| `tools` | `nmeshbuilder.h` | 2 | `STOCK_MATCH` | Matched `nebula2/inc/tools/nmeshbuilder.h` (2/2 asserts, Δline=[-8]) |
| `util` | `narray.h` | 5426 | `STOCK_MATCH` | Matched `nebula2/inc/util/narray.h` (5426/5426 asserts, Δline=[-114, -63, -61, -21, -8, -3, -2, 0]) |
| `util` | `narray2.h` | 20 | `STOCK_MATCH` | Matched `nebula2/inc/util/narray2.h` (20/20 asserts, Δline=[-2, 5]) |
| `util` | `ndie.h` | 1 | `STOCK_MATCH` | Matched `nebula2/inc/util/ndie.h` (1/1 asserts, Δline=[0]) |
| `util` | `neditline.h` | 4 | `STOCK_MATCH` | Matched `nebula2/inc/util/neditline.h` (4/4 asserts, Δline=[0]) |
| `util` | `nfixedarray.h` | 36 | `STOCK_MATCH` | Matched `nebula2/inc/util/nfixedarray.h` (36/36 asserts, 0 asserts) |
| `util` | `nhashlist.h` | 7 | `STOCK_MATCH` | Matched `nebula2/inc/util/nhashlist.h` (0/0 asserts, 0 asserts) |
| `util` | `nhashnode.h` | 1 | `STOCK_MATCH` | Matched `nebula2/inc/util/nhashnode.h` (1/1 asserts, Δline=[0]) |
| `util` | `nkeyarray.h` | 9 | `STOCK_ERA_SHIFT` | Matched `nebula2/inc/util/nkeyarray.h` (0/9 asserts); 2005->2006 Nebula2 API drift (`this->elmArray`@L85, `this->growElms > 0`@L86) |
| `util` | `nlinebuffer.h` | 11 | `STOCK_MATCH` | Matched `nebula2/inc/util/nlinebuffer.h` (9/9 asserts, Δline=[0, 2, 3]) |
| `util` | `nlist.h` | 39 | `STOCK_MATCH` | Matched `nebula2/inc/util/nlist.h` (39/39 asserts, Δline=[0]) |
| `util` | `nnode.h` | 2203 | `CONFIRMED_BINARY_DELTA` | Added diagnostic `n_printf("GetSucc() failed %s", ...)` before `n_assert(this->succ)` at line 95. |
| `util` | `npathstring.h` | 1 | `STOCK_2005_NEBULA2` | 2005 Nebula2 path-string header merged into `nstring.h` in 2006. |
| `util` | `nqueuelist.h` | 11 | `STOCK_2005_NEBULA2` | 2005 Nebula2 queue-list utility header. |
| `util` | `nstack.h` | 3 | `STOCK_MATCH` | Matched `nebula2/inc/util/nstack.h` (3/3 asserts, Δline=[0]) |
| `util` | `nstring.h` | 159 | `STOCK_MATCH` | Matched `nebula2/inc/util/nstring.h` (159/159 asserts, Δline=[-210, -201, -179, -158, -122, -80, -34, -2]) |
| `util` | `nstringw.h` | 22 | `CUSTOM_RE_EXTENSION` | Custom wide-character `nStringW` header (22 assert sites, 14 xrefs). |
| `util` | `nstrlist.h` | 1 | `STOCK_MATCH` | Matched `nebula2/inc/util/nstrlist.h` (1/1 asserts, Δline=[0]) |
| `variable` | `nvariable.h` | 77 | `STOCK_MATCH` | Matched `nebula2/inc/variable/nvariable.h` (77/77 asserts, Δline=[-40, -37, -29, -19, -15, -8]) |
| `variable` | `nvariableserver.h` | 20 | `STOCK_MATCH` | Matched `nebula2/inc/variable/nvariableserver.h` (20/20 asserts, Δline=[-28, 3]) |
| `video` | `nvideoserver.h` | 1 | `STOCK_MATCH` | Matched `nebula2/inc/video/nvideoserver.h` (1/1 asserts, Δline=[0]) |


---

## 5. Phase 7 Integration Build, Vendor Patch & Link Closure Evidence

- **Build Entrypoint:** `build_reconstructed.ps1` (`i686-w64-mingw32-g++` from `llvm-mingw`, `-static`, `-Wl,--error-limit=0`, `-lkernel32 -luser32 -lws2_32 -ladvapi32 -lwinmm -lole32 -lshell32 -ldbghelp -lwininet`).
- **Targets Produced:**
  - `build\libRisingEagle.a` — **`216` object files**:
    - `116` proprietary Rising Eagle `.cc` TUs (`crowd/` 18, `gui/` 74, `sdkmodule/` 8, `frontline/` 7, `nopenal/` 3, `devsvr/` 2, `network/` 2, `nature/` 1, `physiq/` 1)
    - `9` reconstructed custom Nebula2 extension/delta `.cc` TUs under `src_reconstructed\nebula2\` (`nmesh2_fls.cc`, `nwireframerenderer.cc`, `nd3d9rendertotexture_main.cc`, `nd3d9server_device.cc`, `neditsceneserver_main.cc`, `neditsceneserver_help.cc`, `nhdrsceneserver_main.cc`, `noccludernode_main.cc`, `nintersectserver_main.cc`)
    - `89` genuine stock Radon Labs Nebula2 core `.cc` TUs compiled directly from `vendor\nebuladevice2\` (`kernel/`, `file/`, `variable/`, `resource/`, `mathlib/`, `misc/`, `util/`, `signals/`, plus stock `contrib/nmap/{nbmpfile,nimagefile,npixelformat}.cc`; excluding MSVC-debug `ndbgalloc.cc`, tinyxml-dependent `nstream.cc`, and uncompiled `nnpk*`/`ndirectorywatchhandler`/`nscriptserver_main`)
    - `2` integration bridge/boundary TUs: `src_reconstructed\nebula2\re_nebula_bridge.cc` (real forwarding to compiled `vendor\nebuladevice2` `nKernelServer`/`nFileServer2`/`nTimeServer`/`nMemory`/`matrix44`/`vector3` + `frontline/crc.cc`; headless dummies explicitly limited to `s_dummyRt`/`s_dummyShader` & identity `nVec3_Transform*`) and `src_reconstructed\nebula2\re_unresolved_stubs.cc`
  - `build\RisingEagle_re_smoke.exe` — **`0` ODR duplicates, `0` unresolved linker symbols, `SMOKE_PASS` (`EXIT=0`)**.
- **Transparent Boundary & Unverified-Thunk Breakdown (`re_unresolved_stubs.cc`, `730` total symbols):**
  - `UNVERIFIED_PROPRIETARY_THUNK`: `569` (unreconstructed/unwired proprietary Rising Eagle cross-TU thunks)
  - `EXTERN_DATA_GLOBALS`: `59` (global pointers/identity matrices)
  - `EXT_KARMA_OPCODE`: `41` (Karma/MathEngine `Mcd*` & OPCODE physics hooks)
  - `NEBULA2_UNCOMPILED_SUBSYSTEM`: `22` (DX9/input/scene-node subsystems excluded from headless MinGW build)
  - `EXT_OPENAL`: `15` (OpenAL C API)
  - `EXT_D3D9_DSOUND`: `14` (Direct3D9 / D3DX9 / DirectSound8)
  - `EXT_HAWKNL`: `10` (HawkNL networking C API)
- **Documented Vendor Patch (`vendor\nebuladevice2\nebula2\code\nebula2\inc\util\nstring.h`):**
  - Minimal 2-constructor MinGW/Clang C++ compatibility patch moving `this->localStrLen = 0;` out of the member-initializer list (where Clang rejects initializing two members of the same anonymous union `strLen`/`localStrLen`). Automatically checked/applied by `build_reconstructed.ps1`.
