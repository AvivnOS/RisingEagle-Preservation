// airburst_main.cc - mblAirburst 40mm airburst grenade reconstruction
// Verified against RisingEagle.exe decompiles:
//   0x00477490 ctor, 0x004774E0 dtor, 0x00477540 Launch,
//   0x00477660 Trigger, 0x00477810 LoadResources, 0x004778C0 SetPhysicsEnabled.
// Unverified helper thunks marked [?] / UNVERIFIED.

#include "crowd_ordnance.h"

extern void* g_nIntersectServer;                                                // 0x00A309EC
extern void  nKernel_PushCwd(void* pNode);                                      // 0x00404C30 [?]
extern void* nKernel_Lookup(const char* szName);                                // 0x00404270 [?]
extern void  nKernel_PopCwd();                                                  // 0x00405130 [?]
extern void  nRef_LinkNode(void* pRefNode, void* pTargetList);                  // 0x00403CD0 [?]
extern void  nParts_DestroyBase(mblParts* pSelf);                               // 0x0049E000 [?]
extern void  nDynamic_SetPhysicsBase(nDynamicNode* pSelf, bool bEnable);        // 0x004B1120 [?]
extern void* nPhys_FindBodyInInstance(void* pInst, const char* szName);         // 0x0088A1C0 [?]
extern void* nPhys_GetModelTransform(void* pPhysModel);                         // 0x0084E350 [?]
extern void  nPhys_SetBodyOrientation(void* pBody, void* pMat);                 // 0x008699F0 [?]
extern void  nPhys_AttachBody(void* pBody);                                     // 0x004D2300 [?]
extern void* nCrowd_GetPhysFilterConfig();                                      // 0x00471A20 [?]
extern void  nPhys_SetCollisionGroup(void* pBody, unsigned int uiGroup);        // 0x0084E400 [?]
extern void  nVec3_BuildOrthogonalUp(float outUp[3], const float dir[3]);       // 0x00471810 [?]
extern float nVec3_DistanceTo(const float a[3], const float b[3]);              // 0x0046A5B0 [?]
extern void  nIntersect_ExcludeNode(void* pServer, void* pNode);                // 0x0052B150 [?]
extern void  nIntersect_ClearExclusions(void* pServer);                         // 0x00527B40 [?]
extern void  nGameServer_ApplyDamageOrHit(void* pAttacker, void* pVictim, int iWeaponId,
                                          int iMode, const float hitPos[3], const float hitNorm[3],
                                          int iAgeTicks, const char* szTag);    // 0x008378C0 [?]

extern float g_fAirburstArmDist;                                                // 0x0097A7C0 [?]

// 0x00477490 - mblAirburst::mblAirburst()
mblAirburst::mblAirburst()
{
    m_refBodyNode.succ = 0;
    m_refBodyNode.pred = 0;
    m_refBodyNode.ptr  = 0;
    m_refBodyNode.targetObject = 0;

    m_bDetonatePending    = false;
    m_bVisibleArmed       = false;
    m_fLaunchSpeed        = 40.0f; // 0x42200000
    m_ucPhysCollisionFlag = 1;
}

