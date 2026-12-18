// gui_hud.h - Reconstructed Batch 4C GUI HUD, Class/Weapon, Tactical Map, Deploy & Training screens.
// All class sizes, direct parent classes, and vtables verified from RisingEagle.exe AddModule / n_init / n_new:
// Sub-group 1 (In-Game HUD & Class/Weapon Selection — 12 classes):
//   nGuiBaseHudComponents          : nGuiWindow            (sizeof == 0x2FA8, vtable 0x00992818)
//   nGuiCommandMenu                : nGuiFormLayout        (sizeof == 0x03C0, vtable 0x009A9238)
//   nGuiAbe                        : nGuiBaseHudComponents (sizeof == 0x3108, vtable 0x00990088)
//   nGuiTrooper                    : nGuiBaseHudComponents (sizeof == 0x3118, vtable 0x0098F638)
//   nGuiBattleHacker               : nGuiTrooper           (sizeof == 0x3280, vtable 0x0098EEA0)
//   nGuiPlatoonLeader              : nGuiTrooper           (sizeof == 0x3220, vtable 0x0098E730)
//   nGuiSquadLeader                : nGuiTrooper           (sizeof == 0x3170, vtable 0x0098DFC8)
//   nGuiAbeWeaponSelectionScreen   : nGuiFormLayout        (sizeof == 0x0598, vtable 0x009AB420)
//   nGuiSniperWeaponSelectionScreen: nGuiFormLayout        (sizeof == 0x03E8, vtable 0x00996850)
//   nGuiGameSettingsAbeScreen      : nGuiFormLayout        (sizeof == 0x0480, vtable 0x009A50D0)
//   nGuiGameSettingsTroopersScreen : nGuiFormLayout        (sizeof == 0x0480, vtable 0x009A3E88)
//   nGuiSessionStatsScreen         : nGuiFormLayout        (sizeof == 0x2230, vtable 0x009972B0)
// Sub-group 2 (Tactical Map, Deploy, Briefing & Training Screens — 12 classes):
//   nGuiBattleMapScreen            : nGuiFormLayout        (sizeof == 0x0850, vtable 0x009A9C68)
//   nGuiBriefingScreen             : nGuiFormLayout        (sizeof == 0x0480, vtable 0x009A9630)
//   nGuiDeployOrderOfBattleScreen  : nGuiFormLayout        (sizeof == 0x0898, vtable 0x009A5BA0)
//   nGuiDeployScreen               : nGuiFormLayout        (sizeof == 0x03F0, vtable 0x009A57E0)
//   nGuiMissionPreperationScreen   : nGuiFormLayout        (sizeof == 0x0428, vtable 0x009A0508)
//   nGuiSelectionScreen            : nGuiFormLayout        (sizeof == 0x03E8, vtable 0x0099BCD8)
//   nGuiSelectPositionScreen       : nGuiFormLayout        (sizeof == 0x1290, vtable 0x0099B250)
//   nGuiSelectSideScreen           : nGuiFormLayout        (sizeof == 0x0398, vtable 0x0099A560)
//   nGuiTrainingScreen             : nGuiFormLayout        (sizeof == 0x0330, vtable 0x00996218)
//   nGuiSideTrainingScreen         : nGuiFormLayout        (sizeof == 0x03B0, vtable 0x00996CF8)
//   nGuiVideoTrainingScreen        : nGuiFormLayout        (sizeof == 0x0320, vtable 0x009954C0)
//   nGuiXRangeScreen               : nGuiFormLayout        (sizeof == 0x0338, vtable 0x00995228)
#ifndef GUI_HUD_H
#define GUI_HUD_H

#include <stddef.h>
#include <stdint.h>
#include "gui_screens.h"

class nGuiCommandMenu;

// ============================================================================
// Helper entry structs for HUD & Command Menu arrays (UNVERIFIED full padding)
// ============================================================================
struct sGuiCommandEntry
{
    NRef<nGuiButton> command;                   // +0x00..+0x0F (target @ +0x0C)
    NRef<nGuiLabel>  commandName;               // +0x10..+0x1F (target @ +0x1C)
    NRef<nGuiLabel>  commandInfo;               // +0x20..+0x2F (target @ +0x2C) UNVERIFIED
    int              commandId;                 // +0x30 UNVERIFIED
};
typedef char sGuiCommandEntry_cmd_is_0x0C[(offsetof(sGuiCommandEntry, command) + offsetof(NRef<nGuiButton>, targetObject) == 0x0C) ? 1 : -1];

struct sGuiHudMapEntry
{
    NRef<nGuiLabel>  refLabel;                  // +0x00..+0x0F (target @ +0x0C)
    NRef<nGuiLabel>  refSecondaryLabel;         // +0x10..+0x1F (target @ +0x1C) UNVERIFIED
    int              entityId;                  // +0x20 UNVERIFIED
};

struct sGuiBattleMapObject
{
    NRef<nGuiLabel>     refObjectLabel;         // +0x00..+0x0F (target @ +0x0C)
    NRef<nGuiTextLabel> refObjectNameLabel;     // +0x10..+0x1F (target @ +0x1C)
    float               worldPos[2];            // +0x20..+0x27 UNVERIFIED
};

// ============================================================================
// Sub-group 1: In-Game HUD & Class/Weapon Selection (12 classes)
// ============================================================================

// nGuiCommandMenu (sizeof == 0x3C0, inherits nGuiFormLayout 0x2C8, vt 0x009A9238)
class nGuiCommandMenu : public nGuiFormLayout
{
public:
    nGuiCommandMenu();                                                          // 0x0079AC40
    virtual ~nGuiCommandMenu();

    virtual bool OnButtonDown(const nGuiVec2& pos);                             // 0x00798E60
    virtual bool OnButtonUp(const nGuiVec2& pos);                               // 0x00798F40
    virtual void OnShow();                                                      // 0x0079A470
    virtual void OnFrame();                                                     // 0x00798500
    virtual void OnEvent(const nGuiEvent& ev);                                  // 0x0079A1C0

    void         AddCommand(const char* cmdBrush, const char* colorBrush, bool isPlatoonLeader); // 0x0079ADB0
    void         AddSupportCommand(const char* supportBrush, bool isPlatoonLeader);              // 0x0079B860

public:
    NArray<sGuiCommandEntry> m_arrCommands;     // +0x2C8..+0x2DB (num @ +0x2D0, elems @ +0x2D8)
    char                     m_pad2DC[0x304 - 0x2DC]; // +0x2DC..+0x303 UNVERIFIED
    NRef<nGuiLabel>          refWidgetBG;       // +0x304..+0x313 (target @ +0x310)
    NRef<nGuiLabel>          refBackground;     // +0x314..+0x323 (target @ +0x320)
    NRef<nGuiButton>         refCancelButton;   // +0x324..+0x333 (target @ +0x330)
    NRef<nGuiLabel>          refCancelName;     // +0x334..+0x343 (target @ +0x340)
    char                     m_pad344[0x388 - 0x344]; // +0x344..+0x387 UNVERIFIED
    int                      m_iSelectedCommand;// +0x388 (-1 == cancelled)
    char                     m_pad38C[0x3C0 - 0x38C]; // +0x38C..+0x3BF UNVERIFIED
};
typedef char nGuiCommandMenu_size_is_0x3C0[(sizeof(nGuiCommandMenu) == 0x3C0) ? 1 : -1];
typedef char nGuiCommandMenu_cmds_is_0x2C8[(offsetof(nGuiCommandMenu, m_arrCommands) == 0x2C8) ? 1 : -1];
typedef char nGuiCommandMenu_cancel_is_0x330[(offsetof(nGuiCommandMenu, refCancelButton) + offsetof(NRef<nGuiButton>, targetObject) == 0x330) ? 1 : -1];
typedef char nGuiCommandMenu_sel_is_0x388[(offsetof(nGuiCommandMenu, m_iSelectedCommand) == 0x388) ? 1 : -1];

// nGuiBaseHudComponents (sizeof == 0x2FA8, inherits nGuiWindow 0x348, vt 0x00992818)
class nGuiBaseHudComponents : public nGuiWindow
{
public:
    nGuiBaseHudComponents();                                                    // 0x006356D0
    virtual ~nGuiBaseHudComponents();

    virtual bool OnMouseMoved(const nGuiVec2& pos);                             // 0x0060CB60
    virtual void OnKeyUp(int key);                                              // 0x00626360
    virtual void OnShow();                                                      // 0x00608B30
    virtual void OnFrame();                                                     // 0x00640D90
    virtual void OnEvent(const nGuiEvent& ev);                                  // 0x00637C50

    // HUD virtual extensions (vt[33], vt[39..49])
    virtual void UpdateHudLayout();                                             // 0x006487F0 (vt[33])
    virtual void InitHudWidgets();                                              // 0x0064A850 (vt[39])
    virtual void SetWeaponDisplay(const char* name, int ammoType);              // 0x0051B1E0 (vt[40])
    virtual void SetWeaponBounds(int minVal, int maxVal);                       // 0x0051B1E0 (vt[41])
    virtual void UpdatePrimaryAmmo(int ammo, void* extra);                      // 0x00608DC0 (vt[42])
    virtual void UpdateSecondaryAmmo(int ammo);                                 // 0x0051B620 (vt[43])
    virtual void UpdateMagazineCount(int mags);                                 // 0x0051B620 (vt[44])
    virtual void SetWeaponSlotInfo(int slot, int typeId, const char* wpnName,
                                   int iconId, int teamId);                     // 0x004B3010 (vt[45])
    virtual void SetScopeVisible(bool visible);                                 // 0x0060DE10 (vt[46])
    virtual void OnCommandSelectionChanged(int squadIdx);                       // 0x00608DE0 (vt[47])
    virtual void SetCommandMenuVisible(bool visible);                           // 0x00608DF0 (vt[48])
    virtual void SetHackIndicatorVisible(bool visible);                         // 0x0051B620 (vt[49])

