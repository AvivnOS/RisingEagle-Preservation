// armory_main.cc - mblArmory 7-slot soldier weapon inventory & HUD sync reconstruction
// Verified against RisingEagle.exe decompiles:
//   0x004B6750 AttachWeaponAnimations, 0x004B7080 ResupplyAllWeapons,
//   0x004B79E0 FinishWeaponSwitch, 0x004B7E40 PushWeaponSlotHudEvents,
//   0x004B8780 SwitchWeaponSlot, 0x004B9640 AddWeaponByName,
//   0x004B98A0 EquipDefaultClassLoadout.
// Unverified helper thunks marked [?] / UNVERIFIED.

#include "crowd_combat.h"
#include <string.h>

extern void* g_nGuiServer;                                                      // 0x00A6F3E0
extern void* g_nAnimationServer;                                                // 0x00A30B78
extern void* g_pLocalPlayerHolder;                                              // 0x00A26858 (+0x6E4 local soldier NRef)

extern const char* nKernel_GetAssign(const char* szAssign);                     // 0x00407470 [?]
extern void*       nKernel_Lookup(const char* szPath);                          // 0x00404270 [?]
extern void*       nKernel_CloneNode(const char* szNewName);                    // 0x004093D0 [?]
extern void        nKernel_GetFullName(void* pNode, NStr* pOut);                // 0x004096C0 [?]
extern const char* nWeapon_GetAnimPrefix(mblWeapon* pWeap, int iHand);          // 0x00484630 [?]
extern unsigned int nWeapon_GetModeFlags(mblWeapon* pWeap, int iMode);          // 0x00484710 [?]
extern bool        nWeapon_IsSemiAuto(mblWeapon* pWeap, int iMode);             // 0x00484840 [?]
extern bool        nWeapon_NeedsResupply(mblWeapon* pWeap, int iMode);          // 0x00486110 [?]
extern void        nWeapon_BindAnimModel(mblWeapon* pWeap, void* pModel, int iHand); // 0x00486610 [?]
extern void        nWeaponMode_Copy(sWeaponFireMode* pDst, const sWeaponFireMode* pSrc); // 0x0047AEA0 [?]
extern void        nWeaponMode_Destroy(sWeaponFireMode* pMode);                 // 0x00479F50 [?]
extern void*       nAnimServer_LoadWeaponRig(void* pParent, int iHand, int iLod); // 0x00534A90 [?]
extern void*       nSoldier_GetAttachBone(void* pSoldier, int iHand, int iLod); // 0x0048F3C0 [?]
extern bool        nSoldier_CanStartAction(void* pSoldier, int a, int b, int c);// 0x0048E590 [?]
extern bool        nArmory_CanSelectEmptyWeapon(mblWeapon* pWeap);              // 0x004B5EC0 [?]
extern void        nArmory_ApplyActivePose(mblArmory* pSelf, const char* szAnim); // 0x004B5D80 [?]
extern bool        nArmory_SupportsZoom(mblArmory* pSelf);                      // 0x004B5C40 [?]
extern void        nArmory_BeginSwitchAnim(mblArmory* pSelf);                   // 0x004B6270 [?]
extern int         nArmory_InsertWeaponSlot(mblArmory* pSelf, mblWeapon* pWeap, int iFlags); // 0x004B8440 [?]
extern void        nArmory_ConfigureSlotForClass(mblArmory* pSelf, int iSlot, int iClassId); // 0x004B64E0 [?]
extern void        nGameServer_BroadcastResupply(void* pSoldier, short sMask);  // 0x0080D030 [?]
extern void        nGameServer_BroadcastWeaponChange(int iEvent, void* pSoldier, int iArg); // 0x008148C0 [?]
extern void        nGui_NotifyTeamResupply(void* pSoldier, int iArg);           // 0x007C5600 [?]
extern void        nGui_NotifyLocalResupply();                                  // 0x007C5620 [?]

