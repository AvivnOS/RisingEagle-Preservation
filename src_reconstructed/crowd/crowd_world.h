// crowd_world.h - Phase 3 Batch 3D class layouts:
//   mblSoldier  (0x004902D0..0x0049CA80, vtable 0x0097C408, sizeof 0x2128, inherits nDynamicNode)
//   TerrainNode (0x0049F030..0x004AE050 + compile 0x004C4800 + paint 0x004C5AD0..0x004C9610,
//                vtable 0x0097CDF8, inherits nVirtualEntityNode)
#ifndef CROWD_WORLD_H
#define CROWD_WORLD_H

#include <stddef.h>
#include <stdint.h>
#include "crowd_entities.h"
#include "crowd_externs.h"

// ============================================================================
// mblSoldier (soldier_main.cc, vtable 0x0097C408, sizeof == 0x2128)
// Verified against 0x00499EA0 ctor, 0x00495BC0 EnablePhysique, 0x004969C0 ChangeModelPosition,
// 0x00496E60 ReverceChangeStyle, 0x00492890 CheckWeaponVisuals.
// ============================================================================
class mblSoldier : public nDynamicNode
{
public:
    mblSoldier();                                                   // 0x00499EA0
    virtual ~mblSoldier() {}                                        // 0x0049A660 UNVERIFIED full dtor

    void CheckWeaponVisuals(unsigned char ucSlotBit, bool bEnable); // 0x00492890
    void EnablePhysique(bool bEnable);                              // 0x00495BC0
    void ChangeModelPosition(short sNewStance);                     // 0x004969C0
    void ReverceChangeStyle();                                      // 0x00496E60

    char            m_pad520[0x560 - 0x520];    // +0x520..+0x55F UNVERIFIED (includes anim/ping timers)
    int             m_iField560;                // +0x560 UNVERIFIED
    NArray<void*>   m_arr564;                   // +0x564..+0x577 UNVERIFIED
    double          m_dNextResupplyTime;        // +0x578..+0x57F (verified in 0x00469130)
    char            m_pad580[0x618 - 0x580];    // +0x580..+0x617 UNVERIFIED
    NStr            m_strPlayerName;            // +0x618..+0x62B (len @ +0x62A)
    NStr            m_strClanTag;               // +0x62C..+0x63F (len @ +0x63E)
    int             m_pad640;                   // +0x640..+0x643
    int             m_iSoldierClass;            // +0x644 (7 = BattleHacker)
    char            m_pad648[0x658 - 0x648];    // +0x648..+0x657 UNVERIFIED
    short           m_sZoomLevel;               // +0x658 (verified in armory 0x004B79E0)
    char            m_pad65A[0x6BC - 0x65A];    // +0x65A..+0x6BB UNVERIFIED
    float           m_fEyeHeight;               // +0x6BC (init 1.5f = 0x3FC00000)
    NAutoRef<nRoot> m_refTerrain;               // +0x6C0..+0x6D3 ("/usr/level/terrain")
    void*           m_pActivePhysBody;          // +0x6D4 (modelBody, +0x0C == mSpace)
    void*           m_pStandBody;               // +0x6D8 ("stand")
    void*           m_pCrouchBody;              // +0x6DC ("crouch")
    void*           m_pProneBody;               // +0x6E0 ("prone")
    float           m_vCamOffset[3];            // +0x6E4..+0x6EF
    char            m_pad6F0[0x725 - 0x6F0];    // +0x6F0..+0x724 UNVERIFIED
    bool            m_bStanceTransitioning;     // +0x725
    char            m_pad726[0x730 - 0x726];    // +0x726..+0x72F
    int             m_iMoveStyle;               // +0x730
    char            m_pad734[0x798 - 0x734];    // +0x734..+0x797 UNVERIFIED
    bool            m_bFirstPerson;             // +0x798 (verified in armory)
    char            m_pad799[0x7C2 - 0x799];    // +0x799..+0x7C1 UNVERIFIED
    short           m_sPrevStance;              // +0x7C2 (0=crouch, 1=stand, 2=prone)
    short           m_sCurStance;               // +0x7C4 (0=crouch, 1=stand, 2=prone)
    bool            m_bStanceLerpDone;          // +0x7C6
    char            m_pad7C7[0x1D28 - 0x7C7];   // +0x7C7..+0x1D27 UNVERIFIED
    short           m_sTeamRole;                // +0x1D28 (init 4; BattleHacker = 2)
    short           m_pad1D2A;                  // +0x1D2A..+0x1D2B
    NArray<void*>   m_arrCamTracks[4];          // +0x1D2C..+0x1D7B (+0x1D48 numElements for track 1)
    char            m_pad1D7C[0x1DA0 - 0x1D7C]; // +0x1D7C..+0x1D9F UNVERIFIED
    double          m_dStanceChangeTime;        // +0x1DA0..+0x1DA7
    char            m_pad1DA8[0x2060 - 0x1DA8]; // +0x1DA8..+0x205F UNVERIFIED
    unsigned char   m_ucWeaponVisMask;          // +0x2060 (bitmask verified in 0x00492890)
    char            m_pad2061[3];               // +0x2061..+0x2063
    NAutoRef<nRoot> m_refLevelRoot;             // +0x2064..+0x2077 ("/usr/level")
    char            m_pad2078[0x20A8 - 0x2078]; // +0x2078..+0x20A7 UNVERIFIED
    float           m_fMaxViewDist;             // +0x20A8 (init 1000.0f)
    char            m_pad20AC[0x2118 - 0x20AC]; // +0x20AC..+0x2117 UNVERIFIED
    double          m_dLastDamageTime;          // +0x2118..+0x211F (init -1.0)
    int             m_pad2120[2];               // +0x2120..+0x2127