    void         UpdateSquadMemberMapInfo(int index);                           // 0x00631DD0
    void         AddSpiderMarker(int index);                                    // 0x0063FF80
    void         AddTurretMarker(int index);                                    // 0x006411D0
    void         AddGrenadeMarker(int index, int grenadeType);                  // 0x00642220
    void         AddSupportMarker(int index);                                   // 0x00642970
    void         GrowMemberMapList();                                           // 0x006461B0

public:
    char                    m_pad0348[0x0398 - 0x0348]; // +0x0348..+0x0397 UNVERIFIED
    int                     m_iActiveWeaponSlot;        // +0x0398
    char                    m_pad039C[0x0910 - 0x039C]; // +0x039C..+0x090F UNVERIFIED weapon & hud refs
    NRef<nGuiLabel>         refRightBarA;               // +0x0910..+0x091F (target @ +0x091C)
    NRef<nGuiLabel>         refRightBarB;               // +0x0920..+0x092F (target @ +0x092C)
    char                    m_pad0930[0x1D5C - 0x0930]; // +0x0930..+0x1D5B UNVERIFIED
    NRef<nGuiWidget>        refTacticalMapOverlay;      // +0x1D5C..+0x1D6B (target @ +0x1D68)
    char                    m_pad1D6C[0x2184 - 0x1D6C]; // +0x1D6C..+0x2183 UNVERIFIED
    float                   m_fChatInputCooldown;       // +0x2184
    char                    m_pad2188[0x2226 - 0x2188]; // +0x2188..+0x2225 UNVERIFIED
    bool                    m_bHudActive;               // +0x2226
    bool                    m_bScopeVisible;            // +0x2227
    char                    m_pad2228[0x222E - 0x2228]; // +0x2228..+0x222D UNVERIFIED
    bool                    m_bMouseZoneLeft;           // +0x222E
    bool                    m_bMouseZoneRight;          // +0x222F
    char                    m_pad2230[0x2235 - 0x2230]; // +0x2230..+0x2234 UNVERIFIED
    bool                    m_bOverlayLock;             // +0x2235
    bool                    m_bOverlaySubMode;          // +0x2236
    bool                    m_bCommandOverlayOpen;      // +0x2237
    char                    m_pad2238[0x2260 - 0x2238]; // +0x2238..+0x225F UNVERIFIED
    float                   m_vMouseAnchor[4];          // +0x2260..+0x226F
    char                    m_pad2270[0x22C8 - 0x2270]; // +0x2270..+0x22C7 UNVERIFIED
    NRef<nGuiLabel>         refScopeOverlayA;           // +0x22C8..+0x22D7 (target @ +0x22D4)
    NRef<nGuiLabel>         refScopeOverlayB;           // +0x22D8..+0x22E7 (target @ +0x22E4)
    char                    m_pad22E8[0x26FC - 0x22E8]; // +0x22E8..+0x26FB UNVERIFIED
    NArray<sGuiHudMapEntry> m_arrMemberMapList;         // +0x26FC..+0x270F (num @ +0x2704, elems @ +0x270C)
    char                    m_pad2710[0x2720 - 0x2710]; // +0x2710..+0x271F UNVERIFIED
    NArray<sGuiHudMapEntry> m_arrSupportList;           // +0x2720..+0x2733 (num @ +0x2728, elems @ +0x2730)
    char                    m_pad2734[0x2758 - 0x2734]; // +0x2734..+0x2757 UNVERIFIED
    NArray<sGuiHudMapEntry> m_arrTurretList;            // +0x2758..+0x276B (num @ +0x2760, elems @ +0x2768)
    char                    m_pad276C[0x277C - 0x276C]; // +0x276C..+0x277B UNVERIFIED
    int                     m_iHudMode;                 // +0x277C
    char                    m_pad2780[0x28E0 - 0x2780]; // +0x2780..+0x28DF UNVERIFIED
    int                     m_iWeaponClassMode;         // +0x28E0
    char                    m_pad28E4[0x28EA - 0x28E4]; // +0x28E4..+0x28E9 UNVERIFIED
    bool                    m_bTimerActive;             // +0x28EA
    char                    m_pad28EB[0x2929 - 0x28EB]; // +0x28EB..+0x2928 UNVERIFIED
    bool                    m_bBarPending;              // +0x2929
    bool                    m_bEndPending;              // +0x292A
    char                    m_pad292B[0x2940 - 0x292B]; // +0x292B..+0x293F UNVERIFIED
    double                  m_dAlertEndTime;            // +0x2940..+0x2947 (param_1 + 0xA50*4)
    char                    m_pad2948[0x2E04 - 0x2948]; // +0x2948..+0x2E03 UNVERIFIED
    bool                    m_bMenuLocked;              // +0x2E04
    char                    m_pad2E05[0x2E58 - 0x2E05]; // +0x2E05..+0x2E57 UNVERIFIED
    NArray<sGuiHudMapEntry> m_arrFragList;              // +0x2E58..+0x2E6B (num @ +0x2E60, elems @ +0x2E68)
    char                    m_pad2E6C[0x2E84 - 0x2E6C]; // +0x2E6C..+0x2E83 UNVERIFIED
    NRef<nGuiCommandMenu>   refCommandMenu;             // +0x2E84..+0x2E93 (target @ +0x2E90)
    char                    m_pad2E94[0x2FA8 - 0x2E94]; // +0x2E94..+0x2FA7 UNVERIFIED
};
typedef char nGuiBaseHudComponents_size_is_0x2FA8[(sizeof(nGuiBaseHudComponents) == 0x2FA8) ? 1 : -1];
typedef char nGuiBaseHudComponents_rbar_is_0x91C[(offsetof(nGuiBaseHudComponents, refRightBarA) + offsetof(NRef<nGuiLabel>, targetObject) == 0x091C) ? 1 : -1];
typedef char nGuiBaseHudComponents_act_is_0x2226[(offsetof(nGuiBaseHudComponents, m_bHudActive) == 0x2226) ? 1 : -1];
typedef char nGuiBaseHudComponents_scope_is_0x22D4[(offsetof(nGuiBaseHudComponents, refScopeOverlayA) + offsetof(NRef<nGuiLabel>, targetObject) == 0x22D4) ? 1 : -1];
typedef char nGuiBaseHudComponents_map_is_0x26FC[(offsetof(nGuiBaseHudComponents, m_arrMemberMapList) == 0x26FC) ? 1 : -1];
typedef char nGuiBaseHudComponents_cmd_is_0x2E90[(offsetof(nGuiBaseHudComponents, refCommandMenu) + offsetof(NRef<nGuiCommandMenu>, targetObject) == 0x2E90) ? 1 : -1];

// nGuiAbe (sizeof == 0x3108, inherits nGuiBaseHudComponents 0x2FA8, vt 0x00990088)
class nGuiAbe : public nGuiBaseHudComponents
{
public:
    nGuiAbe();                                                                  // 0x005E6620
    virtual ~nGuiAbe();

    virtual void OnShow();                                                      // 0x005E9F40
    virtual void OnFrame();                                                     // 0x005E6AF0
    virtual void UpdateHudLayout();                                             // 0x005E2F60 (vt[33])
    virtual void SetWeaponSlotInfo(int slot, int typeId, const char* wpnName,
                                   int iconId, int teamId);                     // 0x005E8F00 (vt[45])
    virtual void SetScopeVisible(bool visible);                                 // 0x005DD960 (vt[46])

    void         SetCameraMode(int index);                                      // 0x005E59A0
    void         AddAbeWeaponWidget(int slotIndex);                             // 0x005E93A0

public:
    char                  m_pad2FA8[0x2FB8 - 0x2FA8]; // +0x2FA8..+0x2FB7 UNVERIFIED
    NArray<nGuiWidget*>   m_arrWeaponNameLabels;      // +0x2FB8..+0x2FCB (num @ +0x2FC0, elems @ +0x2FC8)
    NRef<nGuiLabel>       refLockedLabel;             // +0x2FCC..+0x2FDB (target @ +0x2FD8)
    NRef<nGuiLabel>       refWeaponInfoLabel[4];      // +0x2FDC..+0x301B (targets @ +0x2FE8..+0x3018)
    char                  m_pad301C[0x30D0 - 0x301C]; // +0x301C..+0x30CF UNVERIFIED reticle & camera labels
    bool                  m_bWeaponRefreshPending;    // +0x30D0
    char                  m_pad30D1[0x3108 - 0x30D1]; // +0x30D1..+0x3107 UNVERIFIED
};
typedef char nGuiAbe_size_is_0x3108[(sizeof(nGuiAbe) == 0x3108) ? 1 : -1];
typedef char nGuiAbe_wpn_is_0x2FB8[(offsetof(nGuiAbe, m_arrWeaponNameLabels) == 0x2FB8) ? 1 : -1];
typedef char nGuiAbe_lock_is_0x2FD8[(offsetof(nGuiAbe, refLockedLabel) + offsetof(NRef<nGuiLabel>, targetObject) == 0x2FD8) ? 1 : -1];
typedef char nGuiAbe_pend_is_0x30D0[(offsetof(nGuiAbe, m_bWeaponRefreshPending) == 0x30D0) ? 1 : -1];

// nGuiTrooper (sizeof == 0x3118, inherits nGuiBaseHudComponents 0x2FA8, vt 0x0098F638)
class nGuiTrooper : public nGuiBaseHudComponents
{
public:
    nGuiTrooper();                                                              // 0x005D0390
    virtual ~nGuiTrooper();

