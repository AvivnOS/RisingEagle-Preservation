// battlehacker_main.cc - mblBattleHacker security grid, hacking & resupply aura reconstruction
// Verified against RisingEagle.exe decompiles:
//   0x0046F310 ctor, 0x0046A6A0 LoadSecurityGrid, 0x0046AE10 CancelActiveHack,
//   0x0046B0E0 OnHackAttemptResult, 0x0046B780 RaycastHackableTarget,
//   0x00469130 UpdateResupplyAura (sibling support/medic soldier class [?]).
// Unverified helper thunks marked [?] / UNVERIFIED.

#include "crowd_combat.h"
#include <math.h>
#include <string.h>

extern void* g_nGuiServer;                                                      // 0x00A6F3E0
extern void* g_nIntersectServer;                                                // 0x00A309EC
extern void* g_pLocalPlayerHolder;                                              // 0x00A26858
extern void* g_pTurretClassHack;                                                // 0x00A26848 [?]
extern double g_dResupplyInterval;                                              // 0x00978288 [?]
extern const char* g_szSecurityGridName;                                        // 0x00978E78 [?]

extern void  nSoldier_ConstructBase(void* pSelf);                               // 0x00499EA0 [?]
extern void  nSoldier_InitSubStruct(void* pSub);                                // 0x0049C550 [?]
extern void  nBattleHacker_InitAnimBlock(mblBattleHacker* pSelf);               // 0x0046E6A0 [?]
extern void  nBattleHacker_InitBounds(float x, float y, float z);               // 0x007FEA00 [?]
extern bool  nSoldier_LoadResourcesBase(mblBattleHacker* pSelf);                // 0x0046C350 [?]
extern void  nKernel_PushCwd(void* pNode);                                      // 0x00404C30 [?]
extern void* nKernel_Lookup(const char* szName);                                // 0x00404270 [?]
extern void  nKernel_PopCwd();                                                  // 0x00405130 [?]
extern void  nBattleHacker_DispatchHackState(mblBattleHacker* pSelf, const unsigned int aEv[12]); // 0x0046CDB0 [?]
extern void  nGameServer_NotifyHackResult(bool bGranted, void* pTarget);        // 0x0083A790 [?]
extern void  nIntersect_SetExcludeNode(void* pServer, void* pNode);             // 0x0052B1A0 [?]
extern bool  nIntersect_RaycastAll(const float origin[3], const float dir[3],
                                   NArray<void*>* pOutHits, float fRange, int iFlags); // 0x0052B0F0 [?]
extern void  nIntersect_ClearExclusions(void* pServer);                         // 0x00527B40 [?]
extern void* nBattleHacker_GetRayHitEntry(mblBattleHacker* pSelf, int iIdx);    // 0x0046B540 [?]
extern int   nGame_GetFriendlyTeamId(int iTeamId);                              // 0x007F1F30 [?]
extern void  nGameServer_CollectSoldiersInRadius(const float pos[3], float fRadius,
                                                 int iTeamId, NArray<void*>* pOut, int iFlags); // 0x00814E40 [?]
extern bool  nSoldier_CheckNeedsAmmo(void* pSoldier);                           // 0x00492A30 [?]
extern void* nCrowd_GetLocalSoldier();                                          // 0x00468680 [?]

// 0x0046F310 - mblBattleHacker::mblBattleHacker()
mblBattleHacker::mblBattleHacker()
{
    nSoldier_ConstructBase(this);
    nSoldier_InitSubStruct(this); // [?] two sub-object inits in decomp
    nSoldier_InitSubStruct(this);

    m_iField216C = 0;
    m_arrGridNodes.Init(0x10);
    m_iField218C = 0;
    m_bHackingActive = false;
    m_pHackTarget = 0;
    m_ptSecurityGrid = 0;

    m_arrHackLinks.Init(0x10);
    m_arrRayHits.Init(0x10);
    nBattleHacker_InitAnimBlock(this);

    m_strHackSound.Init();
    m_iField2164 = 0;
    m_bFlag2168  = false;
    m_iField21DC = 0;
    m_bGridFlagA = true;
    m_bGridFlagB = true;

    m_fGridParamA = 0.05236f; // 0x3D567750 (~3 deg in rad)
    m_fGridParamB = 1.0f;     // 0x3F800000
    m_fGridParamC = 7.0f;     // 0x40E00000
    m_fGridParamD = 500.0f;   // 0x43FA0000

    m_bFlag2128 = false;
    m_bFlag2129 = false;
    m_bFlag212A = false;
    m_iField212C = 0;
    m_bFlag2130 = false;

    // Class ID = 7 (BattleHacker) at soldier offset +0x644 (0x191 dwords), role=8 at +0x3E8
    *(int*)((unsigned char*)this + 0x644)   = 7;
    *(short*)((unsigned char*)this + 0x1D28) = 2;
    *((unsigned char*)this + 0x3E8)         = 8;
    nBattleHacker_InitBounds(-1.0f, -1.0f, -1.0f);
}

