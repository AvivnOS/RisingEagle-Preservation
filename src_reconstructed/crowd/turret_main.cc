// turret_main.cc - mblTurret automated/hackable defense turret reconstruction
// Verified against RisingEagle.exe decompiles:
//   0x0047CC50 ctor, 0x0047CFA0 dtor, 0x00478D30 LookupWeaponTemplate,
//   0x0047A300 UpdateAimInterpolation, 0x0047A710 ForceSelfDestruct,
//   0x0047A800 OnApplyDamage, 0x0047B780 EquipTurretWeapons,
//   0x0047DFF0 ResetTurretState, 0x0047EDB0 HandleHackCommand.
// Unverified helper thunks marked [?] / UNVERIFIED.

#include "crowd_combat.h"
#include <stdlib.h>
#include <string.h>
#include <time.h>

extern void* g_nIntersectServer;                                                // 0x00A309EC
extern void* g_nSceneServer;                                                    // 0x00A30950
extern void* g_pShapeNodeClassTurret;                                           // 0x00A30954
extern void* g_pWeaponClassTurret;                                              // 0x00A26850
extern void* g_nGameModeState;                                                  // 0x00A21F8C
extern float g_matTurretIdentity[16];                                           // 0x009F2438

extern const char* nKernel_GetAssign(const char* szAssign);                     // 0x00407470 [?]
extern void*       nKernel_Lookup(const char* szPath);                          // 0x00404270 [?]
extern void        nKernel_PushCwd(void* pNode);                                // 0x00404C30 [?]
extern void        nKernel_PopCwd();                                            // 0x00405130 [?]
extern void*       nKernel_CloneNode(const char* szNewName);                    // 0x004093D0 [?]
extern void        nKernel_GetFullName(void* pNode, NStr* pOut);                // 0x004096C0 [?]
extern void        nRef_LinkNode(void* pRefNode, void* pTargetList);            // 0x00403CD0 [?]
extern void        nStaticNode_DestroyBase(nStaticNode* pSelf);                 // 0x004AED80 [?]
extern void        nVirtualEntity_ResetBase(nVirtualEntityNode* pSelf);         // 0x004B42F0 [?]
extern void        nMem_Delete(void* p);                                        // 0x004D4A60 [?]
extern void        nTurret_SetFiring(mblTurret* pSelf, bool bFire);             // 0x00479610 [?]
extern void        nTurret_PlayDestroyedFx(mblTurret* pSelf);                   // 0x004798E0 [?]
extern void        nTurret_SetOnlineState(mblTurret* pSelf, int iState);        // 0x00479DA0 [?]
extern void        nTurret_PickNextPatrolAngle(mblTurret* pSelf, double dTime); // 0x0047A0E0 [?]
extern void        nTurret_StartPatrol(mblTurret* pSelf, double dTime);         // 0x004794B0 [?]
extern void        nTurret_TakeRemoteControl(mblTurret* pSelf, int bOn, void* pHacker); // 0x0047A580 [?]
extern void        nTurret_GoOffline(mblTurret* pSelf);                         // 0x0047DEF0 [?]
extern void        nTurret_ClearBreakables(mblTurret* pSelf);                   // 0x0047AD50 [?]
extern void        nTurret_ApplyBaseDamage(void* pBase, float fDelta, const float vDir[3]); // 0x004F9C80 [?]
extern void        nWeapon_AttachMuzzleNode(mblWeapon* pWeap, void* pNode, int iSlot); // 0x00484740 [?]
extern void        nWeapon_AttachFireNode(mblWeapon* pWeap, void* pNode, int iSlot);   // 0x00484780 [?]
extern void        nWeaponMode_Copy(sWeaponFireMode* pDst, const sWeaponFireMode* pSrc); // 0x0047AEA0 [?]
extern void        nIntersect_ExcludeNode(void* pServer, void* pNode);          // 0x0052B150 [?]
extern void        nIntersect_ClearExclusions(void* pServer);                   // 0x00527B40 [?]
extern void        nIntersect_RestorePart(void* pServer, void* pPart);          // 0x00526860 [?]
extern void        nGameServer_ApplyDamageOrHit(void* pAttacker, void* pVictim, int iWeaponId,
                                                int iMode, const float hitPos[3], const float hitNorm[3],
                                                int iAgeTicks, const char* szTag); // 0x008378C0 [?]
extern bool        nBattleHacker_IsAuthorizedClient();                          // 0x0046AB60 [?]

