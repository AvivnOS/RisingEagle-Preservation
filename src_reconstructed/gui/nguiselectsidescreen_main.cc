// nguiselectsidescreen_main.cc - Reconstructed from RisingEagle.exe (\Rising Eagle\code\nebula2\src\gui\nguiselectsidescreen_main.cc)
// Verified functions (vtable 0x0099A560, sizeof 0x398, inherits nGuiFormLayout 0x2C8):
//   0x006AF5D0 nGuiSelectSideScreen   0x006B0C20 OnShow   0x006AF9D0 OnFrame
//   0x006B03B0 OnEvent                0x006B0610 UpdateScreenLayout
#include "gui_hud.h"
#include <string.h>

#define NGUI_SELSIDE_FILE "\\Rising Eagle\\code\\nebula2\\src\\gui\\nguiselectsidescreen_main.cc"

extern bool nGuiServer_IsAutoBalanceEnabled_007C5660();                       // 0x007C5660 [?]
extern void nGuiTextView_AppendLine_006708F0(nGuiTextView* tv, const char* s);// 0x006708F0 [?]
extern void nGuiServer_UpdateTeamBalance_007C7050();                          // 0x007C7050 [?]
extern void nGuiServer_SendSidePacket_0042E4D0(void* src, int opcode);        // 0x0042E4D0 [?]

// 0x006AF5D0 - nGuiSelectSideScreen constructor
nGuiSelectSideScreen::nGuiSelectSideScreen()
{
    refFrame1.targetObject = 0;
    refPicture1.targetObject = 0;
    refSelectSideText.targetObject = 0;
    refScalesLabel.targetObject = 0;
    refSelectSideHeader.targetObject = 0;
    refSide1Button.targetObject = 0;
    refSide2Button.targetObject = 0;
    refSide1Text.targetObject = 0;
    refSide1Balance.targetObject = 0;
    refSide2Text.targetObject = 0;
    refSide2Balance.targetObject = 0;
    m_iSide1FactionId = 0;
    m_iSide2FactionId = 1;
    memset(m_pad380, 0, sizeof(m_pad380));
}

nGuiSelectSideScreen::~nGuiSelectSideScreen()
{
    refSide2Balance.targetObject = 0;
    refSide2Text.targetObject = 0;
    refSide1Balance.targetObject = 0;
    refSide1Text.targetObject = 0;
    refSide2Button.targetObject = 0;
    refSide1Button.targetObject = 0;
    refSelectSideHeader.targetObject = 0;
    refScalesLabel.targetObject = 0;
    refSelectSideText.targetObject = 0;
    refPicture1.targetObject = 0;
    refFrame1.targetObject = 0;
}

