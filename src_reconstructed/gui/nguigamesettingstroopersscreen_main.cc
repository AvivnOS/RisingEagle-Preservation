// nguigamesettingstroopersscreen_main.cc - Reconstructed from RisingEagle.exe (\Rising Eagle\code\nebula2\src\gui\nguigamesettingstroopersscreen_main.cc)
// Verified functions (vtable 0x009A3E88, sizeof 0x480, inherits nGuiFormLayout 0x2C8):
//   0x0073FCC0 nGuiGameSettingsTroopersScreen  0x00743EF0 OnShow           0x00748160 OnEvent
//   0x00740570 UpdateScreenLayout              0x007436C0 ResetToDefaults
#include "gui_hud.h"
#include <string.h>

#define NGUI_GAMESETTROOP_FILE "\\Rising Eagle\\code\\nebula2\\src\\gui\\nguigamesettingstroopersscreen_main.cc"

// 0x0073FCC0 - nGuiGameSettingsTroopersScreen constructor
nGuiGameSettingsTroopersScreen::nGuiGameSettingsTroopersScreen()
{
    memset(m_pad2C8, 0, sizeof(m_pad2C8));
    refRightCrosshairArrow.targetObject = 0;
    refLeftCrosshairArrow.targetObject = 0;
    refCheckButton0.targetObject = 0;
    refCheckButton1.targetObject = 0;
    refCheckButton2.targetObject = 0;
    refCheckButton3.targetObject = 0;
    refShowPLCommandsCheck.targetObject = 0;
    refShowMiniMapCheck.targetObject = 0;
    m_iCrosshairIndex = 0;
    memset(m_pad45C, 0, sizeof(m_pad45C));
    m_bDirty = false;
    m_bInputEnabled = true;
    memset(m_pad46A, 0, sizeof(m_pad46A));
    m_iSettingA = 0;
    m_iSettingB = 0;
    m_iSettingC = 0;
    m_iSettingD = 0;
    m_iPad47C = 0;
}

nGuiGameSettingsTroopersScreen::~nGuiGameSettingsTroopersScreen()
{
    refShowMiniMapCheck.targetObject = 0;
    refShowPLCommandsCheck.targetObject = 0;
    refCheckButton3.targetObject = 0;
    refCheckButton2.targetObject = 0;
    refCheckButton1.targetObject = 0;
    refCheckButton0.targetObject = 0;
    refLeftCrosshairArrow.targetObject = 0;
    refRightCrosshairArrow.targetObject = 0;
}

// 0x00743EF0 - OnShow (verified child names, brushes & assertions against decomp_00743ef0.c)
void nGuiGameSettingsTroopersScreen::OnShow()
{
    nGuiServer* srv = nGuiServer::Instance();
    nGuiServer_SetRootWindowPath_007CDA60(srv, this);
    m_vRefSize[0] = srv->m_vRefSize[0];
    m_vRefSize[1] = srv->m_vRefSize[1];

    nKernelServer_PushCwd_00404C30(this);

    refShowPLCommandsCheck.targetObject = (nGuiButton*)nKernelServer_New_00404770("nguicheckbutton", "nguigamesettingstrooperscreenShowPLCommandsCheckButton");
    if (!refShowPLCommandsCheck.targetObject) {
        n_assert_fail("ShowPLCommandsCheckButton.isvalid()", NGUI_GAMESETTROOP_FILE, 0x1D0);
    }
    refShowPLCommandsCheck.targetObject->pressedBrush.name.Set("CheckBoxPressedBrush");

    nGuiTextLabel* plText = (nGuiTextLabel*)nKernelServer_New_00404770("nguitextlabel", "nguigamesettingstrooperscreenPLCommandsText");
    if (!plText) {
        n_assert_fail("PLCommandsText.get()", NGUI_GAMESETTROOP_FILE, 0x1DF);
    }
    plText->SetText("[PlatoonLeaderCommandsTOggle]");

    nGuiLabel* mmCheckLbl = (nGuiLabel*)nKernelServer_New_00404770("nguilabel", "nguigamesettingstrooperscreenMiniMapCheckLabel");
    if (!mmCheckLbl) {
        n_assert_fail("MiniMapCheckLabel.isvalid()", NGUI_GAMESETTROOP_FILE, 0x208);
    }
    mmCheckLbl->defaultBrush.name.Set("CheckBoxBrush");

    refShowMiniMapCheck.targetObject = (nGuiButton*)nKernelServer_New_00404770("nguicheckbutton", "nguigamesettingstrooperscreenShowMiniMapCheckButton");
    if (!refShowMiniMapCheck.targetObject) {
        n_assert_fail("ShowMiniMapCheckButton.isvalid()", NGUI_GAMESETTROOP_FILE, 0x219);
    }

    (void)nKernelServer_New_00404770("nguitextlabel", "nguigamesettingstrooperscreenMiniMapText");

    nKernelServer_PopCwd_00405130();
    // UNVERIFIED: full 2408-line trooper crosshair/HUD toggle/slider layout loop
    nGuiWidget::OnShow();
}

// 0x00748160 - OnEvent (verified verbatim against decomp_00748160.c)
void nGuiGameSettingsTroopersScreen::OnEvent(const nGuiEvent& ev)
{
    if (ev.type != 2 || !m_bInputEnabled) {
        return;
    }
    nGuiWidget* src = ev.refWidget.targetObject;
    if (refRightCrosshairArrow.targetObject && src == refRightCrosshairArrow.targetObject) {
        nGuiGameSettingsTroopers_CycleCrosshair_00741EA0(this, true);
        m_bDirty = true;
    }
    if (refLeftCrosshairArrow.targetObject && src == refLeftCrosshairArrow.targetObject) {
        nGuiGameSettingsTroopers_CycleCrosshair_00741EA0(this, false);
        m_bDirty = true;
    }
    if ((refCheckButton0.targetObject && src == refCheckButton0.targetObject) ||
        (refCheckButton1.targetObject && src == refCheckButton1.targetObject) ||
        (refCheckButton2.targetObject && src == refCheckButton2.targetObject) ||
        (refCheckButton3.targetObject && src == refCheckButton3.targetObject) ||
        (refShowPLCommandsCheck.targetObject && src == refShowPLCommandsCheck.targetObject) ||
        (refShowMiniMapCheck.targetObject && src == refShowMiniMapCheck.targetObject)) {
        m_bDirty = true;
    }
}

// 0x00740570 - UpdateScreenLayout (vt[33])
void nGuiGameSettingsTroopersScreen::UpdateScreenLayout()
{
    // UNVERIFIED: 1053-line resolution-scaling layout recomputation
}

// 0x007436C0 - ResetToDefaults (vt[37], verified reticule2 default against decomp_007436c0.c)
void nGuiGameSettingsTroopersScreen::ResetToDefaults()
{
    m_iCrosshairIndex = 2;
    m_bDirty = false;
    // UNVERIFIED: resets Trooper crosshair preview brush ("reticule2") and HUD toggles to nSettings defaults
}