static void UnlinkTurretNRef(NRef<nRoot>& ref)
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

// 0x0047CC50 - mblTurret::mblTurret()
mblTurret::mblTurret()
{
    m_refWeapon.succ = m_refWeapon.pred = m_refWeapon.ptr = 0;
    m_refWeapon.targetObject = 0;

    m_fMinPitch    = 5.0f;         // 0x40A00000
    m_fMaxPitch    = 15.0f;        // 0x41700000
    m_fTargetYaw   = 0.0f;
    m_fTargetPitch = 0.0f;
    m_vTankEuler[0] = m_vTankEuler[1] = m_vTankEuler[2] = 0.0f;
    m_vGunEuler[0]  = m_vGunEuler[1]  = m_vGunEuler[2]  = 0.0f;

    m_fMaxYawDeg   = 360.0f;       // 0x43B40000
    m_fMaxPitchRad = 1.57079637f;  // 0x3FC90FDB
    m_refNode4E4.succ = m_refNode4E4.pred = m_refNode4E4.ptr = 0;
    m_refNode4E4.targetObject = 0;
    m_bActive4F8   = true;
    m_fDetectRange = 25.0f;        // 0x41C80000

    m_snTank.succ = m_snTank.pred = m_snTank.ptr = 0;
    m_snTank.targetObject = 0;
    m_snGun.succ = m_snGun.pred = m_snGun.ptr = 0;
    m_snGun.targetObject = 0;

    m_bFiring           = false;
    m_bAimInterpolating = false;
    m_dLastUpdateTime   = 0.0;
    m_arrTargets.Init(0x10);

    m_ref54C.succ = m_ref54C.pred = m_ref54C.ptr = 0;
    m_ref54C.targetObject = 0;

    for (int i = 0; i < 4; ++i) m_astrMountNames[i].Init();
    for (int i = 0; i < 2; ++i) m_astrTurretWeapons[i].Init();

    m_fFireRateScale     = 1.0f;
    m_iBurstCount        = 1;
    m_iBurstMask         = 0x20;
    m_iTargetId          = -1;
    m_iBonusAmmo         = 2000;
    m_bOffline           = false;
    m_bRemoteControlled  = false;
    m_pControllerSoldier = 0;

    memcpy(m_matTurret, g_matTurretIdentity, sizeof(m_matTurret));
    m_arr668.Init(0x10);
    m_dTimer680 = 0.0;
    m_arr688.Init(0x10);
    m_bFlag69C      = false;
    m_fSavedTankYaw = 0.0f;
    m_arrBreakableParts.Init(0x10);
    m_bRepairing    = false;
    m_bDestroyed    = false;
    m_fRepairRate   = 0.0f;
    m_strHackerName.Init();
    m_strHackerClan.Init();
    m_pOwnerHacker  = 0;

    srand((unsigned int)time(0));
    m_iEntityCategory = 5;
    m_strStaticTag.Set("turret");
}

// 0x0047CFA0 - mblTurret::~mblTurret()
mblTurret::~mblTurret()
{
    m_strHackerClan.Free();
    m_strHackerName.Free();
    nTurret_ClearBreakables(this);

    if (m_arr688.elements) {
        nMem_Delete((int*)m_arr688.elements - 1);
        m_arr688.elements = 0;
    }
    if (m_arr668.elements) {
        nMem_Delete(m_arr668.elements);
        m_arr668.elements = 0;
    }
    for (int i = 1; i >= 0; --i) m_astrTurretWeapons[i].Free();
    for (int i = 3; i >= 0; --i) m_astrMountNames[i].Free();

    UnlinkTurretNRef(m_ref54C);
    if (m_arrTargets.elements) {
        nMem_Delete(m_arrTargets.elements);
        m_arrTargets.elements = 0;
    }
    UnlinkTurretNRef(m_snGun);
    UnlinkTurretNRef(m_snTank);
    UnlinkTurretNRef(m_refNode4E4);

    if (m_refWeapon.targetObject && m_refWeapon.succ) {
        void** pSucc = (void**)m_refWeapon.succ;
        void** pPred = (void**)m_refWeapon.pred;
        pSucc[1] = pPred;
        *pPred = pSucc;
        m_refWeapon.succ = 0;
        m_refWeapon.pred = 0;
    }
    m_refWeapon.targetObject = 0;
    nStaticNode_DestroyBase(this);
}

