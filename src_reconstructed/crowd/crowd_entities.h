// crowd_entities.h - base entity hierarchy for src_reconstructed/crowd/
// Verified against RisingEagle.exe decompiles:
//   nVirtualEntityNode (0x004B2DE0..0x004B5420, sizeof 0x458)
//   nStaticNode        (0x004AEC20..0x004AF8B0, sizeof 0x470)
//   nDynamicNode       (0x004AF920..0x004B1210, sizeof 0x520)
//   AdEntityNode       (0x004B1DB0..0x004B2AD0, sizeof 0x4F0)
#ifndef CROWD_ENTITIES_H
#define CROWD_ENTITIES_H

#include <stddef.h>
#include <stdint.h>
#include "../frontline/ngameserver.h"
#include "../frontline/nfsm.h"

// Transform history sample (stride == 0x24). Verified in 0x004B37E0.
struct sPoseSample
{
    int   iTick;        // +0x00 UNVERIFIED
    float fTime;        // +0x04
    float pos[3];       // +0x08..+0x13
    float rot[4];       // +0x14..+0x23 (quaternion)
};
typedef char sPoseSample_size_is_0x24[(sizeof(sPoseSample) == 0x24) ? 1 : -1];

// Base transform/scene node stand-in up to +0x294 (base of nVirtualEntityNode, initialized by FUN_0050FA10).
class nCrowdTransformBase : public nSceneNode
{
public:
    virtual ~nCrowdTransformBase() {}
    char              m_pad134[0x190 - sizeof(nSceneNode)]; // +0x134..+0x18F UNVERIFIED
    NAutoRef<nRoot>   refPhysiqueServer;                    // +0x190..+0x1A3 (targetObject @ +0x19C)
    float             m_vLocalPos[3];                       // +0x1A4..+0x1AF (verified in victorypoint/support/spidercharge)
    char              m_pad1B0[0x218 - 0x1B0];              // +0x1B0..+0x217 UNVERIFIED
    unsigned char     m_ucTransformFlags;                   // +0x218 (bit 0 dirty)
    char              m_pad219[0x238 - 0x219];              // +0x219..+0x237 UNVERIFIED
    float             m_matWorld[16];                       // +0x238..+0x277 (pos @ +0x268..+0x270)
    bool              m_bWorldDirty;                        // +0x278 (verified in victorypoint/support/spidercharge)
    char              m_pad279[0x280 - 0x279];              // +0x279..+0x27F UNVERIFIED
    void*             m_pPhysModel;                         // +0x280 (verified in airburst/spidercharge)
    int               m_pad284;                             // +0x284..+0x287 UNVERIFIED
    int               m_iPhysMaterialType;                  // +0x288 (0..8 PHM_MAX)
    char              m_pad28C[0x294 - 0x28C];              // +0x28C..+0x293 UNVERIFIED
};
typedef char nCrowdTransformBase_size_is_0x294[(sizeof(nCrowdTransformBase) == 0x294) ? 1 : -1];
typedef char nCrowdTransformBase_phys_is_0x19C[(offsetof(nCrowdTransformBase, refPhysiqueServer) + offsetof(NRef<nRoot>, targetObject) == 0x19C) ? 1 : -1];
typedef char nCrowdTransformBase_pos_is_0x268[(offsetof(nCrowdTransformBase, m_matWorld) + 12 * sizeof(float) == 0x268) ? 1 : -1];

// nVirtualEntityNode (vtable 0x0097DDE0, sizeof == 0x458)
class nVirtualEntityNode : public nCrowdTransformBase
{
public:
    nVirtualEntityNode();                                                       // 0x004B3BE0
    virtual ~nVirtualEntityNode();                                              // 0x004B5420

    bool           LoadResources();                                             // 0x004B2DE0
    void           UnloadResources();                                           // 0x004B3F20
    bool           HasDamagedBreakables() const;                                // 0x004B32D0
    void           ApplyImpulseToChildren(float fDmg, const float dir[3]);      // 0x004B34D0
    unsigned short PackNetworkState(unsigned char* pOut, unsigned int uiFlags, int iTick); // 0x004B3560
    static bool    SamplePoseHistory(float fTime, const NArray<sPoseSample>* pHist,
                                     float outPos[3], float outRot[4]);         // 0x004B37E0
    bool           AddHealth(float fDelta, void* pArg3, nRoot* pDamagedShape);  // 0x004B4130
    void           RegisterShape(nRoot* pShape, bool bUnregister);              // 0x004B4410
    int            GetFsmStateOrZero();                                         // 0x004B4730
    bool           CheckLineOfSight(nRoot* pIgnoreEnt, const float* pfOrigin,
                                    float* pfOutHitPos, int iMaxPoints);        // 0x004B48C0