    static void*    m_pWeaponClass;             // 0x00A26940 ("mblweapon")
    static int      m_iTickTimeVarHandle;       // 0x00A26944 ("ticktime")
};
typedef char mblSoldier_size_is_0x2128[(sizeof(mblSoldier) == 0x2128) ? 1 : -1];
typedef char mblSoldier_body_is_0x6D4[(offsetof(mblSoldier, m_pActivePhysBody) == 0x6D4) ? 1 : -1];
typedef char mblSoldier_stance_is_0x7C4[(offsetof(mblSoldier, m_sCurStance) == 0x7C4) ? 1 : -1];
typedef char mblSoldier_vismask_is_0x2060[(offsetof(mblSoldier, m_ucWeaponVisMask) == 0x2060) ? 1 : -1];

// ============================================================================
// TerrainNode grid & chunk structs (verified in 0x0049F5F0, 0x004AC9E0, 0x004C4800)
// ============================================================================
struct sTerrainCell
{
    float vPos[3];              // +0x00..+0x0B
    float vNormal[3];           // +0x0C..+0x17
    int   iField18;             // +0x18 UNVERIFIED
    int   iField1C;             // +0x1C UNVERIFIED
    char  m_pad20[0x18];        // +0x20..+0x37 UNVERIFIED
};
typedef char sTerrainCell_size_is_0x38[(sizeof(sTerrainCell) == 0x38) ? 1 : -1];

struct sTerrainChunk
{
    int           iGridX;       // +0x00
    int           iGridZ;       // +0x04
    NArray<void*> arrGeom;      // +0x08..+0x1B (1000 x 16-byte entries = 16000 bytes in 0x004C4800)
    float         aBounds[6];   // +0x1C..+0x33
    int           iPad34;       // +0x34
};
typedef char sTerrainChunk_size_is_0x38[(sizeof(sTerrainChunk) == 0x38) ? 1 : -1];