// 0x004B6750 - mblArmory::AttachWeaponAnimations()
void mblArmory::AttachWeaponAnimations()
{
    typedef int  (__thiscall *GetClassFn)(nVirtualEntityNode*, int);
    typedef void (__thiscall *SetVisibleFn)(nRoot*, int);

    bool bFirstPerson = (*((unsigned char*)m_pOwnerSoldier + 0x798) != 0);
    int iLod = bFirstPerson ? 4 : 5;
    GetClassFn getClass = *(GetClassFn*)(*(unsigned char**)m_pOwnerSoldier + 0x1B4);
    int iClassId = getClass(m_pOwnerSoldier, 0);

    for (int i = 0; i < 7; ++i) {
        mblWeapon* pWeap = m_aSlots[i].m_refWeapon.targetObject;
        if (!pWeap) continue;

        NStr strAnim;
        strAnim.Init();
        strAnim.Set(nWeapon_GetAnimPrefix(pWeap, 0));
        if (iClassId == 7) strAnim.Append("_r"); // [?] DAT_0097BF88 (2 chars)
        if (!bFirstPerson) {
            NStr strThird;
            strThird.Init();
            strThird.Set("third_");
            strThird.Append(strAnim.Get());
            strAnim.Set(strThird.Get());
            strThird.Free();
        }

        if (!g_nAnimationServer) {
            n_assert_fail("Singleton", "../../code/nebula2/inc\\anim2/nanimationserver.h", 0x96);
        }
        void* pBone0 = nSoldier_GetAttachBone(m_pOwnerSoldier, 0, iLod);
        nRoot* pModel0 = (nRoot*)nAnimServer_LoadWeaponRig(pBone0, 0, iLod);
        nWeapon_BindAnimModel(pWeap, pModel0, 0);
        if (pModel0 && pWeap != m_pActiveWeapon) {
            SetVisibleFn setVis = *(SetVisibleFn*)(*(unsigned char**)pModel0 + 0xFC);
            setVis(pModel0, 0);
        }

        if (iClassId == 7) {
            strAnim.Set(nWeapon_GetAnimPrefix(pWeap, 1));
            strAnim.Append("_l"); // [?] DAT_0097BDA4 (2 chars)
            if (!bFirstPerson) {
                NStr strThird;
                strThird.Init();
                strThird.Set("third_");
                strThird.Append(strAnim.Get());
                strAnim.Set(strThird.Get());
                strThird.Free();
            }
            void* pBone1 = nSoldier_GetAttachBone(m_pOwnerSoldier, 1, iLod);
            nRoot* pModel1 = (nRoot*)nAnimServer_LoadWeaponRig(pBone1, 1, iLod);
            nWeapon_BindAnimModel(pWeap, pModel1, 1);
            if (pModel1 && pWeap != m_pActiveWeapon) {
                SetVisibleFn setVis = *(SetVisibleFn*)(*(unsigned char**)pModel1 + 0xFC);
                setVis(pModel1, 0);
            }
        }
        strAnim.Free();
    }
}

