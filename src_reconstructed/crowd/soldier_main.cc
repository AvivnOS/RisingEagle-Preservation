// soldier_main.cc - mblSoldier stance physics, camera lerp, and weapon-visual guard reconstruction
// Verified against RisingEagle.exe decompiles:
//   0x00499EA0 ctor, 0x00492890 CheckWeaponVisuals, 0x00495BC0 EnablePhysique,
//   0x004969C0 ChangeModelPosition, 0x00496E60 ReverceChangeStyle.
// Unverified helper thunks marked [?] / UNVERIFIED.

#include "crowd_world.h"
#include <string.h>

extern void*  g_nVariableServer;                                                // 0x00A30948
extern void*  g_nGameModeState;                                                 // 0x00A21F8C
extern double g_dStanceLerpFast;                                                // 0x00978278 [?]
extern double g_dStanceLerpSlow;                                                // 0x00978290 [?]
extern unsigned char g_aGlobalStanceGuiEv[0x70];                                // 0x00A26948 [?]

extern void*  nKernel_FindClass(const char* szName);                            // 0x00404700 [?]
extern int    nVarServer_GetHandleByName(const char* szName);                   // 0x00519E20 [?]
extern void   nSoldier_InitProfiler(const char* szName, int iMode);             // 0x0041B5A0 [?]
extern void   nSoldier_ResetDefaults(mblSoldier* pSelf);                        // 0x00495050 [?]
extern void   nDynamic_SetPhysicsBase(nDynamicNode* pSelf, bool bEnable);       // 0x004B1120 [?]
extern void*  nPhys_FindBodyInInstance(void* pInst, const char* szName);        // 0x0088A1C0 [?]
extern void   nPhys_AttachBody(void* pBody);                                    // 0x004D2300 [?]
extern void*  nCrowd_GetPhysFilterConfig();                                     // 0x00471A20 [?]
extern void   nPhys_SetCollisionGroup(void* pBody, unsigned int uiGroup);       // 0x0084E400 [?]
extern void   nPhys_RemoveBodyFromSpace(void* pBody);                           // 0x0084C6D0 [?]
extern void   nPhys_AddBodyToSpace(void* pSpace, void* pBody, int iFlags);      // 0x0084C510 [?]
extern void*  nPhys_GetRigidBody(void* pBody);                                  // 0x00890020 [?]
extern void   nPhys_DisableRigidBody(void* pRigid);                             // 0x0086A110 [?]
extern void   nPhys_GetLinearVelocity(void* pRigid, float outVel[3]);           // 0x00869800 [?]
extern void   nPhys_SetLinearVelocity(void* pRigid, float vx, float vy, float vz); // 0x00869C50 [?]
extern void*  nPhys_GetBodyTransform(void* pBody);                              // 0x0084E350 [?]
extern void   nSoldier_CopyBodyPose(void* pDstMat, void* pSrcMat);              // 0x0048CD40 [?]
extern void   nSoldier_SetMoveSpeedMode(mblSoldier* pSelf, int iMode);          // 0x0048CE00 [?]
extern void   nSoldier_SyncStancePhysBounds(mblSoldier* pSelf);                 // 0x00483C50 [?]
extern void   nSoldier_ApplyVelocityVec(float vx, float vy, float vz);          // 0x00491670 [?]
extern void*  nSoldier_GetCamKey(mblSoldier* pSelf, int iIdx);                  // 0x00494DF0 [?]

void* mblSoldier::m_pWeaponClass       = 0; // 0x00A26940
int   mblSoldier::m_iTickTimeVarHandle = 0; // 0x00A26944

static const float kCrouchEyeY = 1.08f; // 0x3F8A3D71
static const float kStandEyeY  = 1.68f; // 0x3FD70A3D
static const float kProneEyeY  = 0.30f; // 0x3E99999A