// 0x00478D30 - mblTurret::LookupWeaponTemplate(const char* szName)
nRoot* mblTurret::LookupWeaponTemplate(const char* szName)
{
    NStr strPath;
    strPath.Init();
    strPath.Set(nKernel_GetAssign("weaponspath"));
    if (!szName) {
        n_assert_fail("str", "../../code/nebula2/inc\\util/nstring.h", 0x1C5);
    }
    strPath.Append(szName);
    nRoot* pWeap = (nRoot*)nKernel_Lookup(strPath.Get());
    strPath.Free();
    if (!pWeap) {
        n_assert_fail("ptWeapon", "\\Rising Eagle\\code\\nebula2\\src\\crowd\\turret_main.cc", 0xDF);
    }
    return pWeap;
}

// 0x0047A300 - mblTurret::UpdateAimInterpolation(double dTime)
void mblTurret::UpdateAimInterpolation(double dTime)
{
    if (!m_bAimInterpolating) return;

    unsigned char* pTank = (unsigned char*)m_snTank.targetObject;
    unsigned char* pGun  = (unsigned char*)m_snGun.targetObject;
    if (!pTank || !pGun) {
        n_assert_fail("this->targetObject", "../../code/nebula2/inc\\kernel/nref.h", 0xCC);
        return;
    }

    m_vTankEuler[0] = *(float*)(pTank + 0x1B0);
    m_vTankEuler[1] = *(float*)(pTank + 0x1B4);
    m_vTankEuler[2] = *(float*)(pTank + 0x1B8);
    m_vGunEuler[0]  = *(float*)(pGun  + 0x1B0);
    m_vGunEuler[1]  = *(float*)(pGun  + 0x1B4);
    m_vGunEuler[2]  = *(float*)(pGun  + 0x1B8);

    float fTime = (float)dTime;
    if (fTime >= m_fInterpEndTime) {
        m_vTankEuler[2] = m_fTargetYaw;
        m_vGunEuler[0]  = m_fTargetPitch;
        *(float*)(pTank + 0x1B0) = m_vTankEuler[0];
        *(float*)(pTank + 0x1B4) = m_vTankEuler[1];
        *(float*)(pTank + 0x1B8) = m_vTankEuler[2];
        *(pTank + 0x218) |= 3;
        *(pTank + 0x278) = 1;
        *(float*)(pGun + 0x1B0) = m_vGunEuler[0];
        *(float*)(pGun + 0x1B4) = m_vGunEuler[1];
        *(float*)(pGun + 0x1B8) = m_vGunEuler[2];
        *(pGun + 0x218) |= 3;
        *(pGun + 0x278) = 1;
        nTurret_PickNextPatrolAngle(this, dTime);
    } else if (m_fInterpCurTime < m_fInterpEndTime) {
        float t = (fTime - m_fInterpCurTime) / (m_fInterpEndTime - m_fInterpCurTime);
        m_vTankEuler[2] = (m_fTargetYaw   - m_vTankEuler[2]) * t + m_vTankEuler[2];
        m_vGunEuler[0]  = (m_fTargetPitch - m_vGunEuler[0])  * t + m_vGunEuler[0];
        m_fInterpCurTime = fTime;
        *(float*)(pTank + 0x1B0) = m_vTankEuler[0];
        *(float*)(pTank + 0x1B4) = m_vTankEuler[1];
        *(float*)(pTank + 0x1B8) = m_vTankEuler[2];
        *(pTank + 0x218) |= 3;
        *(pTank + 0x278) = 1;
        *(float*)(pGun + 0x1B0) = m_vGunEuler[0];
        *(float*)(pGun + 0x1B4) = m_vGunEuler[1];
        *(float*)(pGun + 0x1B8) = m_vGunEuler[2];
        *(pGun + 0x218) |= 3;
        *(pGun + 0x278) = 1;
    }

    nRoot* pParent = *(nRoot**)(pTank + 0x34);
    typedef void (__thiscall *UpdateMatFn)(nRoot*, const float*);
    UpdateMatFn updateMat = *(UpdateMatFn*)(*(unsigned char**)pParent + 0x38);
    updateMat(pParent, m_matWorld);
}