    virtual void OnShow();                                                      // 0x005DA760
    virtual void OnFrame();                                                     // 0x005DA1D0
    virtual void UpdateHudLayout();                                             // 0x005D84B0 (vt[33])
    virtual void InitHudWidgets();                                              // 0x005D6610 (vt[39])
    virtual void SetWeaponDisplay(const char* name, int ammoType);              // 0x005D4890 (vt[40])
    virtual void SetWeaponBounds(int minVal, int maxVal);                       // 0x005D0110 (vt[41])
    virtual void UpdatePrimaryAmmo(int ammo, void* extra);                      // 0x005D09F0 (vt[42])
    virtual void UpdateSecondaryAmmo(int ammo);                                 // 0x005D0B00 (vt[43])
    virtual void UpdateMagazineCount(int mags);                                 // 0x005D0F50 (vt[44])
    virtual void SetWeaponSlotInfo(int slot, int typeId, const char* wpnName,
                                   int iconId, int teamId);                     // 0x005DD6C0 (vt[45])
    virtual void SetScopeVisible(bool visible);                                 // 0x005D1E60 (vt[46])

public:
    char            m_pad2FA8[0x2FD8 - 0x2FA8]; // +0x2FA8..+0x2FD7 UNVERIFIED
    NStr            m_strWeaponName;            // +0x2FD8..+0x2FEB
    NStr            m_strPrimaryAmmo;           // +0x2FEC..+0x2FFF
    NStr            m_strMagazineCount;         // +0x3000..+0x3013
    int             m_iWeaponMinBound;          // +0x3014
    int             m_iWeaponMaxBound;          // +0x3018
    NRef<nGuiLabel> refWeaponFontLabel;         // +0x301C..+0x302B (target @ +0x3028)
    NRef<nGuiLabel> refRoundsFontLabel;         // +0x302C..+0x303B (target @ +0x3038)
    NRef<nGuiLabel> refMagazineFontLabel;       // +0x303C..+0x304B (target @ +0x3048)
    NRef<nGuiLabel> refSecondaryFontLabel;      // +0x304C..+0x305B (target @ +0x3058)
    char            m_pad305C[0x309C - 0x305C]; // +0x305C..+0x309B UNVERIFIED
    NRef<nGuiLabel> refSniperReticuleA;         // +0x309C..+0x30AB (target @ +0x30A8)
    NRef<nGuiLabel> refSniperReticuleB;         // +0x30AC..+0x30BB (target @ +0x30B8)
    char            m_pad30BC[0x3100 - 0x30BC]; // +0x30BC..+0x30FF UNVERIFIED
    bool            m_bWeaponNameDirty;         // +0x3100
    bool            m_bPrimaryAmmoDirty;        // +0x3101
    bool            m_bMagazineDirty;           // +0x3102
    char            m_pad3103[5];               // +0x3103..+0x3107 UNVERIFIED
    int             m_iWeaponFlags;             // +0x3108 (0x2000, 0x20000, 0x118000)
    int             m_iSecondaryAmmoVal;        // +0x310C
    int             m_iAmmoModeState;           // +0x3110
    int             m_iPad3114;                 // +0x3114 UNVERIFIED
};
typedef char nGuiTrooper_size_is_0x3118[(sizeof(nGuiTrooper) == 0x3118) ? 1 : -1];
typedef char nGuiTrooper_wname_is_0x2FD8[(offsetof(nGuiTrooper, m_strWeaponName) == 0x2FD8) ? 1 : -1];
typedef char nGuiTrooper_bounds_is_0x3014[(offsetof(nGuiTrooper, m_iWeaponMinBound) == 0x3014) ? 1 : -1];
typedef char nGuiTrooper_dirty_is_0x3100[(offsetof(nGuiTrooper, m_bWeaponNameDirty) == 0x3100) ? 1 : -1];
typedef char nGuiTrooper_flags_is_0x3108[(offsetof(nGuiTrooper, m_iWeaponFlags) == 0x3108) ? 1 : -1];

// nGuiBattleHacker (sizeof == 0x3280, inherits nGuiTrooper 0x3118, vt 0x0098EEA0)
class nGuiBattleHacker : public nGuiTrooper
{
public:
    nGuiBattleHacker();                                                         // 0x005CC520
    virtual ~nGuiBattleHacker();

    virtual bool OnMouseMoved(const nGuiVec2& pos);                             // 0x005C7CF0
    virtual bool OnButtonDown(const nGuiVec2& pos);                             // 0x005CC1C0
    virtual void OnShow();                                                      // 0x005CC8F0
    virtual void OnFrame();                                                     // 0x005C7CC0
    virtual void OnEvent(const nGuiEvent& ev);                                  // 0x005C7390
    virtual void UpdateHudLayout();                                             // 0x005CB7B0 (vt[33])
    virtual void SetHackIndicatorVisible(bool visible);                         // 0x005C7BA0 (vt[49])

public:
    char                 m_pad3118[0x312C - 0x3118]; // +0x3118..+0x312B UNVERIFIED
    bool                 m_bHackProgressActive;      // +0x312C
    char                 m_pad312D[0x314C - 0x312D]; // +0x312D..+0x314B UNVERIFIED
    int                  m_iActiveItButtonCount;     // +0x314C
    NArray<nGuiWidget*>  m_arrItButtons;             // +0x3150..+0x3163 (num @ +0x3158, elems @ +0x3160)
    char                 m_pad3164[0x31B4 - 0x3164]; // +0x3164..+0x31B3 UNVERIFIED
    NRef<nGuiLabel>      refHackMenuFrame;           // +0x31B4..+0x31C3 (target @ +0x31C0)
    NRef<nGuiLabel>      refRepairSign;              // +0x31C4..+0x31D3 (target @ +0x31D0)
    NRef<nGuiLabel>      refItMap;                   // +0x31D4..+0x31E3 (target @ +0x31E0)
    NRef<nGuiLabel>      refHackingCircle;           // +0x31E4..+0x31F3 (target @ +0x31F0)
    char                 m_pad31F4[0x3234 - 0x31F4]; // +0x31F4..+0x3233 UNVERIFIED
    NRef<nGuiButton>     refSubmitButton;            // +0x3234..+0x3243 (target @ +0x3240)
    NRef<nGuiLabel>      refRejectMessage;           // +0x3244..+0x3253 (target @ +0x3250)
    NArray<sGuiCommandEntry> m_arrHackMenuButtons;   // +0x3254..+0x3267 (num @ +0x325C, elems @ +0x3264)
    char                 m_pad3268[0x3280 - 0x3268]; // +0x3268..+0x327F UNVERIFIED
};
typedef char nGuiBattleHacker_size_is_0x3280[(sizeof(nGuiBattleHacker) == 0x3280) ? 1 : -1];
typedef char nGuiBattleHacker_prog_is_0x312C[(offsetof(nGuiBattleHacker, m_bHackProgressActive) == 0x312C) ? 1 : -1];
typedef char nGuiBattleHacker_it_is_0x3150[(offsetof(nGuiBattleHacker, m_arrItButtons) == 0x3150) ? 1 : -1];
typedef char nGuiBattleHacker_circ_is_0x31F0[(offsetof(nGuiBattleHacker, refHackingCircle) + offsetof(NRef<nGuiLabel>, targetObject) == 0x31F0) ? 1 : -1];
typedef char nGuiBattleHacker_sub_is_0x3240[(offsetof(nGuiBattleHacker, refSubmitButton) + offsetof(NRef<nGuiButton>, targetObject) == 0x3240) ? 1 : -1];

// nGuiPlatoonLeader (sizeof == 0x3220, inherits nGuiTrooper 0x3118, vt 0x0098E730)
class nGuiPlatoonLeader : public nGuiTrooper
{
public:
    nGuiPlatoonLeader();                                                        // 0x005C2A90
    virtual ~nGuiPlatoonLeader();

    virtual bool OnButtonDown(const nGuiVec2& pos);                             // 0x005ABC20
    virtual bool OnButtonUp(const nGuiVec2& pos);                               // 0x005B90D0
    virtual void OnShow();                                                      // 0x005C2C60
    virtual void OnFrame();                                                     // 0x005C07D0
    virtual void OnEvent(const nGuiEvent& ev);                                  // 0x005B9080
    virtual void UpdateHudLayout();                                             // 0x005BB400 (vt[33])
    virtual void OnCommandSelectionChanged(int squadIdx);                       // 0x005B8E70 (vt[47])
    virtual void SetCommandMenuVisible(bool visible);                           // 0x005C19F0 (vt[48])

public:
    NArray<sGuiHudMapEntry> m_arrSquadMarkers;      // +0x3118..+0x312B (num @ +0x3120, elems @ +0x3128)
    NArray<sGuiHudMapEntry> m_arrSquadMapMarkers;   // +0x312C..+0x313F (num @ +0x3134, elems @ +0x313C)
    NArray<sGuiHudMapEntry> m_arrSupportMarkers;    // +0x3140..+0x3153 (num @ +0x3148, elems @ +0x3150)
    char                    m_pad3154[0x3194 - 0x3154]; // +0x3154..+0x3193 UNVERIFIED
    bool                    m_bCommandDispatched;   // +0x3194
    char                    m_pad3195[2];           // +0x3195..+0x3196 UNVERIFIED
    bool                    m_bSelectionDirty;      // +0x3197
    bool                    m_bSquadMenuDirty;      // +0x3198
    char                    m_pad3199[0x3220 - 0x3199]; // +0x3199..+0x321F UNVERIFIED
};
typedef char nGuiPlatoonLeader_size_is_0x3220[(sizeof(nGuiPlatoonLeader) == 0x3220) ? 1 : -1];
typedef char nGuiPlatoonLeader_sqd_is_0x3118[(offsetof(nGuiPlatoonLeader, m_arrSquadMarkers) == 0x3118) ? 1 : -1];
typedef char nGuiPlatoonLeader_disp_is_0x3194[(offsetof(nGuiPlatoonLeader, m_bCommandDispatched) == 0x3194) ? 1 : -1];
typedef char nGuiPlatoonLeader_dirty_is_0x3198[(offsetof(nGuiPlatoonLeader, m_bSquadMenuDirty) == 0x3198) ? 1 : -1];

// nGuiSquadLeader (sizeof == 0x3170, inherits nGuiTrooper 0x3118, vt 0x0098DFC8)
class nGuiSquadLeader : public nGuiTrooper
{
public:
    nGuiSquadLeader();                                                          // 0x005B0DB0
    virtual ~nGuiSquadLeader();

    virtual bool OnButtonDown(const nGuiVec2& pos);                             // 0x005ABC20
    virtual bool OnButtonUp(const nGuiVec2& pos);                               // 0x005ABCF0
    virtual void OnShow();                                                      // 0x005B53B0
    virtual void OnFrame();                                                     // 0x005AB710
    virtual void OnEvent(const nGuiEvent& ev);                                  // 0x005ABCA0
    virtual void UpdateHudLayout();                                             // 0x005AC250 (vt[33])
    virtual void SetCommandMenuVisible(bool visible);                           // 0x005AB390 (vt[48])

public:
    char                    m_pad3118[0x3130 - 0x3118]; // +0x3118..+0x312F UNVERIFIED
    bool                    m_bCommandDispatched;       // +0x3130
    char                    m_pad3131[3];               // +0x3131..+0x3133 UNVERIFIED
    float                   m_vMenuCursorPos[2];        // +0x3134..+0x313B
    int                     m_iActiveMemberCount;       // +0x313C
    NArray<sGuiHudMapEntry> m_arrMemberMarkers;         // +0x3140..+0x3153 (num @ +0x3148, elems @ +0x3150)
    NArray<sGuiHudMapEntry> m_arrMemberMapMarkers;      // +0x3154..+0x3167 (num @ +0x315C, elems @ +0x3164)
    char                    m_pad3168[0x3170 - 0x3168]; // +0x3168..+0x316F UNVERIFIED
};
typedef char nGuiSquadLeader_size_is_0x3170[(sizeof(nGuiSquadLeader) == 0x3170) ? 1 : -1];
typedef char nGuiSquadLeader_disp_is_0x3130[(offsetof(nGuiSquadLeader, m_bCommandDispatched) == 0x3130) ? 1 : -1];
typedef char nGuiSquadLeader_mem_is_0x3140[(offsetof(nGuiSquadLeader, m_arrMemberMarkers) == 0x3140) ? 1 : -1];

