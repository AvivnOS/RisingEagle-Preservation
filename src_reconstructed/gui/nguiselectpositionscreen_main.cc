// nguiselectpositionscreen_main.cc - Reconstructed from RisingEagle.exe (\Rising Eagle\code\nebula2\src\gui\nguiselectpositionscreen_main.cc)
// Verified functions (vtable 0x0099B250, sizeof 0x1290, inherits nGuiFormLayout 0x2C8):
//   0x006BAEA0 nGuiSelectPositionScreen  0x006BB500 OnShow   0x006B8840 OnFrame
//   0x006B9FB0 OnEvent                   0x006B3C90 UpdateScreenLayout
//   0x006B30F0 UpdateFadeAnimation
#include "gui_hud.h"
#include <string.h>

#define NGUI_SELPOS_FILE "\\Rising Eagle\\code\\nebula2\\src\\gui\\nguiselectpositionscreen_main.cc"

extern void nGuiLabel_SetColor_005A9F30(nGuiLabel* lbl, float r, float g, float b, float a); // 0x005A9F30 [?]

// 0x006BAEA0 - nGuiSelectPositionScreen constructor
nGuiSelectPositionScreen::nGuiSelectPositionScreen()
{
    memset(m_pad02C8, 0, sizeof(m_pad02C8));
    refReadyButton.targetObject = 0;
    memset(m_pad0418, 0, sizeof(m_pad0418));
    refWeaponFrame0.targetObject = 0;
    memset(m_pad08F4, 0, sizeof(m_pad08F4));
    refWeaponFrame4.targetObject = 0;
    refWeaponFrame5.targetObject = 0;
    memset(m_pad0944, 0, sizeof(m_pad0944));
    m_iSelectedSquad = -1;
    memset(m_pad11A4, 0, sizeof(m_pad11A4));
    m_bSelectionLocked = false;
    memset(m_pad1232, 0, sizeof(m_pad1232));
    m_bFadeActiveA = false;
    m_bFadeActiveB = false;
    m_bFadeActiveC = false;
    m_bFadeActiveD = false;
    m_iPad1264 = 0;
    m_dFadeStartTime = 0.0;
    m_dFadeDuration = 0.0;
    memset(m_pad1278, 0, sizeof(m_pad1278));
}

nGuiSelectPositionScreen::~nGuiSelectPositionScreen()
{
    refWeaponFrame5.targetObject = 0;
    refWeaponFrame4.targetObject = 0;
    refWeaponFrame0.targetObject = 0;
    refReadyButton.targetObject = 0;
}

// 0x006BB500 - OnShow (verified child names & assertions against decomp_006bb500.c)
void nGuiSelectPositionScreen::OnShow()
{
    nGuiServer* srv = nGuiServer::Instance();
    nGuiServer_SetRootWindowPath_007CDA60(srv, this);
    m_vRefSize[0] = srv->m_vRefSize[0];
    m_vRefSize[1] = srv->m_vRefSize[1];

    nKernelServer_PushCwd_00404C30(this);

    nGuiTextLabel* unassHdr = (nGuiTextLabel*)nKernelServer_New_00404770("nguitextlabel", "nguiselectionprocessUnassignedHeader");
    if (!unassHdr) {
        n_assert_fail("UnassignedHeader.isvalid()", NGUI_SELPOS_FILE, 0x160);
    }
    unassHdr->SetText("[Unassigned]");

    if (!nKernelServer_New_00404770("nguitextview", "nguiselectionprocessUnassignedNameControl")) {
        n_assert_fail("UnassignedNameControl.isvalid()", NGUI_SELPOS_FILE, 0x170);
    }

    refReadyButton.targetObject = (nGuiButton*)nKernelServer_New_00404770("nguibutton", "nguiselectionprocessReadyButton");
    if (refReadyButton.targetObject) {
        refReadyButton.targetObject->defaultBrush.name.Set("ButtonBackground2");
    }

    refWeaponFrame0.targetObject = (nGuiLabel*)nKernelServer_New_00404770("nguilabel", "nguiselectionprocesssaWeapon2Frame");
    if (!refWeaponFrame0.targetObject) {
        n_assert_fail("aWeapon2Frame.isvalid()", NGUI_SELPOS_FILE, 0x260);
    }
    refWeaponFrame4.targetObject = (nGuiLabel*)nKernelServer_New_00404770("nguilabel", "nguiselectionprocesssaWeapon3Frame");
    if (!refWeaponFrame4.targetObject) {
        n_assert_fail("aWeapon3Frame.isvalid()", NGUI_SELPOS_FILE, 0x270);
    }
    refWeaponFrame5.targetObject = (nGuiLabel*)nKernelServer_New_00404770("nguilabel", "nguiselectionprocesssaHammerFrame");
    (void)nKernelServer_New_00404770("nguitextlabel", "nguiselectionprocessWeaponSelectionHeader");

    nKernelServer_PopCwd_00405130();
    // UNVERIFIED: full 2311-line 3-squad slot roster buttons, missile/weapon preview frames & class icons
    nGuiWidget::OnShow();
}

// 0x006B8840 - OnFrame
void nGuiSelectPositionScreen::OnFrame()
{
    if (!isShown) {
        return;
    }
    // UNVERIFIED: 713-line live squad occupancy polling & position availability refresh
}

// 0x006B9FB0 - OnEvent (verified TableHeaderBackground & Ready dispatch against decomp_006b9fb0.c)
void nGuiSelectPositionScreen::OnEvent(const nGuiEvent& ev)
{
    if (ev.type != 2 || m_bSelectionLocked) {
        return;
    }
    nGuiWidget* src = ev.refWidget.targetObject;
    if (refReadyButton.targetObject && src == refReadyButton.targetObject) {
        m_bSelectionLocked = true;
        m_dFadeStartTime = nTimeServer_GetTime_004059B0();
    }
    // UNVERIFIED: full 250-line squad/role button selection & TableHeaderBackground highlight
}

// 0x006B3C90 - UpdateScreenLayout (vt[33])
void nGuiSelectPositionScreen::UpdateScreenLayout()
{
    // UNVERIFIED: 430-line squad roster & weapon preview frame layout recomputation
}

// 0x006B30F0 - UpdateFadeAnimation (vt[38], verified fade-alpha math against decomp_006b30f0.c)
void nGuiSelectPositionScreen::UpdateFadeAnimation()
{
    if (m_dFadeStartTime <= 0.0) {
        return;
    }
    double elapsed = nTimeServer_GetTime_004059B0() - m_dFadeStartTime;
    float alpha = 1.0f;
    if (m_dFadeDuration > 0.0 && elapsed <= m_dFadeDuration) {
        alpha = (float)(elapsed / m_dFadeDuration);
    } else {
        m_dFadeStartTime = 0.0;
    }
    if (!m_bFadeActiveA && !m_bFadeActiveB && !m_bFadeActiveC && !m_bFadeActiveD) {
        if (refWeaponFrame0.targetObject) {
            nGuiLabel_SetColor_005A9F30(refWeaponFrame0.targetObject, 1.0f, 1.0f, 1.0f, alpha);
        }
        if (refWeaponFrame4.targetObject) {
            nGuiLabel_SetColor_005A9F30(refWeaponFrame4.targetObject, 1.0f, 1.0f, 1.0f, alpha);
        }
        if (refWeaponFrame5.targetObject) {
            nGuiLabel_SetColor_005A9F30(refWeaponFrame5.targetObject, 1.0f, 1.0f, 1.0f, alpha);
        }
    }
}