// 0x00499EA0 - mblSoldier::mblSoldier()
mblSoldier::mblSoldier()
{
    nSoldier_InitProfiler("anim logic FSM", 3);
    nSoldier_InitProfiler("ping Server Sync", 1);

    m_iField560 = 0;
    m_arr564.Init(0x10);
    m_strPlayerName.Init();
    m_strClanTag.Init();

    m_fEyeHeight = 1.5f; // 0x3FC00000
    m_refTerrain.Init("/usr/level/terrain");

    m_pActivePhysBody = 0;
    m_pStandBody      = 0;
    m_pCrouchBody     = 0;
    m_pProneBody      = 0;
    m_vCamOffset[0] = m_vCamOffset[1] = m_vCamOffset[2] = 0.0f;

    m_sTeamRole = 4;
    for (int i = 0; i < 4; ++i) m_arrCamTracks[i].Init(0x10);

    m_refLevelRoot.Init("/usr/level");

    m_fMaxViewDist    = 1000.0f; // 0x447A0000
    m_dLastDamageTime = -1.0;

    nSoldier_ResetDefaults(this);

    m_pWeaponClass    = nKernel_FindClass("mblweapon");
    m_iEntityCategory = 3;
    if (!g_nVariableServer) {
        n_assert_fail("Singleton", "../../code/nebula2/inc\\variable/nvariableserver.h", 0x6F);
    }
    m_iTickTimeVarHandle = nVarServer_GetHandleByName("ticktime");
}

// 0x00492890 - mblSoldier::CheckWeaponVisuals(unsigned char ucSlotBit, bool bEnable)
void mblSoldier::CheckWeaponVisuals(unsigned char ucSlotBit, bool bEnable)
{
    unsigned char ucBit = (unsigned char)(1u << (ucSlotBit & 0x1F));
    if (bEnable) m_ucWeaponVisMask |= ucBit;
    else         m_ucWeaponVisMask &= (unsigned char)(~ucBit);

    bool bSeen = false;
    for (unsigned int uMask = 1; uMask < 0x100; uMask <<= 1) {
        if ((uMask & (unsigned int)m_ucWeaponVisMask) != 0) {
            if (bSeen) {
                n_assert_fail("CheckWeaponVisuals()",
                              "\\Rising Eagle\\code\\nebula2\\src\\crowd\\soldier_main.cc", 0x15D2);
                return;
            }
            bSeen = true;
        }
    }
}

// 0x00495BC0 - mblSoldier::EnablePhysique(bool bEnable)
void mblSoldier::EnablePhysique(bool bEnable)
{
    if (bEnable && *((unsigned char*)this + 0xD0) == 0) {
        typedef void (__thiscall *InitResFn)(mblSoldier*);
        InitResFn initRes = *(InitResFn*)(*(unsigned char**)this + 0x18);
        initRes(this);
    }

    nDynamic_SetPhysicsBase(this, bEnable);
    if (!bEnable) {
        m_pProneBody      = 0;
        m_pCrouchBody     = 0;
        m_pStandBody      = 0;
        m_pActivePhysBody = 0;
        return;
    }

    if (m_pAssetInstance) {
        m_pStandBody      = nPhys_FindBodyInInstance(m_pAssetInstance, "stand");
        m_pActivePhysBody = m_pStandBody;
        if (m_pStandBody && *(void**)((unsigned char*)m_pStandBody + 0x0C) == 0) {
            n_assert_fail("modelBody->mSpace",
                          "\\Rising Eagle\\code\\nebula2\\src\\crowd\\soldier_main.cc", 0x144);
        }
        m_pCrouchBody = nPhys_FindBodyInInstance(m_pAssetInstance, "crouch");
        m_pProneBody  = nPhys_FindBodyInInstance(m_pAssetInstance, "prone");
        if (!m_pActivePhysBody) return;

        nPhys_AttachBody(m_pActivePhysBody);
        nPhys_AttachBody(m_pCrouchBody);
        nPhys_AttachBody(m_pProneBody);

        unsigned int uiSoldierGrp = *(unsigned int*)((unsigned char*)nCrowd_GetPhysFilterConfig() + 0x9C);
        nPhys_SetCollisionGroup(m_pStandBody,  uiSoldierGrp);
        nPhys_SetCollisionGroup(m_pCrouchBody, uiSoldierGrp);
        nPhys_SetCollisionGroup(m_pProneBody,  uiSoldierGrp);
    }

    if (m_pActivePhysBody) {
        nPhys_RemoveBodyFromSpace(m_pCrouchBody);
        nPhys_DisableRigidBody(nPhys_GetRigidBody(m_pCrouchBody));
        nPhys_RemoveBodyFromSpace(m_pProneBody);
        nPhys_DisableRigidBody(nPhys_GetRigidBody(m_pProneBody));
        nSoldier_SetMoveSpeedMode(this, 0);
    }
}

