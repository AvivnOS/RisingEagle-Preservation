// nguiinternetgamescreen_main.cc - Reconstructed from RisingEagle.exe (\Rising Eagle\code\nebula2\src\gui\nguiinternetgamescreen_main.cc)
// Verified functions (vtable 0x009A2290, sizeof 0x8C8):
//   0x0072C530 nGuiInternetGameScreen
//   0x00727290 OnMouseMoved
//   0x00727B70 OnKeyUp
//   0x0072E100 OnShow
//   0x00734750 OnFrame
//   0x00735FC0 OnEvent
#include "gui_screens.h"
#include <string.h>

#define NGUI_INETGAME_FILE "\\Rising Eagle\\code\\nebula2\\src\\gui\\nguiinternetgamescreen_main.cc"

extern void nGuiInternetGame_RefreshList_004467B0(nGuiInternetGameScreen* scr); // 0x004467B0 [?]
extern void nGuiInternetGame_ConnectSelected_005A41D0(nGuiInternetGameScreen* scr); // 0x005A41D0 [?]

// 0x0072C530 - nGuiInternetGameScreen constructor
nGuiInternetGameScreen::nGuiInternetGameScreen()
{
    memset(m_pad2C8, 0, sizeof(m_pad2C8));
    refRefreshButton.targetObject = 0;
    refJoinButton.targetObject = 0;
    memset(m_pad398, 0, sizeof(m_pad398));
    refServerTable.targetObject = 0;
    refFilterNameEntry.targetObject = 0;
    refFilterIpEntry.targetObject = 0;
    memset(m_pad3F8, 0, sizeof(m_pad3F8));
    m_bPopulatingServers = false;
    m_bSortAscending = true;
    memset(m_pad60E, 0, sizeof(m_pad60E));
}

nGuiInternetGameScreen::~nGuiInternetGameScreen()
{
    refFilterIpEntry.targetObject = 0;
    refFilterNameEntry.targetObject = 0;
    refServerTable.targetObject = 0;
    refJoinButton.targetObject = 0;
    refRefreshButton.targetObject = 0;
}

// 0x00727290 - OnMouseMoved
bool nGuiInternetGameScreen::OnMouseMoved(const nGuiVec2& pos)
{
    if (!isShown) return false;
    // UNVERIFIED: column header hover tooltip loop (+0x4A4..+0x549) omitted
    return nGuiWidget::OnMouseMoved(pos);
}

// 0x00727B70 - OnKeyUp (verified filter text entry forwards @ +0x3E4/+0x3F4 against decomp_00727b70.c)
void nGuiInternetGameScreen::OnKeyUp(int key)
{
    if (!isShown) return;
    if (refFilterNameEntry.targetObject) refFilterNameEntry.targetObject->OnKeyUp(key);
    if (refFilterIpEntry.targetObject)   refFilterIpEntry.targetObject->OnKeyUp(key);
}

// 0x00734750 - OnFrame
void nGuiInternetGameScreen::OnFrame()
{
    if (!isShown) return;
    // UNVERIFIED: server browser row & badge icon refresh (Dedicated/Official/Voip/AutoBalance/Roaming) omitted
    nGuiWidget::OnFrame();
}

// 0x00735FC0 - OnEvent (verified refresh/sort/join flow against decomp_00735fc0.c)
void nGuiInternetGameScreen::OnEvent(const nGuiEvent& ev)
{
    if (ev.type != 2) return;
    nGuiWidget* src = ev.refWidget.targetObject;
    if (refRefreshButton.targetObject && src == refRefreshButton.targetObject) {
        m_bPopulatingServers = true;
        nGuiInternetGame_RefreshList_004467B0(this);
    } else if (refJoinButton.targetObject && src == refJoinButton.targetObject) {
        nGuiServer_ShowPopupMsg_00707680_Helper("[ConnectionMessage]");
        nGuiInternetGame_ConnectSelected_005A41D0(this);
    }
}

// 0x0072E100 - OnShow
void nGuiInternetGameScreen::OnShow()
{
    nGuiServer* srv = nGuiServer::Instance();
    nGuiServer_SetRootWindowPath_007CDA60(srv, this);
    m_vRefSize[0] = srv->m_vRefSize[0];
    m_vRefSize[1] = srv->m_vRefSize[1];

    nKernelServer_PushCwd_00404C30(this);
    refRefreshButton.targetObject   = (nGuiButton*)nKernelServer_New_00404770("nguibutton", "InternetGameRefreshButton");
    refJoinButton.targetObject      = (nGuiButton*)nKernelServer_New_00404770("nguibutton", "InternetGameJoinButton");
    refServerTable.targetObject     = (nGuiTextTable*)nKernelServer_New_00404770("nguitexttable", "InternetGameServerTable");
    refFilterNameEntry.targetObject = (nGuiTextEntry*)nKernelServer_New_00404770("nguitextentry", "InternetGameFilterNameEntry");
    refFilterIpEntry.targetObject   = (nGuiTextEntry*)nKernelServer_New_00404770("nguitextentry", "InternetGameFilterIpEntry");
    nKernelServer_PopCwd_00405130();

    nGuiWidget::OnShow();
}
