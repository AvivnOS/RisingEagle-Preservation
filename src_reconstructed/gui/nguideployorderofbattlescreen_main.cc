// nguideployorderofbattlescreen_main.cc - Reconstructed from RisingEagle.exe (\Rising Eagle\code\nebula2\src\gui\nguideployorderofbattlescreen_main.cc)
// Verified functions (vtable 0x009A5BA0, sizeof 0x898, inherits nGuiFormLayout 0x2C8):
//   0x007636A0 nGuiDeployOrderOfBattleScreen   0x00764010 OnShow
#include "gui_hud.h"
#include <stdio.h>
#include <string.h>

#define NGUI_DEPOOB_FILE "\\Rising Eagle\\code\\nebula2\\src\\gui\\nguideployorderofbattlescreen_main.cc"

// 0x007636A0 - nGuiDeployOrderOfBattleScreen constructor
nGuiDeployOrderOfBattleScreen::nGuiDeployOrderOfBattleScreen()
{
    refFrame1.targetObject = 0;
    refClassHeader.targetObject = 0;
    refSquad1Header.targetObject = 0;
    refSquad2Header.targetObject = 0;
    refSquad3Header.targetObject = 0;
    memset(m_pad318, 0, sizeof(m_pad318));
    refBaseLineLabel.targetObject = 0;
    memset(m_pad518, 0, sizeof(m_pad518));
}

nGuiDeployOrderOfBattleScreen::~nGuiDeployOrderOfBattleScreen()
{
    refBaseLineLabel.targetObject = 0;
    refSquad3Header.targetObject = 0;
    refSquad2Header.targetObject = 0;
    refSquad1Header.targetObject = 0;
    refClassHeader.targetObject = 0;
    refFrame1.targetObject = 0;
}

// 0x00764010 - OnShow (verified child names, brushes & assertions against decomp_00764010.c)
void nGuiDeployOrderOfBattleScreen::OnShow()
{
    nGuiServer* srv = nGuiServer::Instance();
    nGuiServer_SetRootWindowPath_007CDA60(srv, this);
    m_vRefSize[0] = srv->m_vRefSize[0];
    m_vRefSize[1] = srv->m_vRefSize[1];

    nKernelServer_PushCwd_00404C30(this);

    refFrame1.targetObject = (nGuiLabel*)nKernelServer_New_00404770("nguilabel", "nguideployorderofbattleFrame1");
    if (!refFrame1.targetObject) {
        n_assert_fail("Frame1.isvalid()", NGUI_DEPOOB_FILE, 0x26);
    }
    refFrame1.targetObject->defaultBrush.name.Set("FrameFill");

    for (int i = 0; i < 16; ++i) {
        char nameBuf[64];
        sprintf(nameBuf, "nguideployorderofbattlePositionName%d", i);
        nGuiTextLabel* posLbl = (nGuiTextLabel*)nKernelServer_New_00404770("nguitextlabel", nameBuf);
        if (!posLbl) {
            n_assert_fail("textButtons[index].get()", NGUI_DEPOOB_FILE, 0x36);
        }
        posLbl->defaultBrush.name.Set("WhitePos_Background");

        sprintf(nameBuf, "nguideployorderofbattlePlayerName%d", i);
        nGuiTextLabel* plrLbl = (nGuiTextLabel*)nKernelServer_New_00404770("nguitextlabel", nameBuf);
        if (!plrLbl) {
            n_assert_fail("textLabels[index].get()", NGUI_DEPOOB_FILE, 0x49);
        }
        plrLbl->defaultBrush.name.Set("WhitePosFilling_Background");
    }

    refBaseLineLabel.targetObject = (nGuiTextLabel*)nKernelServer_New_00404770("nguitextlabel", "nguideployorderofbattleBaseLine");
    refClassHeader.targetObject   = (nGuiTextLabel*)nKernelServer_New_00404770("nguitextlabel", "nguideployorderofbattleClassHeader");
    if (!refClassHeader.targetObject) {
        n_assert_fail("ClassHeader.isvalid()", NGUI_DEPOOB_FILE, 0x68);
    }
    refSquad1Header.targetObject  = (nGuiTextLabel*)nKernelServer_New_00404770("nguitextlabel", "nguideployorderofbattleSquad1Header");
    refSquad2Header.targetObject  = (nGuiTextLabel*)nKernelServer_New_00404770("nguitextlabel", "nguideployorderofbattleSquad2Header");
    refSquad3Header.targetObject  = (nGuiTextLabel*)nKernelServer_New_00404770("nguitextlabel", "nguideployorderofbattleSquad3Header");

    nKernelServer_PopCwd_00405130();
    // UNVERIFIED: full 756-line squad table cell rect grid & MenuFont4/White_Background layout
    nGuiWidget::OnShow();
}