// 0x004969C0 - mblSoldier::ChangeModelPosition(short sNewStance)
void mblSoldier::ChangeModelPosition(short sNewStance)
{
    if (!m_pActivePhysBody || sNewStance == m_sCurStance) return;

    m_bStanceTransitioning = true;
    if (!g_nTimeServer) {
        n_assert_fail("0 != Singleton", "../../code/nebula2/inc\\kernel/ntimeserver.h", 0x5D);
    }
    m_dStanceChangeTime = nTimeServer_GetTime();

    void* pSpace = *(void**)((unsigned char*)m_pActivePhysBody + 0x0C);
    float vel[3] = { 0.0f, 0.0f, 0.0f };
    nPhys_GetLinearVelocity(nPhys_GetRigidBody(m_pActivePhysBody), vel);

    m_arrCamTracks[1].numElements = 0;
    unsigned char* pKey0 = (unsigned char*)nSoldier_GetCamKey(this, 0);
    *(double*)(pKey0 + 0x00) = 0.0;
    *(float*)(pKey0 + 0x08)  = 0.0f;
    *(float*)(pKey0 + 0x0C)  = 0.0f;
    *(float*)(pKey0 + 0x10)  = 0.0f;
    *(float*)(pKey0 + 0x14)  = 1.0f;

    void* pNewBody = 0;
    float fTargetY = kStandEyeY;
    double dDur    = g_dStanceLerpFast;

    if (sNewStance == 0) {
        pNewBody = m_pCrouchBody;
        fTargetY = kCrouchEyeY;
    } else if (sNewStance == 1) {
        pNewBody = m_pStandBody;
        fTargetY = kStandEyeY;
        if (m_sPrevStance == 2) dDur = g_dStanceLerpSlow;
    } else if (sNewStance == 2) {
        pNewBody = m_pProneBody;
        fTargetY = kProneEyeY;
        if (m_sPrevStance == 1) dDur = g_dStanceLerpSlow;
    }

    if (pNewBody) {
        nPhys_SetLinearVelocity(nPhys_GetRigidBody(m_pActivePhysBody), 0.0f, 0.0f, 0.0f);
        nPhys_DisableRigidBody(nPhys_GetRigidBody(m_pActivePhysBody));
        m_sCurStance = sNewStance;
        nSoldier_CopyBodyPose(nPhys_GetBodyTransform(pNewBody), nPhys_GetBodyTransform(m_pActivePhysBody));
        nPhys_RemoveBodyFromSpace(m_pActivePhysBody);
        m_pActivePhysBody = pNewBody;
        nPhys_AddBodyToSpace(pSpace, m_pActivePhysBody, 0);
        nPhys_SetLinearVelocity(nPhys_GetRigidBody(m_pActivePhysBody), vel[0], vel[1], vel[2]);

        m_bStanceLerpDone = false;
        unsigned char* pKey1 = (unsigned char*)nSoldier_GetCamKey(this, 1);
        *(double*)(pKey1 + 0x00) = m_dStanceChangeTime;
        *(float*)(pKey1 + 0x08)  = m_vCamOffset[0];
        *(float*)(pKey1 + 0x0C)  = m_vCamOffset[1];
        *(float*)(pKey1 + 0x10)  = m_vCamOffset[2];
        *(float*)(pKey1 + 0x14)  = 1.0f;

        unsigned char* pKey2 = (unsigned char*)nSoldier_GetCamKey(this, 2);
        *(double*)(pKey2 + 0x00) = m_dStanceChangeTime + dDur;
        *(float*)(pKey2 + 0x08)  = 0.0f;
        *(float*)(pKey2 + 0x0C)  = fTargetY;
        *(float*)(pKey2 + 0x10)  = 0.0f;
        *(float*)(pKey2 + 0x14)  = 1.0f;
    }

    if (*(void**)((unsigned char*)m_pActivePhysBody + 0x0C) == 0) {
        n_assert_fail("modelBody->mSpace",
                      "\\Rising Eagle\\code\\nebula2\\src\\crowd\\soldier_main.cc", 0x53C);
    }
    nSoldier_SyncStancePhysBounds(this);

    typedef void (__thiscall *OnStanceChangedFn)(mblSoldier*, short);
    OnStanceChangedFn onStance = *(OnStanceChangedFn*)(*(unsigned char**)this + 0x280);
    onStance(this, sNewStance);
}

