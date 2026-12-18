// crowd_combat.h - Phase 3 Batch 3C class layouts:
//   mblTurret       (0x00478D30..0x0047EDB0, vtable 0x0097AFD8, inherits nStaticNode)
//   mblWeapon       (0x00484E10..0x0048BD70, vtable 0x0097BA78, inherits nDynamicNode)
//   mblArmory       (0x004B6750..0x004B98A0, inherits nSceneNode)
//   mblBattleHacker (0x00469130..0x0046F310, vtable 0x00979488, inherits mblSoldier)
#ifndef CROWD_COMBAT_H
#define CROWD_COMBAT_H

#include <stddef.h>
#include <stdint.h>
#include "crowd_entities.h"
#include "crowd_externs.h"

// ============================================================================
// mblWeapon fire-mode block (sizeof == 0x150, verified in 0x00488320, 0x00487520, 0x004B7E40)
// ============================================================================
struct sWeaponFireMode
{
    NStr          m_strName;                // +0x00..+0x13
    NStr          m_strHudIcon;             // +0x14..+0x27
    int           m_iAmmoTypeMask;          // +0x28 (+0x580 / +0x6D0 in mblWeapon)
    short         m_sMaxMags;               // +0x2C (+0x584)
    short         m_pad2E;                  // +0x2E
    int           m_iMagCapacity;           // +0x30 (+0x588)
    int           m_pad34;                  // +0x34
    double        m_dFireInterval;          // +0x38..+0x3F (+0x590)
    int           m_iField40;               // +0x40 (+0x598) UNVERIFIED
    NStr          m_astrTags[8];            // +0x44..+0xE3 (index 7 @ +0xD0 == +0x628 in weapon_cmds)
    int           m_aiParams[7];            // +0xE4..+0xFF (+0x63C..+0x654 in weapon_cmds)
    bool          m_bFlag100;               // +0x100 UNVERIFIED
    char          m_pad101[3];              // +0x101..+0x103
    void*         m_pFlashNodeA;            // +0x104 (+0x65C)
    void*         m_pFlashNodeB;            // +0x108 (+0x660)
    int           m_iSoundVariants;         // +0x10C (+0x664, init 1)
    NArray<int>   m_arrMagazines;           // +0x110..+0x123 (+0x668, numElements @ +0x670)
    short         m_sCurrentMagIdx;         // +0x124 (+0x67C)
    short         m_pad126;                 // +0x126
    double        m_dLastFireTime;          // +0x128..+0x12F (+0x680)
    int           m_iFireModeType;          // +0x130 (+0x688: 0/2 auto/burst, 1 semi)
    int           m_iTotalAmmo;             // +0x134 (+0x68C / +0x7DC)
    int           m_iMaxTotalAmmo;          // +0x138 (+0x690 / +0x7E0)
    NRef<nRoot>   m_refVisualModel;         // +0x13C..+0x14B (targetObject @ +0x148 == +0x6A0 / +0x7F0)
    int           m_pad14C;                 // +0x14C..+0x14F
};
typedef char sWeaponFireMode_size_is_0x150[(sizeof(sWeaponFireMode) == 0x150) ? 1 : -1];
typedef char sWeaponFireMode_tag7_is_0xD0[(offsetof(sWeaponFireMode, m_astrTags) + 7 * sizeof(NStr) == 0xD0) ? 1 : -1];
typedef char sWeaponFireMode_mags_is_0x110[(offsetof(sWeaponFireMode, m_arrMagazines) == 0x110) ? 1 : -1];
typedef char sWeaponFireMode_vis_is_0x148[(offsetof(sWeaponFireMode, m_refVisualModel) + offsetof(NRef<nRoot>, targetObject) == 0x148) ? 1 : -1];

struct sWeaponSoundRef
{
    NRef<nRoot>   m_refSound;               // +0x00..+0x0F (targetObject @ +0x0C)
    int           m_iSoundParam;            // +0x10
    bool          m_bMuted;                 // +0x14 (init 1)
    char          m_pad15[3];               // +0x15..+0x17
};
typedef char sWeaponSoundRef_size_is_0x18[(sizeof(sWeaponSoundRef) == 0x18) ? 1 : -1];

// mblWeapon (weapon_main.cc + weapon_cmds.cc, vtable 0x0097BA78)
class mblWeapon : public nDynamicNode
{
public:
    mblWeapon();                                                    // 0x00488320
    virtual ~mblWeapon();                                           // 0x004887C0