// 0x004B7080 - mblArmory::ResupplyAllWeapons(short sMask)
void mblArmory::ResupplyAllWeapons(short sMask)
{
    if (!m_pOwnerSoldier) return;

    typedef int (__thiscall *GetClassFn)(nVirtualEntityNode*, int);
    GetClassFn getClass = *(GetClassFn*)(*(unsigned char**)m_pOwnerSoldier + 0x1B4);
    int iSlotCount = (getClass(m_pOwnerSoldier, 1) == 7) ? 3 : 6;
    unsigned int uiMask = (unsigned int)(unsigned short)sMask;

    if (*(int*)((unsigned char*)g_nNetServer + 0x84) == 0) {
        for (int i = 0; i < iSlotCount; ++i) {
            mblWeapon* pWeap = m_aSlots[i].m_refWeapon.targetObject;
            if (!pWeap) continue;
            if (uiMask & (1u << (i * 2)))     pWeap->RefillAmmo(0, 0);
            if (uiMask & (1u << (i * 2 + 1))) pWeap->RefillAmmo(1, 0);
        }
    } else {
        uiMask = 0;
        for (int i = 0; i < iSlotCount; ++i) {
            mblWeapon* pWeap = m_aSlots[i].m_refWeapon.targetObject;
            if (!pWeap) continue;
            if (nWeapon_NeedsResupply(pWeap, 0)) {
                uiMask |= (1u << (i * 2));
                pWeap->RefillAmmo(0, 0);
            }
            if (nWeapon_NeedsResupply(pWeap, 1)) {
                uiMask |= (1u << (i * 2 + 1));
                pWeap->RefillAmmo(1, 0);
            }
        }
        if ((short)uiMask < 1) return;
        nGameServer_BroadcastResupply(m_pOwnerSoldier, (short)uiMask);
    }

    if ((short)uiMask > 0) {
        if (g_pLocalPlayerHolder && *(void**)((unsigned char*)g_pLocalPlayerHolder + 0x6E4)) {
            nVirtualEntityNode* pLocal = *(nVirtualEntityNode**)((unsigned char*)g_pLocalPlayerHolder + 0x6E4);
            GetClassFn getLocCls = *(GetClassFn*)(*(unsigned char**)pLocal + 0x1B4);
            if (getLocCls(pLocal, 1) == 10) {
                if (!g_nGuiServer) n_assert_fail("Singleton", "../../code/nebula2/inc\\gui/nguiserver.h", 0x44A);
                nGui_NotifyTeamResupply(m_pOwnerSoldier, 0);
            }
        }
        if (*((unsigned char*)m_pOwnerSoldier + 0x2BC) == 1) {
            if (!g_nGuiServer) n_assert_fail("Singleton", "../../code/nebula2/inc\\gui/nguiserver.h", 0x44A);
            nGui_NotifyLocalResupply();
        }
    }
}

// 0x004B79E0 - mblArmory::FinishWeaponSwitch()
void mblArmory::FinishWeaponSwitch()
{
    if (m_sPendingSlot == -1 || !m_aSlots[m_sPendingSlot].m_refWeapon.targetObject) return;

    m_sCurrentSlot = m_sPendingSlot;
    mblWeapon* pWeap = m_aSlots[m_sCurrentSlot].m_refWeapon.targetObject;
    bool bFirstPerson = (*((unsigned char*)m_pOwnerSoldier + 0x798) != 0);
    pWeap->SetWeaponState(bFirstPerson ? 4 : 5);

    m_pActiveWeapon = pWeap;
    if (m_pActiveWeapon) {
        nArmory_ApplyActivePose(this, nWeapon_GetAnimPrefix(m_pActiveWeapon, 0));
    }
    m_sPendingSlot = -1;

    if (*(short*)((unsigned char*)m_pOwnerSoldier + 0x658) > 1 && !nArmory_SupportsZoom(this)) {
        typedef void (__thiscall *ResetZoomFn)(nVirtualEntityNode*, int);
        ResetZoomFn resetZoom = *(ResetZoomFn*)(*(unsigned char**)m_pOwnerSoldier + 0x120);
        resetZoom(m_pOwnerSoldier, 0);
    }

    if (*((unsigned char*)m_pOwnerSoldier + 0x2BC) == 1) {
        unsigned char guiEv[0x70];
        memset(guiEv, 0, sizeof(guiEv));
        nNetEvent_Init(guiEv);

        *(int*)(guiEv + 0x00) = 0x1F;
        *(int*)(guiEv + 0x3C) = m_sCurrentSlot + 1;
        nNetEvent_Pack(guiEv);
        nGui_PushGameEvent(guiEv);

        *(int*)(guiEv + 0x00) = 0x20;
        *(int*)(guiEv + 0x3C) = (int)nWeapon_GetModeFlags(m_pActiveWeapon, 0);
        nNetEvent_Pack(guiEv);
        nGui_PushGameEvent(guiEv);

        *(int*)(guiEv + 0x00) = 0x21;
        *(int*)(guiEv + 0x3C) = (m_pActiveWeapon->m_aModes[0].m_iAmmoTypeMask == 0x20000)
                                ? -1 : m_pActiveWeapon->m_aModes[0].m_arrMagazines.numElements;
        nNetEvent_Pack(guiEv);
        nGui_PushGameEvent(guiEv);

        *(int*)(guiEv + 0x00) = 0x22;
        if (m_pActiveWeapon->m_aModes[0].m_iAmmoTypeMask == 0x20000 ||
            m_pActiveWeapon->m_aModes[0].m_arrMagazines.numElements == 0) {
            *(int*)(guiEv + 0x3C) = -1;
        } else {
            *(int*)(guiEv + 0x3C) = m_pActiveWeapon->m_aModes[0].m_arrMagazines.elements[m_pActiveWeapon->m_aModes[0].m_sCurrentMagIdx];
        }
        *(int*)(guiEv + 0x40)           = (m_pActiveWeapon->m_aModes[0].m_iAmmoTypeMask == 0) ? -1 : m_pActiveWeapon->m_aModes[0].m_iTotalAmmo;
        *(unsigned char*)(guiEv + 0x48) = nWeapon_IsSemiAuto(m_pActiveWeapon, -1) ? 1 : 0;
        nNetEvent_Pack(guiEv);
        nGui_PushGameEvent(guiEv);

        *(int*)(guiEv + 0x00) = 0x0B;
        *(int*)(guiEv + 0x3C) = (nWeapon_GetModeFlags(m_pActiveWeapon, 1) == 0 || m_pActiveWeapon->m_aModes[1].m_iAmmoTypeMask == 0)
                                ? -1 : m_pActiveWeapon->m_aModes[1].m_iTotalAmmo;
        nNetEvent_Pack(guiEv);
        nGui_PushGameEvent(guiEv);

        *(int*)(guiEv + 0x00) = 0x23;
        nNetEvent_Pack(guiEv);
        nGui_PushGameEvent(guiEv);
        nNetEvent_Free(guiEv);

        typedef void (__thiscall *NotifySoldierFn)(nVirtualEntityNode*, int, int);
        NotifySoldierFn notify = *(NotifySoldierFn*)(*(unsigned char**)m_pOwnerSoldier + 0x290);
        notify(m_pOwnerSoldier, 4, 1);
    }

    if (*(int*)((unsigned char*)g_nNetServer + 0x84) != 0 &&
        *((unsigned char*)g_nGameServerPtr + 0x2E0) == 1) {
        nGameServer_BroadcastWeaponChange(4, m_pOwnerSoldier, 1);
    }
}

