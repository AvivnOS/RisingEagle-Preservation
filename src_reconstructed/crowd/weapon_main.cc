// weapon_main.cc - mblWeapon primary/secondary fire, ammo, reload, HUD & world-drop reconstruction
// Verified against RisingEagle.exe decompiles:
//   0x00488320 ctor, 0x004887C0 dtor, 0x00484E10 SetWeaponState,
//   0x00486EA0 DropAndAttachWorldModel, 0x00487520 EquipShowAndNotifyHud,
//   0x00487CB0 RefillAmmo, 0x0048BD70 TriggerFireMode.
// Unverified helper thunks marked [?] / UNVERIFIED.

#include "crowd_combat.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

extern void*  g_nGuiServer;                                                     // 0x00A6F3E0
extern void*  g_nVariableServer;                                                // 0x00A30948
extern void*  g_nAnimationServer;                                               // 0x00A30B78
extern void*  g_pVarName_Alpha;                                                 // 0x00973D30 [?]
extern void*  g_pDroppedWeaponsRoot;                                            // 0x00A8759C [?]
extern double g_dWeaponShotExpireDefault;                                       // 0x00979AF8 [?]

extern void*  nKernel_FindClass(const char* szName);                            // 0x00404700 [?]
extern void*  nKernel_Lookup(const char* szPath);                               // 0x00404270 [?]
extern void   nRef_LinkNode(void* pRefNode, void* pTargetList);                 // 0x00403CD0 [?]
extern int    nVarServer_GetHandleByName(void* pName);                          // 0x00519E20 [?]
extern void   nMem_Delete(void* p);                                             // 0x004D4A60 [?]
extern void   nDynamic_DestroyBase(nDynamicNode* pSelf);                        // 0x004B0D40 [?]
extern void   nWeaponMode_Init(sWeaponFireMode* pMode);                         // 0x004864C0 [?]
extern void   nWeaponMode_Destroy(sWeaponFireMode* pMode);                      // 0x00479F50 [?]
extern void   nWeapon_SetSubPartVis(NStr* pPartName, int bVis);                 // 0x00484680 [?]
extern void   nWeapon_SyncMagCaches(mblWeapon* pSelf);                          // 0x00485500 [?]
extern int    nWeapon_ExecuteFireTick(mblWeapon* pSelf, short sModeIdx);        // 0x0048B5C0 [?]
extern void   nWeapon_RecordShotEvent(mblWeapon* pSelf, double dTime);          // 0x00484C60 [?]
extern void   nWeapon_SetDualSpecialFlag(void* pOwner, bool bActive);           // 0x0046F100 [?]
extern void*  nAnimServer_CloneWeaponModel(mblWeapon* pSelf, int a1, int a2);   // 0x00534A90 [?]
extern void   nWeapon_AttachDroppedPhysics(void* pModel);                       // 0x007F2F90 [?]
extern void   nWeapon_RegisterDroppedModel(mblWeapon* pSelf, void* pModel);     // 0x004A5670 [?]
extern void   nWeapon_GetFullPath(void* pNode, NStr* pOut);                     // 0x004096C0 [?]
extern void   nAnimNode_ResetStartTime(void* pNode, double dTime);              // 0x004FC850 [?]
extern void   nAnimNode_TriggerStart(void* pNode);                              // 0x0050FFB0 [?]
extern short  nSoldier_GetActiveSlot(void* pSoldier);                           // 0x00491B70 [?]
extern double nWeapon_GetAnimClock();                                           // 0x004719C0 [?]

void* mblWeapon::m_ptSoldierClass      = 0; // 0x00A268D4
void* mblWeapon::m_ptGrenadeClass      = 0; // 0x00A268D8
void* mblWeapon::m_ptMissileClass      = 0; // 0x00A268DC
void* mblWeapon::m_ptSpiderChargeClass = 0; // 0x00A268E0
void* mblWeapon::m_ptAirburstClass     = 0; // 0x00A268E4

static char g_cLastFireSoundIdx = -1; // 0x009F2574

static void UnlinkWeaponNRef(NRef<nRoot>& ref)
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