// nGuiAbeWeaponSelectionScreen (sizeof == 0x598, inherits nGuiFormLayout 0x2C8, vt 0x009AB420)
class nGuiAbeWeaponSelectionScreen : public nGuiFormLayout
{
public:
    nGuiAbeWeaponSelectionScreen();                                             // 0x007BCC60
    virtual ~nGuiAbeWeaponSelectionScreen();

    virtual bool OnButtonUp(const nGuiVec2& pos);                               // 0x007C2500
    virtual void OnShow();                                                      // 0x007BD170
    virtual void OnEvent(const nGuiEvent& ev);                                  // 0x007C3890
    virtual void UpdateScreenLayout();                                          // 0x007BBAD0 (vt[33])

    void         LoadWeaponDefinitions();                                       // 0x007C2640

public:
    NRef<nGuiLabel>     refFrame1;              // +0x2C8..+0x2D7 (target @ +0x2D4)
    char                m_pad2D8[0x368 - 0x2D8];// +0x2D8..+0x367 UNVERIFIED headers & textviews
    NRef<nGuiComboBox>  refPod1Combo;           // +0x368..+0x377 (target @ +0x374)
    NRef<nGuiComboBox>  refPod2Combo;           // +0x378..+0x387 (target @ +0x384)
    NRef<nGuiComboBox>  refPod3Combo;           // +0x388..+0x397 (target @ +0x394)
    NRef<nGuiComboBox>  refPod4Combo;           // +0x398..+0x3A7 (target @ +0x3A4)
    char                m_pad3A8[0x58C - 0x3A8];// +0x3A8..+0x58B UNVERIFIED weapon list data
    bool                m_bLocked;              // +0x58C
    char                m_pad58D[3];            // +0x58D..+0x58F UNVERIFIED
    float               m_vLastDisplaySize[2];  // +0x590..+0x597
};
typedef char nGuiAbeWeaponSelectionScreen_size_is_0x598[(sizeof(nGuiAbeWeaponSelectionScreen) == 0x598) ? 1 : -1];
typedef char nGuiAbeWeaponSelectionScreen_pod1_is_0x374[(offsetof(nGuiAbeWeaponSelectionScreen, refPod1Combo) + offsetof(NRef<nGuiComboBox>, targetObject) == 0x374) ? 1 : -1];
typedef char nGuiAbeWeaponSelectionScreen_lock_is_0x58C[(offsetof(nGuiAbeWeaponSelectionScreen, m_bLocked) == 0x58C) ? 1 : -1];

// nGuiSniperWeaponSelectionScreen (sizeof == 0x3E8, inherits nGuiFormLayout 0x2C8, vt 0x00996850)
class nGuiSniperWeaponSelectionScreen : public nGuiFormLayout
{
public:
    nGuiSniperWeaponSelectionScreen();                                          // 0x00677E30
    virtual ~nGuiSniperWeaponSelectionScreen();

    virtual void OnShow();                                                      // 0x006780E0
    virtual void OnEvent(const nGuiEvent& ev);                                  // 0x00679A70
    virtual void UpdateScreenLayout();                                          // 0x006774E0 (vt[33])

    void         LoadWeaponDefinitions();                                       // 0x00679BB0

public:
    NRef<nGuiLabel>     refFrame1;              // +0x2C8..+0x2D7 (target @ +0x2D4)
    NRef<nGuiTextLabel> refComboHeader;         // +0x2D8..+0x2E7 (target @ +0x2E4)
    NRef<nGuiTextLabel> refRifleHeader;         // +0x2E8..+0x2F7 (target @ +0x2F4)
    NRef<nGuiTextLabel> refWeaponDescHeader;    // +0x2F8..+0x307 (target @ +0x304)
    NRef<nGuiTextView>  refWeaponDescText;      // +0x308..+0x317 (target @ +0x314)
    NRef<nGuiComboBox>  refRifleCombo;          // +0x318..+0x327 (target @ +0x324)
    NRef<nGuiLabel>     refFrame3;              // +0x328..+0x337 (target @ +0x334)
    char                m_pad338[0x3DC - 0x338];// +0x338..+0x3DB UNVERIFIED weapon entries
    float               m_vLastDisplaySize[2];  // +0x3DC..+0x3E3
    int                 m_iPad3E4;              // +0x3E4 UNVERIFIED
};
typedef char nGuiSniperWeaponSelectionScreen_size_is_0x3E8[(sizeof(nGuiSniperWeaponSelectionScreen) == 0x3E8) ? 1 : -1];
typedef char nGuiSniperWeaponSelectionScreen_combo_is_0x324[(offsetof(nGuiSniperWeaponSelectionScreen, refRifleCombo) + offsetof(NRef<nGuiComboBox>, targetObject) == 0x324) ? 1 : -1];
typedef char nGuiSniperWeaponSelectionScreen_disp_is_0x3DC[(offsetof(nGuiSniperWeaponSelectionScreen, m_vLastDisplaySize) == 0x3DC) ? 1 : -1];

// nGuiGameSettingsAbeScreen (sizeof == 0x480, inherits nGuiFormLayout 0x2C8, vt 0x009A50D0)
class nGuiGameSettingsAbeScreen : public nGuiFormLayout
{
public:
    nGuiGameSettingsAbeScreen();                                                // 0x007519C0
    virtual ~nGuiGameSettingsAbeScreen();

    virtual void OnShow();                                                      // 0x00756980
    virtual void OnEvent(const nGuiEvent& ev);                                  // 0x0075AFD0
    virtual void UpdateScreenLayout();                                          // 0x007522A0 (vt[33])
    virtual void ResetToDefaults();                                             // 0x00755E00 (vt[37])

public:
    char             m_pad2C8[0x3D8 - 0x2C8];   // +0x2C8..+0x3D7 UNVERIFIED labels/sliders
    NRef<nGuiButton> refRightCrosshairArrow;    // +0x3D8..+0x3E7 (target @ +0x3E4)
    NRef<nGuiButton> refLeftCrosshairArrow;     // +0x3E8..+0x3F7 (target @ +0x3F4)
    NRef<nGuiButton> refCheckButton0;           // +0x3F8..+0x407 (target @ +0x404)
    NRef<nGuiButton> refCheckButton1;           // +0x408..+0x417 (target @ +0x414)
    NRef<nGuiButton> refCheckButton2;           // +0x418..+0x427 (target @ +0x424)
    NRef<nGuiButton> refCheckButton3;           // +0x428..+0x437 (target @ +0x434)
    NRef<nGuiButton> refShowPLCommandsCheck;    // +0x438..+0x447 (target @ +0x444)
    NRef<nGuiButton> refShowMiniMapCheck;       // +0x448..+0x457 (target @ +0x454)
    int              m_iCrosshairIndex;         // +0x458
    char             m_pad45C[0x468 - 0x45C];   // +0x45C..+0x467 UNVERIFIED
    bool             m_bDirty;                  // +0x468
    bool             m_bInputEnabled;           // +0x469
    char             m_pad46A[2];               // +0x46A..+0x46B
    int              m_iSettingA;               // +0x46C
    int              m_iSettingB;               // +0x470
    int              m_iSettingC;               // +0x474
    int              m_iSettingD;               // +0x478
    int              m_iPad47C;                 // +0x47C UNVERIFIED
};
typedef char nGuiGameSettingsAbeScreen_size_is_0x480[(sizeof(nGuiGameSettingsAbeScreen) == 0x480) ? 1 : -1];
typedef char nGuiGameSettingsAbeScreen_arr_is_0x3E4[(offsetof(nGuiGameSettingsAbeScreen, refRightCrosshairArrow) + offsetof(NRef<nGuiButton>, targetObject) == 0x3E4) ? 1 : -1];
typedef char nGuiGameSettingsAbeScreen_dirty_is_0x468[(offsetof(nGuiGameSettingsAbeScreen, m_bDirty) == 0x468) ? 1 : -1];

// nGuiGameSettingsTroopersScreen (sizeof == 0x480, inherits nGuiFormLayout 0x2C8, vt 0x009A3E88)
class nGuiGameSettingsTroopersScreen : public nGuiFormLayout
{
public:
    nGuiGameSettingsTroopersScreen();                                           // 0x0073FCC0
    virtual ~nGuiGameSettingsTroopersScreen();