// 0x004774E0 - mblAirburst::~mblAirburst()
mblAirburst::~mblAirburst()
{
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

// 0x00477540 - mblAirburst::Launch(...)
void mblAirburst::Launch(const float vDir[3], void* pOwner, int iWeaponId)
{
    if (!m_pPhysModel) {
        n_assert_fail("phModel", "\\Rising Eagle\\code\\nebula2\\src\\crowd\\airburst_main.cc", 0x23);
    }
    void* pMat = nPhys_GetModelTransform(m_pPhysModel);
    float up[3];
    nVec3_BuildOrthogonalUp(up, vDir);
    float lookMat[16];
    mblSpiderCharge::BuildLookAtMatrix(lookMat, vDir, up);
    nPhys_SetBodyOrientation(*(void**)((unsigned char*)m_pPhysModel + 0x28), pMat);

    if (m_refBodyNode.targetObject) {
        typedef void (__thiscall *SetVisibleFn)(nRoot*, int);
        SetVisibleFn setVis = *(SetVisibleFn*)(*(unsigned char**)m_refBodyNode.targetObject + 0xFC);
        setVis(m_refBodyNode.targetObject, 0);
    }

    typedef void (__thiscall *SetVelFn)(mblAirburst*, float, float, float);
    SetVelFn setVel = *(SetVelFn*)(*(unsigned char**)this + 0x14C);
    setVel(this, m_fLaunchSpeed * vDir[0], m_fLaunchSpeed * vDir[1], m_fLaunchSpeed * vDir[2]);

    m_pOwnerSoldier = pOwner;
    m_iWeaponId     = iWeaponId;

    typedef void (__thiscall *VoidFn)(mblAirburst*);
    VoidFn onActivate = *(VoidFn*)(*(unsigned char**)this + 0x25C);
    onActivate(this);
}

// 0x00477660 - mblAirburst::Trigger()
void mblAirburst::Trigger()
{
    if (!m_bVisibleArmed && m_refBodyNode.targetObject && m_pOwnerSoldier) {
        typedef const float* (__thiscall *GetPosFn)(void*);
        GetPosFn getOwnerPos = *(GetPosFn*)(*(unsigned char**)m_pOwnerSoldier + 0x11C);
        const float* pfOwnerPos = getOwnerPos(m_pOwnerSoldier);
        const float* pfBodyPos  = &((nCrowdTransformBase*)m_refBodyNode.targetObject)->m_matWorld[12];
        if (nVec3_DistanceTo(pfOwnerPos, pfBodyPos) > g_fAirburstArmDist) {
            typedef void (__thiscall *SetVisibleFn)(nRoot*, int);
            SetVisibleFn setVis = *(SetVisibleFn*)(*(unsigned char**)m_refBodyNode.targetObject + 0xFC);
            setVis(m_refBodyNode.targetObject, 1);
            m_bVisibleArmed = true;
        }
    }

    if (m_bDetonatePending) {
        if (!g_nIntersectServer) {
            n_assert_fail("Singleton", "../../code/nebula2/inc\\intersect/nintersectserver.h", 0xE3);
        }
        nIntersect_ExcludeNode(g_nIntersectServer, m_refBodyNode.targetObject);
        int iAgeTicks = *(int*)((unsigned char*)g_nGameServerPtr + 0x604) - m_iSpawnSessionId;
        nGameServer_ApplyDamageOrHit(m_pOwnerSoldier, m_refBodyNode.targetObject, m_iWeaponId, 1,
                                     m_vImpactPos, m_vImpactNormal, iAgeTicks, "Airburst");
        if (!g_nIntersectServer) {
            n_assert_fail("Singleton", "../../code/nebula2/inc\\intersect/nintersectserver.h", 0xE3);
        }
        nIntersect_ClearExclusions(g_nIntersectServer);
        m_fHealth = 0.0f;

        typedef void (__thiscall *VoidFn)(mblAirburst*);
        VoidFn onFinish = *(VoidFn*)(*(unsigned char**)this + 0x260);
        onFinish(this);
        m_bDetonatePending = false;
    }
}

// 0x00477810 - mblAirburst::LoadResources()
void mblAirburst::LoadResources()
{
    nKernel_PushCwd(this);
    nRoot* pBody = (nRoot*)nKernel_Lookup("airburstgrenade");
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
        n_assert_fail("refBodyNode", "\\Rising Eagle\\code\\nebula2\\src\\crowd\\airburst_main.cc", 0x38);
    }
    nVirtualEntityNode::LoadResources();
}

// 0x004778C0 - mblAirburst::SetPhysicsEnabled(bool bEnable)
void mblAirburst::SetPhysicsEnabled(bool bEnable)
{
    nDynamic_SetPhysicsBase(this, bEnable);
    if (!bEnable) {
        m_bVisibleArmed = false;
        return;
    }
    if (m_pAssetInstance) {
        m_pPhysModel = nPhys_FindBodyInInstance(m_pAssetInstance, "grenade40mm_geometry");
        if (!m_pPhysModel) {
            n_assert_fail("phModel", "\\Rising Eagle\\code\\nebula2\\src\\crowd\\airburst_main.cc", 0x58);
        }
        if (m_pPhysModel) {
            nPhys_AttachBody(m_pPhysModel);
            void* pCfg = nCrowd_GetPhysFilterConfig();
            nPhys_SetCollisionGroup(m_pPhysModel, *(unsigned int*)((unsigned char*)pCfg + 0xA8));
        }
    }
}
