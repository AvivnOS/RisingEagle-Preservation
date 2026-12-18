// nguivideoscreen_main.cc - Reconstructed from RisingEagle.exe (\Rising Eagle\code\nebula2\src\gui\nguivideoscreen_main.cc)
// Verified functions (vtable 0x00995708, sizeof 0x4D0):
//   0x00661B70 nGuiVideoScreen
//   0x006652E0 OnEvent
//   0x00667620 OnShow
#include "gui_screens.h"
#include <string.h>

#define NGUI_VIDEOSCREEN_FILE "\\Rising Eagle\\code\\nebula2\\src\\gui\\nguivideoscreen_main.cc"

extern void nGuiVideoScreen_ApplyPreset_006647A0(nGuiVideoScreen* scr);         // 0x006647A0 [?]
extern void nGuiComboBox_CloseList_0079D330(nGuiComboBox* cb, bool notify);     // 0x0079D330 [?]

// 0x00661B70 - nGuiVideoScreen constructor
nGuiVideoScreen::nGuiVideoScreen()
{
    memset(m_pad2C8, 0, sizeof(m_pad2C8));
    refQualityPresetCombo.targetObject = 0;
    refEffectsCombo.targetObject = 0;
    refTexturesCombo.targetObject = 0;
    refResolutionCombo.targetObject = 0;
    memset(m_pad428, 0, sizeof(m_pad428));
    refVSyncButton.targetObject = 0;
    memset(m_pad4B8, 0, sizeof(m_pad4B8));
    m_bSettingsChanged = false;
    memset(m_pad4C5, 0, sizeof(m_pad4C5));
}

nGuiVideoScreen::~nGuiVideoScreen()
{
    refVSyncButton.targetObject = 0;
    refResolutionCombo.targetObject = 0;
    refTexturesCombo.targetObject = 0;
    refEffectsCombo.targetObject = 0;
    refQualityPresetCombo.targetObject = 0;
}

// 0x006652E0 - OnEvent (verified combo dropdown close & "Custom" preset transition against decomp_006652e0.c)
void nGuiVideoScreen::OnEvent(const nGuiEvent& ev)
{
    nGuiWidget* src = ev.refWidget.targetObject;
    if (ev.type == 0x1D) { // ComboBox opened
        if (refQualityPresetCombo.targetObject && src == refQualityPresetCombo.targetObject) {
            if (refEffectsCombo.targetObject)    nGuiComboBox_CloseList_0079D330(refEffectsCombo.targetObject, false);
            if (refTexturesCombo.targetObject)   nGuiComboBox_CloseList_0079D330(refTexturesCombo.targetObject, false);
            if (refResolutionCombo.targetObject) nGuiComboBox_CloseList_0079D330(refResolutionCombo.targetObject, false);
        }
    } else if (ev.type == 0x17 || ev.type == 2) {
        if (refQualityPresetCombo.targetObject && src == refQualityPresetCombo.targetObject) {
            nGuiVideoScreen_ApplyPreset_006647A0(this);
            m_bSettingsChanged = true;
        } else if (src == refEffectsCombo.targetObject ||
                   src == refTexturesCombo.targetObject ||
                   src == refResolutionCombo.targetObject ||
                   src == refVSyncButton.targetObject) {
            m_bSettingsChanged = true;
        }
    }
}

// 0x00667620 - OnShow (verified widget names, brushes & assertions against decomp_00667620.c)
void nGuiVideoScreen::OnShow()
{
    nGuiServer* srv = nGuiServer::Instance();
    nGuiServer_SetRootWindowPath_007CDA60(srv, this);
    m_vRefSize[0] = srv->m_vRefSize[0];
    m_vRefSize[1] = srv->m_vRefSize[1];

    nKernelServer_PushCwd_00404C30(this);

    refQualityPresetCombo.targetObject = (nGuiComboBox*)nKernelServer_New_00404770("nguicombobox", "nguivideoscreenQualityCombo");

    refEffectsCombo.targetObject = (nGuiComboBox*)nKernelServer_New_00404770("nguicombobox", "nguivideoscreenEffectsCombo");
    if (!refEffectsCombo.targetObject) {
        n_assert_fail("EffectsCombo.isvalid()", NGUI_VIDEOSCREEN_FILE, 0xA8);
    }

    refTexturesCombo.targetObject = (nGuiComboBox*)nKernelServer_New_00404770("nguicombobox", "nguivideoscreenTexturesCombo");
    if (refTexturesCombo.targetObject) {
        refTexturesCombo.targetObject->defaultBrush.name.Set("White_Background");
    }

    refResolutionCombo.targetObject = (nGuiComboBox*)nKernelServer_New_00404770("nguicombobox", "nguivideoscreenResolutionCombo");
    if (!refResolutionCombo.targetObject) {
        n_assert_fail("ResolutionCombo.isvalid()", NGUI_VIDEOSCREEN_FILE, 0xDC);
    }

    nGuiTextLabel* vsyncText = (nGuiTextLabel*)nKernelServer_New_00404770("nguitextlabel", "nguivideoscreenVSyncText");
    if (!vsyncText) {
        n_assert_fail("VSyncText.isvalid()", NGUI_VIDEOSCREEN_FILE, 0xF0);
    }
    vsyncText->SetText("[VSync]");

    nGuiLabel* vsyncChkLbl = (nGuiLabel*)nKernelServer_New_00404770("nguilabel", "nguivideoscreenVSyncCheckLabel");
    if (!vsyncChkLbl) {
        n_assert_fail("VSyncCheckLabel.isvalid()", NGUI_VIDEOSCREEN_FILE, 0xFA);
    }
    vsyncChkLbl->defaultBrush.name.Set("CheckBoxBrush");

    refVSyncButton.targetObject = (nGuiButton*)nKernelServer_New_00404770("nguicheckbutton", "nguivideoscreenVSyncButton");
    if (!refVSyncButton.targetObject) {
        n_assert_fail("VSyncButton.isvalid()", NGUI_VIDEOSCREEN_FILE, 0x104);
    }

    nKernelServer_PopCwd_00405130();
    nGuiWidget::OnShow();
}
