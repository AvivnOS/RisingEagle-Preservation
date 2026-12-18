// nguigamesettingsdronescreen_main.cc - Reconstructed from RisingEagle.exe (\Rising Eagle\code\nebula2\src\gui\nguigamesettingsdronescreen_main.cc)
// Verified functions (vtable 0x009A4C20, sizeof 0x448):
//   0x0074CDD0 nGuiGameSettingsDroneScreen
//   0x0074E5B0 OnShow
//   0x00751240 OnEvent
#include "gui_screens.h"
#include <string.h>

#define NGUI_DRONESCREEN_FILE "\\Rising Eagle\\code\\nebula2\\src\\gui\\nguigamesettingsdronescreen_main.cc"

extern void nGuiDroneSettings_CycleCrosshair_0074D500(nGuiGameSettingsDroneScreen* scr, bool next); // 0x0074D500 [?]

// 0x0074CDD0 - nGuiGameSettingsDroneScreen constructor
nGuiGameSettingsDroneScreen::nGuiGameSettingsDroneScreen()
{
    memset(m_pad2C8, 0, sizeof(m_pad2C8));
    refRightCrosshairArrow.targetObject = 0;
    refLeftCrosshairArrow.targetObject = 0;
    refAutoReloadButton.targetObject = 0;
    memset(m_pad3C8, 0, sizeof(m_pad3C8));
    m_bDirty = false;
    m_bInputEnabled = true;
    memset(m_pad42A, 0, sizeof(m_pad42A));
}

nGuiGameSettingsDroneScreen::~nGuiGameSettingsDroneScreen()
{
    refAutoReloadButton.targetObject = 0;
    refLeftCrosshairArrow.targetObject = 0;
    refRightCrosshairArrow.targetObject = 0;
}

// 0x00751240 - OnEvent (verified verbatim against decomp_00751240.c)
void nGuiGameSettingsDroneScreen::OnEvent(const nGuiEvent& ev)
{
    if (ev.type != 2 || !m_bInputEnabled) {
        return;
    }
    nGuiWidget* src = ev.refWidget.targetObject;
    if (refRightCrosshairArrow.targetObject && src == refRightCrosshairArrow.targetObject) {
        nGuiDroneSettings_CycleCrosshair_0074D500(this, true);
        m_bDirty = true;
    }
    if (refLeftCrosshairArrow.targetObject && src == refLeftCrosshairArrow.targetObject) {
        nGuiDroneSettings_CycleCrosshair_0074D500(this, false);
        m_bDirty = true;
    }
    if (refAutoReloadButton.targetObject && src == refAutoReloadButton.targetObject) {
        m_bDirty = true;
    }
}

// 0x0074E5B0 - OnShow (verified child names, brushes & assertions against decomp_0074e5b0.c)
void nGuiGameSettingsDroneScreen::OnShow()
{
    nGuiServer* srv = nGuiServer::Instance();
    nGuiServer_SetRootWindowPath_007CDA60(srv, this);
    m_vRefSize[0] = srv->m_vRefSize[0];
    m_vRefSize[1] = srv->m_vRefSize[1];

    nKernelServer_PushCwd_00404C30(this);

    nGuiTextLabel* header = (nGuiTextLabel*)nKernelServer_New_00404770("nguitextlabel", "nguigamesettingsdronescreenSettingsHeader");
    if (header) {
        header->SetText("Heads Up Display");
    }

    refRightCrosshairArrow.targetObject = (nGuiButton*)nKernelServer_New_00404770("nguibutton", "nguigamesettingsdronescreenRightCrosshairArrow");
    if (!refRightCrosshairArrow.targetObject) {
        n_assert_fail("RightCrosshairArrow.isvalid()", NGUI_DRONESCREEN_FILE, 0xE2);
    }
    refRightCrosshairArrow.targetObject->defaultBrush.name.Set("RightArrow");

    refLeftCrosshairArrow.targetObject = (nGuiButton*)nKernelServer_New_00404770("nguibutton", "nguigamesettingsdronescreenLeftCrosshairArrow");

    nGuiLabel* autoReloadLbl = (nGuiLabel*)nKernelServer_New_00404770("nguilabel", "nguigamesettingsdronescreenAutoReloadCheckLabel");
    if (!autoReloadLbl) {
        n_assert_fail("AutoReloadCheckLabel.isvalid()", NGUI_DRONESCREEN_FILE, 0xF4);
    }
    autoReloadLbl->defaultBrush.name.Set("CheckBoxBrush");

    refAutoReloadButton.targetObject = (nGuiButton*)nKernelServer_New_00404770("nguicheckbutton", "nguigamesettingsdronescreenAutoReloadButton");

    nKernelServer_PopCwd_00405130();
    nGuiWidget::OnShow();
}
