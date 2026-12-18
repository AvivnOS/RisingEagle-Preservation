#pragma once
// Rising Eagle (2008) — Custom Nebula2 Extensions & Binary-Verified Deltas
// Grounded on headless Ghidra decompiles (E:\scratch\agent\out\) and
// diffed against genuine Radon Labs Nebula2 (vendor\nebuladevice2\).

#include <cstddef>
#include <cstdint>

namespace re_n2 {

struct Vec3 {
    float x, y, z;
};

struct Vec4 {
    float x, y, z, w;
};

// Extern runtime hooks bridged in Phase 7 (re_nebula_bridge.cc -> vendor/nebuladevice2)
extern "C" {
    void  n2_assert_fail(const char* expr, const char* file, int line);
    void  n2_printf(const char* fmt, ...);
    void* n2_kernel_new(const char* className, const char* path);
    void* n2_kernel_lookup(const char* path);
    void* n2_kernel_find_class(const char* className);
    void* n2_alloc(uint32_t bytes);
    void  n2_free(void* ptr);
    void  n2_opcode_set_pointers(void* faceData, void* vertexData);
    void  n2_opcode_set_strides(uint32_t triStride, uint32_t vertStride);
    void  n2_opcode_build_tree(void* opcodeModel, void* meshInterface);
    void* n2_gfx_get_singleton();
    int   n2_gfx_get_feature_set(void* gfxServer);
    void* n2_gfx_new_render_target(void* gfxServer, const char* name, int w, int h, int fmt, int usage);
    void* n2_gfx_new_shader(void* gfxServer, const char* filename);
    void  n2_d3d9_log_hr(const char* file, int line, int32_t hr, const char* msg, int fatal);
}

// 1. nMesh2Fls (src/gfx2/nmesh2_fls.cc — 0x00544F80..0x00545310)
struct nMesh2Fls {
    uint8_t  pad00[0x0C];
    int32_t  opcodeTriCount;    // +0x0C
    int32_t  opcodeVertCount;   // +0x10
    uint8_t  pad14[0x10];
    void*    opcodeModel;       // +0x24
    uint8_t  pad28[0x10];
    int32_t  numVertices;       // +0x38
    int32_t  numFaces;          // +0x3C
    Vec3*    vertexData;        // +0x40
    int32_t* faceData;          // +0x44
    Vec3*    normalData;        // +0x48
    uint32_t pad4C;             // +0x4C
    int32_t  activeFaceCount;   // +0x50

    void BeginBuild(int32_t verts, int32_t faces);
    void SetVertex(int32_t index, const Vec3& v);
    void SetFace(int32_t index, int32_t p0, int32_t p1, int32_t p2);
    void EndBuild();
    void Release();
};
static_assert(offsetof(nMesh2Fls, opcodeTriCount) == 0x0C, "nMesh2Fls::opcodeTriCount");
static_assert(offsetof(nMesh2Fls, opcodeModel) == 0x24, "nMesh2Fls::opcodeModel");
static_assert(offsetof(nMesh2Fls, numVertices) == 0x38, "nMesh2Fls::numVertices");
static_assert(offsetof(nMesh2Fls, vertexData) == 0x40, "nMesh2Fls::vertexData");
static_assert(offsetof(nMesh2Fls, activeFaceCount) == 0x50, "nMesh2Fls::activeFaceCount");

// 2. nWireframeRenderer (src/gfx2/nwireframerenderer.cc — 0x005497D0..0x0054ADD0)
struct nWireframeVertex {
    float x, y, z;
    float r, g, b, a;
};
static_assert(sizeof(nWireframeVertex) == 0x1C, "nWireframeVertex stride");

struct nWireframeRenderer {
    void*    refNodeNext;       // +0x00
    void*    refNodePrev;       // +0x04
    uint32_t pad08;             // +0x08
    void*    refShader;         // +0x0C
    uint8_t  pad10[0x14];       // +0x10..+0x23
    const char* shaderNamePtr;  // +0x24
    char     shaderNameLocal[16]; // +0x28
    uint8_t  pad38[0x60];       // +0x38..+0x97
    Vec4     color;             // +0x98..+0xA7
    uint8_t  padA8[0x40];       // +0xA8..+0xE7
    uint8_t  inBegin;           // +0xE8
    uint8_t  initialized;       // +0xE9
    uint8_t  padEA[2];
    nWireframeVertex* curVerts; // +0xEC
    int32_t  maxVerts;          // +0xF0
    uint32_t padF4;             // +0xF4
    int32_t  curVertCount;      // +0xF8
    uint32_t primType;          // +0xFC
    uint8_t  pad100[8];         // +0x100..+0x107
    int32_t  batchMode;         // +0x108
    uint8_t  pad10C[0x10];      // +0x10C..+0x11B
    int32_t  batchedCount;      // +0x11C
    float    modelView[16];     // +0x120..+0x15F
    Vec3     scratchVec;        // +0x160..+0x16B