    virtual void OnShow();                                                      // 0x00743EF0
    virtual void OnEvent(const nGuiEvent& ev);                                  // 0x00748160
    virtual void UpdateScreenLayout();                                          // 0x00740570 (vt[33])
    virtual void ResetToDefaults();                                             // 0x007436C0 (vt[37])

public:
    char             m_pad2C8[0x3D8 - 0x2C8];   // +0x2C8..+0x3D7 UNVERIFIED labels/sliders
    NRef<nGuiButton> refRightCrosshairArrow;    // +0x3D8..+0x3E7 (target @ +0x3E4)
    NRef<nGuiButton> refLeftCrosshairArrow;     // +0x3E8..+0x3F7 (target @ +0x3F4)
    NRef<nGuiButton> refCheckButton0;           // +0x3F8..+0x407 (target @ +0x404)
    NRef<nGuiButton> refCheckButton1;           // +0x408..+0x417 (target @ +0x414)
    NRef<nGuiButton> refCheckButton2;           // +0x418..+0x427 (target @ +0x424)
    NRef<nGuiButton> refCheckButton3;           // +0x428..+0x437 (target @ +0x434)
    NRef<nGuiButton> refShowPLCommandsCheck;    // +0x438..+0x447 (target @ +0x444)
    NRef<nGuiButton> refShowMiniMapCheck;       // +0x448..+0x457 (target @ +0x454)
    int              m_iCrosshairIndex;         // +0x458
    char             m_pad45C[0x468 - 0x45C];   // +0x45C..+0x467 UNVERIFIED
    bool             m_bDirty;                  // +0x468
    bool             m_bInputEnabled;           // +0x469
    char             m_pad46A[2];               // +0x46A..+0x46B
    int              m_iSettingA;               // +0x46C
    int              m_iSettingB;               // +0x470
    int              m_iSettingC;               // +0x474
    int              m_iSettingD;               // +0x478
    int              m_iPad47C;                 // +0x47C UNVERIFIED
};
typedef char nGuiGameSettingsTroopersScreen_size_is_0x480[(sizeof(nGuiGameSettingsTroopersScreen) == 0x480) ? 1 : -1];
typedef char nGuiGameSettingsTroopersScreen_arr_is_0x3E4[(offsetof(nGuiGameSettingsTroopersScreen, refRightCrosshairArrow) + offsetof(NRef<nGuiButton>, targetObject) == 0x3E4) ? 1 : -1];
typedef char nGuiGameSettingsTroopersScreen_dirty_is_0x468[(offsetof(nGuiGameSettingsTroopersScreen, m_bDirty) == 0x468) ? 1 : -1];

// nGuiSessionStatsScreen (sizeof == 0x2230, inherits nGuiFormLayout 0x2C8, vt 0x009972B0)
class nGuiSessionStatsScreen : public nGuiFormLayout
{
public:
    nGuiSessionStatsScreen();                                                   // 0x006822D0
    virtual ~nGuiSessionStatsScreen();

    virtual void OnShow();                                                      // 0x00682880 (UNVERIFIED layout)
    virtual void OnFrame();                                                     // 0x006813D0
    virtual void OnEvent(const nGuiEvent& ev);                                  // 0x006817E0
    virtual void UpdateScreenLayout();                                          // 0x0067ED90 (vt[33])

public:
    char             m_pad02C8[0x0518 - 0x02C8]; // +0x02C8..+0x0517 UNVERIFIED stat table labels
    NRef<nGuiButton> refTeamTabA;                // +0x0518..+0x0527 (target @ +0x0524)
    NRef<nGuiButton> refTeamTabB;                // +0x0528..+0x0537 (target @ +0x0534)
    char             m_pad0538[0x0628 - 0x0538]; // +0x0538..+0x0627 UNVERIFIED
    NRef<nGuiButton> refProfileButton;           // +0x0628..+0x0637 (target @ +0x0634)
    NRef<nGuiButton> refCloseButton;             // +0x0638..+0x0647 (target @ +0x0644)
    char             m_pad0648[0x2198 - 0x0648]; // +0x0648..+0x2197 UNVERIFIED player row cache (0x8C/entry)
    bool             m_bProfileFetchFailed;      // +0x2198
    bool             m_bProfileFetchActive;      // +0x2199
    char             m_pad219A[2];               // +0x219A..+0x219B
    int              m_iSelectedTeam;            // +0x219C
    int              m_iSelectedRow;             // +0x21A0
    char             m_pad21A4[0x21C0 - 0x21A4]; // +0x21A4..+0x21BF UNVERIFIED
    double           m_dProfileFetchStartTime;   // +0x21C0..+0x21C7
    int              m_iProfileCountdownFrames;  // +0x21C8
    char             m_pad21CC[0x2230 - 0x21CC]; // +0x21CC..+0x222F UNVERIFIED
};
typedef char nGuiSessionStatsScreen_size_is_0x2230[(sizeof(nGuiSessionStatsScreen) == 0x2230) ? 1 : -1];
typedef char nGuiSessionStatsScreen_tabA_is_0x524[(offsetof(nGuiSessionStatsScreen, refTeamTabA) + offsetof(NRef<nGuiButton>, targetObject) == 0x0524) ? 1 : -1];
typedef char nGuiSessionStatsScreen_fetch_is_0x2198[(offsetof(nGuiSessionStatsScreen, m_bProfileFetchFailed) == 0x2198) ? 1 : -1];
typedef char nGuiSessionStatsScreen_cnt_is_0x21C8[(offsetof(nGuiSessionStatsScreen, m_iProfileCountdownFrames) == 0x21C8) ? 1 : -1];

// ============================================================================
// Sub-group 2: Tactical Map, Deploy, Briefing & Training Screens (12 classes)
// ============================================================================

// nGuiBattleMapScreen (sizeof == 0x850, inherits nGuiFormLayout 0x2C8, vt 0x009A9C68)
class nGuiBattleMapScreen : public nGuiFormLayout
{
public:
    nGuiBattleMapScreen();                                                      // 0x007A85C0
    virtual ~nGuiBattleMapScreen();

    virtual bool OnMouseMoved(const nGuiVec2& pos);                             // 0x007A5000
    virtual bool OnButtonDown(const nGuiVec2& pos);                             // 0x007A4D40
    virtual bool OnButtonUp(const nGuiVec2& pos);                               // 0x007AC840
    virtual void OnShow();                                                      // 0x007A8EB0
    virtual void UpdateScreenLayout();                                          // 0x007AED60 (vt[33])

    void         AddInsertionPoint(int index);                                  // 0x007AD650
    void         AddObjectiveMarker(int index);                                 // 0x007ADAC0

public:
    NRef<nGuiLabel>              refMapLabel;           // +0x2C8..+0x2D7 (target @ +0x2D4)
    NRef<nGuiLabel>              refFrame1;             // +0x2D8..+0x2E7 (target @ +0x2E4)
    char                         m_pad2E8[0x318 - 0x2E8]; // +0x2E8..+0x317 UNVERIFIED
    NRef<nGuiLabel>              refSquadDragSlot0;     // +0x318..+0x327 (target @ +0x324)
    NRef<nGuiLabel>              refSquadDragSlot1;     // +0x328..+0x337 (target @ +0x334)
    NRef<nGuiLabel>              refSquadDragSlot2;     // +0x338..+0x347 (target @ +0x344)
    char                         m_pad348[0x6B0 - 0x348]; // +0x348..+0x6AF UNVERIFIED squad labels
    NArray<sGuiBattleMapObject>  m_arrObjectivePoints;  // +0x6B0..+0x6C3 (num @ +0x6B8, elems @ +0x6C0)
    NArray<sGuiBattleMapObject>  m_arrInsertionPoints;  // +0x6C4..+0x6D7 (num @ +0x6CC, elems @ +0x6D4)
    char                         m_pad6D8[0x72C - 0x6D8]; // +0x6D8..+0x72B UNVERIFIED
    NRef<nGuiTextLabel>          refPlHeader;           // +0x72C..+0x73B (target @ +0x738)
    NRef<nGuiTextLabel>          refInstructionsHeader; // +0x73C..+0x74B (target @ +0x748)
    char                         m_pad74C[0x7DC - 0x74C]; // +0x74C..+0x7DB UNVERIFIED
    NRef<nGuiLabel>              refInsertionDragLabel; // +0x7DC..+0x7EB (target @ +0x7E8)
    char                         m_pad7EC[0x828 - 0x7EC]; // +0x7EC..+0x827 UNVERIFIED
    bool                         m_bDraggingSquad0;     // +0x828
    bool                         m_bDraggingSquad1;     // +0x829
    bool                         m_bDraggingSquad2;     // +0x82A
    bool                         m_bCanPlaceInsertion;  // +0x82B
    bool                         m_bObjectivesBuilt;    // +0x82C
    bool                         m_bInsertionsBuilt;    // +0x82D
    bool                         m_bDraggingInsertion;  // +0x82E
    bool                         m_bMapHover;           // +0x82F
    int                          m_iDraggedInsertionIdx;// +0x830
    char                         m_pad834[0x850 - 0x834]; // +0x834..+0x84F UNVERIFIED
};
typedef char nGuiBattleMapScreen_size_is_0x850[(sizeof(nGuiBattleMapScreen) == 0x850) ? 1 : -1];
typedef char nGuiBattleMapScreen_obj_is_0x6B0[(offsetof(nGuiBattleMapScreen, m_arrObjectivePoints) == 0x6B0) ? 1 : -1];
typedef char nGuiBattleMapScreen_ins_is_0x6C4[(offsetof(nGuiBattleMapScreen, m_arrInsertionPoints) == 0x6C4) ? 1 : -1];
typedef char nGuiBattleMapScreen_drag_is_0x82E[(offsetof(nGuiBattleMapScreen, m_bDraggingInsertion) == 0x82E) ? 1 : -1];

// nGuiBriefingScreen (sizeof == 0x480, inherits nGuiFormLayout 0x2C8, vt 0x009A9630)
class nGuiBriefingScreen : public nGuiFormLayout
{
public:
    nGuiBriefingScreen();                                                       // 0x007A1190
    virtual ~nGuiBriefingScreen();

    virtual void OnShow();                                                      // 0x007A1730
    virtual void OnEvent(const nGuiEvent& ev);                                  // 0x007A47B0
    virtual void UpdateScreenLayout();                                          // 0x007A0BC0 (vt[33])

public:
    NRef<nGuiLabel>     refFrame3;              // +0x2C8..+0x2D7 (target @ +0x2D4)
    NRef<nGuiLabel>     refFrame4;              // +0x2D8..+0x2E7 (target @ +0x2E4)
    NRef<nGuiLabel>     refMapLabel;            // +0x2E8..+0x2F7 (target @ +0x2F4)
    char                m_pad2F8[0x318 - 0x2F8];// +0x2F8..+0x317 UNVERIFIED
    NRef<nGuiButton>    refDecreaseMapButton;   // +0x318..+0x327 (target @ +0x324)
    NRef<nGuiButton>    refEnlargeMapButton;    // +0x328..+0x337 (target @ +0x334)
    NRef<nGuiTextLabel> refOperationHeader;     // +0x338..+0x347 (target @ +0x344)
    char                m_pad348[0x3FC - 0x348];// +0x348..+0x3FB UNVERIFIED textviews & headers
    nGuiRect            m_rcMapRect;            // +0x3FC..+0x40B
    char                m_pad40C[0x414 - 0x40C];// +0x40C..+0x413 UNVERIFIED
    bool                m_bMapEnlarged;         // +0x414
    bool                m_bInputEnabled;        // +0x415
    char                m_pad416[0x480 - 0x416];// +0x416..+0x47F UNVERIFIED
};
typedef char nGuiBriefingScreen_size_is_0x480[(sizeof(nGuiBriefingScreen) == 0x480) ? 1 : -1];
typedef char nGuiBriefingScreen_enl_is_0x334[(offsetof(nGuiBriefingScreen, refEnlargeMapButton) + offsetof(NRef<nGuiButton>, targetObject) == 0x334) ? 1 : -1];
typedef char nGuiBriefingScreen_rect_is_0x3FC[(offsetof(nGuiBriefingScreen, m_rcMapRect) == 0x3FC) ? 1 : -1];
typedef char nGuiBriefingScreen_flag_is_0x414[(offsetof(nGuiBriefingScreen, m_bMapEnlarged) == 0x414) ? 1 : -1];