// 0x0047A710 - mblTurret::ForceSelfDestruct()
void mblTurret::ForceSelfDestruct()
{
    if (m_fHealth == 0.0f) return;

    nTurret_SetFiring(this, false);
    NStr strBase;
    strBase.Init();
    nKernel_GetFullName(this, &strBase);
    strBase.Append("/base");
    void* pBase = nKernel_Lookup(strBase.Get());
    strBase.Free();
    if (!pBase) {
        n_assert_fail("snBase", "\\Rising Eagle\\code\\nebula2\\src\\crowd\\turret_main.cc", 0x3EE);
    }

    float zeroDir[3] = { 0.0f, 0.0f, 0.0f };
    nTurret_ApplyBaseDamage(pBase, -m_fHealth, zeroDir);
    nTurret_PickNextPatrolAngle(this, *(double*)((unsigned char*)g_nGameServerPtr + 0x3648));
}

// 0x0047A800 - mblTurret::OnApplyDamage()
bool mblTurret::OnApplyDamage()
{
    bool bRes = AddHealth(0.0f, 0, 0); // [?] forwards to nVirtualEntityNode::AddHealth
    if (m_fHealth != 0.0f) return bRes;

    nTurret_PickNextPatrolAngle(this, *(double*)((unsigned char*)g_nGameServerPtr + 0x3648));
    nTurret_SetFiring(this, false);

    if (m_pControllerSoldier) {
        typedef void (__thiscall *EjectFn)(void*);
        EjectFn eject = *(EjectFn*)(*(unsigned char**)m_pControllerSoldier + 0x234);
        eject(m_pControllerSoldier);
    }
    m_bRemoteControlled  = false;
    m_pControllerSoldier = 0;
    m_bFiring            = false;
    nTurret_SetFiring(this, false);

    if (!m_snTank.targetObject) {
        n_assert_fail("this->targetObject", "../../code/nebula2/inc\\kernel/nref.h", 0xCC);
    }
    m_fSavedTankYaw = *(float*)((unsigned char*)m_snTank.targetObject + 0x1B8);

    NStr strBase;
    strBase.Init();
    nKernel_GetFullName(this, &strBase);
    strBase.Append("/base");
    nCrowdTransformBase* pBase = (nCrowdTransformBase*)nKernel_Lookup(strBase.Get());
    strBase.Free();
    if (!pBase) {
        n_assert_fail("snBase", "\\Rising Eagle\\code\\nebula2\\src\\crowd\\turret_main.cc", 0x469);
    }

    if (*(int*)((unsigned char*)g_nNetServer + 0x84) != 0) {
        if (m_iField3C0 != 0) {
            // Notify turret hacker of destruction (opcode 0x54, 9 bytes)
            unsigned char pkt[9];
            unsigned int uiSession = *(unsigned int*)((unsigned char*)g_nGameServerPtr + 0x604);
            unsigned short usHackerId = *(unsigned short*)((unsigned char*)(uintptr_t)m_iField3C0 + 0x2BE);
            pkt[0] = 0x54;
            memcpy(pkt + 1, &uiSession, 4);
            memcpy(pkt + 5, &usHackerId, 2);
            pkt[7] = 0;
            pkt[8] = 0;
            nNet_SendPacket(pkt, 9, 1, 0, 1);
            nBattleHacker_ClearHackLink((void*)(uintptr_t)m_iField3C0);
        }
        nTurret_SetOnlineState(this, 0);
    }

    if (!g_nIntersectServer) {
        n_assert_fail("Singleton", "../../code/nebula2/inc\\intersect/nintersectserver.h", 0xE3);
    }
    nIntersect_ExcludeNode(g_nIntersectServer, pBase);

    float upNorm[3] = { 0.0f, 1.0f, 0.0f };
    nGameServer_ApplyDamageOrHit(this, pBase, 0x80000, 1, &pBase->m_matWorld[12], upNorm, 0, "Turret_large");
    nIntersect_ClearExclusions(g_nIntersectServer);

    nTurret_PlayDestroyedFx(this);
    m_bDestroyed = true;
    return bRes;
}