// 0x00496E60 - mblSoldier::ReverceChangeStyle()
void mblSoldier::ReverceChangeStyle()
{
    if (!m_pActivePhysBody || m_sCurStance == m_sPrevStance) return;

    float vel[3] = { 0.0f, 0.0f, 0.0f };
    nPhys_GetLinearVelocity(nPhys_GetRigidBody(m_pActivePhysBody), vel);
    nPhys_SetLinearVelocity(nPhys_GetRigidBody(m_pActivePhysBody), 0.0f, 0.0f, 0.0f);
    nPhys_DisableRigidBody(nPhys_GetRigidBody(m_pActivePhysBody));

    void* pSpace = *(void**)((unsigned char*)m_pActivePhysBody + 0x0C);
    m_sCurStance           = m_sPrevStance;
    m_bStanceTransitioning = false;
    nPhys_RemoveBodyFromSpace(m_pActivePhysBody);

    void* pRestoreBody = 0;
    float fEyeY = kStandEyeY;
    if (m_sCurStance == 0)      { pRestoreBody = m_pCrouchBody; fEyeY = kCrouchEyeY; }
    else if (m_sCurStance == 1) { pRestoreBody = m_pStandBody;  fEyeY = kStandEyeY;  }
    else if (m_sCurStance == 2) { pRestoreBody = m_pProneBody;  fEyeY = kProneEyeY;  }

    if (pRestoreBody) {
        nSoldier_CopyBodyPose(nPhys_GetBodyTransform(pRestoreBody), nPhys_GetBodyTransform(m_pActivePhysBody));
        m_pActivePhysBody = pRestoreBody;

        unsigned char* pKey1 = (unsigned char*)nSoldier_GetCamKey(this, 1);
        *(double*)(pKey1 + 0x00) = m_dStanceChangeTime;
        *(float*)(pKey1 + 0x08)  = m_vCamOffset[0];
        *(float*)(pKey1 + 0x0C)  = m_vCamOffset[1];
        *(float*)(pKey1 + 0x10)  = m_vCamOffset[2];
        *(float*)(pKey1 + 0x14)  = 1.0f;

        unsigned char* pKey2 = (unsigned char*)nSoldier_GetCamKey(this, 2);
        *(double*)(pKey2 + 0x00) = m_dStanceChangeTime + g_dStanceLerpFast;
        *(float*)(pKey2 + 0x08)  = 0.0f;
        *(float*)(pKey2 + 0x0C)  = fEyeY;
        *(float*)(pKey2 + 0x10)  = 0.0f;
        *(float*)(pKey2 + 0x14)  = 1.0f;
    }

    if (*(int*)((unsigned char*)g_nGameModeState + 0x54) != 4) {
        *(int*)(g_aGlobalStanceGuiEv + 0x00)   = 0x30;
        *(int*)(g_aGlobalStanceGuiEv + 0x3C)   = (int)(unsigned short)m_sCurStance;
        *(void**)(g_aGlobalStanceGuiEv + 0x4C) = this;
        nNetEvent_Pack(g_aGlobalStanceGuiEv);
        nGui_PushGameEvent(g_aGlobalStanceGuiEv);
    }

    nPhys_AddBodyToSpace(pSpace, m_pActivePhysBody, 0);
    if (*(void**)((unsigned char*)m_pActivePhysBody + 0x0C) == 0) {
        n_assert_fail("modelBody->mSpace",
                      "\\Rising Eagle\\code\\nebula2\\src\\crowd\\soldier_main.cc", 0x636);
    }
    nSoldier_SyncStancePhysBounds(this);
    nSoldier_SetMoveSpeedMode(this, m_iMoveStyle);
    nPhys_SetLinearVelocity(nPhys_GetRigidBody(m_pActivePhysBody), vel[0], vel[1], vel[2]);
}