// nGuiDeployOrderOfBattleScreen (sizeof == 0x898, inherits nGuiFormLayout 0x2C8, vt 0x009A5BA0)
class nGuiDeployOrderOfBattleScreen : public nGuiFormLayout
{
public:
    nGuiDeployOrderOfBattleScreen();                                            // 0x007636A0
    virtual ~nGuiDeployOrderOfBattleScreen();

    virtual void OnShow();                                                      // 0x00764010

public:
    NRef<nGuiLabel>     refFrame1;              // +0x2C8..+0x2D7 (target @ +0x2D4)
    NRef<nGuiTextLabel> refClassHeader;         // +0x2D8..+0x2E7 (target @ +0x2E4)
    NRef<nGuiTextLabel> refSquad1Header;        // +0x2E8..+0x2F7 (target @ +0x2F4)
    NRef<nGuiTextLabel> refSquad2Header;        // +0x2F8..+0x307 (target @ +0x304)
    NRef<nGuiTextLabel> refSquad3Header;        // +0x308..+0x317 (target @ +0x314)
    char                m_pad318[0x508 - 0x318];// +0x318..+0x507 UNVERIFIED textButtons[N]
    NRef<nGuiTextLabel> refBaseLineLabel;       // +0x508..+0x517 (target @ +0x514)
    char                m_pad518[0x898 - 0x518];// +0x518..+0x897 UNVERIFIED textLabels[N]
};
typedef char nGuiDeployOrderOfBattleScreen_size_is_0x898[(sizeof(nGuiDeployOrderOfBattleScreen) == 0x898) ? 1 : -1];
typedef char nGuiDeployOrderOfBattleScreen_base_is_0x514[(offsetof(nGuiDeployOrderOfBattleScreen, refBaseLineLabel) + offsetof(NRef<nGuiTextLabel>, targetObject) == 0x514) ? 1 : -1];

// nGuiDeployScreen (sizeof == 0x3F0, inherits nGuiFormLayout 0x2C8, vt 0x009A57E0)
class nGuiDeployScreen : public nGuiFormLayout
{
public:
    nGuiDeployScreen();                                                         // 0x0075E670
    virtual ~nGuiDeployScreen();

    virtual void OnKeyUp(int key);                                              // 0x0075FCC0
    virtual void OnShow();                                                      // 0x007624F0
    virtual void OnFrame();                                                     // 0x00761A70
    virtual void OnEvent(const nGuiEvent& ev);                                  // 0x00761FD0
    virtual void UpdateScreenLayout();                                          // 0x00760690 (vt[33])
    virtual void RefreshSubScreens();                                           // 0x0075EAC0 (vt[38])

public:
    NRef<nGuiLabel>  refLocalGameLabel;         // +0x2C8..+0x2D7 (target @ +0x2D4)
    NRef<nGuiLabel>  refInternetGameLabel;      // +0x2D8..+0x2E7 (target @ +0x2E4)
    NRef<nGuiLabel>  refServerInfoLabel;        // +0x2E8..+0x2F7 (target @ +0x2F4)
    NRef<nGuiLabel>  refLeaderBoardsLabel;      // +0x2F8..+0x307 (target @ +0x304)
    NRef<nGuiButton> refLocalGameButton;        // +0x308..+0x317 (target @ +0x314)
    NRef<nGuiButton> refInternetGameButton;     // +0x318..+0x327 (target @ +0x324)
    NRef<nGuiButton> refServerInfoButton;       // +0x328..+0x337 (target @ +0x334)
    NRef<nGuiButton> refLeaderBoardsButton;     // +0x338..+0x347 (target @ +0x344)
    NRef<nGuiWidget> refInternetGameScreen;     // +0x348..+0x357 (target @ +0x354)
    NRef<nGuiWidget> refServerInfoScreen;       // +0x358..+0x367 (target @ +0x364)
    NRef<nGuiWidget> refLeaderBoardsScreen;     // +0x368..+0x377 (target @ +0x374)
    NRef<nGuiWidget> refSelectPositionScreen;   // +0x378..+0x387 (target @ +0x384 == +900)
    NRef<nGuiWidget> refMsgBoxScreen;           // +0x388..+0x397 (target @ +0x394)
    NRef<nGuiWidget> refLoadWindowScreen;       // +0x398..+0x3A7 (target @ +0x3A4)
    int              m_iActiveTab;              // +0x3A8
    int              m_iPrevTab;                // +0x3AC
    bool             m_bInputEnabled;           // +0x3B0
    bool             m_bPopulated;              // +0x3B1
    bool             m_bFlag3B2;                // +0x3B2 UNVERIFIED
    char             m_pad3B3;                  // +0x3B3
    int              m_iPendingAction;          // +0x3B4
    int              m_iPopulateDelayFrames;    // +0x3B8
    int              m_iPad3BC;                 // +0x3BC UNVERIFIED
    int              m_iUnlockCountdown;        // +0x3C0
    char             m_pad3C4[0x3D1 - 0x3C4];   // +0x3C4..+0x3D0 UNVERIFIED
    bool             m_bInSelectionFlow;        // +0x3D1
    char             m_pad3D2[0x3F0 - 0x3D2];   // +0x3D2..+0x3EF UNVERIFIED
};
typedef char nGuiDeployScreen_size_is_0x3F0[(sizeof(nGuiDeployScreen) == 0x3F0) ? 1 : -1];
typedef char nGuiDeployScreen_inet_is_0x354[(offsetof(nGuiDeployScreen, refInternetGameScreen) + offsetof(NRef<nGuiWidget>, targetObject) == 0x354) ? 1 : -1];
typedef char nGuiDeployScreen_sel_is_0x384[(offsetof(nGuiDeployScreen, refSelectPositionScreen) + offsetof(NRef<nGuiWidget>, targetObject) == 0x384) ? 1 : -1];
typedef char nGuiDeployScreen_en_is_0x3B0[(offsetof(nGuiDeployScreen, m_bInputEnabled) == 0x3B0) ? 1 : -1];
typedef char nGuiDeployScreen_flow_is_0x3D1[(offsetof(nGuiDeployScreen, m_bInSelectionFlow) == 0x3D1) ? 1 : -1];

// nGuiMissionPreperationScreen (sizeof == 0x428, inherits nGuiFormLayout 0x2C8, vt 0x009A0508)
class nGuiMissionPreperationScreen : public nGuiFormLayout
{
public:
    nGuiMissionPreperationScreen();                                             // 0x0070C1C0
    virtual ~nGuiMissionPreperationScreen();

    virtual void OnShow();                                                      // 0x0070C9E0
    virtual void OnFrame();                                                     // 0x0070AE70
    virtual void OnEvent(const nGuiEvent& ev);                                  // 0x0070ED40
    virtual void UpdateScreenLayout();                                          // 0x0070B390 (vt[33])

public:
    NRef<nGuiLabel>  refBriefingLabel;          // +0x2C8..+0x2D7 (target @ +0x2D4)
    NRef<nGuiLabel>  refWeaponSelectionLabel;   // +0x2D8..+0x2E7 (target @ +0x2E4)
    NRef<nGuiLabel>  refServerInfoLabel;        // +0x2E8..+0x2F7 (target @ +0x2F4)
    NRef<nGuiLabel>  refReadyButtonLabel;       // +0x2F8..+0x307 (target @ +0x304)
    NRef<nGuiLabel>  refChangePositionLabel;    // +0x308..+0x317 (target @ +0x314)
    char             m_pad318[0x338 - 0x318];   // +0x318..+0x337 UNVERIFIED
    NRef<nGuiButton> refBriefingButton;         // +0x338..+0x347 (target @ +0x344)
    NRef<nGuiButton> refWeaponSelectionButton;  // +0x348..+0x357 (target @ +0x354)
    NRef<nGuiButton> refServerInfoButton;       // +0x358..+0x367 (target @ +0x364)
    NRef<nGuiButton> refReadyButton;            // +0x368..+0x377 (target @ +0x374)
    NRef<nGuiButton> refChangePositionButton;   // +0x378..+0x387 (target @ +0x384)
    NRef<nGuiWidget> refBriefingScreen;         // +0x388..+0x397 (target @ +0x394)
    NRef<nGuiWidget> refAbeWeaponScreen;        // +0x398..+0x3A7 (target @ +0x3A4)
    NRef<nGuiWidget> refSniperWeaponScreen;     // +0x3A8..+0x3B7 (target @ +0x3B4)
    NRef<nGuiWidget> refBattleMapScreen;        // +0x3B8..+0x3C7 (target @ +0x3C4)
    NRef<nGuiWidget> refServerInfoScreen;       // +0x3C8..+0x3D7 (target @ +0x3D4)
    NRef<nGuiWidget> refLoadScreen;             // +0x3D8..+0x3E7 (target @ +0x3E4)
    char             m_pad3E8[4];               // +0x3E8..+0x3EB UNVERIFIED
    int              m_iActiveTab;              // +0x3EC
    bool             m_bTabFlags[4];            // +0x3F0..+0x3F3
    int              m_iReadyState;             // +0x3F4
    char             m_pad3F8[0x420 - 0x3F8];   // +0x3F8..+0x41F UNVERIFIED
    bool             m_bWeaponTabBlinkActive;   // +0x420
    char             m_pad421[0x428 - 0x421];   // +0x421..+0x427 UNVERIFIED
};
typedef char nGuiMissionPreperationScreen_size_is_0x428[(sizeof(nGuiMissionPreperationScreen) == 0x428) ? 1 : -1];
typedef char nGuiMissionPreperationScreen_brf_is_0x344[(offsetof(nGuiMissionPreperationScreen, refBriefingButton) + offsetof(NRef<nGuiButton>, targetObject) == 0x344) ? 1 : -1];
typedef char nGuiMissionPreperationScreen_tab_is_0x3EC[(offsetof(nGuiMissionPreperationScreen, m_iActiveTab) == 0x3EC) ? 1 : -1];
typedef char nGuiMissionPreperationScreen_blk_is_0x420[(offsetof(nGuiMissionPreperationScreen, m_bWeaponTabBlinkActive) == 0x420) ? 1 : -1];

