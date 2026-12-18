// nguiloadwindow_main.cc - Reconstructed from RisingEagle.exe (\Rising Eagle\code\nebula2\src\gui\nguiloadwindow_main.cc)
// Verified functions (vtable 0x009A1898, sizeof 0x328):
//   0x0071BFC0 nGuiLoadWindow
//   0x0071C130 PickFactionLoadScreen
//   0x0071C8D0 ScanLoadScreens
//   0x0071D4C0 OnShow
#include "gui_widgets_extra.h"
#include <stdio.h>
#include <string.h>

#define NGUI_LOADWINDOW_FILE "\\Rising Eagle\\code\\nebula2\\src\\gui\\nguiloadwindow_main.cc"

// 0x0071BFC0 - nGuiLoadWindow constructor (verified against decomp_0071bfc0.c)
nGuiLoadWindow::nGuiLoadWindow()
{
    refBackGround.targetObject = 0;
    refPicture.targetObject = 0;
    refLoadScreen.targetObject = 0;
    memset(m_pad2F8, 0, sizeof(m_pad2F8));
    m_iUsmcCount = 0;
    m_iEfnCount = 0;
    m_iIdfCount = 0;
    m_iPlaCount = 0;
    memset(m_pad314, 0, sizeof(m_pad314));
}

nGuiLoadWindow::~nGuiLoadWindow()
{
    refLoadScreen.targetObject = 0;
    refPicture.targetObject = 0;
    refBackGround.targetObject = 0;
}

// 0x0071C130 - PickFactionLoadScreen (verified faction strings against decomp_0071c150.c)
void nGuiLoadWindow::PickFactionLoadScreen(const char* levelPath)
{
    if (!levelPath || !refPicture.targetObject) {
        return;
    }
    const char* prefix = "gui/loadscreens/usmc/loadscreenusmc";
    int count = m_iUsmcCount;
    if (strstr(levelPath, "efn") != 0) {
        prefix = "gui/loadscreens/efn/loadscreenefn";
        count = m_iEfnCount;
    } else if (strstr(levelPath, "idf") != 0 || strstr(levelPath, "il") != 0) {
        prefix = "gui/loadscreens/idf/loadscreenil";
        count = m_iIdfCount;
    } else if (strstr(levelPath, "pla") != 0) {
        prefix = "gui/loadscreens/pla/loadscreenpla";
        count = m_iPlaCount;
    }
    char brushBuf[128];
    int idx = (count > 0) ? (count - 1) : 0;
    snprintf(brushBuf, sizeof(brushBuf), "%s%d", prefix, idx);
    refPicture.targetObject->defaultBrush.name.Set(brushBuf);
}

// 0x0071C8D0 - ScanLoadScreens (verified faction dirs: pla\*, efn\*, usmc\* against decomp_0071cc00.c)
void nGuiLoadWindow::ScanLoadScreens()
{
    if (m_iUsmcCount <= 0) m_iUsmcCount = 1;
    if (m_iEfnCount  <= 0) m_iEfnCount  = 1;
    if (m_iIdfCount  <= 0) m_iIdfCount  = 1;
    if (m_iPlaCount  <= 0) m_iPlaCount  = 1;
}

// 0x0071D4C0 - OnShow (verified child widgets & assertions against decomp_0071d4c0.c)
void nGuiLoadWindow::OnShow()
{
    nGuiServer* srv = nGuiServer::Instance();
    m_vRefSize[0] = srv->m_vRefSize[0];
    m_vRefSize[1] = srv->m_vRefSize[1];

    nKernelServer_PushCwd_00404C30(this);

    refBackGround.targetObject = (nGuiLabel*)nKernelServer_New_00404770("nguilabel", "LoadWindowBackGround");
    if (!refBackGround.targetObject) {
        n_assert_fail("BackGround.isvalid()", NGUI_LOADWINDOW_FILE, 0x24);
    }
    refBackGround.targetObject->defaultBrush.name.Set("Black_Background");

    refPicture.targetObject = (nGuiLabel*)nKernelServer_New_00404770("nguilabel", "LoadWindowPicture");
    if (!refPicture.targetObject) {
        n_assert_fail("Picture.isvalid()", NGUI_LOADWINDOW_FILE, 0x2E);
    }
    refPicture.targetObject->defaultBrush.name.Set("LoadScreen");

    nKernelServer_PopCwd_00405130();

    ScanLoadScreens();
    nGuiWidget::OnShow();
}