    void InitShader(const char* shaderFilename);
    void Begin(uint32_t p2, uint32_t p3, uint32_t p4, uint32_t p5, int32_t mode, uint32_t prim);
    void DrawLine(const Vec3& a, const Vec3& b);
    void DrawTriangle(const Vec3& a, const Vec3& b, const Vec3& c);
    void End();
};
static_assert(offsetof(nWireframeRenderer, refShader) == 0x0C, "nWireframeRenderer::refShader");
static_assert(offsetof(nWireframeRenderer, color) == 0x98, "nWireframeRenderer::color");
static_assert(offsetof(nWireframeRenderer, inBegin) == 0xE8, "nWireframeRenderer::inBegin");
static_assert(offsetof(nWireframeRenderer, curVertCount) == 0xF8, "nWireframeRenderer::curVertCount");
static_assert(offsetof(nWireframeRenderer, batchMode) == 0x108, "nWireframeRenderer::batchMode");
static_assert(offsetof(nWireframeRenderer, modelView) == 0x120, "nWireframeRenderer::modelView");

// 3. nD3D9RenderToTexture (src/gfx2/nd3d9rendertotexture_main.cc — 0x004185B0)
struct nD3D9RenderToTexture {
    uint8_t  pad00[0xB8];
    void*    mutexHandle;       // +0xB8
    uint8_t  isValid;           // +0xBC
    uint8_t  padBD[3];
    int32_t  texSize;           // +0xC0
    uint8_t  padC4[0x44];       // +0xC4..+0x107
    void*    refNodeNext;       // +0x108
    void*    refNodePrev;       // +0x10C
    uint32_t pad110;            // +0x110
    void*    refTexture;        // +0x114
    void*    colorSurfaces[20]; // +0x118..+0x167
    void*    depthSurfaces[20]; // +0x168..+0x1B7

    bool Load();
    void Unload();
    bool CreateRenderTargets(int32_t format);
};
static_assert(offsetof(nD3D9RenderToTexture, mutexHandle) == 0xB8, "nD3D9RTT::mutex");
static_assert(offsetof(nD3D9RenderToTexture, isValid) == 0xBC, "nD3D9RTT::isValid");
static_assert(offsetof(nD3D9RenderToTexture, refTexture) == 0x114, "nD3D9RTT::refTexture");
static_assert(offsetof(nD3D9RenderToTexture, depthSurfaces) == 0x168, "nD3D9RTT::depthSurfaces");

// 4. nD3D9ServerDelta (src/gfx2/nd3d9server_device.cc — 0x00411090)
struct nD3D9ServerDelta {
    uint8_t  pad00[0x1AC8];
    uint8_t  devCaps[0xC4];        // +0x1AC8..+0x1B8B
    uint32_t pixelShaderVersion;   // +0x1B8C
    uint8_t  pad1B90[0x78];        // +0x1B90..+0x1C07
    uint32_t featureSet;           // +0x1C08
    uint8_t  pad1C0C[0x238];       // +0x1C0C..+0x1E43
    void*    m_pd3dDevice;         // +0x1E44
    void*    m_pD3D9;              // +0x1E48

    void UpdateFeatureSet();
};
static_assert(offsetof(nD3D9ServerDelta, devCaps) == 0x1AC8, "nD3D9ServerDelta::devCaps");
static_assert(offsetof(nD3D9ServerDelta, pixelShaderVersion) == 0x1B8C, "nD3D9ServerDelta::psVer");
static_assert(offsetof(nD3D9ServerDelta, featureSet) == 0x1C08, "nD3D9ServerDelta::featureSet");
static_assert(offsetof(nD3D9ServerDelta, m_pd3dDevice) == 0x1E44, "nD3D9ServerDelta::device");
static_assert(offsetof(nD3D9ServerDelta, m_pD3D9) == 0x1E48, "nD3D9ServerDelta::d3d9");

// 5. nWindowHandlerDelta (src/gfx2/nwindowhandler.cc — 0x0059A5E0)
struct nWindowHandlerDelta {
    const char* defaultTitle;
    void InitDefaultTitle();
};

// 6. nKernelServerDelta (src/kernel/nkernelserver.cc — 0x00404160, 0x00404770)
enum ApplicationType : uint32_t {
    APP_UNDEFINED = 0,
    APP_CLIENT = 1,
    APP_DEDICATED_SERVER = 2
};

struct nKernelServerDelta {
    uint8_t  pad00[0x50];
    void*    mutexHandle;          // +0x50
    uint32_t pad54;                // +0x54
    uint32_t mainThreadId;         // +0x58
    ApplicationType appType;       // +0x5C

