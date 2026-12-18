// nguiabe_main.cc - Reconstructed from RisingEagle.exe (\Rising Eagle\code\nebula2\src\gui\nguiabe_main.cc)
// Verified functions (vtable 0x00990088, sizeof 0x3108, inherits nGuiBaseHudComponents 0x2FA8):
//   0x005E6620 nGuiAbe             0x005E9F40 OnShow            0x005E6AF0 OnFrame
//   0x005E2F60 UpdateHudLayout     0x005E8F00 SetWeaponSlotInfo 0x005DD960 SetScopeVisible
//   0x005E59A0 SetCameraMode       0x005E93A0 AddAbeWeaponWidget
#include "gui_hud.h"
#include <stdio.h>
#include <string.h>

#define NGUI_ABE_FILE "\\Rising Eagle\\code\\nebula2\\src\\gui\\nguiabe_main.cc"

extern void nGuiAbe_HighlightWeapon_005E0AF0(nGuiAbe* abe, int slot); // 0x005E0AF0 [?]

// 0x005E6620 - nGuiAbe constructor
nGuiAbe::nGuiAbe()
{
    memset(m_pad2FA8, 0, sizeof(m_pad2FA8));
    m_arrWeaponNameLabels.Init(8);
    refLockedLabel.targetObject = 0;
    for (int i = 0; i < 4; ++i) {
        refWeaponInfoLabel[i].targetObject = 0;
    }
    memset(m_pad301C, 0, sizeof(m_pad301C));
    m_bWeaponRefreshPending = false;
    memset(m_pad30D1, 0, sizeof(m_pad30D1));
}

nGuiAbe::~nGuiAbe()
{
    m_arrWeaponNameLabels.Free();
    for (int i = 0; i < 4; ++i) {
        refWeaponInfoLabel[i].targetObject = 0;
    }
    refLockedLabel.targetObject = 0;
}

// 0x005E9F40 - OnShow (verified key widgets & brushes against decomp_005e9f40.c)
void nGuiAbe::OnShow()
{
    nGuiBaseHudComponents::OnShow();

    nKernelServer_PushCwd_00404C30(this);
    refLockedLabel.targetObject = (nGuiLabel*)nKernelServer_New_00404770("nguilabel", "AbeLockedLabel");
    if (!refLockedLabel.targetObject) {
        n_assert_fail("LockedLabel.isvalid()", NGUI_ABE_FILE, 0x70);
    }

    refWeaponInfoLabel[0].targetObject = (nGuiLabel*)nKernelServer_New_00404770("nguilabel", "HudWeaponOutline1");
    if (!refWeaponInfoLabel[0].targetObject) {
        n_assert_fail("WeaponInfoLabel[0] .isvalid()", NGUI_ABE_FILE, 0x85);
    }
    refWeaponInfoLabel[0].targetObject->defaultBrush.name.Set("AbeStand");
    nKernelServer_PopCwd_00405130();

    // UNVERIFIED: full 2591-line ABE HUD pod/medikit/EmpKit/FireConditionBrush layout setup
}

// 0x005E6AF0 - OnFrame (verified verbatim against decomp_005e6af0.c)
void nGuiAbe::OnFrame()
{
    nGuiBaseHudComponents::OnFrame();
    if (m_bWeaponRefreshPending && m_iActiveWeaponSlot > 1) {
        nGuiHud_SelectWeaponSlot_005D0140(this, m_iActiveWeaponSlot - 2);
        nGuiAbe_HighlightWeapon_005E0AF0(this, m_iActiveWeaponSlot - 2);
        m_bWeaponRefreshPending = false;
    }
}

// 0x005E2F60 - UpdateHudLayout (vt[33], verified AbeReticule1..5 selection)
void nGuiAbe::UpdateHudLayout()
{
    nGuiBaseHudComponents::UpdateHudLayout();
    // UNVERIFIED: 869-line ABE reticule (AbeReticule1..AbeReticule5) and pod icon scaling loop
}

// 0x005E8F00 - SetWeaponSlotInfo (vt[45], verified faction suffix & weapon labels against decomp_005e8f00.c)
void nGuiAbe::SetWeaponSlotInfo(int slot, int typeId, const char* wpnName, int iconId, int teamId)
{
    (void)slot;
    (void)typeId;
    (void)iconId;
    const char* suffix = "_error";
    switch (teamId) {
        case 0: suffix = "_usmc"; break;
        case 1: suffix = "_efn";  break;
        case 2: suffix = "_pla";  break;
        case 3: suffix = "_idf";  break;
        case 4: suffix = "_irgc"; break;
        default: break;
    }
    if (wpnName && strstr(wpnName, "Demolition Hammer") != 0) {
        // Special demolition hammer brush path
    }
    (void)suffix;
    // UNVERIFIED: full 276-line pod brush & "Extra Ammo" / "IT Granade" label binding
}

// 0x005DD960 - SetScopeVisible (vt[46], verified base delegation & overlay guard)
void nGuiAbe::SetScopeVisible(bool visible)
{
    nGuiBaseHudComponents::SetScopeVisible(visible);
    if (visible && !m_bCommandOverlayOpen) {
        // UNVERIFIED: toggle per-pod ammo & outline labels in weapon array
    }
}

// 0x005E59A0 - SetCameraMode (verified assert & debug log against decomp_005e59a0.c)
void nGuiAbe::SetCameraMode(int index)
{
    nGuiScreen_LogDebug_00403970("\nnGuiAbe::SetCameraMode()\n");
    if (index >= m_arrWeaponNameLabels.numElements) {
        n_assert_fail("index < WeaponNameLabels.Size()", NGUI_ABE_FILE, 0x9B0);
    }
    // UNVERIFIED: camera overlay visibility switch across WeaponNameLabels
}

// 0x005E93A0 - AddAbeWeaponWidget (verified child names & asserts against decomp_005e93a0.c)
void nGuiAbe::AddAbeWeaponWidget(int slotIndex)
{
    char nameBuf[64];
    nKernelServer_PushCwd_00404C30(this);

    sprintf(nameBuf, "Weapon%dPAmmo", slotIndex);
    if (!nKernelServer_New_00404770("nguifontlabel", nameBuf)) {
        n_assert_fail("weapon.lblAmmo[0].isvalid()", NGUI_ABE_FILE, 0xC23);
    }

    sprintf(nameBuf, "Weapon%dImage", slotIndex);
    if (!nKernelServer_New_00404770("nguilabel", nameBuf)) {
        n_assert_fail("weapon.lblWeaponImage.isvalid()", NGUI_ABE_FILE, 0xC31);
    }

    sprintf(nameBuf, "Weapon%dImageOutline", slotIndex);
    if (!nKernelServer_New_00404770("nguilabel", nameBuf)) {
        n_assert_fail("weapon.lblWeaponImageOutline.isvalid()", NGUI_ABE_FILE, 0xC3C);
    }

    sprintf(nameBuf, "Weapon%dName", slotIndex);
    if (!nKernelServer_New_00404770("nguifontlabel", nameBuf)) {
        n_assert_fail("weapon.lblWeaponName.isvalid()", NGUI_ABE_FILE, 0xC47);
    }

    sprintf(nameBuf, "Weapon%dKeyNum", slotIndex);
    if (!nKernelServer_New_00404770("nguifontlabel", nameBuf)) {
        n_assert_fail("weapon.lblKeyNum.isvalid()", NGUI_ABE_FILE, 0xC55);
    }

    nKernelServer_PopCwd_00405130();
}