// 0x00488320 - mblWeapon::mblWeapon()
mblWeapon::mblWeapon()
{
    m_iWeaponSlotIndex = -1;
    for (int i = 0; i < 2; ++i) m_astrAmmoNames[i].Init();
    for (int i = 0; i < 2; ++i) nWeaponMode_Init(&m_aModes[i]);

    m_sActiveMode = 0;
    for (int i = 0; i < 2; ++i) {
        m_aFireSounds[i].m_refSound.succ = 0;
        m_aFireSounds[i].m_refSound.pred = 0;
        m_aFireSounds[i].m_refSound.ptr  = 0;
        m_aFireSounds[i].m_refSound.targetObject = 0;
        m_aFireSounds[i].m_iSoundParam = 0;
        m_aFireSounds[i].m_bMuted      = true;
    }

    m_iWeaponState = 6;
    m_refOwnerSoldier.succ = m_refOwnerSoldier.pred = m_refOwnerSoldier.ptr = 0;
    m_refOwnerSoldier.targetObject = 0;
    m_cSlotId = 0;
    m_strWeaponTag.Init();
    m_strWeaponTag.Set("");

    m_refAttachBone.succ = m_refAttachBone.pred = m_refAttachBone.ptr = 0;
    m_refAttachBone.targetObject = 0;
    m_bFlag884 = false;
    m_usNetId  = 0xFFFF;
    m_bFlag888 = false;
    m_iField88C = 0;
    m_iField890 = 0;
    m_arrShots.Init(0x10);

    for (int i = 0; i < 2; ++i) {
        sWeaponFireMode& m = m_aModes[i];
        m.m_strName.Set("");
        m.m_strHudIcon.Set("");
        m.m_iAmmoTypeMask  = 0;
        m.m_sMaxMags       = 0;
        m.m_iMagCapacity   = 0;
        m.m_dFireInterval  = 0.0;
        m.m_iField40       = 0;
        for (int t = 0; t < 8; ++t) m.m_astrTags[t].Set("");
        for (int p = 0; p < 7; ++p) m.m_aiParams[p] = 0;
        m.m_bFlag100       = false;
        m.m_pFlashNodeA    = 0;
        m.m_pFlashNodeB    = 0;
        m.m_iSoundVariants = 1;
        m.m_sCurrentMagIdx = 0;
        m.m_dLastFireTime  = 0.0;
        m.m_iTotalAmmo     = 0;
        m.m_iMaxTotalAmmo  = 0;
        m_abTriggerHeld[i]     = true;
        m_abModeSoundPlayed[i] = false;
        m_aiModeState[i]       = 1;
    }

    if (!m_ptSoldierClass) {
        m_ptSoldierClass = nKernel_FindClass("mblsoldier");
        if (!m_ptSoldierClass) n_assert_fail("m_ptSoldierClass", "\\Rising Eagle\\code\\nebula2\\src\\crowd\\weapon_main.cc", 0x4F);
    }
    if (!m_ptGrenadeClass) {
        m_ptGrenadeClass = nKernel_FindClass("mblgrenade");
        if (!m_ptGrenadeClass) n_assert_fail("m_ptGrenadeClass", "\\Rising Eagle\\code\\nebula2\\src\\crowd\\weapon_main.cc", 0x54);
    }
    if (!m_ptMissileClass) {
        m_ptMissileClass = nKernel_FindClass("mblmissile");
        if (!m_ptMissileClass) n_assert_fail("m_ptMissileClass", "\\Rising Eagle\\code\\nebula2\\src\\crowd\\weapon_main.cc", 0x59);
    }
    if (!m_ptSpiderChargeClass) {
        m_ptSpiderChargeClass = nKernel_FindClass("mblspidercharge");
        if (!m_ptSpiderChargeClass) n_assert_fail("m_ptSpiderChargeClass", "\\Rising Eagle\\code\\nebula2\\src\\crowd\\weapon_main.cc", 0x5E);
    }
    if (!m_ptAirburstClass) {
        m_ptAirburstClass = nKernel_FindClass("mblairburst");
        if (!m_ptAirburstClass) n_assert_fail("m_ptAirburstClass", "\\Rising Eagle\\code\\nebula2\\src\\crowd\\weapon_main.cc", 99);
    }

    if (!g_nVariableServer) {
        n_assert_fail("Singleton", "../../code/nebula2/inc\\variable/nvariableserver.h", 0x6F);
    }
    m_iAlphaVarHandle = nVarServer_GetHandleByName(g_pVarName_Alpha);
    m_arrShots.numElements = 0;
    m_iField8A8 = 0;
    m_iField8AC = 0;
}

