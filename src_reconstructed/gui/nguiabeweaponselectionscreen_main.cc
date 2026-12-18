// nguiabeweaponselectionscreen_main.cc - Reconstructed from RisingEagle.exe (\Rising Eagle\code\nebula2\src\gui\nguiabeweaponselectionscreen_main.cc)
// Verified functions (vtable 0x009AB420, sizeof 0x598, inherits nGuiFormLayout 0x2C8):
//   0x007BCC60 nGuiAbeWeaponSelectionScreen  0x007C2500 OnButtonUp  0x007BD170 OnShow
//   0x007C3890 OnEvent                       0x007BBAD0 UpdateScreenLayout
//   0x007C2640 LoadWeaponDefinitions
#include "gui_hud.h"
#include <string.h>

#define NGUI_ABEWPNSCR_FILE "\\Rising Eagle\\code\\nebula2\\src\\gui\\nguiabeweaponselectionscreen_main.cc"

extern void nGuiAbeWpn_SelectPod_007C0480(nGuiAbeWeaponSelectionScreen* scr, int podIdx); // 0x007C0480 [?]

// 0x007BCC60 - nGuiAbeWeaponSelectionScreen constructor
nGuiAbeWeaponSelectionScreen::nGuiAbeWeaponSelectionScreen()
{
    refFrame1.targetObject = 0;
    memset(m_pad2D8, 0, sizeof(m_pad2D8));
    refPod1Combo.targetObject = 0;
    refPod2Combo.targetObject = 0;
    refPod3Combo.targetObject = 0;
    refPod4Combo.targetObject = 0;
    memset(m_pad3A8, 0, sizeof(m_pad3A8));
    m_bLocked = false;
    memset(m_pad58D, 0, sizeof(m_pad58D));
    m_vLastDisplaySize[0] = 0.0f;
    m_vLastDisplaySize[1] = 0.0f;
}

nGuiAbeWeaponSelectionScreen::~nGuiAbeWeaponSelectionScreen()
{
    refPod4Combo.targetObject = 0;
    refPod3Combo.targetObject = 0;
    refPod2Combo.targetObject = 0;
    refPod1Combo.targetObject = 0;
    refFrame1.targetObject = 0;
}

// 0x007C2500 - OnButtonUp (verified pod combo hit-testing against decomp_007c2500.c)
bool nGuiAbeWeaponSelectionScreen::OnButtonUp(const nGuiVec2& pos)
{
    if (!isShown || m_bLocked) {
        return false;
    }
    if (refPod1Combo.targetObject && refPod1Combo.targetObject->Inside(pos)) {
        bool r = refPod1Combo.targetObject->OnButtonUp(pos);
        nGuiAbeWpn_SelectPod_007C0480(this, 1);
        return r;
    }
    if (refPod2Combo.targetObject && refPod2Combo.targetObject->Inside(pos)) {
        bool r = refPod2Combo.targetObject->OnButtonUp(pos);
        nGuiAbeWpn_SelectPod_007C0480(this, 2);
        return r;
    }
    if (refPod3Combo.targetObject && refPod3Combo.targetObject->Inside(pos)) {
        bool r = refPod3Combo.targetObject->OnButtonUp(pos);
        nGuiAbeWpn_SelectPod_007C0480(this, 3);
        return r;
    }
    if (refPod4Combo.targetObject && refPod4Combo.targetObject->Inside(pos)) {
        bool r = refPod4Combo.targetObject->OnButtonUp(pos);
        nGuiAbeWpn_SelectPod_007C0480(this, 4);
        return r;
    }
    return nGuiWidget::OnButtonUp(pos);
}

