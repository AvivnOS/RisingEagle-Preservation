// nguipersonalinfoscreen_main.cc - Reconstructed from RisingEagle.exe (\Rising Eagle\code\nebula2\src\gui\nguipersonalinfoscreen_main.cc)
// Verified functions (vtable 0x0099E418, sizeof 0x520):
//   0x006E7890 nGuiPersonalInfoScreen
//   0x006E9300 OnKeyUp
//   0x006E9720 OnEvent
//   0x006EA6F0 OnFrame
//   0x006EB880 OnShow
#include "gui_screens.h"
#include <string.h>

#define NGUI_PERSONALINFO_FILE "\\Rising Eagle\\code\\nebula2\\src\\gui\\nguipersonalinfoscreen_main.cc"

extern void nGuiPersonalInfo_SaveField_0042F5F0(const char* fieldName, const char* value); // 0x0042F5F0 [?]

// 0x006E7890 - nGuiPersonalInfoScreen constructor
nGuiPersonalInfoScreen::nGuiPersonalInfoScreen()
{
    memset(m_pad2C8, 0, sizeof(m_pad2C8));
    refUpdateButton.targetObject = 0;
    memset(m_pad388, 0, sizeof(m_pad388));
    refAllowProfileButton.targetObject = 0;
    refClanTagEntry.targetObject = 0;
    refAllowEmailButton.targetObject = 0;
    memset(m_pad488, 0, sizeof(m_pad488));
}

nGuiPersonalInfoScreen::~nGuiPersonalInfoScreen()
{
    refAllowEmailButton.targetObject = 0;
    refClanTagEntry.targetObject = 0;
    refAllowProfileButton.targetObject = 0;
    refUpdateButton.targetObject = 0;
}

// 0x006E9300 - OnKeyUp (verified clan tag entry forward @ +0x474 against decomp_006e9300.c)
void nGuiPersonalInfoScreen::OnKeyUp(int key)
{
    if (!isShown) return;
    if (refClanTagEntry.targetObject) {
        refClanTagEntry.targetObject->OnKeyUp(key);
    }
}

// 0x006EA6F0 - OnFrame
void nGuiPersonalInfoScreen::OnFrame()
{
    if (!isShown) return;
    // UNVERIFIED: hover tooltip & async Sake save status polling omitted
    nGuiWidget::OnFrame();
}

// 0x006E9720 - OnEvent (verified PlayerClanNameTag / ViewMyProfile / ViewMyEmail update against decomp_006e9720.c)
void nGuiPersonalInfoScreen::OnEvent(const nGuiEvent& ev)
{
    if (ev.type != 2) return;
    nGuiWidget* src = ev.refWidget.targetObject;
    if (refUpdateButton.targetObject && src == refUpdateButton.targetObject) {
        const char* clan = refClanTagEntry.targetObject ? refClanTagEntry.targetObject->GetText() : "";
        nGuiPersonalInfo_SaveField_0042F5F0("PlayerClanNameTag", clan);
        nGuiPersonalInfo_SaveField_0042F5F0("ViewMyProfile",
            (refAllowProfileButton.targetObject && refAllowProfileButton.targetObject->pressed) ? "1" : "0");
        nGuiPersonalInfo_SaveField_0042F5F0("ViewMyEmail",
            (refAllowEmailButton.targetObject && refAllowEmailButton.targetObject->pressed) ? "1" : "0");
        nGuiServer_ShowPopupMsg_00707680_Helper("You need to log in again for this to take effect.");
    }
}

// 0x006EB880 - OnShow (verified child widgets, brushes & assertions against decomp_006eb880.c)
void nGuiPersonalInfoScreen::OnShow()
{
    nGuiServer* srv = nGuiServer::Instance();
    nGuiServer_SetRootWindowPath_007CDA60(srv, this);
    m_vRefSize[0] = srv->m_vRefSize[0];
    m_vRefSize[1] = srv->m_vRefSize[1];

    nKernelServer_PushCwd_00404C30(this);

    refUpdateButton.targetObject = (nGuiButton*)nKernelServer_New_00404770("nguibutton", "PersonalInfoUpdateButton");
    if (!refUpdateButton.targetObject) {
        n_assert_fail("UpdateButton.isvalid()", NGUI_PERSONALINFO_FILE, 0x52);
    }
    refUpdateButton.targetObject->defaultBrush.name.Set("ButtonBackground1");

    nGuiLabel* allowLbl = (nGuiLabel*)nKernelServer_New_00404770("nguilabel", "PersonalInfoAllowProfileCheckLabel");
    if (!allowLbl) {
        n_assert_fail("AllowProfileCheckLabel.isvalid()", NGUI_PERSONALINFO_FILE, 0x64);
    }
    allowLbl->defaultBrush.name.Set("CheckBoxBrush");

    refAllowProfileButton.targetObject = (nGuiButton*)nKernelServer_New_00404770("nguicheckbutton", "PersonalInfoAllowProfileCheckButton");
    if (!refAllowProfileButton.targetObject) {
        n_assert_fail("AllowProfileButton.isvalid()", NGUI_PERSONALINFO_FILE, 0x72);
    }
    refAllowProfileButton.targetObject->pressedBrush.name.Set("CheckBoxPressedBrush");

    refClanTagEntry.targetObject = (nGuiTextEntry*)nKernelServer_New_00404770("nguitextentry", "PersonalInfoClanTagEntry");
    refAllowEmailButton.targetObject = (nGuiButton*)nKernelServer_New_00404770("nguicheckbutton", "PersonalInfoAllowEmailCheckButton");
    // UNVERIFIED: remaining profile info text labels & layout coordinates omitted

    nKernelServer_PopCwd_00405130();
    nGuiWidget::OnShow();
}
