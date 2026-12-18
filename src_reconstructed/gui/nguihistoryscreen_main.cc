// nguihistoryscreen_main.cc - Reconstructed from RisingEagle.exe (\Rising Eagle\code\nebula2\src\gui\nguihistoryscreen_main.cc)
// Verified functions (vtable 0x009A3478, sizeof 0x4F8):
//   0x007391A0 nGuiHistoryScreen
//   0x0073B5A0 OnShow
#include "gui_screens.h"
#include <string.h>

#define NGUI_HISTORYSCREEN_FILE "\\Rising Eagle\\code\\nebula2\\src\\gui\\nguihistoryscreen_main.cc"

// 0x007391A0 - nGuiHistoryScreen constructor
nGuiHistoryScreen::nGuiHistoryScreen()
{
    refFrameBg.targetObject = 0;
    refEnlistedSinceHeader.targetObject = 0;
    refTotalBattleTimeHdr.targetObject = 0;
    refTotalBattleTimeBody.targetObject = 0;
    memset(m_pad308, 0, sizeof(m_pad308));
}

nGuiHistoryScreen::~nGuiHistoryScreen()
{
    refTotalBattleTimeBody.targetObject = 0;
    refTotalBattleTimeHdr.targetObject = 0;
    refEnlistedSinceHeader.targetObject = 0;
    refFrameBg.targetObject = 0;
}

// 0x0073B5A0 - OnShow (verified child widgets & assertions against decomp_0073b5a0.c)
void nGuiHistoryScreen::OnShow()
{
    nGuiServer* srv = nGuiServer::Instance();
    m_vRefSize[0] = srv->m_vRefSize[0];
    m_vRefSize[1] = srv->m_vRefSize[1];

    nKernelServer_PushCwd_00404C30(this);

    refFrameBg.targetObject = (nGuiLabel*)nKernelServer_New_00404770("nguilabel", "HistoryScreenFrameBg");
    if (refFrameBg.targetObject) {
        refFrameBg.targetObject->defaultBrush.name.Set("FrameFill");
    }

    refEnlistedSinceHeader.targetObject = (nGuiTextLabel*)nKernelServer_New_00404770("nguitextlabel", "HistoryScreenEnlistedSinceHeader");
    if (refEnlistedSinceHeader.targetObject) {
        refEnlistedSinceHeader.targetObject->SetText("[Enlisted]");
    }

    refTotalBattleTimeHdr.targetObject = (nGuiTextLabel*)nKernelServer_New_00404770("nguitextlabel", "HistoryScreenTotalBattleTimeHeader");
    if (!refTotalBattleTimeHdr.targetObject) {
        n_assert_fail("TotalBattleTimeHeader.isvalid()", NGUI_HISTORYSCREEN_FILE, 0x62);
    }

    refTotalBattleTimeBody.targetObject = (nGuiTextLabel*)nKernelServer_New_00404770("nguitextlabel", "HistoryScreenTotalBattleTimeBody");

    nKernelServer_PopCwd_00405130();
    nGuiWidget::OnShow();
}