// 0x004887C0 - mblWeapon::~mblWeapon()
mblWeapon::~mblWeapon()
{
    for (int i = 0; i < 2; ++i) {
        if (nGame_IsClientOrLocal()) {
            if (!m_aFireSounds[i].m_refSound.targetObject) {
                n_assert_fail("this->targetObject", "../../code/nebula2/inc\\kernel/nref.h", 0xCC);
            }
            nAudio_StopInstance(m_aFireSounds[i].m_refSound.targetObject);
            m_aFireSounds[i].m_bMuted = true;
        }
    }

    UnlinkWeaponNRef(m_refOwnerSoldier);
    UnlinkWeaponNRef(m_refAttachBone);

    void* pRaw = m_arrShots.elements;
    m_arrShots.growSize = 0;
    m_arrShots.allocSize = 0;
    m_arrShots.numElements = 0;
    m_arrShots.flags = 0;
    if (pRaw) {
        int iCount = *((int*)pRaw - 1);
        unsigned char* pEnd = (unsigned char*)pRaw + iCount * 0x20;
        for (int k = iCount; k > 0; --k) {
            pEnd -= 0x20;
            *(int*)(pEnd + 0x00)            = 0;
            *(int*)(pEnd + 0x04)            = -1;
            *(int*)(pEnd + 0x08)            = 0;
            *(double*)(pEnd + 0x10)         = g_dWeaponShotExpireDefault;
            *(unsigned short*)(pEnd + 0x18) = 0xFFFF;
        }
        nMem_Delete((int*)pRaw - 1);
        m_arrShots.elements = 0;
    }

    m_strWeaponTag.Free();
    for (int i = 1; i >= 0; --i) UnlinkWeaponNRef(m_aFireSounds[i].m_refSound);
    for (int i = 1; i >= 0; --i) nWeaponMode_Destroy(&m_aModes[i]);
    for (int i = 1; i >= 0; --i) m_astrAmmoNames[i].Free();
    nDynamic_DestroyBase(this);
}

// 0x00484E10 - mblWeapon::SetWeaponState(int iState)
void mblWeapon::SetWeaponState(int iState)
{
    if (iState == 4 || iState == 5 || iState == 7) {
        int bVis = (iState == 4) ? 1 : 0;
        if (iState == 7) m_bFlag884 = true;
        nWeapon_SetSubPartVis(&m_aModes[0].m_astrTags[2], bVis); // +0x5C4
        nWeapon_SetSubPartVis(&m_aModes[1].m_astrTags[2], bVis); // +0x714
        nWeapon_SetSubPartVis(&m_aModes[0].m_astrTags[0], bVis); // +0x59C
        nWeapon_SetSubPartVis(&m_aModes[1].m_astrTags[0], bVis); // +0x6EC
        nWeapon_SetSubPartVis(&m_aModes[0].m_astrTags[1], bVis); // +0x5B0
        nWeapon_SetSubPartVis(&m_aModes[1].m_astrTags[1], bVis); // +0x700
        nWeapon_SetSubPartVis(&m_aModes[0].m_astrTags[3], bVis); // +0x5D8
        nWeapon_SetSubPartVis(&m_aModes[1].m_astrTags[3], bVis); // +0x728
    } else if (iState == 6) {
        m_bFlag884 = true;
    }

    m_iWeaponState = iState;

    if (*(int*)((unsigned char*)g_nNetServer + 0x84) != 0) {
        if (!m_refOwnerSoldier.targetObject) {
            n_assert_fail("this->targetObject", "../../code/nebula2/inc\\kernel/nref.h", 0xAA);
        }
        typedef int (__thiscall *GetClassFn)(nRoot*, int);
        GetClassFn getClass = *(GetClassFn*)(*(unsigned char**)m_refOwnerSoldier.targetObject + 0x1B4);
        if (getClass(m_refOwnerSoldier.targetObject, 0) == 7) {
            bool bHasHeavy = (m_aModes[0].m_iAmmoTypeMask == 0x4000 && m_aModes[0].m_iTotalAmmo != 0) ||
                             (m_aModes[1].m_iAmmoTypeMask == 0x4000 && m_aModes[1].m_iTotalAmmo != 0);
            if (bHasHeavy) {
                nWeapon_SetDualSpecialFlag(m_refOwnerSoldier.targetObject, iState != 6);
            }
        }
    }
}