// Terrain painter helper sub-object (passed to 0x004C8060, back-ptr to TerrainNode @ +0x7C)
struct sTerrainPainter
{
    char        m_pad00[0x7C];  // +0x00..+0x7B UNVERIFIED
    class TerrainNode* m_pOwner;// +0x7C
    NRef<nRoot> m_refTex1;      // +0x80..+0x8F ("common:tex1.dds", targetObject @ +0x8C)
    NRef<nRoot> m_refTex2;      // +0x90..+0x9F ("common:tex2.tga", targetObject @ +0x9C)
    NRef<nRoot> m_refTex3;      // +0xA0..+0xAF ("common:tex3.tga", targetObject @ +0xAC)
};
typedef char sTerrainPainter_owner_is_0x7C[(offsetof(sTerrainPainter, m_pOwner) == 0x7C) ? 1 : -1];
typedef char sTerrainPainter_tex1_is_0x8C[(offsetof(sTerrainPainter, m_refTex1) + offsetof(NRef<nRoot>, targetObject) == 0x8C) ? 1 : -1];

// TerrainNode (terrainnode_main.cc + terrainnode_compile.cc + terrainnode_paint.cc, vtable 0x0097CDF8)
class TerrainNode : public nVirtualEntityNode
{
public:
    TerrainNode();                                                  // 0x004AB0A0
    virtual ~TerrainNode() {}                                       // 0x004AD9A0 UNVERIFIED full dtor

    sTerrainCell* GetGridCell(int x, int z);                        // 0x0049F5F0
    bool          InitTerrain();                                    // 0x004AC9E0
    void          EndFlattenBrush();                                // 0x004AC410
    void          EndSmoothBrush();                                 // 0x004AC4D0
    void          CompileTerrainMesh();                             // 0x004C4800 (terrainnode_compile.cc)
    void          BackupSplatTexture();                             // 0x004C6E10 (terrainnode_paint.cc)
    void          FlushPaintCanvasToLayers(int iLayerA, int iLayerB); // 0x004C70E0 (terrainnode_paint.cc)
    static void   InitPainterResources(sTerrainPainter* pPainter);  // 0x004C8060 (terrainnode_paint.cc)