// 0x004B7E40 - mblArmory::PushWeaponSlotHudEvents(int iSlot, bool bIncludeName)
void mblArmory::PushWeaponSlotHudEvents(int iSlot, bool bIncludeName)
{
    if (*((unsigned char*)m_pOwnerSoldier + 0x2BC) == 0) return;

    mblWeapon* pWeap = m_aSlots[iSlot].m_refWeapon.targetObject;
    if (!pWeap) {
        n_assert_fail("this->targetObject", "../../code/nebula2/inc\\kernel/nref.h", 0xCC);
    }
    if (!g_nGuiServer) {
        n_assert_fail("Singleton", "../../code/nebula2/inc\\gui/nguiserver.h", 0x44A);
    }

    unsigned char guiEv[0x70];
    memset(guiEv, 0, sizeof(guiEv));
    nNetEvent_Init(guiEv);

    *(int*)(guiEv + 0x00) = 0x24;
    *(int*)(guiEv + 0x3C) = iSlot;
    *(int*)(guiEv + 0x40) = (pWeap->m_aModes[0].m_iAmmoTypeMask == 0) ? -1 : pWeap->m_aModes[0].m_iTotalAmmo;
    *(int*)(guiEv + 0x44) = 0;
    (void)bIncludeName;
    nGui_PushGameEvent(guiEv);

    if (pWeap->m_aModes[1].m_strHudIcon.Get()[0] != '\0') {
        *(int*)(guiEv + 0x00) = 0x24;
        *(int*)(guiEv + 0x3C) = iSlot;
        *(int*)(guiEv + 0x40) = (pWeap->m_aModes[1].m_iAmmoTypeMask == 0) ? -1 : pWeap->m_aModes[1].m_iTotalAmmo;
        *(int*)(guiEv + 0x44) = 1;
        nGui_PushGameEvent(guiEv);
    }
    nNetEvent_Free(guiEv);
}

