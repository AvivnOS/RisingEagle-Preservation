// nguixrangescreen_main.cc - Reconstructed from RisingEagle.exe (\Rising Eagle\code\nebula2\src\gui\nguixrangescreen_main.cc)
// Verified functions (vtable 0x00995228, sizeof 0x338, inherits nGuiFormLayout 0x2C8):
//   0x0065F000 nGuiXRangeScreen   0x0065FC80 OnShow   0x0065F860 OnEvent
//   0x0065F960 UpdateScreenLayout
#include "gui_hud.h"
#include <string.h>

#define NGUI_XRANGE_FILE "\\Rising Eagle\\code\\nebula2\\src\\gui\\nguixrangescreen_main.cc"

extern void nGuiTrainingScreen_LockTabs_0066C210(nGuiTrainingScreen* scr, bool locked); // 0x0066C210 [?]
extern void nGuiSideTraining_SetVisible_0067B9C0(nGuiWidget* scr, bool vis);            // 0x0067B9C0 [?]

// 0x0065F000 - nGuiXRangeScreen constructor
nGuiXRangeScreen::nGuiXRangeScreen()
{
    refFrameLabel.targetObject = 0;
    refXrangeHeader.targetObject = 0;
    refReadyButtonLabel.targetObject = 0;
    refReadyButton.targetObject = 0;
    refTrainingDescription.targetObject = 0;
    refSideTrainingScreen.targetObject = 0;
    m_iPad328 = 0;
    m_bSideSelectOpen = false;
    memset(m_pad32D, 0, sizeof(m_pad32D));
    m_pParentTraining = 0;
    m_iPad334 = 0;
}

nGuiXRangeScreen::~nGuiXRangeScreen()
{
    refSideTrainingScreen.targetObject = 0;
    refTrainingDescription.targetObject = 0;
    refReadyButton.targetObject = 0;
    refReadyButtonLabel.targetObject = 0;
    refXrangeHeader.targetObject = 0;
    refFrameLabel.targetObject = 0;
}

// 0x0065FC80 - OnShow (verified verbatim child names, labels & assertions against decomp_0065fc80.c)
void nGuiXRangeScreen::OnShow()
{
    nGuiServer* srv = nGuiServer::Instance();
    nGuiServer_SetRootWindowPath_007CDA60(srv, this);
    m_vRefSize[0] = srv->m_vRefSize[0];
    m_vRefSize[1] = srv->m_vRefSize[1];

    nKernelServer_PushCwd_00404C30(this);

    refFrameLabel.targetObject = (nGuiLabel*)nKernelServer_New_00404770("nguilabel", "nguixrangescreenFrameLabel");
    if (!refFrameLabel.targetObject) {
        n_assert_fail("FrameLabel.isvalid()", NGUI_XRANGE_FILE, 0x24);
    }

    refXrangeHeader.targetObject = (nGuiTextLabel*)nKernelServer_New_00404770("nguitextlabel", "nguixrangescreenXrangeHeader");
    if (!refXrangeHeader.targetObject) {
        n_assert_fail("XrangeHeader.isvalid()", NGUI_XRANGE_FILE, 0x31);
    }
    refXrangeHeader.targetObject->SetText("X-Range Training Facility");

    refReadyButtonLabel.targetObject = (nGuiLabel*)nKernelServer_New_00404770("nguilabel", "nguixrangescreenReadyButtonLabel");
    if (!refReadyButtonLabel.targetObject) {
        n_assert_fail("ReadyButtonLabel.isvalid()", NGUI_XRANGE_FILE, 0x43);
    }
    refReadyButtonLabel.targetObject->defaultBrush.name.Set("BriefingReadyButton");

    refReadyButton.targetObject = (nGuiButton*)nKernelServer_New_00404770("nguibutton", "nguixrangescreenReadyButton");
    if (!refReadyButton.targetObject) {
        n_assert_fail("ReadyButton.isvalid()", NGUI_XRANGE_FILE, 0x4D);
    }
    refReadyButton.targetObject->defaultBrush.name.Set("ButtonBackground2");

    refTrainingDescription.targetObject = (nGuiTextView*)nKernelServer_New_00404770("nguitextview", "nguixrangescreenTrainingDescription");
    if (!refTrainingDescription.targetObject) {
        n_assert_fail("TrainingDescription.isvalid()", NGUI_XRANGE_FILE, 0x5A);
    }

    refSideTrainingScreen.targetObject = (nGuiWidget*)nKernelServer_New_00404770("nguisidetrainingscreen", "nguixrangescreenSideTrainingScreen");
    if (!refSideTrainingScreen.targetObject) {
        n_assert_fail("SideTrainingScreen.isvalid()", NGUI_XRANGE_FILE, 0x68);
    }

    nKernelServer_PopCwd_00405130();
    nGuiWidget::OnShow();
}

// 0x0065F860 - OnEvent (verified verbatim against decomp_0065f860.c)
void nGuiXRangeScreen::OnEvent(const nGuiEvent& ev)
{
    if (ev.type != 2) {
        return;
    }
    nGuiWidget* src = ev.refWidget.targetObject;
    if (refReadyButton.targetObject && src == refReadyButton.targetObject && !m_bSideSelectOpen) {
        m_bSideSelectOpen = true;
        if (refFrameLabel.targetObject)          refFrameLabel.targetObject->Hide();
        if (refReadyButtonLabel.targetObject)    refReadyButtonLabel.targetObject->Hide();
        if (refTrainingDescription.targetObject) refTrainingDescription.targetObject->Hide();
        if (m_pParentTraining) {
            nGuiTrainingScreen_LockTabs_0066C210(m_pParentTraining, true);
        }
        if (refSideTrainingScreen.targetObject) {
            nGuiSideTraining_SetVisible_0067B9C0(refSideTrainingScreen.targetObject, true);
        }
    }
}

// 0x0065F960 - UpdateScreenLayout (vt[33])
void nGuiXRangeScreen::UpdateScreenLayout()
{
    // UNVERIFIED: 95-line resolution-scaling layout recomputation
}
