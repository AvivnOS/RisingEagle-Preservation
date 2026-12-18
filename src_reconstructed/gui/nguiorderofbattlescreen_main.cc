// nguiorderofbattlescreen_main.cc - Reconstructed from RisingEagle.exe (\Rising Eagle\code\nebula2\src\gui\nguiorderofbattlescreen_main.cc)
// Verified functions (vtable 0x0099EC98, sizeof 0x878):
//   0x006F6000 nGuiOrderOfBattleScreen
//   0x006F1160 OnKeyUp
//   0x006F9380 OnEvent
//   0x006FDA30 OnShow
#include "gui_screens.h"
#include <string.h>

#define NGUI_OOBSCREEN_FILE "\\Rising Eagle\\code\\nebula2\\src\\gui\\nguiorderofbattlescreen_main.cc"

extern void nGuiServer_ShowPopupMsg_00707680_Helper(const char* msg);           // [?]

// 0x006F6000 - nGuiOrderOfBattleScreen constructor
nGuiOrderOfBattleScreen::nGuiOrderOfBattleScreen()
{
    memset(m_pad2C8, 0, sizeof(m_pad2C8));
    refProfileNameEntry.targetObject = 0;
    refApplyButton.targetObject = 0;
    refRemoveButton.targetObject = 0;
    memset(m_pad4F8, 0, sizeof(m_pad4F8));
}

nGuiOrderOfBattleScreen::~nGuiOrderOfBattleScreen()
{
    refRemoveButton.targetObject = 0;
    refApplyButton.targetObject = 0;
    refProfileNameEntry.targetObject = 0;
}

// 0x006F1160 - OnKeyUp (verified verbatim against decomp_006f1160.c)
void nGuiOrderOfBattleScreen::OnKeyUp(int key)
{
    if (!isShown) {
        return;
    }
    if (!refProfileNameEntry.targetObject) {
        n_assert_fail("this->targetObject", "../../code/nebula2/inc\\kernel/nref.h", 0xCC);
    }
    refProfileNameEntry.targetObject->OnKeyUp(key);
}

// 0x006F9380 - OnEvent (verified message keys against decomp_006f9380.c)
void nGuiOrderOfBattleScreen::OnEvent(const nGuiEvent& ev)
{
    if (ev.type != 2) {
        return;
    }
    nGuiWidget* src = ev.refWidget.targetObject;
    if (refRemoveButton.targetObject && src == refRemoveButton.targetObject) {
        const char* profName = refProfileNameEntry.targetObject ? refProfileNameEntry.targetObject->GetText() : "";
        if (strcmp(profName, "Default") == 0) {
            nGuiServer_ShowPopupMsg_00707680_Helper("[OrderOfBattleDefaultDeletionErrorMsg]");
        } else {
            nGuiServer_ShowPopupMsg_00707680_Helper("[OrderOfBattleRemoveMsg]");
        }
    } else if (refApplyButton.targetObject && src == refApplyButton.targetObject) {
        const char* profName = refProfileNameEntry.targetObject ? refProfileNameEntry.targetObject->GetText() : "";
        if (strcmp(profName, "Default") == 0) {
            nGuiServer_ShowPopupMsg_00707680_Helper("[OrderOfBattleDefaultChangeErrorMsg]");
        } else {
            nGuiServer_ShowPopupMsg_00707680_Helper("[OrderOfBattleApplyMsg]");
        }
    }
}

// 0x006FDA30 - OnShow
void nGuiOrderOfBattleScreen::OnShow()
{
    nGuiServer* srv = nGuiServer::Instance();
    nGuiServer_SetRootWindowPath_007CDA60(srv, this);
    m_vRefSize[0] = srv->m_vRefSize[0];
    m_vRefSize[1] = srv->m_vRefSize[1];

    nKernelServer_PushCwd_00404C30(this);
    refProfileNameEntry.targetObject = (nGuiTextEntry*)nKernelServer_New_00404770("nguitextentry", "OOBProfileNameEntry");
    refApplyButton.targetObject      = (nGuiButton*)nKernelServer_New_00404770("nguibutton", "OOBApplyButton");
    refRemoveButton.targetObject     = (nGuiButton*)nKernelServer_New_00404770("nguibutton", "OOBRemoveButton");
    nKernelServer_PopCwd_00405130();

    nGuiWidget::OnShow();
}
