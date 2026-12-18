// nguipersonalprofilescreen_main.cc - Reconstructed from RisingEagle.exe (\Rising Eagle\code\nebula2\src\gui\nguipersonalprofilescreen_main.cc)
// Verified functions (vtable 0x0099E140, sizeof 0x4B8):
//   0x006E3260 OnKeyUp
//   0x006E4020 OnEvent
//   0x006E4630 OnShow
#include "gui_screens.h"
#include <string.h>

#define NGUI_PERSPROFILE_FILE "\\Rising Eagle\\code\\nebula2\\src\\gui\\nguipersonalprofilescreen_main.cc"

extern void nGuiPersonalProfile_HideAllTabs_006E3890(nGuiPersonalProfileScreen* scr); // 0x006E3890 [?]

nGuiPersonalProfileScreen::nGuiPersonalProfileScreen()
{
    memset(m_pad2C8, 0, sizeof(m_pad2C8));
    refHistoryButton.targetObject = 0;
    refQualificationsButton.targetObject = 0;
    refPersonalInfoButton.targetObject = 0;
    refMedalsButton.targetObject = 0;
    refPersonalInfoScreen.targetObject = 0;
    memset(m_pad358, 0, sizeof(m_pad358));
    m_iActiveTab = 0;
    memset(m_pad38C, 0, sizeof(m_pad38C));
}

nGuiPersonalProfileScreen::~nGuiPersonalProfileScreen()
{
    refPersonalInfoScreen.targetObject = 0;
    refMedalsButton.targetObject = 0;
    refPersonalInfoButton.targetObject = 0;
    refQualificationsButton.targetObject = 0;
    refHistoryButton.targetObject = 0;
}

// 0x006E3260 - OnKeyUp (verified verbatim forward to +0x354 against decomp_006e3260.c)
void nGuiPersonalProfileScreen::OnKeyUp(int key)
{
    if (refPersonalInfoScreen.targetObject) {
        refPersonalInfoScreen.targetObject->OnKeyUp(key);
    }
}

// 0x006E4020 - OnEvent (verified 4-tab switching & ButtonBackground4 highlight against decomp_006e4020.c)
void nGuiPersonalProfileScreen::OnEvent(const nGuiEvent& ev)
{
    if (ev.type != 2) return;
    nGuiWidget* src = ev.refWidget.targetObject;

    if (refHistoryButton.targetObject && src == refHistoryButton.targetObject && m_iActiveTab != 0) {
        nGuiPersonalProfile_HideAllTabs_006E3890(this);
        m_iActiveTab = 0;
        refHistoryButton.targetObject->defaultBrush.name.Set("ButtonBackground4");
    } else if (refQualificationsButton.targetObject && src == refQualificationsButton.targetObject && m_iActiveTab != 1) {
        nGuiPersonalProfile_HideAllTabs_006E3890(this);
        m_iActiveTab = 1;
        refQualificationsButton.targetObject->defaultBrush.name.Set("ButtonBackground4");
    } else if (refPersonalInfoButton.targetObject && src == refPersonalInfoButton.targetObject && m_iActiveTab != 2) {
        nGuiPersonalProfile_HideAllTabs_006E3890(this);
        m_iActiveTab = 2;
        refPersonalInfoButton.targetObject->defaultBrush.name.Set("ButtonBackground4");
    } else if (refMedalsButton.targetObject && src == refMedalsButton.targetObject && m_iActiveTab != 3) {
        nGuiPersonalProfile_HideAllTabs_006E3890(this);
        m_iActiveTab = 3;
        refMedalsButton.targetObject->defaultBrush.name.Set("ButtonBackground4");
    }
}

// 0x006E4630 - OnShow (verified tab labels, buttons & assertions against decomp_006e4630.c)
void nGuiPersonalProfileScreen::OnShow()
{
    nGuiServer* srv = nGuiServer::Instance();
    nGuiServer_SetRootWindowPath_007CDA60(srv, this);
    m_vRefSize[0] = srv->m_vRefSize[0];
    m_vRefSize[1] = srv->m_vRefSize[1];

    nKernelServer_PushCwd_00404C30(this);

    nGuiLabel* histTab = (nGuiLabel*)nKernelServer_New_00404770("nguilabel", "HistoryTab");
    if (!histTab) {
        n_assert_fail("HistoryTab.isvalid()", NGUI_PERSPROFILE_FILE, 0x26);
    }

    refHistoryButton.targetObject = (nGuiButton*)nKernelServer_New_00404770("nguibutton", "HistoryButton");
    if (!refHistoryButton.targetObject) {
        n_assert_fail("HistoryButton.isvalid()", NGUI_PERSPROFILE_FILE, 0x34);
    }
    refHistoryButton.targetObject->defaultBrush.name.Set("ButtonBackground4");

    nGuiLabel* qualTab = (nGuiLabel*)nKernelServer_New_00404770("nguilabel", "QualificationsTab");
    if (!qualTab) {
        n_assert_fail("QualificationsTab.isvalid()", NGUI_PERSPROFILE_FILE, 0x42);
    }

    refQualificationsButton.targetObject = (nGuiButton*)nKernelServer_New_00404770("nguibutton", "QualificationsButton");
    if (!refQualificationsButton.targetObject) {
        n_assert_fail("PersonalQualificationsButton.isvalid()", NGUI_PERSPROFILE_FILE, 0x50);
    }

    nGuiLabel* infoTab = (nGuiLabel*)nKernelServer_New_00404770("nguilabel", "PersonalInfoTab");
    if (!infoTab) {
        n_assert_fail("PersonalInfoTab.isvalid()", NGUI_PERSPROFILE_FILE, 0x5E);
    }

    refPersonalInfoButton.targetObject = (nGuiButton*)nKernelServer_New_00404770("nguibutton", "PersonalInfoButton");
    if (!refPersonalInfoButton.targetObject) {
        n_assert_fail("PersonalInfoButton.isvalid()", NGUI_PERSPROFILE_FILE, 0x6C);
    }

    refMedalsButton.targetObject = (nGuiButton*)nKernelServer_New_00404770("nguibutton", "MedalsButton");
    refPersonalInfoScreen.targetObject = (nGuiWidget*)nKernelServer_New_00404770("nguipersonalinfoscreen", "PersonalInfoScreen");
    // UNVERIFIED: HistoryScreen/QualificationsScreen/MedalsScreen child creation & layout rects omitted

    nKernelServer_PopCwd_00405130();
    nGuiWidget::OnShow();
}
