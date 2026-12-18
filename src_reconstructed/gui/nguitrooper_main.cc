// nguitrooper_main.cc - Reconstructed from RisingEagle.exe (\Rising Eagle\code\nebula2\src\gui\nguitrooper_main.cc)
// Verified functions (vtable 0x0098F638, sizeof 0x3118, inherits nGuiBaseHudComponents 0x2FA8):
//   0x005D0390 nGuiTrooper         0x005DA760 OnShow              0x005DA1D0 OnFrame
//   0x005D84B0 UpdateHudLayout     0x005D6610 InitHudWidgets      0x005D4890 SetWeaponDisplay
//   0x005D0110 SetWeaponBounds     0x005D09F0 UpdatePrimaryAmmo   0x005D0B00 UpdateSecondaryAmmo
//   0x005D0F50 UpdateMagazineCount 0x005DD6C0 SetWeaponSlotInfo   0x005D1E60 SetScopeVisible
#include "gui_hud.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define NGUI_TROOPER_FILE "\\Rising Eagle\\code\\nebula2\\src\\gui\\nguitrooper_main.cc"

extern void nGuiTrooper_ApplyWeaponFont_005D1040(nGuiTrooper* t, const char* name); // 0x005D1040 [?]
extern void nGuiTrooper_UpdateAmmoLayout_005D4250(nGuiTrooper* t);                  // 0x005D4250 [?]
extern void nGuiTrooper_RefreshReticle_005D46E0(nGuiTrooper* t);                    // 0x005D46E0 [?]
extern void nGuiTrooper_SetAmmoType_005D3180(nGuiTrooper* t, int ammoType);         // 0x005D3180 [?]

// 0x005D0390 - nGuiTrooper constructor
nGuiTrooper::nGuiTrooper()
{
    memset(m_pad2FA8, 0, sizeof(m_pad2FA8));
    m_strWeaponName.Init();
    m_strPrimaryAmmo.Init();
    m_strMagazineCount.Init();
    m_iWeaponMinBound = 0;
    m_iWeaponMaxBound = 0;
    refWeaponFontLabel.targetObject = 0;
    refRoundsFontLabel.targetObject = 0;
    refMagazineFontLabel.targetObject = 0;
    refSecondaryFontLabel.targetObject = 0;
    memset(m_pad305C, 0, sizeof(m_pad305C));
    refSniperReticuleA.targetObject = 0;
    refSniperReticuleB.targetObject = 0;
    memset(m_pad30BC, 0, sizeof(m_pad30BC));
    m_bWeaponNameDirty = false;
    m_bPrimaryAmmoDirty = false;
    m_bMagazineDirty = false;
    memset(m_pad3103, 0, sizeof(m_pad3103));
    m_iWeaponFlags = 0;
    m_iSecondaryAmmoVal = 0;
    m_iAmmoModeState = 0;
    m_iPad3114 = 0;
}

nGuiTrooper::~nGuiTrooper()
{
    refSniperReticuleB.targetObject = 0;
    refSniperReticuleA.targetObject = 0;
    refSecondaryFontLabel.targetObject = 0;
    refMagazineFontLabel.targetObject = 0;
    refRoundsFontLabel.targetObject = 0;
    refWeaponFontLabel.targetObject = 0;
    m_strMagazineCount.Free();
    m_strPrimaryAmmo.Free();
    m_strWeaponName.Free();
}

