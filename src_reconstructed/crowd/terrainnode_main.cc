// terrainnode_main.cc - TerrainNode heightmap grid, octree & editor brush reconstruction
// Verified against RisingEagle.exe decompiles:
//   0x004AB0A0 ctor, 0x0049F5F0 GetGridCell, 0x004AC9E0 InitTerrain,
//   0x004AC410 EndFlattenBrush, 0x004AC4D0 EndSmoothBrush.
// Unverified helper thunks marked [?] / UNVERIFIED.

#include "crowd_world.h"
#include <string.h>

extern void*  g_nGfxServer2;                                                    // 0x00A30908
extern void*  g_nGameModeState;                                                 // 0x00A21F8C
extern void*  g_pTerrainFallOffData;                                            // 0x00A2A668
extern void*  g_pTerrainSelectedData;                                           // 0x00A2A66C

extern void   nKernel_Log(const char* szMsg);                                   // 0x00403970 [?]
extern void*  nKernel_New(const char* szClass, const char* szPath);             // 0x00404770 [?]
extern void   nRef_LinkNode(void* pRefNode, void* pTargetList);                 // 0x00403CD0 [?]
extern void*  nMem_New(unsigned int uiBytes);                                   // 0x004D4A10 [?]
extern void   nMem_Delete(void* p);                                             // 0x004D4A60 [?]
extern void   nTerrain_InitSubA(TerrainNode* pSelf);                            // 0x0083BC80 [?]
extern void   nTerrain_InitSubB(TerrainNode* pSelf);                            // 0x004C1D60 [?]
extern void   nTerrain_InitSubC(TerrainNode* pSelf);                            // 0x00546010 [?]
extern void   nTerrain_InitPainterSub(TerrainNode* pSelf);                      // 0x004C7E10 [?]
extern void   nTerrain_DestroyListItem(void* pItem);                            // 0x004A5860 [?]
extern void   nOctree_Configure(void* pOctree);                                 // 0x00524AD0 [?]
extern void   nTerrain_BindPointTileTex(TerrainNode* pSelf, void* pTex);        // 0x004A5670 [?]
extern void   nResource_WaitAndLoad(void* pRes, const char* szFile, int iLine); // [?] Win32 WaitForSingleObject + Load

int g_iTerrainGridSize = 0; // 0x009F2824
int g_iTerrainChunkDim = 0; // 0x009F33AC

static void UnlinkTerrainNRef(NRef<nRoot>& ref)
{
    if (ref.targetObject && ref.succ) {
        void** pSucc = (void**)ref.succ;
        void** pPred = (void**)ref.pred;
        pSucc[1] = pPred;
        *pPred = pSucc;
        ref.succ = 0;
        ref.pred = 0;
    }
    ref.targetObject = 0;
}

// 0x004AB0A0 - TerrainNode::TerrainNode()
TerrainNode::TerrainNode()
{
    nTerrain_InitSubA(this);
    nTerrain_InitSubB(this);
    nTerrain_InitSubC(this);

    m_bNeedsRecompile     = false;
    m_pCompilerHelper     = 0;
    m_bCompilerInit       = false;
    m_bDirtyGeometry      = false;
    m_strPath4D8.Init();
    m_strPath4EC.Init();
    m_strLevelDir.Init();
    m_pBackupD3DTex       = 0;
    m_pBackupD3DSurf      = 0;
    m_bMeshCompiled       = false;
    m_iDetailMapSize      = 0;
    m_bDedicatedMinimal   = false;
    m_pGridCells          = 0;
    memset(m_apChunks, 0, sizeof(m_apChunks));
    memset(m_apChunkMirror, 0, sizeof(m_apChunkMirror));

    m_refPointTileTex.succ = m_refPointTileTex.pred = m_refPointTileTex.ptr = 0;
    m_refPointTileTex.targetObject = 0;
    m_refOctree.succ = m_refOctree.pred = m_refOctree.ptr = 0;
    m_refOctree.targetObject = 0;

    m_pNodeListTail = 0;
    m_arrLayerTextures.Init(0x10);
    nTerrain_InitPainterSub(this);

    m_pPaintCanvasTex    = 0;
    m_iPaintBrushLayer   = -1;
    m_iPaintActiveChunk  = -1;
    m_refPlaneMesh.succ = m_refPlaneMesh.pred = m_refPlaneMesh.ptr = 0;
    m_refPlaneMesh.targetObject = 0;
    m_bCrcComputed        = false;
    m_usTerrainMeshCrc16  = 0;
    m_refSplatMapTex.succ = m_refSplatMapTex.pred = m_refSplatMapTex.ptr = 0;
    m_refSplatMapTex.targetObject = 0;
    m_pBrushWeightBuf     = 0;
    m_bFlattenBrushActive = false;
    m_bSmoothBrushActive  = false;
}

// 0x0049F5F0 - TerrainNode::GetGridCell(int x, int z)
sTerrainCell* TerrainNode::GetGridCell(int x, int z)
{
    if (x < 0 || g_iTerrainGridSize <= x) {
        n_assert_fail("x >= 0 && x < GridSize",
                      "\\Rising Eagle\\code\\nebula2\\src\\crowd\\terrainnode_main.cc", 0x3D7);
    }
    if (z < 0 || g_iTerrainGridSize <= z) {
        n_assert_fail("z >= 0 && z < GridSize",
                      "\\Rising Eagle\\code\\nebula2\\src\\crowd\\terrainnode_main.cc", 0x3D8);
    }
    return &m_pGridCells[g_iTerrainGridSize * z + x];
}

