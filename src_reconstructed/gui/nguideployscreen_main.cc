// nguideployscreen_main.cc - Reconstructed from RisingEagle.exe (\Rising Eagle\code\nebula2\src\gui\nguideployscreen_main.cc)
// Verified functions (vtable 0x009A57E0, sizeof 0x3F0, inherits nGuiFormLayout 0x2C8):
//   0x0075E670 nGuiDeployScreen   0x0075FCC0 OnKeyUp          0x007624F0 OnShow
//   0x00761A70 OnFrame            0x00761FD0 OnEvent          0x00760690 UpdateScreenLayout
//   0x0075EAC0 RefreshSubScreens
#include "gui_hud.h"
#include <string.h>

#define NGUI_DEPLOY_FILE "\\Rising Eagle\\code\\nebula2\\src\\gui\\nguideployscreen_main.cc"

extern bool nGuiSelectionScreen_IsActive_006C2E40(nGuiWidget* selScr);             // 0x006C2E40 [?]
extern void nGuiDeploy_OnSelectionFinished_00761400(nGuiDeployScreen* scr);        // 0x00761400 [?]
extern void nGuiDeploy_FinishPopulate_00760DB0(nGuiDeployScreen* scr);             // 0x00760DB0 [?]
extern void nGuiInternetGame_RefreshList_00727C00(nGuiWidget* inetScr);            // 0x00727C00 [?]
extern void nGuiInternetGame_ClearList_0072BCC0(nGuiWidget* inetScr);              // 0x0072BCC0 [?]
extern void nGuiDeploy_ShowSubTab_0075DFE0(nGuiDeployScreen* scr, int tabIdx);     // 0x0075DFE0 [?]

// 0x0075E670 - nGuiDeployScreen constructor
nGuiDeployScreen::nGuiDeployScreen()
{
    refLocalGameLabel.targetObject = 0;
    refInternetGameLabel.targetObject = 0;
    refServerInfoLabel.targetObject = 0;
    refLeaderBoardsLabel.targetObject = 0;
    refLocalGameButton.targetObject = 0;
    refInternetGameButton.targetObject = 0;
    refServerInfoButton.targetObject = 0;
    refLeaderBoardsButton.targetObject = 0;
    refInternetGameScreen.targetObject = 0;
    refServerInfoScreen.targetObject = 0;
    refLeaderBoardsScreen.targetObject = 0;
    refSelectPositionScreen.targetObject = 0;
    refMsgBoxScreen.targetObject = 0;
    refLoadWindowScreen.targetObject = 0;
    m_iActiveTab = 0;
    m_iPrevTab = -1;
    m_bInputEnabled = true;
    m_bPopulated = false;
    m_bFlag3B2 = false;
    m_pad3B3 = 0;
    m_iPendingAction = 0;
    m_iPopulateDelayFrames = -1;
    m_iPad3BC = 0;
    m_iUnlockCountdown = -1;
    memset(m_pad3C4, 0, sizeof(m_pad3C4));
    m_bInSelectionFlow = false;
    memset(m_pad3D2, 0, sizeof(m_pad3D2));
}

nGuiDeployScreen::~nGuiDeployScreen()
{
    refLoadWindowScreen.targetObject = 0;
    refMsgBoxScreen.targetObject = 0;
    refSelectPositionScreen.targetObject = 0;
    refLeaderBoardsScreen.targetObject = 0;
    refServerInfoScreen.targetObject = 0;
    refInternetGameScreen.targetObject = 0;
    refLeaderBoardsButton.targetObject = 0;
    refServerInfoButton.targetObject = 0;
    refInternetGameButton.targetObject = 0;
    refLocalGameButton.targetObject = 0;
    refLeaderBoardsLabel.targetObject = 0;
    refServerInfoLabel.targetObject = 0;
    refInternetGameLabel.targetObject = 0;
    refLocalGameLabel.targetObject = 0;
}

// 0x0075FCC0 - OnKeyUp (verified verbatim against decomp_0075fcc0.c)
void nGuiDeployScreen::OnKeyUp(int key)
{
    if (refInternetGameScreen.targetObject) {
        refInternetGameScreen.targetObject->OnKeyUp(key);
    }
    if (refSelectPositionScreen.targetObject) {
        refSelectPositionScreen.targetObject->OnKeyUp(key);
    }
}