    void SetWeaponState(int iState);                                // 0x00484E10
    void DropAndAttachWorldModel();                                 // 0x00486EA0
    void EquipShowAndNotifyHud();                                   // 0x00487520
    void RefillAmmo(int iModeIdx, unsigned int uiAmount);           // 0x00487CB0
    void TriggerFireMode(double dTime, short sModeIdx);             // 0x0048BD70
    void SetModeFireParams(int iModeIdx, const NStr& strTag,
                           const int aParams[7]);                   // 0x004BD4F0

    char            m_pad520[8];            // +0x520..+0x527 UNVERIFIED
    int             m_iWeaponSlotIndex;     // +0x528 (init -1; set by weapon_cmds 0x004BD470)
    NStr            m_astrAmmoNames[2];     // +0x52C..+0x553
    int             m_pad554;               // +0x554..+0x557
    sWeaponFireMode m_aModes[2];            // +0x558..+0x7F7 (primary +0x558, secondary +0x6A8)
    short           m_sActiveMode;          // +0x7F8 (0=primary, 1=secondary)
    short           m_pad7FA;               // +0x7FA..+0x7FB
    int             m_aiModeState[2];       // +0x7FC..+0x803 (1=ready, 2=reloading, 4/0x10=firing)
    char            m_pad804[8];            // +0x804..+0x80B UNVERIFIED
    bool            m_abTriggerHeld[2];     // +0x80C..+0x80D
    char            m_pad80E[2];            // +0x80E..+0x80F
    sWeaponSoundRef m_aFireSounds[2];       // +0x810..+0x83F
    int             m_iWeaponState;         // +0x840 (init 6; 4/5=reloading/1P/3P, 6=holstered, 7=hidden)
    NRef<nRoot>     m_refOwnerSoldier;      // +0x844..+0x853 (targetObject @ +0x850)
    int             m_iWeaponClassTag;      // +0x854 (7 = dual/special)
    char            m_cSlotId;              // +0x858
    char            m_pad859[3];            // +0x859..+0x85B
    NStr            m_strWeaponTag;         // +0x85C..+0x86F
    bool            m_abModeSoundPlayed[2]; // +0x870..+0x871
    char            m_pad872[2];            // +0x872..+0x873
    NRef<nRoot>     m_refAttachBone;        // +0x874..+0x883 (targetObject @ +0x880)
    bool            m_bFlag884;             // +0x884 UNVERIFIED
    char            m_pad885;               // +0x885
    unsigned short  m_usNetId;              // +0x886 (init 0xFFFF)
    bool            m_bFlag888;             // +0x888 UNVERIFIED
    char            m_pad889[3];            // +0x889..+0x88B
    int             m_iField88C;            // +0x88C UNVERIFIED
    int             m_iField890;            // +0x890 UNVERIFIED
    NArray<void*>   m_arrShots;             // +0x894..+0x8A7 (elem stride 0x20 in dtor)
    int             m_iField8A8;            // +0x8A8 UNVERIFIED
    int             m_iField8AC;            // +0x8AC UNVERIFIED
    short           m_sBurstRemaining;      // +0x8B0
    short           m_pad8B2;               // +0x8B2
    int             m_iAlphaVarHandle;      // +0x8B4

    static void*    m_ptSoldierClass;       // 0x00A268D4 ("mblsoldier")
    static void*    m_ptGrenadeClass;       // 0x00A268D8 ("mblgrenade")
    static void*    m_ptMissileClass;       // 0x00A268DC ("mblmissile")
    static void*    m_ptSpiderChargeClass;  // 0x00A268E0 ("mblspidercharge")
    static void*    m_ptAirburstClass;      // 0x00A268E4 ("mblairburst")
};
typedef char mblWeapon_slot_is_0x528[(offsetof(mblWeapon, m_iWeaponSlotIndex) == 0x528) ? 1 : -1];
typedef char mblWeapon_mode0_is_0x558[(offsetof(mblWeapon, m_aModes) == 0x558) ? 1 : -1];
typedef char mblWeapon_mode1_is_0x6A8[(offsetof(mblWeapon, m_aModes) + sizeof(sWeaponFireMode) == 0x6A8) ? 1 : -1];
typedef char mblWeapon_act_is_0x7F8[(offsetof(mblWeapon, m_sActiveMode) == 0x7F8) ? 1 : -1];
typedef char mblWeapon_own_is_0x850[(offsetof(mblWeapon, m_refOwnerSoldier) + offsetof(NRef<nRoot>, targetObject) == 0x850) ? 1 : -1];
typedef char mblWeapon_alpha_is_0x8B4[(offsetof(mblWeapon, m_iAlphaVarHandle) == 0x8B4) ? 1 : -1];