// 0x00486EA0 - mblWeapon::DropAndAttachWorldModel()
void mblWeapon::DropAndAttachWorldModel()
{
    if (m_aModes[0].m_refVisualModel.targetObject) {
        typedef void (__thiscall *ReleaseFn)(nRoot*);
        ReleaseFn rel = *(ReleaseFn*)(*(unsigned char**)m_aModes[0].m_refVisualModel.targetObject + 4);
        rel(m_aModes[0].m_refVisualModel.targetObject);
        UnlinkWeaponNRef(m_aModes[0].m_refVisualModel);
    }
    m_iWeaponClassTag = 0;

    if (!g_nAnimationServer) {
        n_assert_fail("Singleton", "../../code/nebula2/inc\\anim2/nanimationserver.h", 0x96);
    }
    void* pCloned = nAnimServer_CloneWeaponModel(this, 0, 7);
    if (pCloned) {
        nWeapon_AttachDroppedPhysics(pCloned);
        nWeapon_RegisterDroppedModel(this, pCloned);

        NStr strBase;
        strBase.Init();
        nWeapon_GetFullPath(pCloned, &strBase);

        NStr strFlashP;
        strFlashP.Init();
        strFlashP.Set(strBase.Get());
        strFlashP.Append("/shape0/flash_p/scl");
        void* pFlashP = nKernel_Lookup(strFlashP.Get());
        strFlashP.Free();

        NStr strFlashS;
        strFlashS.Init();
        strFlashS.Set(strBase.Get());
        strFlashS.Append("/shape0/flash_s/scl");
        void* pFlashS = nKernel_Lookup(strFlashS.Get());
        strFlashS.Free();
        strBase.Free();

        if (pFlashS) {
            unsigned char* pParentS = *(unsigned char**)((unsigned char*)pFlashS + 0x34);
            *(pParentS + 0x866) = 0;
            m_aModes[1].m_pFlashNodeB = pFlashS;
            nAnimNode_ResetStartTime(pFlashS, 0.0);
        }
        if (pFlashP) {
            unsigned char* pParentP = *(unsigned char**)((unsigned char*)pFlashP + 0x34);
            *(pParentP + 0x866) = 0;
            m_aModes[0].m_pFlashNodeB = pFlashP;
            nAnimNode_ResetStartTime(pFlashP, 0.0);
        }
    }

    typedef void (__thiscall *UpdateMatFn)(mblWeapon*);
    UpdateMatFn updateMat = *(UpdateMatFn*)(*(unsigned char**)this + 0x38);
    updateMat(this);
    if (m_refOwnerSoldier.targetObject) {
        UnlinkWeaponNRef(m_refOwnerSoldier);
    }

    // Re-parent into global dropped weapons container (0x00A8759C)
    if (g_pDroppedWeaponsRoot) {
        nRef_LinkNode(this, (unsigned char*)g_pDroppedWeaponsRoot + 0x3C);
    }
}