// 0x004B8780 - mblArmory::SwitchWeaponSlot(short sSlotKey, int iMode)
bool mblArmory::SwitchWeaponSlot(short sSlotKey, int iMode)
{
    short sTarget = (short)((sSlotKey >> 8) - 1);
    if (!m_bArmoryReady || sTarget == m_sCurrentSlot) return false;
    if (iMode == 0 && m_pOwnerSoldier && !nSoldier_CanStartAction(m_pOwnerSoldier, 1, 0x10, 7)) return false;
    if (sTarget > 6 || sTarget < 0) return true;
    if (!m_aSlots[sTarget].m_bAvailable) return false;

    mblWeapon* pTargetWeap = m_aSlots[sTarget].m_refWeapon.targetObject;
    if ((nWeapon_GetModeFlags(pTargetWeap, 0) & 0x1000000u) &&
        (nWeapon_GetModeFlags(pTargetWeap, 1) & 0x1000000u)) {
        return false;
    }

    if (m_sCurrentSlot != -1) {
        mblWeapon* pCurWeap = m_aSlots[m_sCurrentSlot].m_refWeapon.targetObject;
        if (pCurWeap->m_aiModeState[0] == 2 || pCurWeap->m_aiModeState[1] == 2) return false;
    }

    if (pTargetWeap->m_aModes[0].m_iAmmoTypeMask != 0 &&
        pTargetWeap->m_aModes[0].m_iTotalAmmo == 0 &&
        !nArmory_CanSelectEmptyWeapon(pTargetWeap)) {
        return false;
    }

    m_sPrevSlot = m_sCurrentSlot;
    typedef int  (__thiscall *GetClassFn)(nVirtualEntityNode*, int);
    typedef nRoot* (__thiscall *GetModelFn)(mblWeapon*);
    typedef void (__thiscall *SetVisibleFn)(nRoot*, int);

    GetClassFn getClass = *(GetClassFn*)(*(unsigned char**)m_pOwnerSoldier + 0x1B4);
    int iClassId = getClass(m_pOwnerSoldier, 0);
    bool bInstantSwap = (iMode == 2) ||
                        (iClassId == 7 && ((m_sCurrentSlot == 0 && sTarget == 1) || (m_sCurrentSlot == 1 && sTarget == 0)));

    if (bInstantSwap) {
        if (m_sCurrentSlot != -1) {
            mblWeapon* pCurWeap = m_aSlots[m_sCurrentSlot].m_refWeapon.targetObject;
            GetModelFn getModel = *(GetModelFn*)(*(unsigned char**)pCurWeap + 0x204);
            m_pPrevModel = getModel(pCurWeap);
            if (m_pPrevModel && iClassId != 7) {
                SetVisibleFn setVis = *(SetVisibleFn*)(*(unsigned char**)m_pPrevModel + 0xFC);
                setVis(m_pPrevModel, 0);
            }
            pCurWeap->SetWeaponState(6);
        }
        m_sPendingSlot = sTarget;
        FinishWeaponSwitch();

        GetModelFn getNextModel = *(GetModelFn*)(*(unsigned char**)pTargetWeap + 0x204);
        m_pNextModel = getNextModel(pTargetWeap);
        if (m_pNextModel) {
            SetVisibleFn setVis = *(SetVisibleFn*)(*(unsigned char**)m_pNextModel + 0xFC);
            setVis(m_pNextModel, 1);
            return true;
        }
    } else {
        GetModelFn getNextModel = *(GetModelFn*)(*(unsigned char**)pTargetWeap + 0x204);
        m_pNextModel = getNextModel(pTargetWeap);
        if (m_sCurrentSlot != -1) {
            mblWeapon* pCurWeap = m_aSlots[m_sCurrentSlot].m_refWeapon.targetObject;
            GetModelFn getPrevModel = *(GetModelFn*)(*(unsigned char**)pCurWeap + 0x204);
            m_pPrevModel = getPrevModel(pCurWeap);
            if (iMode == 1) {
                m_pActiveWeapon = 0;
                m_sCurrentSlot  = -1;
            } else if (!nSoldier_CanStartAction(m_pOwnerSoldier, 1, 0x10, 7)) {
                return false;
            }
        }
        m_sPendingSlot = sTarget;
        nArmory_BeginSwitchAnim(this);
    }
    return true;
}

