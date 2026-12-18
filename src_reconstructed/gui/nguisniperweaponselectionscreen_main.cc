// nguisniperweaponselectionscreen_main.cc - Reconstructed from RisingEagle.exe (\Rising Eagle\code\nebula2\src\gui\nguisniperweaponselectionscreen_main.cc)
// Verified functions (vtable 0x00996850, sizeof 0x3E8, inherits nGuiFormLayout 0x2C8):
//   0x00677E30 nGuiSniperWeaponSelectionScreen  0x006780E0 OnShow
//   0x00679A70 OnEvent                          0x006774E0 UpdateScreenLayout
//   0x00679BB0 LoadWeaponDefinitions
#include "gui_hud.h"
#include <string.h>

#define NGUI_SNIPERWPNSCR_FILE "\\Rising Eagle\\code\\nebula2\\src\\gui\\nguisniperweaponselectionscreen_main.cc"

extern void nGuiComboBox_SetDropDownEnabled_0079D330(nGuiComboBox* cb, bool en);   // 0x0079D330 [?]
extern int  nGuiComboBox_GetSelectedIndex_0079D110(nGuiComboBox* cb);              // 0x0079D110 [?]
extern void nGameServer_SelectSniperWeapon_00816720(int idx);                      // 0x00816720 [?]
extern void nGuiSniperWpn_RefreshDescription_006794A0(nGuiSniperWeaponSelectionScreen* scr); // 0x006794A0 [?]

// 0x00677E30 - nGuiSniperWeaponSelectionScreen constructor
nGuiSniperWeaponSelectionScreen::nGuiSniperWeaponSelectionScreen()
{
    refFrame1.targetObject = 0;
    refComboHeader.targetObject = 0;
    refRifleHeader.targetObject = 0;
    refWeaponDescHeader.targetObject = 0;
    refWeaponDescText.targetObject = 0;
    refRifleCombo.targetObject = 0;
    refFrame3.targetObject = 0;
    memset(m_pad338, 0, sizeof(m_pad338));
    m_vLastDisplaySize[0] = 0.0f;
    m_vLastDisplaySize[1] = 0.0f;
    m_iPad3E4 = 0;
}

nGuiSniperWeaponSelectionScreen::~nGuiSniperWeaponSelectionScreen()
{
    refFrame3.targetObject = 0;
    refRifleCombo.targetObject = 0;
    refWeaponDescText.targetObject = 0;
    refWeaponDescHeader.targetObject = 0;
    refRifleHeader.targetObject = 0;
    refComboHeader.targetObject = 0;
    refFrame1.targetObject = 0;
}

// 0x006780E0 - OnShow (verified child names, headers & assertions against decomp_006780e0.c)
void nGuiSniperWeaponSelectionScreen::OnShow()
{
    nGuiServer* srv = nGuiServer::Instance();
    nGuiServer_SetRootWindowPath_007CDA60(srv, this);
    m_vRefSize[0] = srv->m_vRefSize[0];
    m_vRefSize[1] = srv->m_vRefSize[1];

    nKernelServer_PushCwd_00404C30(this);

    refFrame1.targetObject = (nGuiLabel*)nKernelServer_New_00404770("nguilabel", "nguisniperweaponselectionscreenframe1");
    if (refFrame1.targetObject) {
        refFrame1.targetObject->defaultBrush.name.Set("FrameFill");
    }

    refComboHeader.targetObject = (nGuiTextLabel*)nKernelServer_New_00404770("nguitextlabel", "nguisniperweaponselectionscreenComboHeader");
    if (!refComboHeader.targetObject) {
        n_assert_fail("ComboHeader.isvalid()", NGUI_SNIPERWPNSCR_FILE, 0x35);
    }
    refComboHeader.targetObject->SetText("[SelectWeapon]");

    refRifleHeader.targetObject = (nGuiTextLabel*)nKernelServer_New_00404770("nguitextlabel", "nguisniperweaponselectionscreenRifleHeader");
    if (!refRifleHeader.targetObject) {
        n_assert_fail("RifleHeader.isvalid()", NGUI_SNIPERWPNSCR_FILE, 0x45);
    }
    refRifleHeader.targetObject->SetText("[SniperRifleHeader]");

    refRifleCombo.targetObject = (nGuiComboBox*)nKernelServer_New_00404770("nguicombobox", "nguisniperweaponselectionscreenRifleCombo");
    if (!refRifleCombo.targetObject) {
        n_assert_fail("RifleCombo.isvalid()", NGUI_SNIPERWPNSCR_FILE, 0x55);
    }

    refFrame3.targetObject = (nGuiLabel*)nKernelServer_New_00404770("nguilabel", "nguisniperweaponselectionscreenframe3");
    if (!refFrame3.targetObject) {
        n_assert_fail("Frame1.isvalid()", NGUI_SNIPERWPNSCR_FILE, 0x65);
    }
    refFrame3.targetObject->defaultBrush.name.Set("WeaponTest");

    refWeaponDescHeader.targetObject = (nGuiTextLabel*)nKernelServer_New_00404770("nguitextlabel", "nguisniperweaponselectionscreenweaponDescriptionHeader");
    refWeaponDescText.targetObject   = (nGuiTextView*)nKernelServer_New_00404770("nguitextview", "nguisniperweaponselectionscreenWeaponDescriptionText");

    nKernelServer_PopCwd_00405130();
    // UNVERIFIED: full 635-line rect positioning & font setup (MenuFont2/MenuFont3/White_Background)
    nGuiWidget::OnShow();
}

// 0x00679A70 - OnEvent (verified verbatim against decomp_00679a70.c)
void nGuiSniperWeaponSelectionScreen::OnEvent(const nGuiEvent& ev)
{
    if (ev.type == 0x29) {
        if (refRifleCombo.targetObject) {
            nGuiComboBox_SetDropDownEnabled_0079D330(refRifleCombo.targetObject, false);
        }
        return;
    }
    if (ev.type == 0x2A) {
        if (refRifleCombo.targetObject) {
            nGuiComboBox_SetDropDownEnabled_0079D330(refRifleCombo.targetObject, true);
        }
        return;
    }
    nGuiWidget* src = ev.refWidget.targetObject;
    if ((ev.type == 0x1F || ev.type == 2) && refRifleCombo.targetObject && src == refRifleCombo.targetObject) {
        int selIdx = nGuiComboBox_GetSelectedIndex_0079D110(refRifleCombo.targetObject);
        nGameServer_SelectSniperWeapon_00816720(selIdx);
        nGuiSniperWpn_RefreshDescription_006794A0(this);
    }
}

// 0x006774E0 - UpdateScreenLayout (vt[33])
void nGuiSniperWeaponSelectionScreen::UpdateScreenLayout()
{
    // UNVERIFIED: 216-line resolution-scaling layout recomputation
}

// 0x00679BB0 - LoadWeaponDefinitions (verified assign & assert against decomp_00679bb0.c)
void nGuiSniperWeaponSelectionScreen::LoadWeaponDefinitions()
{
    const char* wpnPath = nFileServer2_GetAssign_00407470("weaponspath");
    if (!wpnPath) {
        n_assert_fail("ptWeapon", NGUI_SNIPERWPNSCR_FILE, 0x186);
    }
    // UNVERIFIED: populates sniper rifle entries into refRifleCombo
}
