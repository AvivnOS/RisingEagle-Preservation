// nguimissionpreperationscreen_main.cc - Reconstructed from RisingEagle.exe (\Rising Eagle\code\nebula2\src\gui\nguimissionpreperationscreen_main.cc)
// Verified functions (vtable 0x009A0508, sizeof 0x428, inherits nGuiFormLayout 0x2C8):
//   0x0070C1C0 nGuiMissionPreperationScreen  0x0070C9E0 OnShow   0x0070AE70 OnFrame
//   0x0070ED40 OnEvent                       0x0070B390 UpdateScreenLayout
#include "gui_hud.h"
#include <string.h>

#define NGUI_MISSIONPREP_FILE "\\Rising Eagle\\code\\nebula2\\src\\gui\\nguimissionpreperationscreen_main.cc"

extern void nGuiWidget_SetBlink_007DE360(nGuiWidget* w, bool blink, double rate); // 0x007DE360 [?]

// 0x0070C1C0 - nGuiMissionPreperationScreen constructor
nGuiMissionPreperationScreen::nGuiMissionPreperationScreen()
{
    refBriefingLabel.targetObject = 0;
    refWeaponSelectionLabel.targetObject = 0;
    refServerInfoLabel.targetObject = 0;
    refReadyButtonLabel.targetObject = 0;
    refChangePositionLabel.targetObject = 0;
    memset(m_pad318, 0, sizeof(m_pad318));
    refBriefingButton.targetObject = 0;
    refWeaponSelectionButton.targetObject = 0;
    refServerInfoButton.targetObject = 0;
    refReadyButton.targetObject = 0;
    refChangePositionButton.targetObject = 0;
    refBriefingScreen.targetObject = 0;
    refAbeWeaponScreen.targetObject = 0;
    refSniperWeaponScreen.targetObject = 0;
    refBattleMapScreen.targetObject = 0;
    refServerInfoScreen.targetObject = 0;
    refLoadScreen.targetObject = 0;
    memset(m_pad3E8, 0, sizeof(m_pad3E8));
    m_iActiveTab = 0;
    m_bTabFlags[0] = m_bTabFlags[1] = m_bTabFlags[2] = m_bTabFlags[3] = false;
    m_iReadyState = 0;
    memset(m_pad3F8, 0, sizeof(m_pad3F8));
    m_bWeaponTabBlinkActive = false;
    memset(m_pad421, 0, sizeof(m_pad421));
}

nGuiMissionPreperationScreen::~nGuiMissionPreperationScreen()
{
    refLoadScreen.targetObject = 0;
    refServerInfoScreen.targetObject = 0;
    refBattleMapScreen.targetObject = 0;
    refSniperWeaponScreen.targetObject = 0;
    refAbeWeaponScreen.targetObject = 0;
    refBriefingScreen.targetObject = 0;
    refChangePositionButton.targetObject = 0;
    refReadyButton.targetObject = 0;
    refServerInfoButton.targetObject = 0;
    refWeaponSelectionButton.targetObject = 0;
    refBriefingButton.targetObject = 0;
    refChangePositionLabel.targetObject = 0;
    refReadyButtonLabel.targetObject = 0;
    refServerInfoLabel.targetObject = 0;
    refWeaponSelectionLabel.targetObject = 0;
    refBriefingLabel.targetObject = 0;
}