// 0x004B9640 - mblArmory::AddWeaponByName(const char* szPrimary, const char* szAlt)
int mblArmory::AddWeaponByName(const char* szPrimary, const char* szAlt)
{
    if (!m_bArmoryReady || !szPrimary || !szPrimary[0]) return -1;

    NStr strPath;
    strPath.Init();
    strPath.Set(nKernel_GetAssign("weaponspath"));
    strPath.Append(szPrimary);
    nRoot* pOrig = (nRoot*)nKernel_Lookup(strPath.Get());
    strPath.Free();

    if (!pOrig) {
        n_assert_fail("ptOriginalWeapon", "\\Rising Eagle\\code\\nebula2\\src\\crowd\\armory_main.cc", 0x7B);
        return -1;
    }

    NStr strClone;
    strClone.Init();
    nKernel_GetFullName(this, &strClone);
    strClone.Append("/");
    strClone.Append(szPrimary);
    strClone.Append("_");
    mblWeapon* pCloned = (mblWeapon*)nKernel_CloneNode(strClone.Get());
    strClone.Free();

    if (!pCloned) {
        n_assert_fail("ptWeaponClass", "\\Rising Eagle\\code\\nebula2\\src\\crowd\\armory_main.cc", 0x86);
        return -1;
    }

    unsigned char ucFlag = *((unsigned char*)g_nGameServerPtr + 0x318);
    pCloned->m_aModes[0].m_bFlag100 = (ucFlag != 0);
    pCloned->m_aModes[1].m_bFlag100 = (ucFlag != 0);

    if (szAlt && szAlt[0]) {
        NStr strAlt;
        strAlt.Init();
        strAlt.Set(nKernel_GetAssign("weaponspath"));
        strAlt.Append(szAlt);
        mblWeapon* pAlt = (mblWeapon*)nKernel_Lookup(strAlt.Get());
        strAlt.Free();
        if (!pAlt) {
            n_assert_fail("ptWeapon", "\\Rising Eagle\\code\\nebula2\\src\\crowd\\armory_main.cc", 0xB2);
        } else {
            nWeaponMode_Copy(&pCloned->m_aModes[1], &pAlt->m_aModes[0]);
        }
    }

    int iSlot = nArmory_InsertWeaponSlot(this, pCloned, 0);
    if (iSlot != -1) return iSlot;

    typedef void (__thiscall *ReleaseFn)(mblWeapon*);
    ReleaseFn rel = *(ReleaseFn*)(*(unsigned char**)pCloned + 4);
    rel(pCloned);
    return -1;
}

// 0x004B98A0 - mblArmory::EquipDefaultClassLoadout()
void mblArmory::EquipDefaultClassLoadout()
{
    typedef int (__thiscall *GetClassFn)(nVirtualEntityNode*, int);
    typedef int (__thiscall *GetTeamFn)(nVirtualEntityNode*);
    GetClassFn getClass = *(GetClassFn*)(*(unsigned char**)m_pOwnerSoldier + 0x1B4);
    GetTeamFn  getTeam  = *(GetTeamFn*)(*(unsigned char**)m_pOwnerSoldier + 0x170);
    int iClassId = getClass(m_pOwnerSoldier, 1);
    int iTeamId  = getTeam(m_pOwnerSoldier);

    for (int i = 0; i < m_arrLoadouts.numElements; ++i) {
        sArmoryLoadout& ld = m_arrLoadouts.elements[i];
        if (ld.m_iClassId == iClassId && ld.m_iTeamId == iTeamId) {
            for (int w = 0; w < 7; ++w) {
                int iSlot = AddWeaponByName(ld.m_astrWeaponNames[w].Get(), 0);
                nArmory_ConfigureSlotForClass(this, iSlot, iClassId);
            }
            SwitchWeaponSlot(0x200, 2);
            return;
        }
    }
}