    void* FindClass(const char* className);
    void* New(const char* className, const char* path);
    void  SetApplicationType(ApplicationType t);
};
static_assert(offsetof(nKernelServerDelta, mutexHandle) == 0x50, "nKernelServerDelta::mutex");
static_assert(offsetof(nKernelServerDelta, mainThreadId) == 0x58, "nKernelServerDelta::mainThreadId");

// 7. nFileDelta (src/kernel/nfile.cc — 0x0040B210)
struct nFileDelta {
    uint8_t  pad00[8];
    uint16_t lineNumber;           // +0x08
    uint8_t  isOpen;               // +0x0A
    uint8_t  pad0B;
    void*    win32Handle;          // +0x0C

    bool Open(const char* fileName, const char* accessMode);
    void Close();
};
static_assert(offsetof(nFileDelta, isOpen) == 0x0A, "nFileDelta::isOpen");

// 8. nEditSceneServer, nHdrSceneServer, nOccluderNode
struct nBatchSample {
    uint8_t  pad00[8];
    void*    sample;               // +0x08
    uint8_t  pad0C[0x14];
    int32_t  vertexWidth;          // +0x20
    uint32_t vertexComponents;     // +0x24
};
static_assert(offsetof(nBatchSample, sample) == 0x08, "nBatchSample::sample");
static_assert(offsetof(nBatchSample, vertexComponents) == 0x24, "nBatchSample::vertexComponents");

struct nEditSceneServer {
    uint8_t  pad00[0x11F98];
    int32_t  numShaders;           // +0x11F98
    int32_t  allocShaders;         // +0x11F9C
    void**   shaderArray;          // +0x11FA0
    uint8_t  pad11FA4[0x199];      // +0x11FA4..+0x1213C
    uint8_t  isOpen;               // +0x1213D
    uint8_t  pad1213E[0x52];       // +0x1213E..+0x1218F
    void*    renderBuffer;         // +0x12190
    uint8_t  pad12194[0x140];      // +0x12194..+0x122D3
    void*    hdrSceneBuffer;       // +0x122D4
    uint8_t  pad122D8[0x0C];
    void*    hdrPostBuffer0;       // +0x122E4
    uint8_t  pad122E8[0x0C];
    void*    hdrPostBuffer1;       // +0x122F4
    uint8_t  pad122F8[0x40];
    Vec4     hdrSampleOffsets[15]; // +0x12338..+0x12427
    Vec4     hdrSampleWeights[15]; // +0x12428..+0x12517
    uint8_t  pad12518[0x44];
    void*    grassDoStatesHead;    // +0x1255C
    uint8_t  pad12560[0x0C];
    void*    grassActiveState;     // +0x1256C

    void ComputeBatchVertexFormat(nBatchSample* batch, int32_t baseWidth, uint32_t baseComps,
                                  bool hasAtlasUv, bool hasSkinOrFlag);
    void ResetBatches();
    void ComputeGaussBlur5x5(uint32_t texWidth, uint32_t texHeight, float multiplier);
    void ComputeBloomWeights(bool horizontal, int32_t texSize, float deviation, float multiplier);
    void ReleaseHdrBuffers();
    bool EnsureEffectRenderBuffer(int32_t width, int32_t height);
    void* FindOrLoadShader(const char* shaderName);
    void AddGrassState(void* grassDesc);
};
static_assert(offsetof(nEditSceneServer, numShaders) == 0x11F98, "nEditSceneServer::numShaders");
static_assert(offsetof(nEditSceneServer, isOpen) == 0x1213D, "nEditSceneServer::isOpen");
static_assert(offsetof(nEditSceneServer, renderBuffer) == 0x12190, "nEditSceneServer::renderBuffer");
static_assert(offsetof(nEditSceneServer, hdrSceneBuffer) == 0x122D4, "nEditSceneServer::hdrSceneBuffer");
static_assert(offsetof(nEditSceneServer, hdrSampleWeights) == 0x12428, "nEditSceneServer::hdrSampleWeights");
static_assert(offsetof(nEditSceneServer, grassActiveState) == 0x1256C, "nEditSceneServer::grassActiveState");

struct nHdrSceneServer {
    uint8_t  pad00[0x11CD4];
    void*    hdrSceneBuffer;       // +0x11CD4
    uint8_t  pad11CD8[0x0C];
    void*    hdrPostBuffer0;       // +0x11CE4
    uint8_t  pad11CE8[0x0C];
    void*    hdrPostBuffer1;       // +0x11CF4
    uint8_t  pad11CF8[0x50];
    Vec4     hdrSampleOffsets[15]; // +0x11D48..+0x11E37
    Vec4     hdrSampleWeights[15]; // +0x11E38..+0x11F27

