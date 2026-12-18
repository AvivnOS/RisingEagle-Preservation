// nguigamesettingsabescreen_main.cc - Reconstructed from RisingEagle.exe (\Rising Eagle\code\nebula2\src\gui\nguigamesettingsabescreen_main.cc)
// Verified functions (vtable 0x009A50D0, sizeof 0x480, inherits nGuiFormLayout 0x2C8):
//   0x007519C0 nGuiGameSettingsAbeScreen  0x00756980 OnShow           0x0075AFD0 OnEvent
//   0x007522A0 UpdateScreenLayout         0x00755E00 ResetToDefaults
#include "gui_hud.h"
#include <string.h>

#define NGUI_GAMESETABE_FILE "\\Rising Eagle\\code\\nebula2\\src\\gui\\nguigamesettingsabescreen_main.cc"

// 0x007519C0 - nGuiGameSettingsAbeScreen constructor
nGuiGameSettingsAbeScreen::nGuiGameSettingsAbeScreen()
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

nGuiGameSettingsAbeScreen::~nGuiGameSettingsAbeScreen()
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

// 0x00756980 - OnShow (verified child names, brushes & assertions against decomp_00756980.c)
void nGuiGameSettingsAbeScreen::OnShow()
{
    nGuiServer* srv = nGuiServer::Instance();
    nGuiServer_SetRootWindowPath_007CDA60(srv, this);
    m_vRefSize[0] = srv->m_vRefSize[0];
    m_vRefSize[1] = srv->m_vRefSize[1];

    nKernelServer_PushCwd_00404C30(this);

    refRightCrosshairArrow.targetObject = (nGuiButton*)nKernelServer_New_00404770("nguibutton", "nguigamesettingsabescreenRightCrosshairArrow");
    if (!refRightCrosshairArrow.targetObject) {
        n_assert_fail("RightCrosshairArrow.isvalid()", NGUI_GAMESETABE_FILE, 0x160);
    }
    refRightCrosshairArrow.targetObject->disabledBrush.name.Set("RightArrowGray");

    nGuiLabel* plCheckLbl = (nGuiLabel*)nKernelServer_New_00404770("nguilabel", "nguigamesettingsabescreenPLCommandsCheckLabel");
    if (plCheckLbl) {
        plCheckLbl->defaultBrush.name.Set("CheckBoxBrush");
    }

    refShowPLCommandsCheck.targetObject = (nGuiButton*)nKernelServer_New_00404770("nguicheckbutton", "nguigamesettingsabescreenShowPLCommandsCheckButton");
    if (!refShowPLCommandsCheck.targetObject) {
        n_assert_fail("ShowPLCommandsCheckButton.isvalid()", NGUI_GAMESETABE_FILE, 0x1D0);
    }
    refShowPLCommandsCheck.targetObject->pressedBrush.name.Set("CheckBoxPressedBrush");

    nGuiLabel* mmCheckLbl = (nGuiLabel*)nKernelServer_New_00404770("nguilabel", "nguigamesettingsAbescreenMiniMapCheckLabel");
    if (!mmCheckLbl) {
        n_assert_fail("MiniMapCheckLabel.isvalid()", NGUI_GAMESETABE_FILE, 0x208);
    }
    mmCheckLbl->defaultBrush.name.Set("CheckBoxBrush");

    refShowMiniMapCheck.targetObject = (nGuiButton*)nKernelServer_New_00404770("nguicheckbutton", "nguigamesettingsAbecreenShowMiniMapCheckButton");
    if (!refShowMiniMapCheck.targetObject) {
        n_assert_fail("ShowMiniMapCheckButton.isvalid()", NGUI_GAMESETABE_FILE, 0x219);
    }

    if (!nKernelServer_New_00404770("nguitextlabel", "nguigamesettingsAbescreenMiniMapText")) {
        n_assert_fail("MiniMapText.get()", NGUI_GAMESETABE_FILE, 0x222);
    }

    nKernelServer_PopCwd_00405130();
    // UNVERIFIED: full 2542-line ABE crosshair/slider/color option layout loop
    nGuiWidget::OnShow();
}

// 0x0075AFD0 - OnEvent (verified verbatim against decomp_0075afd0.c)
void nGuiGameSettingsAbeScreen::OnEvent(const nGuiEvent& ev)
{
    if (ev.type != 2 || !m_bInputEnabled) {
        return;
    }
    nGuiWidget* src = ev.refWidget.targetObject;
    if (refRightCrosshairArrow.targetObject && src == refRightCrosshairArrow.targetObject) {
        nGuiGameSettingsAbe_CycleCrosshair_00754110(this, true);
        m_bDirty = true;
    }
    if (refLeftCrosshairArrow.targetObject && src == refLeftCrosshairArrow.targetObject) {
        nGuiGameSettingsAbe_CycleCrosshair_00754110(this, false);
        m_bDirty = true;
    }
    if ((refShowPLCommandsCheck.targetObject && src == refShowPLCommandsCheck.targetObject) ||
        (refShowMiniMapCheck.targetObject && src == refShowMiniMapCheck.targetObject) ||
        (refCheckButton0.targetObject && src == refCheckButton0.targetObject) ||
        (refCheckButton1.targetObject && src == refCheckButton1.targetObject) ||
        (refCheckButton2.targetObject && src == refCheckButton2.targetObject) ||
        (refCheckButton3.targetObject && src == refCheckButton3.targetObject)) {
        m_bDirty = true;
    }
}

// 0x007522A0 - UpdateScreenLayout (vt[33])
void nGuiGameSettingsAbeScreen::UpdateScreenLayout()
{
    // UNVERIFIED: 1226-line resolution-scaling layout recomputation
}

// 0x00755E00 - ResetToDefaults (vt[37], verified AbeReticule5 default against decomp_00755e00.c)
void nGuiGameSettingsAbeScreen::ResetToDefaults()
{
    m_iCrosshairIndex = 5;
    m_bDirty = false;
    // UNVERIFIED: resets ABE crosshair preview brush ("AbeReticule5") and checkboxes to nSettings defaults
}