// 0x0047B780 - mblTurret::EquipTurretWeapons()
void mblTurret::EquipTurretWeapons()
{
    const char* szPrim = m_astrTurretWeapons[0].Get();
    const char* szSec  = m_astrTurretWeapons[1].Get();
    if (!szPrim[0] && !szSec[0]) return;

    if (m_refWeapon.targetObject) {
        typedef void (__thiscall *ReleaseFn)(mblWeapon*);
        ReleaseFn rel = *(ReleaseFn*)(*(unsigned char**)m_refWeapon.targetObject + 4);
        rel(m_refWeapon.targetObject);
    }

    nRoot* pTmpl = LookupWeaponTemplate(szPrim);
    if (!m_snGun.targetObject) {
        n_assert_fail("this->targetObject", "../../code/nebula2/inc\\kernel/nref.h", 0xFC);
    }

    nKernel_PushCwd(m_snGun.targetObject);
    void* pFire1   = nKernel_Lookup("fire1");
    void* pFire2   = nKernel_Lookup("fire2");
    void* pMobile1 = nKernel_Lookup("mobile1");
    void* pMobile2 = nKernel_Lookup("mobile2");
    if (pFire1) *((unsigned char*)pFire1 + 0x866) = 0;
    if (pFire2) *((unsigned char*)pFire2 + 0x866) = 0;
    (void)pMobile2;
    nKernel_PopCwd();

    nKernel_PushCwd(this);
    NStr strClone;
    strClone.Init();
    strClone.Set(szPrim);
    strClone.Append("_");
    mblWeapon* pWeap = (mblWeapon*)nKernel_Lookup(strClone.Get());
    if (!pWeap) {
        pWeap = (mblWeapon*)nKernel_CloneNode(strClone.Get());
    }
    strClone.Free();
    nKernel_PopCwd();

    m_refWeapon.targetObject = pWeap;
    if (!pWeap) {
        n_assert_fail("m_refWeapon.get()", "\\Rising Eagle\\code\\nebula2\\src\\crowd\\turret_main.cc", 0xAB);
        return;
    }

    if (m_iBonusAmmo != 0) {
        pWeap->m_aModes[0].m_iMagCapacity += m_iBonusAmmo;
        if (pWeap->m_aModes[0].m_arrMagazines.elements && pWeap->m_aModes[0].m_arrMagazines.numElements > 0) {
            pWeap->m_aModes[0].m_arrMagazines.elements[0] += m_iBonusAmmo;
        }
        pWeap->m_aModes[0].m_iTotalAmmo    += m_iBonusAmmo;
        pWeap->m_aModes[0].m_iMaxTotalAmmo  = pWeap->m_aModes[0].m_iTotalAmmo;
    }

    if (pMobile1) nWeapon_AttachMuzzleNode(pWeap, pMobile1, 0);
    if (pFire1)   nWeapon_AttachFireNode(pWeap, pFire1, 0);

    if (szSec[0]) {
        mblWeapon* pSecTmpl = (mblWeapon*)LookupWeaponTemplate(szSec);
        if (pSecTmpl) {
            nWeaponMode_Copy(&pWeap->m_aModes[1], &pSecTmpl->m_aModes[0]);
        }
    }
    (void)pTmpl;
}

// 0x0047DFF0 - mblTurret::ResetTurretState()
bool mblTurret::ResetTurretState()
{
    nTurret_SetFiring(this, false);

    if (*(int*)((unsigned char*)g_nGameModeState + 0x54) != 4) {
        for (int i = 0; i < m_arrBreakableParts.numElements; ++i) {
            unsigned char* pEntry = (unsigned char*)m_arrBreakableParts.elements + i * 0x120;
            nRoot* pPart = *(nRoot**)(pEntry + 0x0C);
            if (!pPart) {
                n_assert_fail("this->targetObject", "../../code/nebula2/inc\\kernel/nref.h", 0xFC);
                continue;
            }
            if (!g_nIntersectServer) {
                n_assert_fail("Singleton", "../../code/nebula2/inc\\intersect/nintersectserver.h", 0xE3);
            }
            nIntersect_RestorePart(g_nIntersectServer, pPart);
            *((unsigned char*)pPart + 0x7BC) = 0;
        }
    }

    nVirtualEntity_ResetBase(this);

    nKernel_PushCwd(this);
    nRoot* pTank = (nRoot*)nKernel_Lookup("base/tank");
    UnlinkTurretNRef(m_snTank);
    m_snTank.targetObject = pTank;
    if (pTank) nRef_LinkNode(&m_snTank, (unsigned char*)pTank + 0x28);
    if (!m_snTank.targetObject) {
        n_assert_fail("m_snTank.get()", "\\Rising Eagle\\code\\nebula2\\src\\crowd\\turret_main.cc", 0x342);
    }

    nKernel_PushCwd(m_snTank.targetObject);
    nRoot* pGun = (nRoot*)nKernel_Lookup("gun"); // [?]
    UnlinkTurretNRef(m_snGun);
    m_snGun.targetObject = pGun;
    if (pGun) nRef_LinkNode(&m_snGun, (unsigned char*)pGun + 0x28);
    if (!m_snGun.targetObject) {
        n_assert_fail("m_snGun.get()", "\\Rising Eagle\\code\\nebula2\\src\\crowd\\turret_main.cc", 0x345);
    }
    nKernel_PopCwd();
    nKernel_PopCwd();

    if (m_snTank.targetObject) {
        *(float*)((unsigned char*)m_snTank.targetObject + 0x1B0) = 0.0f;
        *(float*)((unsigned char*)m_snTank.targetObject + 0x1B4) = 0.0f;
    }
    return true;
}