// 0x007624F0 - OnShow (verified child names, subscreen classes & assertions against decomp_007624f0.c)
void nGuiDeployScreen::OnShow()
{
    nGuiServer* srv = nGuiServer::Instance();
    nGuiServer_SetRootWindowPath_007CDA60(srv, this);
    m_vRefSize[0] = srv->m_vRefSize[0];
    m_vRefSize[1] = srv->m_vRefSize[1];

    nKernelServer_PushCwd_00404C30(this);

    refLocalGameLabel.targetObject = (nGuiLabel*)nKernelServer_New_00404770("nguilabel", "DeployLocalGameLabel");
    if (!refLocalGameLabel.targetObject) {
        n_assert_fail("LocalGameLabel.isvalid()", NGUI_DEPLOY_FILE, 0x35);
    }
    refLocalGameLabel.targetObject->defaultBrush.name.Set("LocalGameTab");

    refLocalGameButton.targetObject = (nGuiButton*)nKernelServer_New_00404770("nguibutton", "DeployLocalGameButton");
    if (refLocalGameButton.targetObject) {
        refLocalGameButton.targetObject->defaultBrush.name.Set("ButtonBackground4");
    }

    refInternetGameLabel.targetObject  = (nGuiLabel*)nKernelServer_New_00404770("nguilabel", "DeployInternetGameLabel");
    refInternetGameButton.targetObject = (nGuiButton*)nKernelServer_New_00404770("nguibutton", "DeployInternetGameButton");
    if (!refInternetGameButton.targetObject) {
        n_assert_fail("InternetGameButton.isvalid()", NGUI_DEPLOY_FILE, 0x52);
    }

    refServerInfoLabel.targetObject  = (nGuiLabel*)nKernelServer_New_00404770("nguilabel", "DeployServerInfoLabel");
    refServerInfoButton.targetObject = (nGuiButton*)nKernelServer_New_00404770("nguibutton", "DeployServerInfoButton");

    refLeaderBoardsLabel.targetObject = (nGuiLabel*)nKernelServer_New_00404770("nguilabel", "DeployLeaderBoardsLabel");
    if (!refLeaderBoardsLabel.targetObject) {
        n_assert_fail("LeaderBoardsLabel.isvalid()", NGUI_DEPLOY_FILE, 0x78);
    }
    refLeaderBoardsLabel.targetObject->defaultBrush.name.Set("LeaderBoardsTab");

    refLeaderBoardsButton.targetObject = (nGuiButton*)nKernelServer_New_00404770("nguibutton", "DeployLeaderBoardsButton");
    if (!refLeaderBoardsButton.targetObject) {
        n_assert_fail("LeaderBoardsButton.isvalid()", NGUI_DEPLOY_FILE, 0x82);
    }

    refInternetGameScreen.targetObject = (nGuiWidget*)nKernelServer_New_00404770("nguiinternetgamescreen", "DeployGuiInternetGameScreen");
    if (!refInternetGameScreen.targetObject) {
        n_assert_fail("InternetGameS", NGUI_DEPLOY_FILE, 0x8C);
    }
    refServerInfoScreen.targetObject = (nGuiWidget*)nKernelServer_New_00404770("nguiserverinfoscreen", "DeployGuiServerInfoScreen");
    if (!refServerInfoScreen.targetObject) {
        n_assert_fail("ServerInfoS", NGUI_DEPLOY_FILE, 0x92);
    }
    refLeaderBoardsScreen.targetObject = (nGuiWidget*)nKernelServer_New_00404770("nguileaderboardsscreen", "DeployGuiLeaderBoardScreen");
    if (!refLeaderBoardsScreen.targetObject) {
        n_assert_fail("LeaderBoardS", NGUI_DEPLOY_FILE, 0x97);
    }
    refSelectPositionScreen.targetObject = (nGuiWidget*)nKernelServer_New_00404770("nguiselectionscreen", "DeployGuiSelectPositionScreen");
    if (!refSelectPositionScreen.targetObject) {
        n_assert_fail("SelectPositionS.isvalid()", NGUI_DEPLOY_FILE, 0x9C);
    }
    refMsgBoxScreen.targetObject = (nGuiWidget*)nKernelServer_New_00404770("nguidisconnectserverscreen", "DeployMsgBoxS");
    if (!refMsgBoxScreen.targetObject) {
        n_assert_fail("MsgBoxS.isvalid()", NGUI_DEPLOY_FILE, 0xA1);
    }
    refLoadWindowScreen.targetObject = (nGuiWidget*)nKernelServer_New_00404770("nguiloadwindow", "DeployConnectionLoadWindowS");
    if (!refLoadWindowScreen.targetObject) {
        n_assert_fail("LoadWindowS.isvalid()", NGUI_DEPLOY_FILE, 0xAB);
    }

    nKernelServer_PopCwd_00405130();
    // UNVERIFIED: full 631-line tab layout attachment rules
    nGuiWidget::OnShow();
}