// 0x00487520 - mblWeapon::EquipShowAndNotifyHud()
void mblWeapon::EquipShowAndNotifyHud()
{
    typedef void (__thiscall *SetVisibleFn)(nRoot*, int);
    if (m_aModes[0].m_refVisualModel.targetObject) {
        SetVisibleFn setVis = *(SetVisibleFn*)(*(unsigned char**)m_aModes[0].m_refVisualModel.targetObject + 0xFC);
        setVis(m_aModes[0].m_refVisualModel.targetObject, 1);
    }
    if (m_aModes[1].m_refVisualModel.targetObject) {
        SetVisibleFn setVis = *(SetVisibleFn*)(*(unsigned char**)m_aModes[1].m_refVisualModel.targetObject + 0xFC);
        setVis(m_aModes[1].m_refVisualModel.targetObject, 1);
    }
    if (!m_refOwnerSoldier.targetObject) return;

    bool bIsLocal = (*((unsigned char*)m_refOwnerSoldier.targetObject + 0x2BC) == 1);
    SetWeaponState(bIsLocal ? 4 : 5);

    if (bIsLocal) {
        if (!g_nGuiServer) {
            n_assert_fail("Singleton", "../../code/nebula2/inc\\gui/nguiserver.h", 0x44A);
        }
        unsigned char guiEv[0x70];
        memset(guiEv, 0, sizeof(guiEv));
        nNetEvent_Init(guiEv);

        // Event 0x21: magazine count
        *(int*)(guiEv + 0x00) = 0x21;
        *(int*)(guiEv + 0x3C) = (m_aModes[0].m_iAmmoTypeMask == 0x20000) ? -1 : m_aModes[0].m_arrMagazines.numElements;
        nGui_PushGameEvent(guiEv);

        // Event 0x22: current mag rounds + total reserve + semi/auto flag
        *(int*)(guiEv + 0x00) = 0x22;
        if (m_aModes[0].m_iAmmoTypeMask == 0x20000 || m_aModes[0].m_arrMagazines.numElements == 0) {
            *(int*)(guiEv + 0x3C) = -1;
        } else {
            *(int*)(guiEv + 0x3C) = m_aModes[0].m_arrMagazines.elements[m_aModes[0].m_sCurrentMagIdx];
        }
        *(int*)(guiEv + 0x40)           = (m_aModes[0].m_iAmmoTypeMask == 0) ? -1 : m_aModes[0].m_iTotalAmmo;
        *(unsigned char*)(guiEv + 0x48) = (m_aModes[m_sActiveMode].m_iFireModeType == 1) ? 1 : 0;
        nGui_PushGameEvent(guiEv);

        // Event 0x0B: secondary reserve ammo
        *(int*)(guiEv + 0x00) = 0x0B;
        *(int*)(guiEv + 0x3C) = (m_aModes[1].m_iAmmoTypeMask == 0) ? -1 : m_aModes[1].m_iTotalAmmo;
        nGui_PushGameEvent(guiEv);

        nNetEvent_Free(guiEv);
    }
}