    NRef<nFinalStateMashine> m_refFSM;                  // +0x294..+0x2A3 (targetObject @ +0x2A0)
    bool                     m_bFlag2A4;                // +0x2A4 UNVERIFIED
    char                     m_pad2A5[3];               // +0x2A5..+0x2A7
    NAutoRef<nRoot>          m_refEventServer;          // +0x2A8..+0x2BB ("/sys/servers/eventserver")
    bool                     m_bFlag2BC;                // +0x2BC UNVERIFIED
    char                     m_pad2BD;                  // +0x2BD
    unsigned short           m_usEntityId;              // +0x2BE (0xFFFF = unassigned)
    int                      m_iEntityCategory;         // +0x2C0 (3 = unregister in dtor)
    int                      m_pad2C4;                  // +0x2C4..+0x2C7
    float                    m_mat2C8[16];              // +0x2C8..+0x307 UNVERIFIED
    float                    m_mat308[16];              // +0x308..+0x347 UNVERIFIED
    NStr                     m_strAmbientSound;         // +0x348..+0x35B
    NRef<nRoot>              m_ref35C;                  // +0x35C..+0x36B (targetObject @ +0x368)
    int                      m_iField36C;               // +0x36C UNVERIFIED
    bool                     m_bField370;               // +0x370 (init 1) UNVERIFIED
    char                     m_pad371[3];               // +0x371..+0x373
    float                    m_fField374;               // +0x374 (init 1.0f) UNVERIFIED
    int                      m_iField378;               // +0x378 (init 20) UNVERIFIED
    int                      m_iMaxHealth;              // +0x37C (init -1)
    float                    m_fHealth;                 // +0x380 (init 0.0f)
    float                    m_aField384[3];            // +0x384..+0x38F UNVERIFIED
    float                    m_fField390;               // +0x390 (init 1.0f) UNVERIFIED
    int                      m_iNextShapeId;            // +0x394
    NArray<nRoot*>           m_arrShapes;               // +0x398..+0x3AB (+0x3A0 size)
    NArray<void*>*           m_pArrSubParts;            // +0x3AC
    bool                     m_bCollidable;             // +0x3B0 (init 1, false for grass/border)
    char                     m_pad3B1[3];               // +0x3B1..+0x3B3
    float                    m_fCullDistance;           // +0x3B4 (init 60.0f)
    double                   m_dField3B8;               // +0x3B8..+0x3BF UNVERIFIED
    int                      m_iField3C0;               // +0x3C0 UNVERIFIED
    int                      m_iField3C4;               // +0x3C4 (init -1) UNVERIFIED
    int                      m_aField3C8[8];            // +0x3C8..+0x3E7 UNVERIFIED
    bool                     m_bField3E8;               // +0x3E8 UNVERIFIED
    char                     m_pad3E9[3];               // +0x3E9..+0x3EB
    NArray<float*>           m_arrLosPoints;            // +0x3EC..+0x3FF (+0x3F4 size)
    unsigned char            m_ucNetCache[0x31];        // +0x400..+0x430 (+0x415..+0x42C packed pos/rot)
    bool                     m_bNetPosCached;           // +0x431
    unsigned char            m_ucNetCacheTail[4];       // +0x432..+0x435
    bool                     m_bNetHealthCached;        // +0x436
    char                     m_pad437;                  // +0x437
    unsigned char*           m_pBreakablesBuf;          // +0x438
    unsigned short           m_usBreakablesSize;        // +0x43C
    unsigned short           m_usBreakablesUsed;        // +0x43E
    NArray<nRoot*>           m_arrAllDamagedShapes;     // +0x440..+0x453 (+0x448 size)
    bool                     m_bField454;               // +0x454 UNVERIFIED
    char                     m_pad455[3];               // +0x455..+0x457
};
typedef char nVirtualEntityNode_id_is_0x2BE[(offsetof(nVirtualEntityNode, m_usEntityId) == 0x2BE) ? 1 : -1];
typedef char nVirtualEntityNode_hp_is_0x380[(offsetof(nVirtualEntityNode, m_fHealth) == 0x380) ? 1 : -1];
typedef char nVirtualEntityNode_brk_is_0x438[(offsetof(nVirtualEntityNode, m_pBreakablesBuf) == 0x438) ? 1 : -1];
typedef char nVirtualEntityNode_size_is_0x458[(sizeof(nVirtualEntityNode) == 0x458) ? 1 : -1];

