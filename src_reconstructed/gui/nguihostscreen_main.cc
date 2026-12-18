// nguihostscreen_main.cc - Reconstructed from RisingEagle.exe (\Rising Eagle\code\nebula2\src\gui\nguihostscreen_main.cc)
// Verified functions (vtable 0x009A3240, sizeof 0x330; referenced as Hosttab from nGuiMainMenuScreen +0x694):
//   0x007378D0 ~nGuiHostScreen
//   0x00737AB0 ShowHostTab
//   0x00737DF0 OnKeyUp
//   0x00738590 OnEvent
//   0x007387F0 OnShow
#include "gui_widgets.h"
#include <string.h>

#define NGUI_HOSTSCREEN_FILE "\\Rising Eagle\\code\\nebula2\\src\\gui\\nguihostscreen_main.cc"

extern void nGuiHostScreen_HideAllSubtabs_00738400(nGuiHostScreen* scr);        // 0x00738400 [?]
extern void nGuiSecondHostSubScreen_Show_006EF6C0(nGuiWidget* sub, bool bShow); // 0x006EF6C0 [?]

nGuiHostScreen::nGuiHostScreen()
{
    refServerConfigTab.targetObject = 0;
    refAuxTab.targetObject = 0;
    refServerConfigBtn.targetObject = 0;
    refSecondTabBtn.targetObject = 0;
    m_iActiveTab = 0;
    refServerConfigScreen.targetObject = 0;
    refSecondSubScreen.targetObject = 0;
    m_bInputEnabled = true;
    memset(m_pad32D, 0, sizeof(m_pad32D));
}

// 0x007378D0 - destructor
nGuiHostScreen::~nGuiHostScreen()
{
    refSecondSubScreen.targetObject = 0;
    refServerConfigScreen.targetObject = 0;
    refSecondTabBtn.targetObject = 0;
    refServerConfigBtn.targetObject = 0;
    refAuxTab.targetObject = 0;
    refServerConfigTab.targetObject = 0;
}

// 0x00737AB0 - ShowHostTab (verified against decomp_00737ab0.c; routes to refServerConfigScreen->ShowScreen)
void nGuiHostScreen::ShowHostTab(bool bShow)
{
    if (!bShow) {
        if (refServerConfigBtn.targetObject) {
            refServerConfigBtn.targetObject->OnHide();
            refServerConfigBtn.targetObject->isShown = false;
        }
        if (refSecondTabBtn.targetObject) {
            refSecondTabBtn.targetObject->OnHide();
            refSecondTabBtn.targetObject->isShown = false;
        }
        if (refServerConfigScreen.targetObject) {
            refServerConfigScreen.targetObject->ShowScreen(false);
        }
        if (refSecondSubScreen.targetObject) {
            nGuiSecondHostSubScreen_Show_006EF6C0(refSecondSubScreen.targetObject, false);
        }
        isShown = false;
        return;
    }

    isShown = true;
    if (refServerConfigBtn.targetObject) {
        refServerConfigBtn.targetObject->Show();
    }
    if (refSecondTabBtn.targetObject) {
        refSecondTabBtn.targetObject->Show();
    }
    if (m_iActiveTab == 0 && refServerConfigScreen.targetObject) {
        refServerConfigScreen.targetObject->ShowScreen(true);
    } else if (m_iActiveTab == 1 && refSecondSubScreen.targetObject) {
        nGuiSecondHostSubScreen_Show_006EF6C0(refSecondSubScreen.targetObject, true);
    }
}

// 0x00737DF0 - OnKeyUp (verified verbatim against decomp_00737df0.c)
void nGuiHostScreen::OnKeyUp(int key)
{
    if (refServerConfigScreen.targetObject) {
        refServerConfigScreen.targetObject->OnKeyUp(key);
    }
    if (!refSecondSubScreen.targetObject) {
        n_assert_fail("this->targetObject", "../../code/nebula2/inc\\kernel/nref.h", 0xCC);
    }
    refSecondSubScreen.targetObject->OnKeyUp(key);
}

// 0x00738590 - OnEvent (verified against decomp_00738590.c)
void nGuiHostScreen::OnEvent(const nGuiEvent& ev)
{
    if (m_bInputEnabled && ev.type == 2) {
        if (refServerConfigBtn.targetObject &&
            ev.refWidget.targetObject == refServerConfigBtn.targetObject &&
            m_iActiveTab != 0) {
            nGuiHostScreen_HideAllSubtabs_00738400(this);
            m_iActiveTab = 0;
            if (refServerConfigScreen.targetObject) {
                refServerConfigScreen.targetObject->ShowScreen(true);
            }
            refServerConfigBtn.targetObject->defaultBrush.name.Set("ButtonBackground4");
        }
        if (refSecondTabBtn.targetObject &&
            ev.refWidget.targetObject == refSecondTabBtn.targetObject &&
            m_iActiveTab != 1) {
            nGuiHostScreen_HideAllSubtabs_00738400(this);
            m_iActiveTab = 1;
            if (refSecondSubScreen.targetObject) {
                nGuiSecondHostSubScreen_Show_006EF6C0(refSecondSubScreen.targetObject, true);
            }
            refSecondTabBtn.targetObject->defaultBrush.name.Set("ButtonBackground4");
        }
    }
    if (ev.type == 0x29) {
        m_bInputEnabled = false;
    }
    if (ev.type == 0x2A) {
        m_bInputEnabled = true;
    }
}

// 0x007387F0 - OnShow (verified child creation & ref size copy against decomp_007387f0.c)
void nGuiHostScreen::OnShow()
{
    nGuiServer* srv = nGuiServer::Instance();
    nGuiServer_SetRootWindowPath_007CDA60(srv, this);
    m_vRefSize[0] = srv->m_vRefSize[0];
    m_vRefSize[1] = srv->m_vRefSize[1];

    nKernelServer_PushCwd_00404C30(this);
    refServerConfigTab.targetObject = (nGuiLabel*)nKernelServer_New_00404770("nguilabel", "HostScreenServerConfigTab");
    if (!refServerConfigTab.targetObject) {
        n_assert_fail("ServerConfigTab.isvalid()", NGUI_HOSTSCREEN_FILE, 0x23);
    }
    refServerConfigScreen.targetObject = (nGuiServerConfigScreen*)nKernelServer_New_00404770("nguiserverconfigscreen", "ServerConfigScreen");
    nKernelServer_PopCwd_00405130();

    nGuiRect tabRect;
    tabRect.x0 = 0.2705078f;
    tabRect.y0 = 0.13932292f;
    tabRect.x1 = 0.45f;
    tabRect.y1 = 0.18f;
    refServerConfigTab.targetObject->SetRect(tabRect);

    nGuiWidget::OnShow();
}