// nGuiSelectionScreen (sizeof == 0x3E8, inherits nGuiFormLayout 0x2C8, vt 0x0099BCD8)
class nGuiSelectionScreen : public nGuiFormLayout
{
public:
    nGuiSelectionScreen();                                                      // 0x006C2030
    virtual ~nGuiSelectionScreen();

    virtual void OnShow();                                                      // 0x006C6AD0
    virtual void OnEvent(const nGuiEvent& ev);                                  // 0x006C5FA0
    virtual void UpdateScreenLayout();                                          // 0x006C4390 (vt[33])
    virtual void TickSubScreenFade();                                           // 0x006C42B0 (vt[38])

public:
    NRef<nGuiLabel>  refSelectPositionTab;      // +0x2C8..+0x2D7 (target @ +0x2D4)
    NRef<nGuiLabel>  refSelectSideTab;          // +0x2D8..+0x2E7 (target @ +0x2E4)
    NRef<nGuiLabel>  refSessionStatsTab;        // +0x2E8..+0x2F7 (target @ +0x2F4)
    NRef<nGuiLabel>  refServerInfoTab;          // +0x2F8..+0x307 (target @ +0x304)
    NRef<nGuiButton> refSelectPositionButton;   // +0x308..+0x317 (target @ +0x314)
    NRef<nGuiButton> refSelectSideButton;       // +0x318..+0x327 (target @ +0x324)
    NRef<nGuiButton> refSessionStatsButton;     // +0x328..+0x337 (target @ +0x334)
    NRef<nGuiButton> refServerInfoButton;       // +0x338..+0x347 (target @ +0x344)
    NRef<nGuiWidget> refSelectSideScreen;       // +0x348..+0x357 (target @ +0x354)
    NRef<nGuiWidget> refSelectPositionScreen;   // +0x358..+0x367 (target @ +0x364)
    NRef<nGuiWidget> refMissionPrepScreen;      // +0x368..+0x377 (target @ +0x374)
    NRef<nGuiWidget> refSessionStatsScreen;     // +0x378..+0x387 (target @ +0x384)
    NRef<nGuiWidget> refServerInfoScreen;       // +0x388..+0x397 (target @ +0x394)
    char             m_pad398[0x3D4 - 0x398];   // +0x398..+0x3D3 UNVERIFIED
    int              m_iActiveTab;              // +0x3D4
    bool             m_bSideSelected;           // +0x3D8
    bool             m_bPositionSelected;       // +0x3D9
    char             m_pad3DA[0x3E8 - 0x3DA];   // +0x3DA..+0x3E7 UNVERIFIED
};
typedef char nGuiSelectionScreen_size_is_0x3E8[(sizeof(nGuiSelectionScreen) == 0x3E8) ? 1 : -1];
typedef char nGuiSelectionScreen_pos_is_0x364[(offsetof(nGuiSelectionScreen, refSelectPositionScreen) + offsetof(NRef<nGuiWidget>, targetObject) == 0x364) ? 1 : -1];
typedef char nGuiSelectionScreen_tab_is_0x3D4[(offsetof(nGuiSelectionScreen, m_iActiveTab) == 0x3D4) ? 1 : -1];

// nGuiSelectPositionScreen (sizeof == 0x1290, inherits nGuiFormLayout 0x2C8, vt 0x0099B250)
class nGuiSelectPositionScreen : public nGuiFormLayout
{
public:
    nGuiSelectPositionScreen();                                                 // 0x006BAEA0
    virtual ~nGuiSelectPositionScreen();

    virtual void OnShow();                                                      // 0x006BB500
    virtual void OnFrame();                                                     // 0x006B8840
    virtual void OnEvent(const nGuiEvent& ev);                                  // 0x006B9FB0
    virtual void UpdateScreenLayout();                                          // 0x006B3C90 (vt[33])
    virtual void UpdateFadeAnimation();                                         // 0x006B30F0 (vt[38])

public:
    char             m_pad02C8[0x0408 - 0x02C8]; // +0x02C8..+0x0407 UNVERIFIED squad/class grids
    NRef<nGuiButton> refReadyButton;             // +0x0408..+0x0417 (target @ +0x0414)
    char             m_pad0418[0x08E4 - 0x0418]; // +0x0418..+0x08E3 UNVERIFIED weapon frame previews
    NRef<nGuiLabel>  refWeaponFrame0;            // +0x08E4..+0x08F3 (target @ +0x08F0)
    char             m_pad08F4[0x0924 - 0x08F4]; // +0x08F4..+0x0923 UNVERIFIED
    NRef<nGuiLabel>  refWeaponFrame4;            // +0x0924..+0x0933 (target @ +0x0930)
    NRef<nGuiLabel>  refWeaponFrame5;            // +0x0934..+0x0943 (target @ +0x0940)
    char             m_pad0944[0x11A0 - 0x0944]; // +0x0944..+0x119F UNVERIFIED
    int              m_iSelectedSquad;           // +0x11A0
    char             m_pad11A4[0x1231 - 0x11A4]; // +0x11A4..+0x1230 UNVERIFIED
    bool             m_bSelectionLocked;         // +0x1231
    char             m_pad1232[0x1260 - 0x1232]; // +0x1232..+0x125F UNVERIFIED
    bool             m_bFadeActiveA;             // +0x1260
    bool             m_bFadeActiveB;             // +0x1261
    bool             m_bFadeActiveC;             // +0x1262
    bool             m_bFadeActiveD;             // +0x1263
    int              m_iPad1264;                 // +0x1264 UNVERIFIED
    double           m_dFadeStartTime;           // +0x1268..+0x126F
    double           m_dFadeDuration;            // +0x1270..+0x1277
    char             m_pad1278[0x1290 - 0x1278]; // +0x1278..+0x128F UNVERIFIED
};
typedef char nGuiSelectPositionScreen_size_is_0x1290[(sizeof(nGuiSelectPositionScreen) == 0x1290) ? 1 : -1];
typedef char nGuiSelectPositionScreen_rdy_is_0x414[(offsetof(nGuiSelectPositionScreen, refReadyButton) + offsetof(NRef<nGuiButton>, targetObject) == 0x0414) ? 1 : -1];
typedef char nGuiSelectPositionScreen_fade_is_0x1268[(offsetof(nGuiSelectPositionScreen, m_dFadeStartTime) == 0x1268) ? 1 : -1];

// nGuiSelectSideScreen (sizeof == 0x398, inherits nGuiFormLayout 0x2C8, vt 0x0099A560)
class nGuiSelectSideScreen : public nGuiFormLayout
{
public:
    nGuiSelectSideScreen();                                                     // 0x006AF5D0
    virtual ~nGuiSelectSideScreen();

    virtual void OnShow();                                                      // 0x006B0C20
    virtual void OnFrame();                                                     // 0x006AF9D0
    virtual void OnEvent(const nGuiEvent& ev);                                  // 0x006B03B0
    virtual void UpdateScreenLayout();                                          // 0x006B0610 (vt[33])

public:
    NRef<nGuiLabel>     refFrame1;              // +0x2C8..+0x2D7 (target @ +0x2D4)
    NRef<nGuiLabel>     refPicture1;            // +0x2D8..+0x2E7 (target @ +0x2E4)
    NRef<nGuiTextView>  refSelectSideText;      // +0x2E8..+0x2F7 (target @ +0x2F4)
    NRef<nGuiLabel>     refScalesLabel;         // +0x2F8..+0x307 (target @ +0x304)
    NRef<nGuiTextLabel> refSelectSideHeader;    // +0x308..+0x317 (target @ +0x314)
    NRef<nGuiButton>    refSide1Button;         // +0x318..+0x327 (target @ +0x324)
    NRef<nGuiButton>    refSide2Button;         // +0x328..+0x337 (target @ +0x334)
    NRef<nGuiTextLabel> refSide1Text;           // +0x338..+0x347 (target @ +0x344)
    NRef<nGuiTextLabel> refSide1Balance;        // +0x348..+0x357 (target @ +0x354)
    NRef<nGuiTextLabel> refSide2Text;           // +0x358..+0x367 (target @ +0x364)
    NRef<nGuiTextLabel> refSide2Balance;        // +0x368..+0x377 (target @ +0x374)
    int                 m_iSide1FactionId;      // +0x378
    int                 m_iSide2FactionId;      // +0x37C
    char                m_pad380[0x398 - 0x380];// +0x380..+0x397 UNVERIFIED
};
typedef char nGuiSelectSideScreen_size_is_0x398[(sizeof(nGuiSelectSideScreen) == 0x398) ? 1 : -1];
typedef char nGuiSelectSideScreen_s1_is_0x324[(offsetof(nGuiSelectSideScreen, refSide1Button) + offsetof(NRef<nGuiButton>, targetObject) == 0x324) ? 1 : -1];
typedef char nGuiSelectSideScreen_fac1_is_0x378[(offsetof(nGuiSelectSideScreen, m_iSide1FactionId) == 0x378) ? 1 : -1];

// nGuiTrainingScreen (sizeof == 0x330, inherits nGuiFormLayout 0x2C8, vt 0x00996218)
class nGuiTrainingScreen : public nGuiFormLayout
{
public:
    nGuiTrainingScreen();                                                       // 0x0066B830
    virtual ~nGuiTrainingScreen();