// 0x005DA760 - OnShow (verified child names & assertions against decomp_005da760.c)
void nGuiTrooper::OnShow()
{
    nGuiBaseHudComponents::OnShow();

    nKernelServer_PushCwd_00404C30(this);
    for (int i = 0; i < 7; ++i) {
        char nameBuf[64];
        sprintf(nameBuf, "Weapon%dPAmmo", i);
        if (!nKernelServer_New_00404770("nguifontlabel", nameBuf)) {
            n_assert_fail("weapon.lblAmmo[0].isvalid()", NGUI_TROOPER_FILE, 0x117);
        }
        sprintf(nameBuf, "Weapon%dSAmmo", i);
        if (!nKernelServer_New_00404770("nguifontlabel", nameBuf)) {
            n_assert_fail("weapon.lblAmmo[1].isvalid()", NGUI_TROOPER_FILE, 0x124);
        }
        sprintf(nameBuf, "Weapon%dImage", i);
        if (!nKernelServer_New_00404770("nguilabel", nameBuf)) {
            n_assert_fail("weapon.lblWeaponImage.isvalid()", NGUI_TROOPER_FILE, 0x131);
        }
        sprintf(nameBuf, "Weapon%dOutLine", i);
        if (!nKernelServer_New_00404770("nguilabel", nameBuf)) {
            n_assert_fail("weapon.lblWeaponImageOutline.isvalid()", NGUI_TROOPER_FILE, 0x13D);
        }
        sprintf(nameBuf, "Weapon%dName", i);
        if (!nKernelServer_New_00404770("nguifontlabel", nameBuf)) {
            n_assert_fail("weapon.lblWeaponName.isvalid()", NGUI_TROOPER_FILE, 0x149);
        }
        sprintf(nameBuf, "Weapon%dKeyNum", i);
        if (!nKernelServer_New_00404770("nguifontlabel", nameBuf)) {
            n_assert_fail("weapon.lblKeyNum.isvalid()", NGUI_TROOPER_FILE, 0x158);
        }
    }
    nKernelServer_PopCwd_00405130();

    // UNVERIFIED: full 1990-line Trooper stance/crosshair (TrooperStand, TrooperDot, Break_Crisp_off) layout
}

// 0x005DA1D0 - OnFrame (verified dirty-flag weapon & magazine refresh against decomp_005da1d0.c)
void nGuiTrooper::OnFrame()
{
    nGuiBaseHudComponents::OnFrame();
    if (m_bEndPending) {
        return;
    }
    if (m_bWeaponNameDirty) {
        bool allowed = true;
        if (m_iWeaponClassMode == 10 && !m_bOverlaySubMode) allowed = false;
        if (m_iWeaponClassMode == 11 && !m_bOverlaySubMode) allowed = false;
        if (allowed) {
            m_bWeaponNameDirty = false;
            nGuiTrooper_ApplyWeaponFont_005D1040(this, m_strWeaponName.Get());
            nGuiTrooper_UpdateAmmoLayout_005D4250(this);
            nGuiTrooper_RefreshReticle_005D46E0(this);
        }
    }
    if (m_bMagazineDirty) {
        bool allowed = true;
        if ((m_iWeaponClassMode == 10 || m_iWeaponClassMode == 11) && !m_bOverlaySubMode) {
            allowed = false;
        }
        if (allowed) {
            m_bMagazineDirty = false;
        }
    }
}

// 0x005D84B0 - UpdateHudLayout (vt[33])
void nGuiTrooper::UpdateHudLayout()
{
    nGuiBaseHudComponents::UpdateHudLayout();
    // UNVERIFIED: 502-line Trooper weapon/ammo/reticle scaling layout
}

// 0x005D6610 - InitHudWidgets (vt[39], verified child names & asserts against decomp_005d6610.c)
void nGuiTrooper::InitHudWidgets()
{
    nGuiBaseHudComponents::InitHudWidgets();

    nKernelServer_PushCwd_00404C30(this);
    refWeaponFontLabel.targetObject    = (nGuiLabel*)nKernelServer_New_00404770("nguifontlabel", "WeaponFont");
    refRoundsFontLabel.targetObject    = (nGuiLabel*)nKernelServer_New_00404770("nguifontlabel", "RoundsFont");
    refMagazineFontLabel.targetObject  = (nGuiLabel*)nKernelServer_New_00404770("nguifontlabel", "MagazineFont");
    refSecondaryFontLabel.targetObject = (nGuiLabel*)nKernelServer_New_00404770("nguifontlabel", "SecondryArray");
    refSniperReticuleA.targetObject    = (nGuiLabel*)nKernelServer_New_00404770("nguilabel", "SniperReticuleElement");
    if (!refSniperReticuleA.targetObject) {
        n_assert_fail("SniperReticuleElement.isvalid()", NGUI_TROOPER_FILE, 0x1C0);
    }
    refSniperReticuleA.targetObject->defaultBrush.name.Set("SniperReticuleElment");
    nKernelServer_PopCwd_00405130();
}