// 0x006B0C20 - OnShow (verified child names & assertions against decomp_006b0c20.c)
void nGuiSelectSideScreen::OnShow()
{
    nGuiServer* srv = nGuiServer::Instance();
    nGuiServer_SetRootWindowPath_007CDA60(srv, this);
    m_vRefSize[0] = srv->m_vRefSize[0];
    m_vRefSize[1] = srv->m_vRefSize[1];

    nKernelServer_PushCwd_00404C30(this);

    refFrame1.targetObject = (nGuiLabel*)nKernelServer_New_00404770("nguilabel", "nguiselectsidescreenFrame1");
    if (!refFrame1.targetObject) {
        n_assert_fail("Frame1.isvalid()", NGUI_SELSIDE_FILE, 0x28);
    }
    refFrame1.targetObject->defaultBrush.name.Set("FrameFill");

    refSide1Button.targetObject = (nGuiButton*)nKernelServer_New_00404770("nguibutton", "nguiselectsidescreenside1Button");
    if (!refSide1Button.targetObject) {
        n_assert_fail("side1Button.isvalid()", NGUI_SELSIDE_FILE, 0x32);
    }
    refSide2Button.targetObject = (nGuiButton*)nKernelServer_New_00404770("nguibutton", "nguiselectsidescreenside2Button");
    if (!refSide2Button.targetObject) {
        n_assert_fail("side2Button.isvalid()", NGUI_SELSIDE_FILE, 0x3B);
    }

    refSide1Text.targetObject = (nGuiTextLabel*)nKernelServer_New_00404770("nguitextlabel", "nguiselectsidescreenside1Text");
    if (!refSide1Text.targetObject) {
        n_assert_fail("side1Text.isvalid()", NGUI_SELSIDE_FILE, 0x44);
    }
    refSide1Balance.targetObject = (nGuiTextLabel*)nKernelServer_New_00404770("nguitextlabel", "nguiselectsidescreenside1Balance");
    if (!refSide1Balance.targetObject) {
        n_assert_fail("side1Balance.isvalid()", NGUI_SELSIDE_FILE, 0x51);
    }
    refSide2Text.targetObject = (nGuiTextLabel*)nKernelServer_New_00404770("nguitextlabel", "nguiselectsidescreenside2Text");
    if (!refSide2Text.targetObject) {
        n_assert_fail("side2Text.isvalid()", NGUI_SELSIDE_FILE, 0x5E);
    }
    refSide2Balance.targetObject = (nGuiTextLabel*)nKernelServer_New_00404770("nguitextlabel", "nguiselectsidescreenside2Balance");
    if (!refSide2Balance.targetObject) {
        n_assert_fail("side2Balance.isvalid()", NGUI_SELSIDE_FILE, 0x6B);
    }
    refSelectSideHeader.targetObject = (nGuiTextLabel*)nKernelServer_New_00404770("nguitextlabel", "nguiselectsidescreenSelectSideHeader");
    if (!refSelectSideHeader.targetObject) {
        n_assert_fail("SelectSideHeader.isvalid()", NGUI_SELSIDE_FILE, 0x78);
    }
    refPicture1.targetObject = (nGuiLabel*)nKernelServer_New_00404770("nguilabel", "nguiselectsidescreenpicture1");
    if (!refPicture1.targetObject) {
        n_assert_fail("picture1.isvalid()", NGUI_SELSIDE_FILE, 0x86);
    }
    refScalesLabel.targetObject = (nGuiLabel*)nKernelServer_New_00404770("nguilabel", "nguiselectsidescreenScalesLabel");
    if (!refScalesLabel.targetObject) {
        n_assert_fail("ScalesLabel.isvalid()", NGUI_SELSIDE_FILE, 0x95);
    }
    refSelectSideText.targetObject = (nGuiTextView*)nKernelServer_New_00404770("nguitextview", "nguiselectsidescreenSelectSideText");
    if (!refSelectSideText.targetObject) {
        n_assert_fail("SelectSideText.isvalid()", NGUI_SELSIDE_FILE, 0xA1);
    }

    nKernelServer_PopCwd_00405130();
    // UNVERIFIED: full 635-line side emblem & layout rect attachment
    nGuiWidget::OnShow();
}

// 0x006AF9D0 - OnFrame (verified auto-balance message against decomp_006af9d0.c)
void nGuiSelectSideScreen::OnFrame()
{
    if (!isShown) {
        return;
    }
    if (nGuiServer_IsAutoBalanceEnabled_007C5660()) {
        if (refSelectSideText.targetObject && !refSelectSideText.targetObject->isShown) {
            nGuiTextView_AppendLine_006708F0(refSelectSideText.targetObject, "Server Auto balance enabled");
            refSelectSideText.targetObject->Show();
        }
    } else {
        if (refSelectSideText.targetObject && refSelectSideText.targetObject->isShown) {
            refSelectSideText.targetObject->Hide();
        }
    }
    nGuiServer_UpdateTeamBalance_007C7050();
}

// 0x006B03B0 - OnEvent (verified verbatim against decomp_006b03b0.c)
void nGuiSelectSideScreen::OnEvent(const nGuiEvent& ev)
{
    if (ev.type != 2) {
        return;
    }
    nGuiWidget* src = ev.refWidget.targetObject;
    if (refSide1Button.targetObject && src == refSide1Button.targetObject) {
        nGuiHud_SetSelectedFaction_0080A6D0(m_iSide1FactionId);
        nGuiServer_NotifySideSelected_007C4D10(0);
        nGuiServer_SendSidePacket_0042E4D0(this, 0x34);
    } else if (refSide2Button.targetObject && src == refSide2Button.targetObject) {
        nGuiHud_SetSelectedFaction_0080A6D0(m_iSide2FactionId);
        nGuiServer_NotifySideSelected_007C4D10(0);
        nGuiServer_SendSidePacket_0042E4D0(this, 0x34);
    }
}

// 0x006B0610 - UpdateScreenLayout (vt[33])
void nGuiSelectSideScreen::UpdateScreenLayout()
{
    // UNVERIFIED: 181-line resolution-scaling layout recomputation
}