    char           m_pad458[0x461 - 0x458];     // +0x458..+0x460 UNVERIFIED
    bool           m_bNeedsRecompile;           // +0x461
    char           m_pad462[2];                 // +0x462..+0x463
    void*          m_pCompilerHelper;           // +0x464
    char           m_pad468[8];                 // +0x468..+0x46F UNVERIFIED
    bool           m_bCompilerInit;             // +0x470
    char           m_pad471[0x10];              // +0x471..+0x480 UNVERIFIED
    bool           m_bDirtyGeometry;            // +0x481
    char           m_pad482[0x12];              // +0x482..+0x493 UNVERIFIED
    char           m_compileState[0x44];        // +0x494..+0x4D7 (+0x4D0, +0x4D4) UNVERIFIED
    NStr           m_strPath4D8;                // +0x4D8..+0x4EB
    NStr           m_strPath4EC;                // +0x4EC..+0x4FF
    NStr           m_strLevelDir;               // +0x500..+0x513 ("%s/terrainmesh.nvx2")
    void*          m_pBackupD3DTex;             // +0x514 (IDirect3DTexture9*)
    void*          m_pBackupD3DSurf;            // +0x518 (IDirect3DSurface9*)
    char           m_pad51C[0x60B - 0x51C];     // +0x51C..+0x60A UNVERIFIED
    bool           m_bMeshCompiled;             // +0x60B
    int            m_iDetailMapSize;            // +0x60C
    char           m_pad610[0x678 - 0x610];     // +0x610..+0x677 UNVERIFIED
    bool           m_bDedicatedMinimal;         // +0x678
    char           m_pad679[0x704 - 0x679];     // +0x679..+0x703 UNVERIFIED
    sTerrainCell*  m_pGridCells;                // +0x704 (GridSize * GridSize * 0x38)
    char           m_pad708[0x720 - 0x708];     // +0x708..+0x71F UNVERIFIED
    sTerrainChunk* m_apChunks[32][32];          // +0x720..+0x171F (1024 ptrs = 0x1000 bytes)
    sTerrainChunk* m_apChunkMirror[32][32];     // +0x1720..+0x271F (+0x400 dwords from m_apChunks)
    char           m_pad2720[0x3770 - 0x2720];  // +0x2720..+0x376F UNVERIFIED
    NRef<nRoot>    m_refPointTileTex;           // +0x3770..+0x377F ("common:point_tile.dds", target @ +0x377C)
    char           m_pad3780[0x10];             // +0x3780..+0x378F UNVERIFIED
    NRef<nRoot>    m_refOctree;                 // +0x3790..+0x379F ("/sys/servers/Terroctree", target @ +0x379C)
    char           m_pad37A0[0x4830 - 0x37A0];  // +0x37A0..+0x482F UNVERIFIED
    void*          m_pNodeListTail;             // +0x4830
    char           m_pad4834[0x6320 - 0x4834];  // +0x4834..+0x631F UNVERIFIED
    NArray<void*>  m_arrLayerTextures;          // +0x6320..+0x6333 (+0x6328 numElements, +0x6330 elements)
    char           m_pad6334[0x6414 - 0x6334];  // +0x6334..+0x6413 UNVERIFIED
    void*          m_pPaintCanvasTex;           // +0x6414
    int            m_iPaintBrushLayer;          // +0x6418
    int            m_pad641C;                   // +0x641C
    int            m_iPaintActiveChunk;         // +0x6420
    char           m_pad6424[0x644C - 0x6424];  // +0x6424..+0x644B UNVERIFIED
    NRef<nRoot>    m_refPlaneMesh;              // +0x644C..+0x645B ("common:plane.n3d2", target @ +0x6458)
    bool           m_bCrcComputed;              // +0x645C
    char           m_pad645D;                   // +0x645D
    unsigned short m_usTerrainMeshCrc16;        // +0x645E
    char           m_pad6460[0x649C - 0x6460];  // +0x6460..+0x649B UNVERIFIED
    NRef<nRoot>    m_refSplatMapTex;            // +0x649C..+0x64AB (target @ +0x64A8)
    char           m_pad64AC[0x71B8 - 0x64AC];  // +0x64AC..+0x71B7 UNVERIFIED
    void*          m_pBrushWeightBuf;           // +0x71B8
    bool           m_bFlattenBrushActive;       // +0x71BC [?]
    bool           m_bSmoothBrushActive;        // +0x71BD [?]
    char           m_pad71BE[2];                // +0x71BE..+0x71BF
};
typedef char TerrainNode_dir_is_0x500[(offsetof(TerrainNode, m_strLevelDir) == 0x500) ? 1 : -1];
typedef char TerrainNode_grid_is_0x704[(offsetof(TerrainNode, m_pGridCells) == 0x704) ? 1 : -1];
typedef char TerrainNode_chk_is_0x720[(offsetof(TerrainNode, m_apChunks) == 0x720) ? 1 : -1];
typedef char TerrainNode_oct_is_0x379C[(offsetof(TerrainNode, m_refOctree) + offsetof(NRef<nRoot>, targetObject) == 0x379C) ? 1 : -1];
typedef char TerrainNode_paint_is_0x6414[(offsetof(TerrainNode, m_pPaintCanvasTex) == 0x6414) ? 1 : -1];
typedef char TerrainNode_crc_is_0x645E[(offsetof(TerrainNode, m_usTerrainMeshCrc16) == 0x645E) ? 1 : -1];
typedef char TerrainNode_splat_is_0x64A8[(offsetof(TerrainNode, m_refSplatMapTex) + offsetof(NRef<nRoot>, targetObject) == 0x64A8) ? 1 : -1];

extern int g_iTerrainGridSize;                  // 0x009F2824 ("GridSize")
extern int g_iTerrainChunkDim;                  // 0x009F33AC

#endif // CROWD_WORLD_H