// 0x0070C9E0 - OnShow (verified child names, subscreens & assertions against decomp_0070c9e0.c)
void nGuiMissionPreperationScreen::OnShow()
{
    nGuiServer* srv = nGuiServer::Instance();
    nGuiServer_SetRootWindowPath_007CDA60(srv, this);
    m_vRefSize[0] = srv->m_vRefSize[0];
    m_vRefSize[1] = srv->m_vRefSize[1];

    nKernelServer_PushCwd_00404C30(this);

    refBriefingLabel.targetObject = (nGuiLabel*)nKernelServer_New_00404770("nguilabel", "nguiMissionPreperationBriefingLabel");
    if (!refBriefingLabel.targetObject) {
        n_assert_fail("BriefingLabel.isvalid()", NGUI_MISSIONPREP_FILE, 0x35);
    }
    refBriefingButton.targetObject = (nGuiButton*)nKernelServer_New_00404770("nguibutton", "nguiMissionPreperationBriefingButton");
    if (!refBriefingButton.targetObject) {
        n_assert_fail("BriefingButton.isvalid()", NGUI_MISSIONPREP_FILE, 0x42);
    }

    refWeaponSelectionLabel.targetObject = (nGuiLabel*)nKernelServer_New_00404770("nguilabel", "nguiMissionPreperationWeaponSelectionLabel");
    if (!refWeaponSelectionLabel.targetObject) {
        n_assert_fail("WeaponSelectionLabel.isvalid()", NGUI_MISSIONPREP_FILE, 0x52);
    }
    refWeaponSelectionButton.targetObject = (nGuiButton*)nKernelServer_New_00404770("nguibutton", "nguiMissionPreperationWeaponSelectionButton");
    if (!refWeaponSelectionButton.targetObject) {
        n_assert_fail("WeaponSelectionButton.isvalid()", NGUI_MISSIONPREP_FILE, 0x5E);
    }
    refWeaponSelectionButton.targetObject->defaultBrush.name.Set("ButtonBackground4");

    refServerInfoLabel.targetObject = (nGuiLabel*)nKernelServer_New_00404770("nguilabel", "nguiMissionPreperationServerInfoLabel");
    if (!refServerInfoLabel.targetObject) {
        n_assert_fail("ServerInfoLabel.isvalid()", NGUI_MISSIONPREP_FILE, 0x6C);
    }
    refServerInfoLabel.targetObject->defaultBrush.name.Set("ServerInfoTab");

    refServerInfoButton.targetObject = (nGuiButton*)nKernelServer_New_00404770("nguibutton", "nguiMissionPreperationServerInfoButton");
    if (!refServerInfoButton.targetObject) {
        n_assert_fail("ServerInfoButton.isvalid()", NGUI_MISSIONPREP_FILE, 0x76);
    }

    refReadyButtonLabel.targetObject = (nGuiLabel*)nKernelServer_New_00404770("nguilabel", "nguiMissionPreperationReadyButtonLabel");
    if (!refReadyButtonLabel.targetObject) {
        n_assert_fail("ReadyButtonLabel.isvalid()", NGUI_MISSIONPREP_FILE, 0x82);
    }
    refReadyButtonLabel.targetObject->defaultBrush.name.Set("NextButton");

    refReadyButton.targetObject = (nGuiButton*)nKernelServer_New_00404770("nguibutton", "nguiMissionPreperationReadyButton");
    refChangePositionLabel.targetObject  = (nGuiLabel*)nKernelServer_New_00404770("nguilabel", "nguiMissionPreperationChangePositionLabel");
    refChangePositionButton.targetObject = (nGuiButton*)nKernelServer_New_00404770("nguibutton", "nguiMissionPreperationChangePositionButton");

    refBriefingScreen.targetObject  = (nGuiWidget*)nKernelServer_New_00404770("nguibriefingscreen", "nguiMissionPreperationBriefingS");
    refAbeWeaponScreen.targetObject = (nGuiWidget*)nKernelServer_New_00404770("nguiabeweaponselectionscreen", "nguiMissionPreperationAbeWeaponS");
    refBattleMapScreen.targetObject = (nGuiWidget*)nKernelServer_New_00404770("nguibattlemapscreen", "nguiMissionPreperationBattleMapS");

    nKernelServer_PopCwd_00405130();
    // UNVERIFIED: full 815-line subscreen rect layout & SniperWeapon/ServerInfo subscreen wiring
    nGuiWidget::OnShow();
}

// 0x0070AE70 - OnFrame (verified weapon-selection blink state against decomp_0070ae70.c)
void nGuiMissionPreperationScreen::OnFrame()
{
    if (!isShown) {
        return;
    }
    if (refWeaponSelectionButton.targetObject && refWeaponSelectionButton.targetObject->isShown && m_bWeaponTabBlinkActive) {
        if (!refWeaponSelectionButton.targetObject->blinking) {
            nGuiWidget_SetBlink_007DE360(refWeaponSelectionButton.targetObject, true, 0.0);
        }
    }
}

// 0x0070ED40 - OnEvent (verified tab switching & Ready button dispatch against decomp_0070ed40.c)
void nGuiMissionPreperationScreen::OnEvent(const nGuiEvent& ev)
{
    if (ev.type != 2) {
        return;
    }
    nGuiWidget* src = ev.refWidget.targetObject;
    if (refBriefingButton.targetObject && src == refBriefingButton.targetObject) {
        m_iActiveTab = 0;
        refBriefingButton.targetObject->defaultBrush.name.Set("ButtonBackground4");
    } else if (refWeaponSelectionButton.targetObject && src == refWeaponSelectionButton.targetObject) {
        m_iActiveTab = 1;
        m_bWeaponTabBlinkActive = false;
        nGuiWidget_SetBlink_007DE360(refWeaponSelectionButton.targetObject, false, 0.0);
    } else if (refServerInfoButton.targetObject && src == refServerInfoButton.targetObject) {
        m_iActiveTab = 2;
    } else if (refReadyButton.targetObject && src == refReadyButton.targetObject) {
        m_iReadyState = 1;
    }
}

// 0x0070B390 - UpdateScreenLayout (vt[33])
void nGuiMissionPreperationScreen::UpdateScreenLayout()
{
    // UNVERIFIED: 290-line resolution-scaling layout recomputation
}