    void ComputeBloomWeights(bool horizontal, int32_t texSize, float deviation, float multiplier);
    void ComputeGaussBlur5x5(uint32_t texWidth, uint32_t texHeight, float multiplier);
    void ReleaseHdrBuffers();
    bool CreateHdrBuffers(int32_t width, int32_t height);
};
static_assert(offsetof(nHdrSceneServer, hdrSceneBuffer) == 0x11CD4, "nHdrSceneServer::hdrSceneBuffer");
static_assert(offsetof(nHdrSceneServer, hdrSampleOffsets) == 0x11D48, "nHdrSceneServer::hdrSampleOffsets");
static_assert(offsetof(nHdrSceneServer, hdrSampleWeights) == 0x11E38, "nHdrSceneServer::hdrSampleWeights");

struct nOccluderNode {
    uint8_t  pad00[0x134];         // sizeof(nSceneNode) == 0x134
    Vec3     boundsMin;            // +0x134
    Vec3     boundsMax;            // +0x140
    uint8_t  occluderEnabled;      // +0x14C
    uint8_t  pad14D[3];

    void SetBounds(const Vec3& bmin, const Vec3& bmax);
    bool TestOccluded(const Vec3& point) const;
};

// 9. nIntersectServer (src/intersect/nintersectserver_main.cc — 0x00527A70)
struct nIntersectServer {
    uint8_t  pad00[0x58];
    int32_t  hitCount;             // +0x58
    uint8_t  pad5C[8];
    int32_t  testedCount;          // +0x64
    uint8_t  pad68[0xA8];
    void*    shapeNodeClass;       // +0x110
    uint8_t  pad114[0x278];
    void*    cachedMesh;           // +0x38C
    uint8_t  pad390[0xDC];
    int32_t  activeQueryFlag;      // +0x46C

    void CollectShapeNodes(void* parentNode);
    void ResetQueryStats();
};
static_assert(offsetof(nIntersectServer, hitCount) == 0x58, "nIntersectServer::hitCount");
static_assert(offsetof(nIntersectServer, shapeNodeClass) == 0x110, "nIntersectServer::shapeNodeClass");
static_assert(offsetof(nIntersectServer, cachedMesh) == 0x38C, "nIntersectServer::cachedMesh");

// 10. nViewerAppDelta (src/tools/nviewerapp.cc — 0x00423C60, 0x00425F30)
struct nViewerAppDelta {
    static constexpr int kServerCount = 25;
    void*    servers[kServerCount];
    void*    m_hRenderThreadHandle;
    uint8_t  isOpen;
    uint8_t  pad[3];

    bool Open();
    void Close();
    void Run();
};

// 11. MapBlockDelta (src/map/mapblock.cc — 0x005432B0, 0x005434E0)
struct MapBlockDelta {
    uint8_t  pad00[0x10];
    int32_t  blockSize;            // +0x10
    uint32_t pad14;
    int32_t  startX;               // +0x18
    int32_t  startZ;               // +0x1C
    uint8_t  pad20[0x7C];
    void*    refMeshTriStrip;      // +0x9C
    uint8_t  padA0[0x40];
    int32_t  cachedWidth;          // +0xE0
    int32_t  cachedHeight;         // +0xE4

    void RebuildVertexBuffer(float* heightMap, int32_t mapStride);
    void BuildTriangleStrip(int32_t width, int32_t height);
};
static_assert(offsetof(MapBlockDelta, blockSize) == 0x10, "MapBlockDelta::blockSize");
static_assert(offsetof(MapBlockDelta, refMeshTriStrip) == 0x9C, "MapBlockDelta::refMeshTriStrip");
static_assert(offsetof(MapBlockDelta, cachedWidth) == 0xE0, "MapBlockDelta::cachedWidth");

} // namespace re_n2
