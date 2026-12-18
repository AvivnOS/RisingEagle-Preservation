// grenade_main.cc - mblParts base + mblGrenade hand grenade reconstruction
// Verified against RisingEagle.exe decompiles:
//   mblParts:   0x0049DF60 ctor, 0x0049E160 UpdatePartBase
//   mblGrenade: 0x00476790 MapWeaponTypeMask, 0x004768F0 ctor, 0x00476970 dtor,
//               0x004769F0 Throw, 0x00476B20 Trigger, 0x00476FD0 LoadResources,
//               0x00477080 SetPhysicsEnabled, 0x004770F0 OnCollision.
// Unverified helper thunks marked [?] / UNVERIFIED.

#include "crowd_ordnance.h"
#include <math.h>
#include <string.h>

extern void* g_nGameModeState;                                                  // 0x00A21F8C (+0x54 == 4 dedicated?)
extern void* g_pLocalPlayerHolder;                                              // 0x00A26858 (+0x6E4 local soldier NRef)

extern void  nKernel_PushCwd(void* pNode);                                      // 0x00404C30 [?]
extern void* nKernel_Lookup(const char* szName);                                // 0x00404270 [?]
extern void  nKernel_PopCwd();                                                  // 0x00405130 [?]
extern void  nRef_LinkNode(void* pRefNode, void* pTargetList);                  // 0x00403CD0 [?]
extern void  nVirtualEntity_SetCategory(nVirtualEntityNode* pSelf, int iCat);   // 0x004B2F10 [?]
extern void  nParts_DestroyBase(mblParts* pSelf);                               // 0x0049E000 [?]
extern void  nParts_CleanupExpired(mblParts* pSelf);                            // 0x0049E070 [?]
extern void  nDynamic_SetPhysicsBase(nDynamicNode* pSelf, bool bEnable);        // 0x004B1120 [?]
extern void* nPhys_FindBodyInInstance(void* pInst, const char* szName);         // 0x0088A1C0 [?]
extern void  nPhys_AttachBody(void* pBody);                                     // 0x004D2300 [?]
extern void* nCrowd_GetPhysFilterConfig();                                      // 0x00471A20 [?]
extern void  nPhys_SetCollisionGroup(void* pBody, unsigned int uiGroup);        // 0x0084E400 [?]
extern void* nPhys_GetGeomUserData(int iGeom);                                  // 0x0084E3C0 [?]
extern int   nPhys_GetGeomGroup(int iGeom);                                     // 0x0084E410 [?]
extern void  nPhys_IgnoreContactPair(int iGeomA, int iGeomB);                   // 0x0084C760 [?]
extern void* nPhys_GetServerSingleton();                                        // 0x00405E20 [?]
extern void* nPhys_GetMaterialPair(void* pMatMgr, int iGrpA, int iGrpB);        // 0x0088F790 [?]
extern void  nPhys_SetBounceRestitution(void* pMatPair, float fVal);            // 0x0086A6F0 [?]
extern const char* nTerrain_GetSurfaceMaterialAt(float x, float y, float z);    // 0x0049F110 [?]
extern void  nGameServer_ApplyGlassBreakOrImpact(void* pOwner, void* pTarget,
                                                 float fPower, const float* pPos); // 0x0082B9D0 [?]
extern void  nGameServer_PlayMaterialImpactFx(const char* szMat, unsigned int uiMask,
                                              int iMode, const float pos[3], const float norm[3]); // 0x00803D90 [?]
extern void* nCrowd_GetLocalSoldier();                                          // 0x00468680 [?]
extern void* nCrowd_GetSelfHandle(void* pSelf);                                 // 0x005F1AD0 [?]
extern float nVec3_DistanceTo(const float a[3], const float b[3]);              // 0x0046A5B0 [?]

extern float g_fGrenadeArmDist;                                                 // 0x0097A47C [?]
extern float g_fGrenadeBounceDamp;                                              // 0x00978300 [?]

// ============================================================================
// mblParts base methods (0x0049DF60, 0x0049E160)
// ============================================================================

// 0x0049DF60 - mblParts::mblParts()
mblParts::mblParts()
{
    m_dSpawnTime       = 0.0;
    m_dHackTimer       = -1.0;
    m_iPartOwnerSlot   = 0;
    m_iSpawnSessionId  = 0;
    m_fFuseDuration    = 5.0f;  // 0x40A00000
    m_fCleanupDuration = 30.0f; // 0x41F00000
    m_bPartActive      = false;
    m_bPartFinished    = false;
    m_bPartCleanedUp   = false;
    m_bPartFlag54B     = true;
    m_iPartSubType     = 0;
    m_vImpactPos[0]    = m_vImpactPos[1]    = m_vImpactPos[2]    = 0.0f;
    m_vImpactNormal[0] = m_vImpactNormal[1] = m_vImpactNormal[2] = 0.0f;
    m_pOwnerSoldier    = 0;
    nVirtualEntity_SetCategory(this, 1);
}