// 0x0046A6A0 - mblBattleHacker::LoadSecurityGrid()
bool mblBattleHacker::LoadSecurityGrid()
{
    if (!nSoldier_LoadResourcesBase(this)) return false;

    if (!m_ptSecurityGrid) {
        nKernel_PushCwd(this);
        m_ptSecurityGrid = nKernel_Lookup(g_szSecurityGridName);
        nKernel_PopCwd();
        if (!m_ptSecurityGrid) {
            n_assert_fail("m_ptSecurityGrid",
                          "\\Rising Eagle\\code\\nebula2\\src\\crowd\\battlehacker_main.cc", 0x34);
            return false;
        }

        // Detach security grid from parent scene list and bind back-pointer at +0x294
        unsigned char* pGrid = (unsigned char*)m_ptSecurityGrid;
        void** pSucc = *(void***)(pGrid + 4);
        if (pSucc) {
            void** pPred = *(void***)(pGrid + 8);
            pSucc[1] = pPred;
            *pPred = pSucc;
            *(void**)(pGrid + 4) = 0;
            *(void**)(pGrid + 8) = 0;
        }
        *(void**)(pGrid + 0x34) = 0;
        *(void**)(pGrid + 0x294) = this;
    }
    return true;
}

// 0x0046AE10 - mblBattleHacker::CancelActiveHack(unsigned short* pOutAction)
void mblBattleHacker::CancelActiveHack(unsigned short* pOutAction)
{
    unsigned char guiEv[0x70];
    memset(guiEv, 0, sizeof(guiEv));
    nNetEvent_Init(guiEv);

    if (m_bHackingActive) {
        // Play abort sound (NStr at +0x21B8)
        NStr* pStopSnd = (NStr*)((unsigned char*)this + 0x21B8);
        unsigned char sndTmp[0x18];
        nSound_CreateOrPlay3D(sndTmp, pStopSnd->Get(), 3, this, 0, 0, 0);

        if (m_pHackTarget) {
            typedef int (__thiscall *GetTeamFn)(nVirtualEntityNode*);
            GetTeamFn getTeam = *(GetTeamFn*)(*(unsigned char**)m_pHackTarget + 0x170);
            if (getTeam(m_pHackTarget) != m_iField3C4) {
                nGameServer_NotifyHackResult(!m_bHackSilent, m_pHackTarget);
            }
            m_pHackTarget->m_iField3C0 = 0;
            m_pHackTarget = 0;
        }

        m_bHackingActive = false;

        if (!pOutAction) {
            // Queue action event 0x17 (cancel hack) from soldier event block at +0x1DD4
            unsigned int* pEv = (unsigned int*)((unsigned char*)this + 0x1DD4);
            pEv[0] = 1;
            pEv[1] = 0x20;
            *(unsigned short*)((unsigned char*)this + 0x1DF8) = 0x17;
            nBattleHacker_DispatchHackState(this, pEv);
        } else {
            *pOutAction = 0x17;
        }

        if (*((unsigned char*)this + 0x2BC) == 1) {
            *(int*)(guiEv + 0x00) = 0x25;
            if (!g_nGuiServer) {
                n_assert_fail("Singleton", "../../code/nebula2/inc\\gui/nguiserver.h", 0x44A);
            }
            nGui_PushGameEvent(guiEv);
        }
        m_bHackPendingVoice = false;
    }

    nNetEvent_Free(guiEv);
}

// 0x0046B0E0 - mblBattleHacker::OnHackAttemptResult(bool bGranted)
void mblBattleHacker::OnHackAttemptResult(bool bGranted)
{
    unsigned char guiEv[0x70];
    memset(guiEv, 0, sizeof(guiEv));
    nNetEvent_Init(guiEv);

    if (*((unsigned char*)this + 0x2BC) == 1) {
        *(int*)(guiEv + 0x00)           = 0x39;
        *(unsigned char*)(guiEv + 0x48) = bGranted ? 1 : 0;

        unsigned short usStatus = 1;
        if (m_pHackTarget) {
            void* pCls = *(void**)((unsigned char*)m_pHackTarget + 0x30);
            while (pCls) {
                if (pCls == g_pTurretClassHack) {
                    if (m_pHackTarget->m_fHealth <= 0.0f) usStatus = 0;
                    break;
                }
                pCls = *(void**)((unsigned char*)pCls + 0x34);
            }
        }
        *(unsigned short*)(guiEv + 0x62) = usStatus;

        if (!g_nGuiServer) {
            n_assert_fail("Singleton", "../../code/nebula2/inc\\gui/nguiserver.h", 0x44A);
        }
        nGui_PushGameEvent(guiEv);

        const char* szVoice = 0;
        if (bGranted) {
            if (m_bHackPendingVoice) szVoice = "misc/access_granted";
        } else {
            szVoice = "misc/access_denied";
        }
        if (szVoice) {
            unsigned char sndTmp[0x18];
            nSound_CreateOrPlay3D(sndTmp, szVoice, 3, this, 0, 0, 0);
        }
    }

    m_bHackPendingVoice = false;
    nGameServer_NotifyHackResult(bGranted, m_pHackTarget);
    nNetEvent_Free(guiEv);
}

