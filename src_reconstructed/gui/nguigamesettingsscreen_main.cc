// nguigamesettingsscreen_main.cc - Reconstructed from RisingEagle.exe (\Rising Eagle\code\nebula2\src\gui\nguigamesettingsscreen_main.cc)
// Verified functions (vtable 0x009A47A0, sizeof 0x3C8):
//   0x00748810 nGuiGameSettingsScreen
//   0x00749880 OnButtonDown
//   0x00749900 OnButtonUp
//   0x00749980 OnEvent
//   0x0074B660 OnShow
#include "gui_screens.h"
#include <string.h>

#define NGUI_GAMESETTINGSSCREEN_FILE "\\Rising Eagle\\code\\nebula2\\src\\gui\\nguigamesettingsscreen_main.cc"

extern void nGuiGameSettings_ShowTabA_00754D40(nGuiWidget* sub, bool bShow);    // 0x00754D40 [?]
extern void nGuiGameSettings_ShowTabB_00742600(nGuiWidget* sub, bool bShow);    // 0x00742600 [?]

// 0x00748810 - nGuiGameSettingsScreen constructor
nGuiGameSettingsScreen::nGuiGameSettingsScreen()
{
    memset(m_pad2C8, 0, sizeof(m_pad2C8));
    refTrooperSettingsButton.targetObject = 0;
    refAbeSettingsButton.targetObject = 0;
    refSubScreenA.targetObject = 0;
    refSubScreenB.targetObject = 0;
    memset(m_pad3A8, 0, sizeof(m_pad3A8));
    m_iActiveTab = 0;
    m_iPad3C4 = 0;
}

nGuiGameSettingsScreen::~nGuiGameSettingsScreen()
{
    refSubScreenB.targetObject = 0;
    refSubScreenA.targetObject = 0;
    refAbeSettingsButton.targetObject = 0;
    refTrooperSettingsButton.targetObject = 0;
}

// 0x00749880 - OnButtonDown (verified verbatim against decomp_00749880.c)
bool nGuiGameSettingsScreen::OnButtonDown(const nGuiVec2& pos)
{
    if (!refSubScreenA.targetObject) {
        n_assert_fail("this->targetObject", "../../code/nebula2/inc\\kernel/nref.h", 0xCC);
    }
    refSubScreenA.targetObject->OnButtonDown(pos);
    if (!refSubScreenB.targetObject) {
        n_assert_fail("this->targetObject", "../../code/nebula2/inc\\kernel/nref.h", 0xCC);
    }
    refSubScreenB.targetObject->OnButtonDown(pos);
    return false;
}

// 0x00749900 - OnButtonUp (verified verbatim against decomp_00749900.c)
bool nGuiGameSettingsScreen::OnButtonUp(const nGuiVec2& pos)
{
    if (!refSubScreenA.targetObject) {
        n_assert_fail("this->targetObject", "../../code/nebula2/inc\\kernel/nref.h", 0xCC);
    }
    refSubScreenA.targetObject->OnButtonUp(pos);
    if (!refSubScreenB.targetObject) {
        n_assert_fail("this->targetObject", "../../code/nebula2/inc\\kernel/nref.h", 0xCC);
    }
    refSubScreenB.targetObject->OnButtonUp(pos);
    return false;
}

// 0x00749980 - OnEvent (verified tab switching against decomp_00749980.c)
void nGuiGameSettingsScreen::OnEvent(const nGuiEvent& ev)
{
    if (ev.type != 2) {
        return;
    }
    nGuiWidget* src = ev.refWidget.targetObject;
    if (refTrooperSettingsButton.targetObject && src == refTrooperSettingsButton.targetObject) {
        if (m_iActiveTab != 0) {
            m_iActiveTab = 0;
            if (refSubScreenA.targetObject) nGuiGameSettings_ShowTabA_00754D40(refSubScreenA.targetObject, true);
            if (refSubScreenB.targetObject) nGuiGameSettings_ShowTabB_00742600(refSubScreenB.targetObject, false);
        }
    } else if (refAbeSettingsButton.targetObject && src == refAbeSettingsButton.targetObject) {
        if (m_iActiveTab != 1) {
            m_iActiveTab = 1;
            if (refSubScreenA.targetObject) nGuiGameSettings_ShowTabA_00754D40(refSubScreenA.targetObject, false);
            if (refSubScreenB.targetObject) nGuiGameSettings_ShowTabB_00742600(refSubScreenB.targetObject, true);
        }
    }
}

// 0x0074B660 - OnShow (verified widget names & assertions against decomp_0074b660.c)
void nGuiGameSettingsScreen::OnShow()
{
    nGuiServer* srv = nGuiServer::Instance();
    nGuiServer_SetRootWindowPath_007CDA60(srv, this);
    m_vRefSize[0] = srv->m_vRefSize[0];
    m_vRefSize[1] = srv->m_vRefSize[1];

    nKernelServer_PushCwd_00404C30(this);

    refTrooperSettingsButton.targetObject = (nGuiButton*)nKernelServer_New_00404770("nguibutton", "nguigamesettingsscreenTrooperSettingsButton");
    if (!refTrooperSettingsButton.targetObject) {
        n_assert_fail("TrooperSettingsButton.isvalid()", NGUI_GAMESETTINGSSCREEN_FILE, 0x45);
    }

    refAbeSettingsButton.targetObject = (nGuiButton*)nKernelServer_New_00404770("nguibutton", "nguigamesettingsscreenAbeSettingsButton");
    if (!refAbeSettingsButton.targetObject) {
        n_assert_fail("AbeSettingsButton.isvalid()", NGUI_GAMESETTINGSSCREEN_FILE, 0x55);
    }

    nGuiLabel* tabLeft = (nGuiLabel*)nKernelServer_New_00404770("nguilabel", "nguigamesettingsscreenFrameTabLeft");
    if (!tabLeft) {
        n_assert_fail("FrameTabLeft.isvalid()", NGUI_GAMESETTINGSSCREEN_FILE, 0x6A);
    }
    tabLeft->defaultBrush.name.Set("LineControlsButton");

    nKernelServer_PopCwd_00405130();
    nGuiWidget::OnShow();
}
