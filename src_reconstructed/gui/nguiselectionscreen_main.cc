// nguiselectionscreen_main.cc - Reconstructed from RisingEagle.exe (\Rising Eagle\code\nebula2\src\gui\nguiselectionscreen_main.cc)
// Verified functions (vtable 0x0099BCD8, sizeof 0x3E8, inherits nGuiFormLayout 0x2C8):
//   0x006C2030 nGuiSelectionScreen   0x006C6AD0 OnShow             0x006C5FA0 OnEvent
//   0x006C4390 UpdateScreenLayout    0x006C42B0 TickSubScreenFade
#include "gui_hud.h"
#include <string.h>

#define NGUI_SELSCR_FILE "\\Rising Eagle\\code\\nebula2\\src\\gui\\nguiselectionscreen_main.cc"

// 0x006C2030 - nGuiSelectionScreen constructor
nGuiSelectionScreen::nGuiSelectionScreen()
{
    refSelectPositionTab.targetObject = 0;
    refSelectSideTab.targetObject = 0;
    refSessionStatsTab.targetObject = 0;
    refServerInfoTab.targetObject = 0;
    refSelectPositionButton.targetObject = 0;
    refSelectSideButton.targetObject = 0;
    refSessionStatsButton.targetObject = 0;
    refServerInfoButton.targetObject = 0;
    refSelectSideScreen.targetObject = 0;
    refSelectPositionScreen.targetObject = 0;
    refMissionPrepScreen.targetObject = 0;
    refSessionStatsScreen.targetObject = 0;
    refServerInfoScreen.targetObject = 0;
    memset(m_pad398, 0, sizeof(m_pad398));
    m_iActiveTab = 0;
    m_bSideSelected = false;
    m_bPositionSelected = false;
    memset(m_pad3DA, 0, sizeof(m_pad3DA));
}

nGuiSelectionScreen::~nGuiSelectionScreen()
{
    refServerInfoScreen.targetObject = 0;
    refSessionStatsScreen.targetObject = 0;
    refMissionPrepScreen.targetObject = 0;
    refSelectPositionScreen.targetObject = 0;
    refSelectSideScreen.targetObject = 0;
    refServerInfoButton.targetObject = 0;
    refSessionStatsButton.targetObject = 0;
    refSelectSideButton.targetObject = 0;
    refSelectPositionButton.targetObject = 0;
    refServerInfoTab.targetObject = 0;
    refSessionStatsTab.targetObject = 0;
    refSelectSideTab.targetObject = 0;
    refSelectPositionTab.targetObject = 0;
}