// 0x007BD170 - OnShow (verified child names & assertions against decomp_007bd170.c)
void nGuiAbeWeaponSelectionScreen::OnShow()
{
    nGuiServer* srv = nGuiServer::Instance();
    nGuiServer_SetRootWindowPath_007CDA60(srv, this);
    m_vRefSize[0] = srv->m_vRefSize[0];
    m_vRefSize[1] = srv->m_vRefSize[1];

    nKernelServer_PushCwd_00404C30(this);

    refFrame1.targetObject = (nGuiLabel*)nKernelServer_New_00404770("nguilabel", "nguiabeweaponselectionscreenFrame1");
    if (!refFrame1.targetObject) {
        n_assert_fail("Frame1.isvalid()", NGUI_ABEWPNSCR_FILE, 0x35);
    }

    (void)nKernelServer_New_00404770("nguitextview", "nguiabeweaponselectionscreenWeaponDescriptionText");

    refPod4Combo.targetObject = (nGuiComboBox*)nKernelServer_New_00404770("nguicombobox", "nguiabeweaponselectionscreenpod4ComboTeat");
    if (!refPod4Combo.targetObject) {
        n_assert_fail("pod4Combo.isvalid()", NGUI_ABEWPNSCR_FILE, 0x90);
    }
    refPod3Combo.targetObject = (nGuiComboBox*)nKernelServer_New_00404770("nguicombobox", "nguiabeweaponselectionscreenpod3Combo");
    if (!refPod3Combo.targetObject) {
        n_assert_fail("pod3Combo.isvalid()", NGUI_ABEWPNSCR_FILE, 0xA8);
    }
    refPod2Combo.targetObject = (nGuiComboBox*)nKernelServer_New_00404770("nguicombobox", "nguiabeweaponselectionscreenpod2Combo");
    if (!refPod2Combo.targetObject) {
        n_assert_fail("pod2Combo.isvalid()", NGUI_ABEWPNSCR_FILE, 0xC0);
    }
    refPod1Combo.targetObject = (nGuiComboBox*)nKernelServer_New_00404770("nguicombobox", "nguiabeweaponselectionscreenpod1Combo");
    if (!refPod1Combo.targetObject) {
        n_assert_fail("pod1Combo.isvalid()", NGUI_ABEWPNSCR_FILE, 0xD8);
    }

    nKernelServer_PopCwd_00405130();
    // UNVERIFIED: full 1664-line ABE weapon pod preview/stat bar layout
    nGuiWidget::OnShow();
}

// 0x007C3890 - OnEvent
void nGuiAbeWeaponSelectionScreen::OnEvent(const nGuiEvent& ev)
{
    if (ev.type == 0x29) {
        m_bLocked = true;
        return;
    }
    if (ev.type == 0x2A) {
        m_bLocked = false;
        return;
    }
    if (m_bLocked) {
        return;
    }
    nGuiWidget* src = ev.refWidget.targetObject;
    if (ev.type == 0x1F) {
        if (refPod1Combo.targetObject && src == refPod1Combo.targetObject)      nGuiAbeWpn_SelectPod_007C0480(this, 1);
        else if (refPod2Combo.targetObject && src == refPod2Combo.targetObject) nGuiAbeWpn_SelectPod_007C0480(this, 2);
        else if (refPod3Combo.targetObject && src == refPod3Combo.targetObject) nGuiAbeWpn_SelectPod_007C0480(this, 3);
        else if (refPod4Combo.targetObject && src == refPod4Combo.targetObject) nGuiAbeWpn_SelectPod_007C0480(this, 4);
    }
}

// 0x007BBAD0 - UpdateScreenLayout (vt[33])
void nGuiAbeWeaponSelectionScreen::UpdateScreenLayout()
{
    // UNVERIFIED: 451-line resolution-scaling pod combo and weapon preview layout
}

// 0x007C2640 - LoadWeaponDefinitions (verified assign & extra ammo keys against decomp_007c2640.c)
void nGuiAbeWeaponSelectionScreen::LoadWeaponDefinitions()
{
    const char* wpnPath = nFileServer2_GetAssign_00407470("weaponspath");
    if (!wpnPath) {
        n_assert_fail("ptWeapon", NGUI_ABEWPNSCR_FILE, 0x549);
    }
    // UNVERIFIED: populates HMG Extra Ammo / AC Extra Ammo / AGL Extra Ammo pod entries from weaponspath
}