    virtual void OnShow();                                                      // 0x0066C480
    virtual void OnEvent(const nGuiEvent& ev);                                  // 0x0066BD20
    virtual void UpdateScreenLayout();                                          // 0x0066BEC0 (vt[33])

public:
    NRef<nGuiLabel>  refXRangeLabel;            // +0x2C8..+0x2D7 (target @ +0x2D4)
    NRef<nGuiLabel>  refVideosLabel;            // +0x2D8..+0x2E7 (target @ +0x2E4)
    NRef<nGuiButton> refXRangeButton;           // +0x2E8..+0x2F7 (target @ +0x2F4)
    NRef<nGuiButton> refVideosButton;           // +0x2F8..+0x307 (target @ +0x304)
    NRef<nGuiWidget> refXRangeScreen;           // +0x308..+0x317 (target @ +0x314)
    NRef<nGuiWidget> refVideoTrainingScreen;    // +0x318..+0x327 (target @ +0x324)
    int              m_iActiveTab;              // +0x328 (0=XRange, 1=Videos)
    int              m_iPad32C;                 // +0x32C UNVERIFIED
};
typedef char nGuiTrainingScreen_size_is_0x330[(sizeof(nGuiTrainingScreen) == 0x330) ? 1 : -1];
typedef char nGuiTrainingScreen_xr_is_0x2F4[(offsetof(nGuiTrainingScreen, refXRangeButton) + offsetof(NRef<nGuiButton>, targetObject) == 0x2F4) ? 1 : -1];
typedef char nGuiTrainingScreen_tab_is_0x328[(offsetof(nGuiTrainingScreen, m_iActiveTab) == 0x328) ? 1 : -1];

// nGuiSideTrainingScreen (sizeof == 0x3B0, inherits nGuiFormLayout 0x2C8, vt 0x00996CF8)
class nGuiSideTrainingScreen : public nGuiFormLayout
{
public:
    nGuiSideTrainingScreen();                                                   // 0x0067B5D0
    virtual ~nGuiSideTrainingScreen();

    virtual void OnShow();                                                      // 0x0067CEC0
    virtual void OnEvent(const nGuiEvent& ev);                                  // 0x0067C080
    virtual void UpdateScreenLayout();                                          // 0x0067C4D0 (vt[33])

public:
    NRef<nGuiTextLabel> refHeaderLabel;         // +0x2C8..+0x2D7 (target @ +0x2D4)
    NRef<nGuiTextLabel> refHeader2Label;        // +0x2D8..+0x2E7 (target @ +0x2E4)
    NRef<nGuiTextLabel> refUsmcHeader;          // +0x2E8..+0x2F7 (target @ +0x2F4)
    NRef<nGuiTextLabel> refEfnHeader;           // +0x2F8..+0x307 (target @ +0x304)
    NRef<nGuiTextLabel> refPlaHeader;           // +0x308..+0x317 (target @ +0x314)
    NRef<nGuiTextLabel> refPositionHeader;      // +0x318..+0x327 (target @ +0x324)
    NRef<nGuiTextLabel> refTrainAsHeader;       // +0x328..+0x337 (target @ +0x334)
    NRef<nGuiButton>    refUsmcButton;          // +0x338..+0x347 (target @ +0x344)
    NRef<nGuiButton>    refEfnButton;           // +0x348..+0x357 (target @ +0x354)
    NRef<nGuiButton>    refPlaButton;           // +0x358..+0x367 (target @ +0x364)
    NRef<nGuiButton>    refCancelButton;        // +0x368..+0x377 (target @ +0x374)
    NRef<nGuiLabel>     refCancelButtonLabel;   // +0x378..+0x387 (target @ +0x384)
    NRef<nGuiComboBox>  refPositionCombo;       // +0x388..+0x397 (target @ +0x394)
    int                 m_iPad398;              // +0x398 UNVERIFIED
    int                 m_iSelectedSide;        // +0x39C (0=USMC, 1=EFN, 2=PLA)
    int                 m_iSelectedPosition;    // +0x3A0
    char                m_pad3A4[0x3B0 - 0x3A4];// +0x3A4..+0x3AF UNVERIFIED
};
typedef char nGuiSideTrainingScreen_size_is_0x3B0[(sizeof(nGuiSideTrainingScreen) == 0x3B0) ? 1 : -1];
typedef char nGuiSideTrainingScreen_usmc_is_0x344[(offsetof(nGuiSideTrainingScreen, refUsmcButton) + offsetof(NRef<nGuiButton>, targetObject) == 0x344) ? 1 : -1];
typedef char nGuiSideTrainingScreen_side_is_0x39C[(offsetof(nGuiSideTrainingScreen, m_iSelectedSide) == 0x39C) ? 1 : -1];

// nGuiVideoTrainingScreen (sizeof == 0x320, inherits nGuiFormLayout 0x2C8, vt 0x009954C0)
class nGuiVideoTrainingScreen : public nGuiFormLayout
{
public:
    nGuiVideoTrainingScreen();                                                  // 0x006608A0
    virtual ~nGuiVideoTrainingScreen();

    virtual void OnShow();                                                      // 0x00660F80
    virtual void OnEvent(const nGuiEvent& ev);                                  // 0x00660EC0
    virtual void UpdateScreenLayout();                                          // 0x00670990 (vt[33])

public:
    NRef<nGuiLabel>     refFrameLabel;          // +0x2C8..+0x2D7 (target @ +0x2D4)
    NRef<nGuiTextLabel> refSelectVideoHeader;   // +0x2D8..+0x2E7 (target @ +0x2E4)
    NRef<nGuiButton>    refPlayButton;          // +0x2E8..+0x2F7 (target @ +0x2F4)
    NRef<nGuiLabel>     refPlayLabel;           // +0x2F8..+0x307 (target @ +0x304)
    NRef<nGuiComboBox>  refSelectVideoCombo;    // +0x308..+0x317 (target @ +0x314)
    int                 m_iPad318;              // +0x318 UNVERIFIED
    bool                m_bPlaying;             // +0x31C
    char                m_pad31D[3];            // +0x31D..+0x31F
};
typedef char nGuiVideoTrainingScreen_size_is_0x320[(sizeof(nGuiVideoTrainingScreen) == 0x320) ? 1 : -1];
typedef char nGuiVideoTrainingScreen_play_is_0x2F4[(offsetof(nGuiVideoTrainingScreen, refPlayButton) + offsetof(NRef<nGuiButton>, targetObject) == 0x2F4) ? 1 : -1];
typedef char nGuiVideoTrainingScreen_flg_is_0x31C[(offsetof(nGuiVideoTrainingScreen, m_bPlaying) == 0x31C) ? 1 : -1];

// nGuiXRangeScreen (sizeof == 0x338, inherits nGuiFormLayout 0x2C8, vt 0x00995228)
class nGuiXRangeScreen : public nGuiFormLayout
{
public:
    nGuiXRangeScreen();                                                         // 0x0065F000
    virtual ~nGuiXRangeScreen();

    virtual void OnShow();                                                      // 0x0065FC80
    virtual void OnEvent(const nGuiEvent& ev);                                  // 0x0065F860
    virtual void UpdateScreenLayout();                                          // 0x0065F960 (vt[33])

public:
    NRef<nGuiLabel>     refFrameLabel;          // +0x2C8..+0x2D7 (target @ +0x2D4)
    NRef<nGuiTextLabel> refXrangeHeader;        // +0x2D8..+0x2E7 (target @ +0x2E4)
    NRef<nGuiLabel>     refReadyButtonLabel;    // +0x2E8..+0x2F7 (target @ +0x2F4)
    NRef<nGuiButton>    refReadyButton;         // +0x2F8..+0x307 (target @ +0x304)
    NRef<nGuiTextView>  refTrainingDescription; // +0x308..+0x317 (target @ +0x314)
    NRef<nGuiWidget>    refSideTrainingScreen;  // +0x318..+0x327 (target @ +0x324)
    int                 m_iPad328;              // +0x328 UNVERIFIED
    bool                m_bSideSelectOpen;      // +0x32C
    char                m_pad32D[3];            // +0x32D..+0x32F
    nGuiTrainingScreen* m_pParentTraining;      // +0x330
    int                 m_iPad334;              // +0x334 UNVERIFIED
};
typedef char nGuiXRangeScreen_size_is_0x338[(sizeof(nGuiXRangeScreen) == 0x338) ? 1 : -1];
typedef char nGuiXRangeScreen_rdy_is_0x304[(offsetof(nGuiXRangeScreen, refReadyButton) + offsetof(NRef<nGuiButton>, targetObject) == 0x304) ? 1 : -1];
typedef char nGuiXRangeScreen_open_is_0x32C[(offsetof(nGuiXRangeScreen, m_bSideSelectOpen) == 0x32C) ? 1 : -1];

// Cross-TU HUD bridge functions declared in nguiserver_main.cc (defined in nguibasehudcomponents_main.cc)
void nGuiHud_NotifyTeamResupply_0060EC50(nGuiWindow* hud, void* pSoldier, int iArg); // 0x0060EC50
void nGuiHud_NotifyLocalResupply_0060EEA0(nGuiWindow* hud);                          // 0x0060EEA0
bool nGuiHud_IsOverlayOpenA_00608E20(nGuiWindow* hud);                               // 0x00608E20
bool nGuiHud_IsOverlayOpenB_0060B4D0(nGuiWindow* hud);                               // 0x0060B4D0

// Centralized Batch 4C shared helper externs (prevent cross-TU signature drift)
extern void nGuiHud_ShowCursor_007C4750(bool visible);                               // 0x007C4750 [?]
extern void nGuiHud_SetInputCapture_0080A5C0(bool captured);                         // 0x0080A5C0 [?]
extern void nGuiHud_SetSelectedFaction_0080A6D0(int factionId);                      // 0x0080A6D0 [?]
extern void nGuiHud_SelectWeaponSlot_005D0140(nGuiBaseHudComponents* hud, int slot); // 0x005D0140 [?]
extern void nGuiCommandMenu_Hide_00798B10(nGuiCommandMenu* menu);                    // 0x00798B10 [?]
extern void nGuiCommandMenu_PositionAt_00798090(nGuiCommandMenu* menu, float x, float y); // 0x00798090 [?]
extern void nGuiGameSettingsAbe_CycleCrosshair_00754110(nGuiGameSettingsAbeScreen* scr, bool next); // 0x00754110 [?]
extern void nGuiGameSettingsTroopers_CycleCrosshair_00741EA0(nGuiGameSettingsTroopersScreen* scr, bool next); // 0x00741EA0 [?]
extern void nGuiServer_SetWaitingCursor_007CCC20(bool waiting);                      // 0x007CCC20 [?]
extern void nGuiServer_NotifySideSelected_007C4D10(int mode);                        // 0x007C4D10 [?]

#endif // GUI_HUD_H