// ============================================================================
// mblArmory (armory_main.cc, inherits nSceneNode)
// ============================================================================
struct sArmoryLoadout
{
    int  m_iClassId;                        // +0x00
    int  m_iTeamId;                         // +0x04
    NStr m_astrWeaponNames[7];              // +0x08..+0x93 (7 * 0x14 = 0x8C)
};
typedef char sArmoryLoadout_size_is_0x94[(sizeof(sArmoryLoadout) == 0x94) ? 1 : -1];

struct sArmorySlot
{
    char            m_pad00[0x18];          // +0x00..+0x17 UNVERIFIED
    NRef<mblWeapon> m_refWeapon;            // +0x18..+0x27 (targetObject @ +0x24 -> +0x174 + i*0x2C)
    bool            m_bAvailable;           // +0x28 (+0x178 + i*0x2C)
    char            m_pad29[3];             // +0x29..+0x2B
};
typedef char sArmorySlot_size_is_0x2C[(sizeof(sArmorySlot) == 0x2C) ? 1 : -1];

class mblArmory : public nSceneNode
{
public:
    mblArmory() {}                                                  // UNVERIFIED
    virtual ~mblArmory() {}                                         // UNVERIFIED

    void AttachWeaponAnimations();                                  // 0x004B6750
    void ResupplyAllWeapons(short sMask);                           // 0x004B7080
    void FinishWeaponSwitch();                                      // 0x004B79E0
    void PushWeaponSlotHudEvents(int iSlot, bool bIncludeName);     // 0x004B7E40
    bool SwitchWeaponSlot(short sSlotKey, int iMode);               // 0x004B8780
    int  AddWeaponByName(const char* szPrimary, const char* szAlt); // 0x004B9640
    void EquipDefaultClassLoadout();                                // 0x004B98A0

    NArray<sArmoryLoadout> m_arrLoadouts;   // +0x134..+0x147
    bool                   m_bArmoryReady;  // +0x148
    char                   m_pad149;        // +0x149
    short                  m_sCurrentSlot;  // +0x14A (init -1)
    short                  m_sPendingSlot;  // +0x14C
    short                  m_sPrevSlot;     // +0x14E
    sArmorySlot            m_aSlots[7];     // +0x150..+0x283 (0x150 + 7*0x2C == 0x284)
    nVirtualEntityNode*    m_pOwnerSoldier; // +0x284 (+0x2BC local flag, +0x2BE id, +0x798 1st-person)
    mblWeapon*             m_pActiveWeapon; // +0x288
    char                   m_pad28C[0x18];  // +0x28C..+0x2A3 UNVERIFIED
    nRoot*                 m_pPrevModel;    // +0x2A4
    nRoot*                 m_pNextModel;    // +0x2A8
};
typedef char mblArmory_slot0_is_0x174[(offsetof(mblArmory, m_aSlots) + offsetof(sArmorySlot, m_refWeapon) + offsetof(NRef<mblWeapon>, targetObject) == 0x174) ? 1 : -1];
typedef char mblArmory_avail_is_0x178[(offsetof(mblArmory, m_aSlots) + offsetof(sArmorySlot, m_bAvailable) == 0x178) ? 1 : -1];
typedef char mblArmory_owner_is_0x284[(offsetof(mblArmory, m_pOwnerSoldier) == 0x284) ? 1 : -1];

// ============================================================================
// mblTurret (turret_main.cc, vtable 0x0097AFD8, inherits nStaticNode)
// ============================================================================
class mblTurret : public nStaticNode
{
public:
    mblTurret();                                                    // 0x0047CC50
    virtual ~mblTurret();                                           // 0x0047CFA0

    static nRoot* LookupWeaponTemplate(const char* szName);         // 0x00478D30
    void UpdateAimInterpolation(double dTime);                      // 0x0047A300
    void ForceSelfDestruct();                                       // 0x0047A710
    bool OnApplyDamage();                                           // 0x0047A800
    void EquipTurretWeapons();                                      // 0x0047B780
    bool ResetTurretState();                                        // 0x0047DFF0
    bool HandleHackCommand(short sCmd, nVirtualEntityNode* pHacker);// 0x0047EDB0