// 0x00761A70 - OnFrame (verified selection-flow polling & populate delay against decomp_00761a70.c)
void nGuiDeployScreen::OnFrame()
{
    if (m_bInSelectionFlow && refSelectPositionScreen.targetObject) {
        if (!nGuiSelectionScreen_IsActive_006C2E40(refSelectPositionScreen.targetObject)) {
            m_bInSelectionFlow = false;
            nGuiDeploy_OnSelectionFinished_00761400(this);
        }
    }
    if (m_iPopulateDelayFrames == 1) {
        m_iPopulateDelayFrames = 0;
    } else if (m_iPopulateDelayFrames == 0) {
        m_iPopulateDelayFrames = -1;
        nGuiDeploy_FinishPopulate_00760DB0(this);
        if (refLocalGameButton.targetObject) {
            refLocalGameButton.targetObject->defaultBrush.name.Set("ButtonBackground4");
        }
        if (refInternetGameScreen.targetObject) {
            nGuiInternetGame_RefreshList_00727C00(refInternetGameScreen.targetObject);
        }
    }
}

// 0x00761FD0 - OnEvent (verified "[PopulatingMsg]" & tab switch against decomp_00761fd0.c)
void nGuiDeployScreen::OnEvent(const nGuiEvent& ev)
{
    if (!m_bInputEnabled || ev.type != 2) {
        return;
    }
    nGuiWidget* src = ev.refWidget.targetObject;
    if (refLocalGameButton.targetObject && src == refLocalGameButton.targetObject && m_iActiveTab != 0) {
        if (!m_bPopulated) {
            nGuiServer_ShowPopupMsg_00707680_Helper("[PopulatingMsg]");
            nGuiDeploy_ShowSubTab_0075DFE0(this, 0);
            if (refInternetGameScreen.targetObject) {
                nGuiInternetGame_ClearList_0072BCC0(refInternetGameScreen.targetObject);
            }
            m_iPopulateDelayFrames = 1;
            nGuiServer_SetWaitingCursor_007CCC20(true);
        }
        m_iActiveTab = 0;
    } else if (refInternetGameButton.targetObject && src == refInternetGameButton.targetObject) {
        nGuiDeploy_ShowSubTab_0075DFE0(this, 1);
        m_iActiveTab = 1;
    } else if (refServerInfoButton.targetObject && src == refServerInfoButton.targetObject) {
        nGuiDeploy_ShowSubTab_0075DFE0(this, 2);
        m_iActiveTab = 2;
    } else if (refLeaderBoardsButton.targetObject && src == refLeaderBoardsButton.targetObject) {
        nGuiDeploy_ShowSubTab_0075DFE0(this, 3);
        m_iActiveTab = 3;
    }
}

// 0x00760690 - UpdateScreenLayout (vt[33])
void nGuiDeployScreen::UpdateScreenLayout()
{
    // UNVERIFIED: 182-line resolution-scaling layout recomputation
}

// 0x0075EAC0 - RefreshSubScreens (vt[38], verified unlock countdown against decomp_0075eac0.c)
void nGuiDeployScreen::RefreshSubScreens()
{
    if (m_iUnlockCountdown > 0) {
        m_iUnlockCountdown--;
        if (m_iUnlockCountdown == 0) {
            m_iUnlockCountdown = -1;
            m_bInputEnabled = true;
        }
    }
}