// 0x0046B780 - mblBattleHacker::RaycastHackableTarget()
void* mblBattleHacker::RaycastHackableTarget()
{
    m_arrRayHits.numElements = 0;

    if (!g_nIntersectServer) {
        n_assert_fail("Singleton", "../../code/nebula2/inc\\intersect/nintersectserver.h", 0xE3);
    }

    typedef void*        (__thiscall *GetModelFn)(mblBattleHacker*);
    typedef const float* (__thiscall *GetCamMatFn)(mblBattleHacker*);
    GetModelFn  getModel  = *(GetModelFn*)(*(unsigned char**)this + 0x204);
    GetCamMatFn getCamMat = *(GetCamMatFn*)(*(unsigned char**)this + 0x11C);

    nIntersect_SetExcludeNode(g_nIntersectServer, getModel(this));

    const float* pfCam = getCamMat(this);
    float rayDir[3] = { -pfCam[8], -pfCam[9], -pfCam[10] };
    const float* pfOrigin = &pfCam[12];

    nVirtualEntityNode* pCandidate = 0;
    if (nIntersect_RaycastAll(pfOrigin, rayDir, &m_arrRayHits, 60.0f, 1)) { // 0x42700000 == 60.0f
        for (int i = 0; i < m_arrRayHits.numElements; ++i) {
            unsigned char* pHit = (unsigned char*)nBattleHacker_GetRayHitEntry(this, i);
            void* pShape = *(void**)pHit;
            if (!pShape) break;
            int iLayer = *(int*)((unsigned char*)pShape + 0x108);
            if (iLayer == 0 || iLayer == -1) {
                typedef nVirtualEntityNode* (__thiscall *GetOwnerFn)(void*);
                GetOwnerFn getOwner = *(GetOwnerFn*)(*(unsigned char**)pShape + 0xC0);
                pCandidate = getOwner(pShape);

                const float* pfHitPos = (const float*)(pHit + 8);
                float dx = pfOrigin[0] - pfHitPos[0];
                float dy = pfOrigin[1] - pfHitPos[1];
                float dz = pfOrigin[2] - pfHitPos[2];
                float d2 = dx * dx + dy * dy + dz * dz;
                if (d2 < 0.0f) d2 = 0.0f;
                if (sqrtf(d2) > pCandidate->m_fCullDistance) {
                    pCandidate = 0;
                }
                break;
            }
        }
    }

    nIntersect_ClearExclusions(g_nIntersectServer);

    if (pCandidate) {
        typedef bool (__thiscall *CanBeHackedFn)(nVirtualEntityNode*, mblBattleHacker*);
        typedef bool (__thiscall *IsLockedFn)(nVirtualEntityNode*);
        CanBeHackedFn canHack = *(CanBeHackedFn*)(*(unsigned char**)pCandidate + 0x1D8);
        if (canHack(pCandidate, this)) {
            IsLockedFn isLocked = *(IsLockedFn*)(*(unsigned char**)pCandidate + 0x228);
            if (!isLocked(pCandidate)) return pCandidate;
        }
    }
    return 0;
}

// 0x00469130 - Sibling support/medic soldier resupply aura [?]
void mblBattleHacker::UpdateResupplyAura()
{
    NArray<void*>* pArrNearby = (NArray<void*>*)((unsigned char*)this + 0x2190);
    pArrNearby->numElements = 0;
    int iFriendlyTeam = nGame_GetFriendlyTeamId(m_iField3C4);
    nGameServer_CollectSoldiersInRadius(&m_matWorld[12], 3.0f, iFriendlyTeam, pArrNearby, 3); // 0x40400000 == 3.0f

    for (int i = 0; i < pArrNearby->numElements; ++i) {
        void* pAlly = pArrNearby->elements[i];
        if (!nSoldier_CheckNeedsAmmo(pAlly)) continue;

        if (!g_nTimeServer) {
            n_assert_fail("0 != Singleton", "../../code/nebula2/inc\\kernel/ntimeserver.h", 0x5D);
        }
        *(double*)((unsigned char*)pAlly + 0x578) = nTimeServer_GetTime() + g_dResupplyInterval;

        if (g_pLocalPlayerHolder && *(void**)((unsigned char*)g_pLocalPlayerHolder + 0x6E4) == pAlly) {
            if (!nGame_IsClientOrLocal()) {
                unsigned char sndTmp[0x18];
                void* pInst = nSound_CreateOrPlay3D(sndTmp, "weapons/resupply_loop", 1,
                                                    nCrowd_GetLocalSoldier(), 0, 0, 0);
                nAudio_RegisterInstance(pInst);
            }
        }
    }
}