// 0x0049E160 - mblParts::UpdatePartBase(double dTime)
void mblParts::UpdatePartBase(double dTime)
{
    if (m_bPartActive) {
        if (!m_bPartFinished) {
            if ((double)m_fFuseDuration < dTime - m_dSpawnTime) {
                m_dSpawnTime = dTime;
                typedef void (__thiscall *VoidFn)(mblParts*);
                VoidFn onDetonate = *(VoidFn*)(*(unsigned char**)this + 0x260);
                onDetonate(this);
                m_bPartFinished = true;
                UpdateDynamic(dTime);
                return;
            }
        } else if (!m_bPartCleanedUp && (double)m_fCleanupDuration < dTime - m_dSpawnTime) {
            nParts_CleanupExpired(this);
            m_bPartCleanedUp = true;
        }
    }
    UpdateDynamic(dTime);
}

// ============================================================================
// mblGrenade methods (0x00476790..0x004770F0)
// ============================================================================

// 0x00476790 - mblGrenade::MapWeaponTypeMask(unsigned int uiType)
unsigned int mblGrenade::MapWeaponTypeMask(unsigned int uiType)
{
    if (uiType & 0x04000007u) return 0x04000007u;
    if (uiType & 0x00000070u) return 0x00000070u;
    if (uiType & 0x00000188u) return 0x00000188u;
    if (uiType & 0x00000E00u) return 0x00000E00u;
    if (uiType & 0x00001000u) return 0x00001000u;
    if (uiType & 0x00008000u) return 0x00008000u;
    if (uiType & 0x00080000u) return 0x00080000u;
    if (uiType & 0x00200000u) return 0x00200000u;
    if (uiType & 0x00002000u) return 0x00002000u;
    if (uiType & 0x00004000u) return 0x00004000u;
    if (uiType & 0x00020000u) return 0x00020000u;
    if (uiType & 0x00040000u) return 0x00040000u;
    if (uiType & 0x00100000u) return 0x00100000u;
    if (uiType & 0x00010000u) return 0x00010000u;
    if (uiType & 0x20000000u) return 0x20000000u;
    if (uiType & 0x08000000u) return 0x08000000u;
    if (uiType & 0x10000000u) return 0x10000000u;
    if (uiType & 0x00800000u) return 0x00800000u;
    return (uiType & 0x00400000u) ? 0x00400000u : 0x40000000u;
}

// 0x004768F0 - mblGrenade::mblGrenade()
mblGrenade::mblGrenade()
{
    m_refBodyNode.succ = 0;
    m_refBodyNode.pred = 0;
    m_refBodyNode.ptr  = 0;
    m_refBodyNode.targetObject = 0;

    m_strBounceMaterial.Init();
    m_iPartSubType        = 0x8000;
    m_fFuseDuration       = 4.0f;  // 0x40800000
    m_ucPhysCollisionFlag = 1;
    m_fThrowSpeed         = 17.0f; // 0x41880000
    m_bVisibleArmed       = false;
    m_bBouncePending      = false;
    m_bBounceFxPlayed     = false;
    nVirtualEntity_SetCategory(this, 1);
}

// 0x00476970 - mblGrenade::~mblGrenade()
mblGrenade::~mblGrenade()
{
    m_strBounceMaterial.Free();
    if (m_refBodyNode.targetObject) {
        if (m_refBodyNode.succ) {
            void** pSucc = (void**)m_refBodyNode.succ;
            void** pPred = (void**)m_refBodyNode.pred;
            pSucc[1] = pPred;
            *pPred = pSucc;
            m_refBodyNode.succ = 0;
            m_refBodyNode.pred = 0;
        }
        m_refBodyNode.targetObject = 0;
    }
    if (m_refBodyNode.succ) {
        n_assert_fail("!this->succ", "../../code/nebula2/inc\\util/nnode.h", 0x51);
    }
    nParts_DestroyBase(this);
}

