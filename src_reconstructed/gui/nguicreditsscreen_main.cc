// nguicreditsscreen_main.cc - Reconstructed from RisingEagle.exe (\Rising Eagle\code\nebula2\src\gui\nguicreditsscreen_main.cc)
// Verified functions (vtable 0x009A5E18, sizeof 0x350):
//   0x007656F0 nGuiCreditsScreen
//   0x00765F40 OnShow
#include "gui_screens.h"
#include <string.h>

#define NGUI_CREDITSSCREEN_FILE "\\Rising Eagle\\code\\nebula2\\src\\gui\\nguicreditsscreen_main.cc"

// 0x007656F0 - nGuiCreditsScreen constructor (verified against decomp_007656f0.c)
nGuiCreditsScreen::nGuiCreditsScreen()
{
    refCreditsBg.targetObject = 0;
    refCompanyLogo.targetObject = 0;
    refCreditsLabel.targetObject = 0;
    memset(m_pad2F8, 0, sizeof(m_pad2F8));
    m_arrCreditPages.Init(8);
    m_iCurrentPage = 0;
    m_iPageCount = 0;
    memset(m_pad338, 0, sizeof(m_pad338));
}

nGuiCreditsScreen::~nGuiCreditsScreen()
{
    m_arrCreditPages.Free();
    refCreditsLabel.targetObject = 0;
    refCompanyLogo.targetObject = 0;
    refCreditsBg.targetObject = 0;
}

// 0x00765F40 - OnShow (verified child widgets, brushes & assertions against decomp_00765f40.c)
void nGuiCreditsScreen::OnShow()
{
    nGuiServer* srv = nGuiServer::Instance();
    m_vRefSize[0] = srv->m_vRefSize[0];
    m_vRefSize[1] = srv->m_vRefSize[1];

    nKernelServer_PushCwd_00404C30(this);

    refCreditsBg.targetObject = (nGuiLabel*)nKernelServer_New_00404770("nguilabel", "nGuiCreditsScreenCreditsBg");
    if (!refCreditsBg.targetObject) {
        n_assert_fail("CreditsBg.isvalid()", NGUI_CREDITSSCREEN_FILE, 0x26);
    }
    refCreditsBg.targetObject->defaultBrush.name.Set("Black_Background");

    refCompanyLogo.targetObject = (nGuiLabel*)nKernelServer_New_00404770("nguilabel", "nGuiCreditsScreenCompanyLogo");
    if (!refCompanyLogo.targetObject) {
        n_assert_fail("CompanyLogo.isvalid()", NGUI_CREDITSSCREEN_FILE, 0x34);
    }
    refCompanyLogo.targetObject->defaultBrush.name.Set("ComapnyLogo");

    refCreditsLabel.targetObject = (nGuiLabel*)nKernelServer_New_00404770("nguilabel", "nGuiCreditsScreenCreditsLabel");
    if (!refCreditsLabel.targetObject) {
        n_assert_fail("CreditsLabel.isvalid()", NGUI_CREDITSSCREEN_FILE, 0x42);
    }
    refCreditsLabel.targetObject->defaultBrush.name.Set("CreditsText");

    nKernelServer_PopCwd_00405130();
    nGuiWidget::OnShow();
}