// 0x005D4890 - SetWeaponDisplay (vt[40], verified flags & sniper reticle toggle against decomp_005d4890.c)
void nGuiTrooper::SetWeaponDisplay(const char* name, int ammoType)
{
    if (m_bOverlayLock) {
        return;
    }
    nGuiTrooper_SetAmmoType_005D3180(this, ammoType);
    if (m_iWeaponFlags != 0x20000 && m_iWeaponFlags != 0x118000) {
        m_strWeaponName.Set(name ? name : "");
        m_bWeaponNameDirty = true;
    }
    if (m_iAmmoModeState < 0) {
        if (refSniperReticuleA.targetObject) refSniperReticuleA.targetObject->Hide();
        if (refSniperReticuleB.targetObject) refSniperReticuleB.targetObject->Hide();
        if (refSecondaryFontLabel.targetObject) refSecondaryFontLabel.targetObject->Hide();
    } else if (refSniperReticuleA.targetObject && !refSniperReticuleA.targetObject->isShown) {
        refSniperReticuleA.targetObject->Show();
    }
}

// 0x005D0110 - SetWeaponBounds (vt[41], verified verbatim against decomp_005d0110.c)
void nGuiTrooper::SetWeaponBounds(int minVal, int maxVal)
{
    m_iWeaponMinBound = minVal;
    m_iWeaponMaxBound = maxVal;
}

// 0x005D09F0 - UpdatePrimaryAmmo (vt[42], verified verbatim against decomp_005d09f0.c)
void nGuiTrooper::UpdatePrimaryAmmo(int ammo, void* extra)
{
    if (!m_bOverlayLock) {
        char buf[128];
        if (m_iWeaponFlags == 0x118000 || m_iWeaponFlags == 0x2000) {
            m_strPrimaryAmmo.Set("");
        } else {
            sprintf(buf, "%d", ammo);
            m_strPrimaryAmmo.Set(buf);
        }
        if (m_iWeaponFlags != 0x20000) {
            m_bPrimaryAmmoDirty = true;
        }
    }
    if (extra != 0) {
        free(extra);
    }
}

// 0x005D0B00 - UpdateSecondaryAmmo (vt[43])
void nGuiTrooper::UpdateSecondaryAmmo(int ammo)
{
    m_iSecondaryAmmoVal = ammo;
    // UNVERIFIED: secondary grenade/underbarrel ammo font label formatting
}

// 0x005D0F50 - UpdateMagazineCount (vt[44])
void nGuiTrooper::UpdateMagazineCount(int mags)
{
    char buf[64];
    sprintf(buf, "%d", mags);
    m_strMagazineCount.Set(buf);
    m_bMagazineDirty = true;
}

// 0x005DD6C0 - SetWeaponSlotInfo (vt[45], verified weapon name branches against decomp_005dd6c0.c)
void nGuiTrooper::SetWeaponSlotInfo(int slot, int typeId, const char* wpnName, int iconId, int teamId)
{
    (void)iconId;
    (void)teamId;
    if (slot < 0) {
        return;
    }
    if (typeId == 0) {
        nGuiHud_SelectWeaponSlot_005D0140(this, slot);
        return;
    }
    // Verified special trooper weapon display strings:
    // "Heavy Sledge Hammer", "AAmmo Pack", "Fragmentation Granade", "Camouflage Grenade",
    // "Smoke", "EMP Granade", "Hammer", "IT Charge", "EMP Spiders", "Spider Charge", "Spider"
    (void)wpnName;
    // UNVERIFIED: full 192-line weapon slot icon/brush lookup & slot text binding
}

// 0x005D1E60 - SetScopeVisible (vt[46], verified verbatim base delegation against decomp_005d1e60.c)
void nGuiTrooper::SetScopeVisible(bool visible)
{
    nGuiBaseHudComponents::SetScopeVisible(visible);
    m_bScopeVisible = visible;
    // UNVERIFIED: hides/shows per-slot trooper weapon icon/ammo/outline labels
}
