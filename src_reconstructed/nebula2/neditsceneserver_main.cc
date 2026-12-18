// Reconstructed from RisingEagle.exe: code/nebula2/src/scene/neditsceneserver_main.cc
// Verified functions: 0x004D4BD0 (ComputeBatchVertexFormat), 0x004E63F0 (ResetBatches),
//                     plus Rising Eagle scene server state hooks bridged for frontline/crowd.

#include "nebula2_ext.h"
#include "../network/nstring_re.h"
#include <cstring>

struct sSessionResult;

namespace re_n2 {

static const char* kEditSceneFile = "\\Rising Eagle\\code\\nebula2\\src\\scene\\neditsceneserver_main.cc";

// 0x004D4BD0: Compute vertex width & component flags for batched scene geometry
void nEditSceneServer::ComputeBatchVertexFormat(
    nBatchSample* batch, int32_t baseWidth, uint32_t baseComps,
    bool hasAtlasUv, bool hasSkinOrFlag) {
    if (batch == nullptr || batch->sample == nullptr) {
        n2_assert_fail("this->sample", kEditSceneFile, 0xB83);
        return;
    }
    int32_t width = baseWidth;
    uint32_t comps = baseComps;
    if (hasAtlasUv) {
        width += 6;
        for (int i = 1; i < 4; ++i) {
            comps |= (1u << static_cast<uint32_t>(i + 2));
        }
    }
    if (!hasSkinOrFlag) {
        width += 3;
        comps |= 0x100u;
    } else {
        width += 4;
        comps |= 0x200u;
    }
    if ((comps & 0x800u) == 0u) {
        width += 2;
        comps |= 0x800u;
    }
    batch->vertexWidth = width;
    batch->vertexComponents = comps;
}

// 0x004E63F0: Reset batch buckets ("/sys/common/batches", "/sys/common/SMbatches")
void nEditSceneServer::ResetBatches() {
    this->isOpen = 1;
    (void)n2_kernel_lookup("/sys/common/batches");
    (void)n2_kernel_lookup("/sys/common/SMbatches");
}

} // namespace re_n2

// Direct cross-TU Rising Eagle scene server state implementations (used by frontline/crowd/gui)
static int g_sceneTexLevel = 0;
static int g_sceneDetailLevel = 0;
static int g_sceneLoadingFlag = 0;
static char g_sceneLevelName[260] = {};

void nSceneServer_SetTexLevel_0051B5A0(int lvl)       { g_sceneTexLevel = lvl; }
void nSceneServer_SetDetailLevel_0051B5C0(int lvl)    { g_sceneDetailLevel = lvl; }
void nSceneServer_BeginEndFlag_0051B5E0(int flag)     { g_sceneLoadingFlag = flag; }
void nSceneServer_BeginLoading_0051BF00()             { g_sceneLoadingFlag = 1; }
void nSceneServer_EndLoading_0051D850()               { g_sceneLoadingFlag = 0; }
void nSceneServer_PreloadShaders_0051C210()           {}
void nSceneServer_PostLevelLoad_0051C250()            {}
void nSceneServer_SetSessionResult_0051B620(const sSessionResult*) {}
void nSceneServer_TriggerExplosionFx_004D4B80(int, float) {}

void nSceneServer_SetLevelName_0051D670(const char* name) {
    if (name) {
        std::strncpy(g_sceneLevelName, name, sizeof(g_sceneLevelName) - 1);
        g_sceneLevelName[sizeof(g_sceneLevelName) - 1] = '\0';
    } else {
        g_sceneLevelName[0] = '\0';
    }
}

int nSceneServer_FindLevelIndex_0051E650(const NStr* name) {
    (void)name;
    (void)g_sceneTexLevel;
    (void)g_sceneDetailLevel;
    (void)g_sceneLoadingFlag;
    return -1;
}