// 0x004769F0 - mblGrenade::Throw(void* pOwnerSoldier)
void mblGrenade::Throw(void* pOwnerSoldier)
{
    m_pOwnerSoldier = pOwnerSoldier;
    if (m_refBodyNode.targetObject) {
        typedef void (__thiscall *SetVisibleFn)(nRoot*, int);
        SetVisibleFn setVis = *(SetVisibleFn*)(*(unsigned char**)m_refBodyNode.targetObject + 0xFC);
        setVis(m_refBodyNode.targetObject, 0);
    }

    if (g_pLocalPlayerHolder && *(void**)((unsigned char*)g_pLocalPlayerHolder + 0x6E4) && m_pOwnerSoldier) {
        void* pLocal = nCrowd_GetLocalSoldier();
        typedef int (__thiscall *GetTeamFn)(void*);
        GetTeamFn getOwnerTeam = *(GetTeamFn*)(*(unsigned char**)m_pOwnerSoldier + 0x170);
        GetTeamFn getLocalTeam = *(GetTeamFn*)(*(unsigned char**)pLocal + 0x170);
        if (getLocalTeam(pLocal) == getOwnerTeam(m_pOwnerSoldier)) {
            unsigned char guiEv[0x70];
            memset(guiEv, 0, sizeof(guiEv));
            nNetEvent_Init(guiEv);
            *(int*)(guiEv + 0x00)           = 4;
            *(int*)(guiEv + 0x3C)           = m_iPartSubType;
            *(unsigned char*)(guiEv + 0x48) = 1;
            *(void**)(guiEv + 0x68)         = nCrowd_GetSelfHandle(this);
            nNetEvent_Pack(guiEv);
            nGui_PushGameEvent(guiEv);
            nNetEvent_Free(guiEv);
        }
    }

    typedef void (__thiscall *VoidFn)(mblGrenade*);
    VoidFn onActivate = *(VoidFn*)(*(unsigned char**)this + 0x25C);
    onActivate(this);
}

// 0x00476B20 - mblGrenade::Trigger(double dTime)
void mblGrenade::Trigger(double dTime)
{
    if (!m_bVisibleArmed && m_refBodyNode.targetObject && m_pOwnerSoldier) {
        typedef const float* (__thiscall *GetPosFn)(void*);
        GetPosFn getOwnerPos = *(GetPosFn*)(*(unsigned char**)m_pOwnerSoldier + 0x11C);
        const float* pfOwnerPos = getOwnerPos(m_pOwnerSoldier);
        const float* pfBodyPos  = &((nCrowdTransformBase*)m_refBodyNode.targetObject)->m_matWorld[12];
        if (nVec3_DistanceTo(pfOwnerPos, pfBodyPos) > g_fGrenadeArmDist) {
            typedef void (__thiscall *SetVisibleFn)(nRoot*, int);
            SetVisibleFn setVis = *(SetVisibleFn*)(*(unsigned char**)m_refBodyNode.targetObject + 0xFC);
            setVis(m_refBodyNode.targetObject, 1);
            m_bVisibleArmed = true;
        }
    }

    if (*(int*)((unsigned char*)g_nGameModeState + 0x54) != 4) {
        if (!m_bBouncePending) {
            m_bBounceFxPlayed = false;
        } else if (!m_bBounceFxPlayed) {
            unsigned int uiMask = MapWeaponTypeMask((unsigned int)m_iPartSubType);
            nGameServer_PlayMaterialImpactFx(m_strBounceMaterial.Get(), uiMask, 0,
                                             m_vImpactPos, m_vImpactNormal);
            m_bBounceFxPlayed = true;
        }
    }

    m_bBouncePending = false;
    UpdatePartBase(dTime);
}

// 0x00476FD0 - mblGrenade::LoadResources()
void mblGrenade::LoadResources()
{
    nKernel_PushCwd(this);
    nRoot* pBody = (nRoot*)nKernel_Lookup("grenade");
    if (m_refBodyNode.targetObject && m_refBodyNode.succ) {
        void** pSucc = (void**)m_refBodyNode.succ;
        void** pPred = (void**)m_refBodyNode.pred;
        pSucc[1] = pPred;
        *pPred = pSucc;
        m_refBodyNode.succ = 0;
        m_refBodyNode.pred = 0;
    }
    m_refBodyNode.targetObject = pBody;
    if (pBody) {
        nRef_LinkNode(&m_refBodyNode, (unsigned char*)pBody + 0x28);
    }
    nKernel_PopCwd();

    if (!m_refBodyNode.targetObject) {
        n_assert_fail("this->targetObject", "../../code/nebula2/inc\\kernel/nref.h", 0xFC);
        n_assert_fail("refBodyNode", "\\Rising Eagle\\code\\nebula2\\src\\crowd\\grenade_main.cc", 0x25);
    }
    nVirtualEntityNode::LoadResources();
}