    NRef<mblWeapon> m_refWeapon;            // +0x470..+0x47F (targetObject @ +0x47C)
    float           m_fMinPitch;            // +0x480 (init 5.0f)
    float           m_fMaxPitch;            // +0x484 (init 15.0f)
    float           m_fTargetYaw;           // +0x488
    float           m_fTargetPitch;         // +0x48C
    int             m_pad490;               // +0x490
    float           m_vTankEuler[3];        // +0x494..+0x49F
    float           m_vGunEuler[3];         // +0x4A0..+0x4AB
    char            m_pad4AC[0x4D8 - 0x4AC];// +0x4AC..+0x4D7 UNVERIFIED
    float           m_fMaxYawDeg;           // +0x4D8 (init 360.0f)
    int             m_pad4DC;               // +0x4DC
    float           m_fMaxPitchRad;         // +0x4E0 (init PI/2)
    NRef<nRoot>     m_refNode4E4;           // +0x4E4..+0x4F3 (targetObject @ +0x4F0)
    int             m_pad4F4;               // +0x4F4
    bool            m_bActive4F8;           // +0x4F8 (init 1)
    char            m_pad4F9[3];            // +0x4F9..+0x4FB
    float           m_fDetectRange;         // +0x4FC (init 25.0f)
    NRef<nRoot>     m_snTank;               // +0x500..+0x50F (targetObject @ +0x50C, "base/tank")
    NRef<nRoot>     m_snGun;                // +0x510..+0x51F (targetObject @ +0x51C)
    bool            m_bFiring;              // +0x520
    bool            m_bAimInterpolating;    // +0x521
    char            m_pad522[6];            // +0x522..+0x527
    double          m_dLastUpdateTime;      // +0x528..+0x52F
    float           m_fInterpEndTime;       // +0x530
    float           m_fInterpCurTime;       // +0x534
    NArray<void*>   m_arrTargets;           // +0x538..+0x54B
    NRef<nRoot>     m_ref54C;               // +0x54C..+0x55B (targetObject @ +0x558)
    NStr            m_astrMountNames[4];    // +0x55C..+0x5AB
    NStr            m_astrTurretWeapons[2]; // +0x5AC..+0x5D3 (primary +0x5AC, secondary +0x5C0)
    float           m_fFireRateScale;       // +0x5D4 (init 1.0f)
    int             m_iBurstCount;          // +0x5D8 (init 1)
    int             m_iBurstMask;           // +0x5DC (init 0x20)
    int             m_iTargetId;            // +0x5E0 (init -1)
    char            m_pad5E4[0x608 - 0x5E4];// +0x5E4..+0x607 UNVERIFIED
    int             m_iBonusAmmo;           // +0x608 (init 2000)
    char            m_pad60C[8];            // +0x60C..+0x613 UNVERIFIED
    bool            m_bOffline;             // +0x614
    bool            m_bRemoteControlled;    // +0x615
    char            m_pad616[2];            // +0x616..+0x617
    void*           m_pControllerSoldier;   // +0x618
    char            m_pad61C[0x628 - 0x61C];// +0x61C..+0x627 UNVERIFIED
    float           m_matTurret[16];        // +0x628..+0x667
    NArray<void*>   m_arr668;               // +0x668..+0x67B
    int             m_pad67C;               // +0x67C..+0x67F
    double          m_dTimer680;            // +0x680..+0x687
    NArray<void*>   m_arr688;               // +0x688..+0x69B
    bool            m_bFlag69C;             // +0x69C
    char            m_pad69D[3];            // +0x69D..+0x69F
    float           m_fSavedTankYaw;        // +0x6A0
    NArray<void*>   m_arrBreakableParts;    // +0x6A4..+0x6B7 (elem stride 0x120)
    char            m_pad6B8[8];            // +0x6B8..+0x6BF UNVERIFIED
    bool            m_bRepairing;           // +0x6C0
    bool            m_bDestroyed;           // +0x6C1
    char            m_pad6C2[2];            // +0x6C2..+0x6C3
    float           m_fRepairRate;          // +0x6C4 (20.0f when repairing)
    NStr            m_strHackerName;        // +0x6C8..+0x6DB
    NStr            m_strHackerClan;        // +0x6DC..+0x6EF
    void*           m_pOwnerHacker;         // +0x6F0
};
typedef char mblTurret_weap_is_0x47C[(offsetof(mblTurret, m_refWeapon) + offsetof(NRef<mblWeapon>, targetObject) == 0x47C) ? 1 : -1];
typedef char mblTurret_tank_is_0x50C[(offsetof(mblTurret, m_snTank) + offsetof(NRef<nRoot>, targetObject) == 0x50C) ? 1 : -1];
typedef char mblTurret_wstr_is_0x5AC[(offsetof(mblTurret, m_astrTurretWeapons) == 0x5AC) ? 1 : -1];
typedef char mblTurret_ammo_is_0x608[(offsetof(mblTurret, m_iBonusAmmo) == 0x608) ? 1 : -1];
typedef char mblTurret_own_is_0x6F0[(offsetof(mblTurret, m_pOwnerHacker) == 0x6F0) ? 1 : -1];

