// nguicontrolsscreen_main.cc - Reconstructed from RisingEagle.exe (\Rising Eagle\code\nebula2\src\gui\nguicontrolsscreen_main.cc)
// Verified functions (vtable 0x009A7A30, sizeof 0x460):
//   0x007850D0 nGuiControlsScreen
//   0x00782A80 OnEvent
//   0x00785800 OnShow
#include "gui_screens.h"
#include <string.h>

#define NGUI_CONTROLSSCREEN_FILE "\\Rising Eagle\\code\\nebula2\\src\\gui\\nguicontrolsscreen_main.cc"

extern void nGuiControlsScreen_SelectTab_007810A0(nGuiControlsScreen* scr, int tab); // 0x007810A0 [?]

// 0x007850D0 - nGuiControlsScreen constructor
nGuiControlsScreen::nGuiControlsScreen()
{
    memset(m_pad2C8, 0, sizeof(m_pad2C8));
    refGeneralControlsButton.targetObject = 0;
    refBHControlsButton.targetObject = 0;
    memset(m_pad308, 0, sizeof(m_pad308));
    refCommonControlsScreen.targetObject = 0;
    memset(m_pad3C8, 0, sizeof(m_pad3C8));
    m_iActiveTab = 0;
    m_iStateFlags = 0;
    m_iTabCount = 2;
    memset(m_pad448, 0, sizeof(m_pad448));
}

nGuiControlsScreen::~nGuiControlsScreen()
{
    refCommonControlsScreen.targetObject = 0;
    refBHControlsButton.targetObject = 0;
    refGeneralControlsButton.targetObject = 0;
}

// 0x00782A80 - OnEvent (verified against decomp_00782a80.c)
void nGuiControlsScreen::OnEvent(const nGuiEvent& ev)
{
    if (ev.type != 2) {
        return;
    }
    nGuiWidget* src = ev.refWidget.targetObject;
    if (refGeneralControlsButton.targetObject && src == refGeneralControlsButton.targetObject) {
        m_iActiveTab = 0;
        nGuiControlsScreen_SelectTab_007810A0(this, 0);
    } else if (refBHControlsButton.targetObject && src == refBHControlsButton.targetObject) {
        m_iActiveTab = 1;
        nGuiControlsScreen_SelectTab_007810A0(this, 1);
    }
}

// 0x00785800 - OnShow (verified widget names & assertions against decomp_00785800.c)
void nGuiControlsScreen::OnShow()
{
    nGuiServer* srv = nGuiServer::Instance();
    nGuiServer_SetRootWindowPath_007CDA60(srv, this);
    m_vRefSize[0] = srv->m_vRefSize[0];
    m_vRefSize[1] = srv->m_vRefSize[1];

    nKernelServer_PushCwd_00404C30(this);

    refGeneralControlsButton.targetObject = (nGuiButton*)nKernelServer_New_00404770("nguibutton", "nguicontrolsscreenGeneralControlsButton");
    if (!refGeneralControlsButton.targetObject) {
        n_assert_fail("GeneralControlsButton.isvalid()", NGUI_CONTROLSSCREEN_FILE, 0x4E);
    }

    refBHControlsButton.targetObject = (nGuiButton*)nKernelServer_New_00404770("nguibutton", "nguicontrolsscreenBHControlsButton");
    if (!refBHControlsButton.targetObject) {
        n_assert_fail("BHControlsButton.isvalid()", NGUI_CONTROLSSCREEN_FILE, 0x5E);
    }

    refCommonControlsScreen.targetObject = (nGuiWidget*)nKernelServer_New_00404770("nguicontrolscommonscreen", "nguicontrolsscreenCommonContolS");

    nKernelServer_PopCwd_00405130();
    nGuiWidget::OnShow();
}