// 0x004AC9E0 - TerrainNode::InitTerrain()
bool TerrainNode::InitTerrain()
{
    nKernel_Log("TerrainNode::Init() started");

    // Purge any stale terrain entity list entries
    while (m_pNodeListTail) {
        void** pItem = (void**)m_pNodeListTail;
        void** pPred = (void**)pItem[1];
        if (!pPred) break;
        void** pSucc = (void**)pItem[0];
        if (pSucc) {
            pSucc[1] = pPred;
            *pPred   = pSucc;
            pItem[0] = 0;
            pItem[1] = 0;
        }
        nTerrain_DestroyListItem(pItem);
        nMem_Delete(pItem);
    }

    // Create / attach terrain spatial octree server
    nRoot* pOctree = (nRoot*)nKernel_New("noctree", "/sys/servers/Terroctree");
    UnlinkTerrainNRef(m_refOctree);
    m_refOctree.targetObject = pOctree;
    if (pOctree) {
        nRef_LinkNode(&m_refOctree, (unsigned char*)pOctree + 0x28);
    }
    if (!m_refOctree.targetObject) {
        n_assert_fail("this->targetObject", "../../code/nebula2/inc\\kernel/nref.h", 0xCC);
    }
    nOctree_Configure(m_refOctree.targetObject);

    // Load common:plane.n3d2 helper mesh
    if (!m_refPlaneMesh.targetObject) {
        if (!g_nGfxServer2) {
            n_assert_fail("Singleton", "../../code/nebula2/inc\\gfx2/ngfxserver2.h", 0x1D6);
        }
        typedef nRoot* (__thiscall *NewMeshFn)(void*, const char*);
        NewMeshFn newMesh = *(NewMeshFn*)(*(unsigned char**)g_nGfxServer2 + 0x2C);
        nRoot* pPlane = newMesh(g_nGfxServer2, "common:plane.n3d2");
        if (pPlane) {
            *(int*)((unsigned char*)pPlane + 0xC4) = 2; // usage flags
            UnlinkTerrainNRef(m_refPlaneMesh);
            m_refPlaneMesh.targetObject = pPlane;
            nRef_LinkNode(&m_refPlaneMesh, (unsigned char*)pPlane + 0x28);
        }
    }
    nResource_WaitAndLoad(m_refPlaneMesh.targetObject,
                          "\\Rising Eagle\\code\\nebula2\\src\\crowd\\terrainnode_main.cc", 0x19E);

    // Allocate GridSize x GridSize terrain cell buffer (0x38 bytes/cell)
    if (m_pGridCells) {
        nMem_Delete(m_pGridCells);
        m_pGridCells = 0;
    }
    int iTotalCells = g_iTerrainGridSize * g_iTerrainGridSize;
    m_pGridCells = (sTerrainCell*)nMem_New((unsigned int)iTotalCells * (unsigned int)sizeof(sTerrainCell));
    if (m_pGridCells) {
        memset(m_pGridCells, 0, (size_t)iTotalCells * sizeof(sTerrainCell));
    }

    // Load point_tile.dds texture and reset editor brush buffers on non-dedicated builds
    if (*(int*)((unsigned char*)g_nGameModeState + 0x54) != 4) {
        if (!m_refPointTileTex.targetObject) {
            if (!g_nGfxServer2) {
                n_assert_fail("Singleton", "../../code/nebula2/inc\\gfx2/ngfxserver2.h", 0x1D6);
            }
            typedef nRoot* (__thiscall *NewTexFn)(void*, const char*);
            NewTexFn newTex = *(NewTexFn*)(*(unsigned char**)g_nGfxServer2 + 0x34);
            nRoot* pTex = newTex(g_nGfxServer2, "common:point_tile.dds");
            nTerrain_BindPointTileTex(this, pTex);
        }
        nResource_WaitAndLoad(m_refPointTileTex.targetObject,
                              "\\Rising Eagle\\code\\nebula2\\src\\crowd\\terrainnode_main.cc", 0x1B8);

        if (m_bDedicatedMinimal) return true;

        if (m_pBrushWeightBuf) {
            nMem_Delete(m_pBrushWeightBuf);
            m_pBrushWeightBuf = 0;
        }
        if (g_pTerrainFallOffData != g_pTerrainSelectedData || g_pTerrainSelectedData != 0) {
            n_assert_fail("FallOffData == SelectedData && SelectedData == NULL",
                          "\\Rising Eagle\\code\\nebula2\\src\\crowd\\terrainnode_main.cc", 0x1C0);
        }
    }
    return true;
}

// 0x004AC410 - TerrainNode::EndFlattenBrush()
void TerrainNode::EndFlattenBrush()
{
    if (m_bFlattenBrushActive) {
        n_assert_fail("FlattenBrushStart == false",
                      "\\Rising Eagle\\code\\nebula2\\src\\crowd\\terrainnode_main.cc", 0x100); // [?]
    }
    m_bFlattenBrushActive = false;
}

// 0x004AC4D0 - TerrainNode::EndSmoothBrush()
void TerrainNode::EndSmoothBrush()
{
    if (m_bSmoothBrushActive) {
        n_assert_fail("SmoothBrushStart == false",
                      "\\Rising Eagle\\code\\nebula2\\src\\crowd\\terrainnode_main.cc", 0x110); // [?]
    }
    m_bSmoothBrushActive = false;
}