// 0x00487CB0 - mblWeapon::RefillAmmo(int iModeIdx, unsigned int uiAmount)
void mblWeapon::RefillAmmo(int iModeIdx, unsigned int uiAmount)
{
    if (iModeIdx != 0 && iModeIdx != 1) return;

    sWeaponFireMode& mode = m_aModes[iModeIdx];
    if ((m_iWeaponState == 4 || m_iWeaponState == 5) && m_aiModeState[iModeIdx] == 2) {
        char cSub = (char)((iModeIdx != 0) + 2);
        typedef void (__thiscall *StopAnimFn)(mblWeapon*, int, int, char, const char*);
        StopAnimFn stopAnim = *(StopAnimFn*)(*(unsigned char**)this + 0x25C);
        stopAnim(this, iModeIdx, 0x20, cSub, mode.m_strName.Get());

        if (!m_refOwnerSoldier.targetObject) {
            n_assert_fail("this->targetObject", "../../code/nebula2/inc\\kernel/nref.h", 0xCC);
        }
        typedef void (__thiscall *SoldierAnimFn)(nRoot*, int, int, char, const char*, int);
        SoldierAnimFn sAnim = *(SoldierAnimFn*)(*(unsigned char**)m_refOwnerSoldier.targetObject + 0x174);
        sAnim(m_refOwnerSoldier.targetObject, -1, 0x20, cSub, mode.m_strName.Get(), 0);
    }

    m_aiModeState[iModeIdx] = 1;
    if (m_refOwnerSoldier.targetObject) {
        typedef int (__thiscall *GetClassFn)(nRoot*, int);
        GetClassFn getClass = *(GetClassFn*)(*(unsigned char**)m_refOwnerSoldier.targetObject + 0x1B4);
        if (getClass(m_refOwnerSoldier.targetObject, 0) == 7 &&
            m_aModes[0].m_iAmmoTypeMask == m_aModes[1].m_iAmmoTypeMask) {
            m_aiModeState[0] = 1;
            m_aiModeState[1] = 1;
        }
    }

    if ((int)uiAmount < 1) {
        // Full refill of all magazines
        mode.m_iTotalAmmo = 0;
        mode.m_arrMagazines.numElements = 0;
        for (int i = 0; i < (int)mode.m_sMaxMags; ++i) {
            if (mode.m_arrMagazines.elements && i < mode.m_arrMagazines.allocSize) {
                mode.m_arrMagazines.elements[i] = mode.m_iMagCapacity;
                mode.m_arrMagazines.numElements = i + 1;
                mode.m_iTotalAmmo += mode.m_iMagCapacity;
            }
        }
    } else {
        // Partial top-up across existing magazines
        unsigned int uiRem = uiAmount;
        for (int i = 0; i < (int)mode.m_sMaxMags && (int)uiRem > 0; ++i) {
            if (!mode.m_arrMagazines.elements || i >= mode.m_arrMagazines.numElements) break;
            int iCur = mode.m_arrMagazines.elements[i];
            unsigned int uiNeed = (unsigned int)(mode.m_iMagCapacity - iCur);
            unsigned int uiAdd  = (uiNeed < uiRem) ? uiNeed : uiRem;
            mode.m_arrMagazines.elements[i] = iCur + (int)uiAdd;
            uiRem -= uiAdd;
            mode.m_iTotalAmmo += (int)uiAdd;
        }
    }

    nWeapon_SyncMagCaches(this);

    if (m_refOwnerSoldier.targetObject &&
        *((unsigned char*)m_refOwnerSoldier.targetObject + 0x2BC) == 1) {
        if (!g_nGuiServer) {
            n_assert_fail("Singleton", "../../code/nebula2/inc\\gui/nguiserver.h", 0x44A);
        }
        unsigned char guiEv[0x70];
        memset(guiEv, 0, sizeof(guiEv));
        nNetEvent_Init(guiEv);

        if (nSoldier_GetActiveSlot(m_refOwnerSoldier.targetObject) == (short)m_cSlotId) {
            *(int*)(guiEv + 0x00) = 0x21;
            *(int*)(guiEv + 0x3C) = (m_aModes[0].m_iAmmoTypeMask == 0x20000) ? -1 : m_aModes[0].m_arrMagazines.numElements;
            nGui_PushGameEvent(guiEv);

            *(int*)(guiEv + 0x00) = 0x22;
            *(int*)(guiEv + 0x3C) = (m_aModes[0].m_iAmmoTypeMask == 0x20000 || m_aModes[0].m_arrMagazines.numElements == 0)
                                    ? -1 : m_aModes[0].m_arrMagazines.elements[m_aModes[0].m_sCurrentMagIdx];
            *(int*)(guiEv + 0x40) = (m_aModes[0].m_iAmmoTypeMask == 0) ? -1 : m_aModes[0].m_iTotalAmmo;
            *(unsigned char*)(guiEv + 0x48) = (m_aModes[m_sActiveMode].m_iFireModeType == 1) ? 1 : 0;
            nGui_PushGameEvent(guiEv);

            *(int*)(guiEv + 0x00) = 0x0B;
            *(int*)(guiEv + 0x3C) = (m_aModes[1].m_iAmmoTypeMask == 0) ? -1 : m_aModes[1].m_iTotalAmmo;
            nGui_PushGameEvent(guiEv);
        }

        // Event 0x24: weapon slot ammo icon update
        *(int*)(guiEv + 0x00) = 0x24;
        *(int*)(guiEv + 0x3C) = (int)m_cSlotId;
        *(int*)(guiEv + 0x40) = (mode.m_iAmmoTypeMask == 0) ? -1 : mode.m_iTotalAmmo;
        *(int*)(guiEv + 0x44) = iModeIdx;
        nGui_PushGameEvent(guiEv);
        nNetEvent_Free(guiEv);
    }
}