// 0x00477080 - mblGrenade::SetPhysicsEnabled(bool bEnable)
void mblGrenade::SetPhysicsEnabled(bool bEnable)
{
    nDynamic_SetPhysicsBase(this, bEnable);
    if (!bEnable) {
        m_bVisibleArmed = false;
        return;
    }
    if (m_pAssetInstance) {
        void* pBody = nPhys_FindBodyInInstance(m_pAssetInstance, "grenade_hand");
        if (pBody) {
            nPhys_AttachBody(pBody);
            void* pCfg = nCrowd_GetPhysFilterConfig();
            nPhys_SetCollisionGroup(pBody, *(unsigned int*)((unsigned char*)pCfg + 0xA8));
        }
    }
}

// 0x004770F0 - mblGrenade::OnCollision(int* pContactPair)
void mblGrenade::OnCollision(int* pContactPair)
{
    typedef void (__thiscall *SetMovingFn)(mblGrenade*, int);
    SetMovingFn setMoving = *(SetMovingFn*)(*(unsigned char**)this + 0x1B8);
    setMoving(this, 1);
    m_bBouncePending = true;

    int* pGeoms = (int*)pContactPair[0];
    int iOtherGeom = pGeoms[0];
    // [?] Decomp compares against self geom passed in register/stack; select other geom
    void* pUserData = nPhys_GetGeomUserData(iOtherGeom);
    void* pPhysSrv  = nPhys_GetServerSingleton();

    if (!pUserData || *(void**)((unsigned char*)pUserData + 8) == 0) {
        int iGrp = nPhys_GetGeomGroup(iOtherGeom);
        int iTerrainGrp = *(int*)((unsigned char*)pPhysSrv + 0x9C); // [?]
        if (iGrp == iTerrainGrp) {
            if (*(int*)((unsigned char*)g_nGameModeState + 0x54) != 4) {
                const float* pHitPos = (const float*)pContactPair[1];
                const char* szTerrainMat = nTerrain_GetSurfaceMaterialAt(pHitPos[0], pHitPos[1], pHitPos[2]);
                m_strBounceMaterial.Set(szTerrainMat);
            }
        } else {
            m_strBounceMaterial.Set("SOLDIER");
        }
    } else {
        void* pShape = *(void**)((unsigned char*)pUserData + 8);
        typedef const char* (__thiscall *GetMatFn)(void*);
        GetMatFn getMat = *(GetMatFn*)(*(unsigned char**)pShape + 0xD4);
        m_strBounceMaterial.Set(getMat(pShape));

        int iGlassGrp = *(int*)((unsigned char*)pPhysSrv + 0xAC);
        if (nPhys_GetGeomGroup(iOtherGeom) == iGlassGrp) {
            nPhys_IgnoreContactPair(pGeoms[0], pGeoms[1]);
            const float* pHitPos = (const float*)pContactPair[1];
            nGameServer_ApplyGlassBreakOrImpact(m_pOwnerSoldier, pShape, -1.0f, pHitPos);
            return;
        }
    }

    float fPrevLenSq = m_vImpactPos[0] * m_vImpactPos[0] +
                       m_vImpactPos[1] * m_vImpactPos[1] +
                       m_vImpactPos[2] * m_vImpactPos[2];
    if (fPrevLenSq < 0.0f) fPrevLenSq = 0.0f;
    if (sqrtf(fPrevLenSq) == 0.0f) {
        typedef const float* (__thiscall *GetVelFn)(mblGrenade*);
        typedef void (__thiscall *SetVelFn)(mblGrenade*, float, float, float);
        GetVelFn getVel = *(GetVelFn*)(*(unsigned char**)this + 0x150);
        SetVelFn setVel = *(SetVelFn*)(*(unsigned char**)this + 0x14C);
        const float* pfVel = getVel(this);
        setVel(this, pfVel[0] * g_fGrenadeBounceDamp,
                     pfVel[1] * g_fGrenadeBounceDamp,
                     pfVel[2] * g_fGrenadeBounceDamp);
    }

    const float* pHitPos = (const float*)pContactPair[1];
    m_vImpactPos[0]    = pHitPos[0];
    m_vImpactPos[1]    = pHitPos[1];
    m_vImpactPos[2]    = pHitPos[2];
    m_vImpactNormal[0] = *(const float*)&pContactPair[4];
    m_vImpactNormal[1] = *(const float*)&pContactPair[5];
    m_vImpactNormal[2] = *(const float*)&pContactPair[6];

    int iGrpA = nPhys_GetGeomGroup(pGeoms[0]);
    int iGrpB = nPhys_GetGeomGroup(pGeoms[1]);
    void* pMatPair = nPhys_GetMaterialPair(*(void**)((unsigned char*)pPhysSrv + 0x54), iGrpA, iGrpB);
    nPhys_SetBounceRestitution(pMatPair, 1.0f - m_vImpactNormal[1]);
}
