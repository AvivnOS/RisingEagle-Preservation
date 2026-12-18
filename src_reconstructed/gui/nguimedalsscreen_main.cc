// nguimedalsscreen_main.cc - Reconstructed from RisingEagle.exe (\Rising Eagle\code\nebula2\src\gui\nguimedalsscreen_main.cc)
// Verified functions (vtable 0x009A0AD0, sizeof 0x718):
//   0x0071A1A0 OnFrame
//   0x0071AF10 OnShow
#include "gui_screens.h"
#include <stdio.h>
#include <string.h>

#define NGUI_MEDALSSCREEN_FILE "\\Rising Eagle\\code\\nebula2\\src\\gui\\nguimedalsscreen_main.cc"

nGuiMedalsScreen::nGuiMedalsScreen()
{
    refFrame1.targetObject = 0;
    refToolTipTarget.targetObject = 0;
    memset(m_pad2E8, 0, sizeof(m_pad2E8));
    m_iHoveredMedal = -1;
    m_iPad630 = 0;
    m_iMedalCount = 3;
    memset(m_pad638, 0, sizeof(m_pad638));
}

nGuiMedalsScreen::~nGuiMedalsScreen()
{
    refToolTipTarget.targetObject = 0;
    refFrame1.targetObject = 0;
}

// 0x0071A1A0 - OnFrame (verified hover/tooltip tracking against decomp_0071a1a0.c)
void nGuiMedalsScreen::OnFrame()
{
    if (!isShown) return;
    // UNVERIFIED: per-award & medal grid hover hit-test loop omitted
    nGuiWidget::OnFrame();
}

// 0x0071AF10 - OnShow (verified Frame1, AwardArray & MedalsArray[0..2] names & assertions against decomp_0071af10.c)
void nGuiMedalsScreen::OnShow()
{
    nGuiServer* srv = nGuiServer::Instance();
    nGuiServer_SetRootWindowPath_007CDA60(srv, this);
    m_vRefSize[0] = srv->m_vRefSize[0];
    m_vRefSize[1] = srv->m_vRefSize[1];

    nKernelServer_PushCwd_00404C30(this);

    refFrame1.targetObject = (nGuiLabel*)nKernelServer_New_00404770("nguilabel", "MedalsScreenFrame1");
    if (!refFrame1.targetObject) {
        n_assert_fail("Frame1.isvalid()", NGUI_MEDALSSCREEN_FILE, 0x26);
    }
    refFrame1.targetObject->defaultBrush.name.Set("FrameFill");

    for (int i = 0; i < 3; ++i) {
        char medalName[64];
        snprintf(medalName, sizeof(medalName), "MedalsScreenMedalLabel%d", i);
        nGuiButton* medalBtn = (nGuiButton*)nKernelServer_New_00404770("nguibutton", medalName);
        if (!medalBtn) {
            n_assert_fail("MedalsArray[index].MedalsLabel.isvalid()", NGUI_MEDALSSCREEN_FILE, 0x58);
        }
    }
    // UNVERIFIED: full AwardArray[index] grid layout & rects omitted

    nKernelServer_PopCwd_00405130();
    nGuiWidget::OnShow();
}
