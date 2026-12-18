// nguiserverconfigscreen_main.cc - Reconstructed from RisingEagle.exe (\Rising Eagle\code\nebula2\src\gui\nguiserverconfigscreen_main.cc)
// Class: nGuiServerConfigScreen (vtable 0x00998BA0, sizeof 0x8F8, child of nGuiHostScreen +0x318).
// Verified functions:
//   0x0069CCE0 ~nGuiServerConfigScreen
//   0x0069E700 OnShow (string-xref inventory; 39KB UI builder)
//   0x006A7FF0 OnFrame (launch countdown +0x8F0, refresh countdown +0x8F4)
//   0x006A9760 ShowScreen (visibility + trigger launch +0x8EC)
//   0x006AC3B0 OnEvent (LaunchServerButton -> sets +0x8EC = 1, +0x8F0 = 1)
#include "gui_widgets.h"
#include <string.h>

#define NGUI_SERVERCONFIG_FILE "\\Rising Eagle\\code\\nebula2\\src\\gui\\nguiserverconfigscreen_main.cc"

nGuiServerConfigScreen::nGuiServerConfigScreen()
{
    memset(m_pad2C8, 0, sizeof(m_pad2C8));
    refLaunchServerButton.targetObject = 0;
    memset(m_pad3B8, 0, sizeof(m_pad3B8));
    refMainPanel.targetObject = 0;
    memset(m_pad808, 0, sizeof(m_pad808));
    m_bTriggerLaunch = false;
    memset(m_pad8ED, 0, sizeof(m_pad8ED));
    m_iLaunchCountdown = -1;
    m_iRefreshCountdown = 0;
}

// 0x0069CCE0 - destructor (verified against decomp_0069cce0.c)
nGuiServerConfigScreen::~nGuiServerConfigScreen()
{
    refMainPanel.targetObject = 0;
    refLaunchServerButton.targetObject = 0;
}

// 0x006A7FF0 - OnFrame (verified launch & refresh countdown state machine against decomp_006a7ff0.c)
void nGuiServerConfigScreen::OnFrame()
{
    if (m_iRefreshCountdown > 1) {
        --m_iRefreshCountdown;
    } else if (m_iRefreshCountdown == 1) {
        m_iRefreshCountdown = 0;
    }

    if (m_iLaunchCountdown > 0) {
        --m_iLaunchCountdown;
        if (m_iLaunchCountdown == 0) {
            m_iLaunchCountdown = -1;
            // Dispatches server launch into nGameServer / nNetServer::OpenUdpServer(29023) [UNVERIFIED full config pack]
        }
    }

    nGuiWidget::OnFrame();
}

// 0x006A9760 - ShowScreen (verified against decomp_006a9760.c)
void nGuiServerConfigScreen::ShowScreen(bool bShow)
{
    if (!bShow) {
        if (refMainPanel.targetObject) {
            refMainPanel.targetObject->OnHide();
            refMainPanel.targetObject->isShown = false;
        }
        if (refLaunchServerButton.targetObject) {
            refLaunchServerButton.targetObject->OnHide();
            refLaunchServerButton.targetObject->isShown = false;
        }
        isShown = false;
        return;
    }

    isShown = true;
    if (refMainPanel.targetObject) {
        refMainPanel.targetObject->Show();
    }
    if (refLaunchServerButton.targetObject) {
        refLaunchServerButton.targetObject->Show();
    }
    if (m_bTriggerLaunch) {
        m_bTriggerLaunch = false;
        m_iLaunchCountdown = 2;
    }
}

// 0x006AC3B0 - OnEvent (verified LaunchServerButton -> +0x8EC=1, +0x8F0=1 against decomp_006ac3b0.c)
void nGuiServerConfigScreen::OnEvent(const nGuiEvent& ev)
{
    if (ev.type == 2 &&
        refLaunchServerButton.targetObject &&
        ev.refWidget.targetObject == refLaunchServerButton.targetObject) {
        m_bTriggerLaunch = true;
        m_iLaunchCountdown = 1;
    }
    nGuiWidget::OnEvent(ev);
}

// 0x0069E700 - OnShow (UNVERIFIED 39KB UI layout builder; timed out in Ghidra at 60s)
// Verified child widget string inventory from RisingEagle.exe 0x0069E700..0x006A7FE0:
//   ServerConfigScreenFrame1/Frame2 (nguilabel), ServerConfigScreenLaunchServerButton (nguibutton),
//   ServerConfigScreenServerMessageButton, ServerConfigScreenLevelMapLabel ("Area_Map"),
//   ServerConfigScreenServerServerNameEntry (nguitextentry), ServerConfigScreenPasswordCheckButton (nguicheckbutton),
//   ServerConfigScreenServerPasswordEntry, ServerConfigScreenServerTimeLimitEntry ("15"),
//   ServerConfigScreenAllowFriendlyFireCheckButton, ServerConfigScreenBalanceSidesCheckButton,
//   ServerConfigScreenMaxPlayersCheckButton, ServerConfigScreenAutoReloadCheckButton.
void nGuiServerConfigScreen::OnShow()
{
    nKernelServer_PushCwd_00404C30(this);
    if (!refLaunchServerButton.targetObject) {
        refLaunchServerButton.targetObject = (nGuiButton*)nKernelServer_New_00404770("nguibutton", "ServerConfigScreenLaunchServerButton");
    }
    if (!refMainPanel.targetObject) {
        refMainPanel.targetObject = (nGuiWidget*)nKernelServer_New_00404770("nguilabel", "ServerConfigScreenFrame1");
    }
    nKernelServer_PopCwd_00405130();
    nGuiWidget::OnShow();
}