// 0x0048BD70 - mblWeapon::TriggerFireMode(double dTime, short sModeIdx)
void mblWeapon::TriggerFireMode(double dTime, short sModeIdx)
{
    unsigned int uMode = (unsigned int)sModeIdx;
    sWeaponFireMode& mode = m_aModes[uMode];
    bool bFired = false;

    if (mode.m_dLastFireTime + mode.m_dFireInterval <= dTime) {
        bFired = true;
        typedef void (__thiscall *FireCbFn)(mblWeapon*, unsigned int);
        FireCbFn onFire = *(FireCbFn*)(*(unsigned char**)this + 0x25C);
        onFire(this, uMode);

        m_aiModeState[uMode] = nWeapon_ExecuteFireTick(this, sModeIdx);
        mode.m_dLastFireTime = dTime;
    }

    if (m_abTriggerHeld[uMode] && bFired) {
        if ((mode.m_iFireModeType == 0 || mode.m_iFireModeType == 2) && m_aiModeState[uMode] == 2) {
            if (nGame_IsClientOrLocal() && m_aFireSounds[uMode].m_refSound.targetObject) {
                nAudio_StopInstance(m_aFireSounds[uMode].m_refSound.targetObject);
                m_aFireSounds[uMode].m_bMuted = true;
            }
            unsigned char sndTmp[0x18];
            void* pSnd = nSound_CreateOrPlay3D(sndTmp, mode.m_strName.Get(), 1, this, 0, 0, 0);
            nAudio_RegisterInstance(pSnd);
            nRef_SetTarget(&m_aFireSounds[uMode].m_refSound, pSnd);
            m_aFireSounds[uMode].m_bMuted = false;

            if (mode.m_pFlashNodeA) nAnimNode_TriggerStart(mode.m_pFlashNodeA);
            if (mode.m_pFlashNodeB) nAnimNode_TriggerStart(mode.m_pFlashNodeB);
        } else {
            m_abModeSoundPlayed[uMode] = true;
            unsigned char sndTmp[0x18];
            if (mode.m_iSoundVariants < 2) {
                nSound_CreateOrPlay3D(sndTmp, mode.m_strName.Get(), 1, this, 0, 0, 0);
            } else {
                char cPick;
                do {
                    cPick = (char)(rand() % mode.m_iSoundVariants);
                } while (cPick == g_cLastFireSoundIdx);
                g_cLastFireSoundIdx = cPick;
                char szBuf[64];
                sprintf(szBuf, "%s_%i", mode.m_strName.Get(), (int)cPick);
                nSound_CreateOrPlay3D(sndTmp, szBuf, 1, this, 0, 0, 0);
            }
            if (mode.m_pFlashNodeA) {
                nAnimNode_TriggerStart(mode.m_pFlashNodeA);
                nAnimNode_ResetStartTime(mode.m_pFlashNodeA, nWeapon_GetAnimClock());
            }
            if (mode.m_pFlashNodeB) {
                nAnimNode_TriggerStart(mode.m_pFlashNodeB);
                nAnimNode_ResetStartTime(mode.m_pFlashNodeB, nWeapon_GetAnimClock());
            }
        }
        m_abTriggerHeld[uMode] = false;
    }

    if (m_aiModeState[uMode] != 4 && m_aiModeState[uMode] != 0x10) {
        if (mode.m_iFireModeType != 2 || m_sBurstRemaining != 0) return;
    }

    double dSessionTime = *(double*)((unsigned char*)g_nGameServerPtr + 0x3648);
    nWeapon_RecordShotEvent(this, dSessionTime);

    unsigned int uAnimSub = (unsigned int)((sModeIdx != 0) + 2);
    if (m_refOwnerSoldier.targetObject) {
        typedef void (__thiscall *OnRecoilFn)(nRoot*);
        typedef void (__thiscall *PlayAnimFn)(nRoot*, int, int, unsigned int);
        OnRecoilFn onRecoil = *(OnRecoilFn*)(*(unsigned char**)m_refOwnerSoldier.targetObject + 0x238);
        onRecoil(m_refOwnerSoldier.targetObject);

        unsigned int uPlaySub = uAnimSub;
        if (m_iWeaponClassTag == 7) {
            if (m_aiModeState[uMode ^ 1] == 2) {
                if (mode.m_iFireModeType == 0 || mode.m_iFireModeType == 2) {
                    uPlaySub = (unsigned int)(0x0F - (sModeIdx != 0));
                }
            } else {
                uPlaySub = 0x0B;
            }
        }
        PlayAnimFn playAnim = *(PlayAnimFn*)(*(unsigned char**)m_refOwnerSoldier.targetObject + 0x174);
        playAnim(m_refOwnerSoldier.targetObject, -1, 0x20, uPlaySub);
    }

    if (mode.m_iFireModeType == 0 || mode.m_iFireModeType == 2) {
        int iSaved = m_aiModeState[uMode];
        m_aiModeState[uMode] = 2;
        typedef void (__thiscall *FireAnimFn)(mblWeapon*, unsigned int, int);
        FireAnimFn fireAnim = *(FireAnimFn*)(*(unsigned char**)this + 0x25C);
        fireAnim(this, uMode, 0x20);
        if (mode.m_iFireModeType == 2 && m_sBurstRemaining == 0 && iSaved == 2) {
            m_aiModeState[uMode] = 1;
        } else {
            m_aiModeState[uMode] = iSaved;
        }
    }
}