// 0x0047EDB0 - mblTurret::HandleHackCommand(short sCmd, nVirtualEntityNode* pHacker)
bool mblTurret::HandleHackCommand(short sCmd, nVirtualEntityNode* pHacker)
{
    typedef bool        (__thiscall *CanHackFn)(mblTurret*, short, nVirtualEntityNode*);
    typedef int         (__thiscall *GetTeamFn)(nVirtualEntityNode*);
    typedef const char* (__thiscall *GetStrFn)(nVirtualEntityNode*);

    CanHackFn canHack = *(CanHackFn*)(*(unsigned char**)this + 0x19C);
    if (!canHack(this, sCmd, pHacker)) return false;

    GetTeamFn getTeam = *(GetTeamFn*)(*(unsigned char**)pHacker + 0x170);
    m_iField3C4 = getTeam(pHacker);

    GetStrFn getName = *(GetStrFn*)(*(unsigned char**)pHacker + 0x21C);
    GetStrFn getClan = *(GetStrFn*)(*(unsigned char**)pHacker + 0x220);
    m_strHackerName.Set(getName(pHacker));
    m_strHackerClan.Set(getClan(pHacker));
    m_pOwnerHacker = pHacker;

    if (m_bRemoteControlled) {
        if (m_pControllerSoldier) {
            typedef void (__thiscall *EjectFn)(void*);
            EjectFn eject = *(EjectFn*)(*(unsigned char**)m_pControllerSoldier + 0x234);
            eject(m_pControllerSoldier);
        }
        m_bRemoteControlled  = false;
        m_pControllerSoldier = 0;
        m_bFiring            = false;
        nTurret_SetFiring(this, false);
        if (m_snTank.targetObject) {
            m_fSavedTankYaw = *(float*)((unsigned char*)m_snTank.targetObject + 0x1B8);
        }
    }

    bool bHackerLocal = (*((unsigned char*)pHacker + 0x2BC) == 1);
    unsigned char sndTmp[0x18];

    if (sCmd == 1) { // Bring online
        if (m_bOffline && bHackerLocal) {
            nSound_CreateOrPlay3D(sndTmp, "misc/going_on_line", 3, pHacker, 0, 0, 0);
        }
        if (m_fHealth != 0.0f) {
            m_bOffline = false;
            if (*((unsigned char*)g_nGameServerPtr + 0x2E0) == 1 && m_fHealth > 0.0f) {
                if (*(int*)((unsigned char*)g_nNetServer + 0x84) != 0 || nBattleHacker_IsAuthorizedClient()) {
                    nTurret_StartPatrol(this, *(double*)((unsigned char*)g_nGameServerPtr + 0x3648));
                }
            }
        }
    } else if (sCmd == 2) { // Take offline
        if (!m_bOffline && bHackerLocal) {
            nSound_CreateOrPlay3D(sndTmp, "misc/going_off_line", 3, pHacker, 0, 0, 0);
        }
        nTurret_GoOffline(this);
    } else if (sCmd == 3) { // Remote control
        if (m_fHealth != 0.0f) {
            m_bOffline = false;
            if (*((unsigned char*)g_nGameServerPtr + 0x2E0) == 1 && m_fHealth > 0.0f) {
                if (*(int*)((unsigned char*)g_nNetServer + 0x84) != 0 || nBattleHacker_IsAuthorizedClient()) {
                    nTurret_StartPatrol(this, *(double*)((unsigned char*)g_nGameServerPtr + 0x3648));
                }
            }
        }
        nTurret_TakeRemoteControl(this, 1, pHacker);
    } else if (sCmd == 4) { // Self-destruct
        ForceSelfDestruct();
    } else if (sCmd == 5) { // Repair
        if (bHackerLocal) {
            nSound_CreateOrPlay3D(sndTmp, "misc/repairing", 3, pHacker, 0, 0, 0);
        }
        m_bRepairing  = true;
        m_fRepairRate = 20.0f; // 0x41A00000
    }

    m_dField3B8 = 0.0;
    return true;
}