// ============================================================================
// mblBattleHacker (battlehacker_main.cc, vtable 0x00979488, inherits mblSoldier up to +0x2128)
// ============================================================================
class mblBattleHacker : public nVirtualEntityNode
{
public:
    mblBattleHacker();                                              // 0x0046F310
    virtual ~mblBattleHacker() {}                                   // UNVERIFIED

    bool  LoadSecurityGrid();                                       // 0x0046A6A0
    void  CancelActiveHack(unsigned short* pOutAction);             // 0x0046AE10
    void  OnHackAttemptResult(bool bGranted);                       // 0x0046B0E0
    void* RaycastHackableTarget();                                  // 0x0046B780
    void  UpdateResupplyAura();                                     // 0x00469130 (sibling support/medic aura [?])

    char            m_soldierBody[0x2128 - sizeof(nVirtualEntityNode)]; // +0x458..+0x2127 (mblSoldier base, verified in Batch 3D)
    bool            m_bFlag2128;            // +0x2128 UNVERIFIED
    bool            m_bFlag2129;            // +0x2129 UNVERIFIED
    bool            m_bFlag212A;            // +0x212A UNVERIFIED
    char            m_pad212B;              // +0x212B
    int             m_iField212C;           // +0x212C UNVERIFIED
    bool            m_bFlag2130;            // +0x2130 UNVERIFIED
    char            m_pad2131[0x2164 - 0x2131]; // +0x2131..+0x2163 UNVERIFIED
    int             m_iField2164;           // +0x2164
    bool            m_bFlag2168;            // +0x2168
    char            m_pad2169[3];           // +0x2169..+0x216B
    int             m_iField216C;           // +0x216C
    char            m_pad2170[8];           // +0x2170..+0x2177
    NArray<void*>   m_arrGridNodes;         // +0x2178..+0x218B
    int             m_iField218C;           // +0x218C
    bool            m_bHackingActive;       // +0x2190 (overlaps resupply NArray in sibling class)
    char            m_pad2191[3];           // +0x2191..+0x2193
    nVirtualEntityNode* m_pHackTarget;      // +0x2194
    char            m_pad2198[8];           // +0x2198..+0x219F
    void*           m_ptSecurityGrid;       // +0x21A0
    char            m_pad21A4[0x21B4 - 0x21A4]; // +0x21A4..+0x21B3
    NArray<void*>   m_arrHackLinks;         // +0x21B4..+0x21C7 (overlaps NStr @ +0x21B8 in sibling)
    NArray<void*>   m_arrRayHits;           // +0x21C8..+0x21DB (0x872..0x876 dwords; elem stride 0x28)
    int             m_iField21DC;           // +0x21DC
    char            m_pad21E0[4];           // +0x21E0..+0x21E3
    bool            m_bHackSilent;          // +0x21E4
    bool            m_bHackPendingVoice;    // +0x21E5
    char            m_pad21E6[0x21F8 - 0x21E6]; // +0x21E6..+0x21F7
    float           m_fGridParamA;          // +0x21F8 (0x3D567750 ~0.05236f)
    float           m_fGridParamB;          // +0x21FC (1.0f)
    float           m_fGridParamC;          // +0x2200 (7.0f)
    float           m_fGridParamD;          // +0x2204 (500.0f)
    bool            m_bGridFlagA;           // +0x2208 (init 1)
    bool            m_bGridFlagB;           // +0x2209 (init 1)
    char            m_pad220A[0x22BC - 0x220A]; // +0x220A..+0x22BB UNVERIFIED
    NStr            m_strHackSound;         // +0x22BC..+0x22CF (len @ +0x22CE)
};
typedef char mblBattleHacker_hack_is_0x2190[(offsetof(mblBattleHacker, m_bHackingActive) == 0x2190) ? 1 : -1];
typedef char mblBattleHacker_grid_is_0x21A0[(offsetof(mblBattleHacker, m_ptSecurityGrid) == 0x21A0) ? 1 : -1];
typedef char mblBattleHacker_snd_is_0x22BC[(offsetof(mblBattleHacker, m_strHackSound) == 0x22BC) ? 1 : -1];

#endif // CROWD_COMBAT_H