// nStaticNode (vtable 0x0097D1F8, inherits nVirtualEntityNode)
class nStaticNode : public nVirtualEntityNode
{
public:
    nStaticNode();                                                              // 0x004AEC20
    virtual ~nStaticNode() {}                                                   // UNVERIFIED

    void  InitShapesRecursive(nRoot* pNode);                                    // 0x004AEC80
    void* CreateShapePhysics(nRoot* pShapeNode);                                // 0x004AEE70
    void  AttachToScene(void* pSceneServer, void* pRenderCtx);                  // 0x004AF020
    static void QuatToMatrix44(float outMat[16], const float quat[4]);          // 0x004AF260

    NStr m_strStaticTag;                // +0x458..+0x46B
    int  m_iStaticMode;                 // +0x46C (1 = propagate world transform to children)

    static void* m_pShapeNodeClass;     // 0x00A26B14 ("nshapenode")
};
typedef char nStaticNode_mode_is_0x46C[(offsetof(nStaticNode, m_iStaticMode) == 0x46C) ? 1 : -1];

// nDynamicNode (vtable 0x0097D810, inherits nVirtualEntityNode)
class nDynamicNode : public nVirtualEntityNode
{
public:
    nDynamicNode() {}                                                           // UNVERIFIED ctor (0x004B0A30)
    virtual ~nDynamicNode();                                                    // 0x004B0D40

    void  SetPairCollision(nDynamicNode* pOther, bool bEnable);                 // 0x004AF5A0
    void  RegisterBodiesWithPhysics();                                          // 0x004AF810
    void  SetBodiesActive(bool bActive);                                        // 0x004AF8B0
    void  BindPhysicsModel(void* pModel, const char* szChildName);              // 0x004AF920
    void  EndGeometry();                                                        // 0x004AFAE0
    void  EndPrimitive();                                                       // 0x004AFC60
    void  BeginAssetPart(const char* szName, void* pArg2, const char* szGeomName, void* pArg4); // 0x004AFDA0
    void  DestroyAssetInstance();                                               // 0x004B0B50
    void  BindAssetPartsToScene();                                              // 0x004B0EA0
    void  CloneAssignedFSM();                                                   // 0x004B1210
    int   TransitionFSM(int inputA, int inputB);                                // 0x004B0860
    void  UpdateDynamic(double dTime);                                          // 0x004B08B0

    char            m_pad458[0x464 - 0x458];    // +0x458..+0x463 UNVERIFIED
    NStr            m_str464;                   // +0x464..+0x477 UNVERIFIED
    NStr            m_str478;                   // +0x478..+0x48B UNVERIFIED
    void*           m_pAsset;                   // +0x48C
    void*           m_pGeometry;                // +0x490
    void*           m_pPrimitive;               // +0x494
    void*           m_pAssetPart;               // +0x498
    char            m_pad49C[0x4AC - 0x49C];    // +0x49C..+0x4AB UNVERIFIED
    void*           m_pAssetInstance;           // +0x4AC
    void*           m_pField4B0;                // +0x4B0 UNVERIFIED
    NStr            m_strFsmPath;               // +0x4B4..+0x4C7
    unsigned char   m_ucPhysCollisionFlag;      // +0x4C8
    char            m_pad4C9[0x4D8 - 0x4C9];    // +0x4C9..+0x4D7 UNVERIFIED
    NArray<void*>   m_arrDyn4D8;                // +0x4D8..+0x4EB UNVERIFIED
    NArray<void*>   m_arrDyn4EC;                // +0x4EC..+0x4FF (+0x4F4 size) UNVERIFIED
    NArray<void*>   m_arrDyn500;                // +0x500..+0x513 (+0x508 size) UNVERIFIED
    int             m_pad514[2];                // +0x514..+0x51B UNVERIFIED
    int             m_iLastFsmState;            // +0x51C
};
typedef char nDynamicNode_asset_is_0x48C[(offsetof(nDynamicNode, m_pAsset) == 0x48C) ? 1 : -1];
typedef char nDynamicNode_inst_is_0x4AC[(offsetof(nDynamicNode, m_pAssetInstance) == 0x4AC) ? 1 : -1];
typedef char nDynamicNode_fsm_is_0x4B4[(offsetof(nDynamicNode, m_strFsmPath) == 0x4B4) ? 1 : -1];
typedef char nDynamicNode_state_is_0x51C[(offsetof(nDynamicNode, m_iLastFsmState) == 0x51C) ? 1 : -1];