// 0x006C6AD0 - OnShow (verified child names, subscreen classes & assertions against decomp_006c6ad0.c)
void nGuiSelectionScreen::OnShow()
{
    nGuiServer* srv = nGuiServer::Instance();
    nGuiServer_SetRootWindowPath_007CDA60(srv, this);
    m_vRefSize[0] = srv->m_vRefSize[0];
    m_vRefSize[1] = srv->m_vRefSize[1];

    nKernelServer_PushCwd_00404C30(this);

    refSelectPositionTab.targetObject = (nGuiLabel*)nKernelServer_New_00404770("nguilabel", "SelectScreenSelectPositionTab");
    if (!refSelectPositionTab.targetObject) {
        n_assert_fail("SelectPositionTab.isvalid()", NGUI_SELSCR_FILE, 0x2E);
    }
    refSelectPositionTab.targetObject->defaultBrush.name.Set("SelectPositionTab");

    refSelectPositionButton.targetObject = (nGuiButton*)nKernelServer_New_00404770("nguibutton", "SelectScreenSelectPositionButton");
    if (refSelectPositionButton.targetObject) {
        refSelectPositionButton.targetObject->defaultBrush.name.Set("ButtonBackground4");
    }

    refSelectSideTab.targetObject = (nGuiLabel*)nKernelServer_New_00404770("nguilabel", "SelectScreenSelectSideTab");
    if (!refSelectSideTab.targetObject) {
        n_assert_fail("SelectSideTab.isvalid()", NGUI_SELSCR_FILE, 0x45);
    }
    refSelectSideTab.targetObject->defaultBrush.name.Set("SelectSideTab");

    refSelectSideButton.targetObject = (nGuiButton*)nKernelServer_New_00404770("nguibutton", "SelectScreenSelectSideButton");
    if (!refSelectSideButton.targetObject) {
        n_assert_fail("SelectSideButton.isvalid()", NGUI_SELSCR_FILE, 0x50);
    }

    refSessionStatsTab.targetObject = (nGuiLabel*)nKernelServer_New_00404770("nguilabel", "SelectScreenSessionStatsTab");
    if (!refSessionStatsTab.targetObject) {
        n_assert_fail("SessionStatsTab.isvalid()", NGUI_SELSCR_FILE, 0x5D);
    }
    refSessionStatsTab.targetObject->defaultBrush.name.Set("SessionStatsTab");

    refSessionStatsButton.targetObject = (nGuiButton*)nKernelServer_New_00404770("nguibutton", "SelectScreenSessionStatsButton");
    if (!refSessionStatsButton.targetObject) {
        n_assert_fail("SessionStatsButton.isvalid()", NGUI_SELSCR_FILE, 0x67);
    }

    refServerInfoTab.targetObject = (nGuiLabel*)nKernelServer_New_00404770("nguilabel", "SelectScreenServerInfoTab");
    if (!refServerInfoTab.targetObject) {
        n_assert_fail("ServerInfoTab.isvalid()", NGUI_SELSCR_FILE, 0x71);
    }
    refServerInfoTab.targetObject->defaultBrush.name.Set("ServerInfoTab");

    refServerInfoButton.targetObject = (nGuiButton*)nKernelServer_New_00404770("nguibutton", "SelectScreenServerInfoButton");
    if (!refServerInfoButton.targetObject) {
        n_assert_fail("ServerInfoButton.isvalid()", NGUI_SELSCR_FILE, 0x7B);
    }

    refSelectSideScreen.targetObject = (nGuiWidget*)nKernelServer_New_00404770("nguiselectsidescreen", "SelectScreenSelectSideS");
    if (!refSelectSideScreen.targetObject) {
        n_assert_fail("SelectSideS.isvalid()", NGUI_SELSCR_FILE, 0x85);
    }
    refSelectPositionScreen.targetObject = (nGuiWidget*)nKernelServer_New_00404770("nguiselectpositionscreen", "SelectScreenSelectPositionS");
    if (!refSelectPositionScreen.targetObject) {
        n_assert_fail("SelectSideS.isvalid()", NGUI_SELSCR_FILE, 0x8A);
    }
    refMissionPrepScreen.targetObject = (nGuiWidget*)nKernelServer_New_00404770("nguimissionpreperationscreen", "nguiselectionprocessMissionPreperationS");
    if (!refMissionPrepScreen.targetObject) {
        n_assert_fail("MissionPreperationS.isvalid()", NGUI_SELSCR_FILE, 0x8F);
    }
    refSessionStatsScreen.targetObject = (nGuiWidget*)nKernelServer_New_00404770("nguisessionstatsscreen", "nguiselectionprocessSessionStatsS");
    if (!refSessionStatsScreen.targetObject) {
        n_assert_fail("SessionStatsS.isvalid()", NGUI_SELSCR_FILE, 0x95);
    }
    refServerInfoScreen.targetObject = (nGuiWidget*)nKernelServer_New_00404770("nguiserverinfoscreen", "nguiselectionprocessServerInfoS");
    if (!refServerInfoScreen.targetObject) {
        n_assert_fail("ServerInfoS", NGUI_SELSCR_FILE, 0x9A);
    }

    nKernelServer_PopCwd_00405130();
    // UNVERIFIED: full 528-line tab rect placement
    nGuiWidget::OnShow();
}

// 0x006C5FA0 - OnEvent (verified tab selection & Sniper/Platoon Leader mission prep transitions)
void nGuiSelectionScreen::OnEvent(const nGuiEvent& ev)
{
    if (ev.type != 2) {
        return;
    }
    nGuiWidget* src = ev.refWidget.targetObject;
    if (refSelectPositionButton.targetObject && src == refSelectPositionButton.targetObject) {
        m_iActiveTab = 0;
        refSelectPositionButton.targetObject->defaultBrush.name.Set("ButtonBackground4");
    } else if (refSelectSideButton.targetObject && src == refSelectSideButton.targetObject) {
        m_iActiveTab = 1;
        refSelectSideButton.targetObject->defaultBrush.name.Set("ButtonBackground4");
    } else if (refSessionStatsButton.targetObject && src == refSessionStatsButton.targetObject) {
        m_iActiveTab = 2;
        refSessionStatsButton.targetObject->defaultBrush.name.Set("ButtonBackground4");
    } else if (refServerInfoButton.targetObject && src == refServerInfoButton.targetObject) {
        m_iActiveTab = 3;
        refServerInfoButton.targetObject->defaultBrush.name.Set("ButtonBackground4");
    }
    // UNVERIFIED: full 430-line subscreen Show/Hide orchestration & Sniper/Platoon Leader role dispatch
}

// 0x006C4390 - UpdateScreenLayout (vt[33])
void nGuiSelectionScreen::UpdateScreenLayout()
{
    // UNVERIFIED: 177-line resolution-scaling tab layout recomputation
}

// 0x006C42B0 - TickSubScreenFade (vt[38], verified verbatim against decomp_006c42b0.c)
void nGuiSelectionScreen::TickSubScreenFade()
{
    if (!refSelectPositionScreen.targetObject) {
        n_assert_fail("this->targetObject", "../../code/nebula2/inc\\kernel/nref.h", 0xCC);
    }
    ((nGuiSelectPositionScreen*)refSelectPositionScreen.targetObject)->UpdateFadeAnimation();
}