// AdEntityNode (vtable 0x0097DB58, inherits nVirtualEntityNode) - Massive Inc. dynamic in-game ad surface
class AdEntityNode : public nVirtualEntityNode
{
public:
    AdEntityNode();                                                             // 0x004B2040
    virtual ~AdEntityNode();                                                    // 0x004B2160

    void  ReleaseOcclusionQuery();                                              // 0x004B1DB0
    void  ResetOcclusionQuery();                                                // 0x004B1E30
    float GetVisibleScreenPercent() const;                                      // 0x004B1E80
    float GetViewAngleMetric();                                                 // 0x004B1F10
    void  SetAdType(const char* szType);                                        // 0x004B1FC0
    void  UpdateOcclusionResult();                                              // 0x004B2280
    void  UnloadAdTexture();                                                    // 0x004B2AD0

    NRef<nRoot>   m_refAdTexture;       // +0x458..+0x467 (targetObject @ +0x464)
    NStr          m_strFallbackTex;     // +0x468..+0x47B
    void*         pOcclusionQuery;      // +0x47C (IDirect3DQuery9*)
    int           m_iQueryState;        // +0x480 (-1=none, 0=ready, 2=issued)
    unsigned int  m_uiLastFrameId;      // +0x484
    unsigned int  m_uiSampleFrameId;    // +0x488
    float         m_fAngleMetric;       // +0x48C
    int           m_iField490;          // +0x490 UNVERIFIED
    int           m_iField494;          // +0x494 UNVERIFIED
    float         m_fMinAngleMetric;    // +0x498
    float         m_fOverridePercent;   // +0x49C
    unsigned int  m_uiSampleTimeA;      // +0x4A0
    unsigned int  m_uiSampleTimeB;      // +0x4A4
    unsigned int  m_uiVisiblePixels;    // +0x4A8
    float         m_fVisiblePercent;    // +0x4AC
    bool          m_bIsVisible;         // +0x4B0
    bool          m_bFlag4B1;           // +0x4B1 UNVERIFIED
    bool          m_bFlag4B2;           // +0x4B2 UNVERIFIED
    bool          m_bFlag4B3;           // +0x4B3 UNVERIFIED
    bool          m_bFlag4B4;           // +0x4B4 UNVERIFIED
    bool          m_bForceVisible;      // +0x4B5
    char          m_pad4B6[2];          // +0x4B6..+0x4B7
    double        m_dField4B8;          // +0x4B8..+0x4BF UNVERIFIED
    NStr          m_strZoneName;        // +0x4C0..+0x4D3
    bool          m_bAdActive;          // +0x4D4
    char          m_pad4D5[3];          // +0x4D5..+0x4D7
    int           m_iZoneId;            // +0x4D8 (init -1)
    char          m_szAdType[16];       // +0x4DC..+0x4EB ("Billboard"/"Logo"/"Video"/"Audio"/"Beacon")
};
typedef char AdEntityNode_query_is_0x47C[(offsetof(AdEntityNode, pOcclusionQuery) == 0x47C) ? 1 : -1];
typedef char AdEntityNode_active_is_0x4D4[(offsetof(AdEntityNode, m_bAdActive) == 0x4D4) ? 1 : -1];
typedef char AdEntityNode_type_is_0x4DC[(offsetof(AdEntityNode, m_szAdType) == 0x4DC) ? 1 : -1];

// Shared crowd/physics/scene externs (UNVERIFIED signatures marked [?])
extern void* g_nPhysiqueServer;                                                 // 0x00A2F6B4
extern void* g_pTransformNodeClass;                                             // 0x00A29A64 ("ntransformnode")
extern void* g_pShapeNodeClassVE;                                               // 0x00A29A68 ("nshapenode")
extern void* g_pSoldierClassVE;                                                 // 0x00A29A6C ("mblsoldier")
extern void* g_pPartsClassVE;                                                   // 0x00A29A70 ("mblparts")
extern void* g_pSceneSoldierClass;                                              // 0x00A3096C
extern float g_matEntityIdentity[16];                                           // 0x009F29F8

#endif
