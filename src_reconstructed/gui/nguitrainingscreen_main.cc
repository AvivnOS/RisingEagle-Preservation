// nguitrainingscreen_main.cc - Reconstructed from RisingEagle.exe (\Rising Eagle\code\nebula2\src\gui\nguitrainingscreen_main.cc)
// Verified functions (vtable 0x00996218, sizeof 0x330, inherits nGuiFormLayout 0x2C8):
//   0x0066B830 nGuiTrainingScreen   0x0066C480 OnShow   0x0066BD20 OnEvent
//   0x0066BEC0 UpdateScreenLayout
#include "gui_hud.h"
#include <string.h>

#define NGUI_TRAINING_FILE "\\Rising Eagle\\code\\nebula2\\src\\gui\\nguitrainingscreen_main.cc"

extern void nGuiXRangeScreen_SetVisible_0065F580(nGuiWidget* scr, bool vis);       // 0x0065F580 [?]
extern void nGuiVideoTraining_SetVisible_00660C20(nGuiWidget* scr, bool vis);      // 0x00660C20 [?]

// 0x0066B830 - nGuiTrainingScreen constructor
nGuiTrainingScreen::nGuiTrainingScreen()
{
    refXRangeLabel.targetObject = 0;
    refVideosLabel.targetObject = 0;
    refXRangeButton.targetObject = 0;
    refVideosButton.targetObject = 0;
    refXRangeScreen.targetObject = 0;
    refVideoTrainingScreen.targetObject = 0;
    m_iActiveTab = 0;
    m_iPad32C = 0;
}

nGuiTrainingScreen::~nGuiTrainingScreen()
{
    refVideoTrainingScreen.targetObject = 0;
    refXRangeScreen.targetObject = 0;
    refVideosButton.targetObject = 0;
    refXRangeButton.targetObject = 0;
    refVideosLabel.targetObject = 0;
    refXRangeLabel.targetObject = 0;
}

// 0x0066C480 - OnShow (verified verbatim child names, brushes & asserts against decomp_0066c480.c)
void nGuiTrainingScreen::OnShow()
{
    nGuiServer* srv = nGuiServer::Instance();
    nGuiServer_SetRootWindowPath_007CDA60(srv, this);
    m_vRefSize[0] = srv->m_vRefSize[0];
    m_vRefSize[1] = srv->m_vRefSize[1];

    nKernelServer_PushCwd_00404C30(this);

    refXRangeLabel.targetObject = (nGuiLabel*)nKernelServer_New_00404770("nguilabel", "nguitrainingscreenXRangeLabel");
    if (!refXRangeLabel.targetObject) {
        n_assert_fail("XRangeLabel.isvalid()", NGUI_TRAINING_FILE, 0x23);
    }
    refXRangeLabel.targetObject->defaultBrush.name.Set("XrangeTab");

    refXRangeButton.targetObject = (nGuiButton*)nKernelServer_New_00404770("nguibutton", "nguitrainingscreenXRangeButton");
    if (!refXRangeButton.targetObject) {
        n_assert_fail("XRangeButton.isvalid()", NGUI_TRAINING_FILE, 0x2D);
    }
    refXRangeButton.targetObject->defaultBrush.name.Set("ButtonBackground4");

    refVideosLabel.targetObject = (nGuiLabel*)nKernelServer_New_00404770("nguilabel", "nguitrainingscreenVideosLabel");
    if (!refVideosLabel.targetObject) {
        n_assert_fail("VideosLabel.isvalid()", NGUI_TRAINING_FILE, 0x3A);
    }
    refVideosLabel.targetObject->defaultBrush.name.Set("VideoTrainingTab");

    refVideosButton.targetObject = (nGuiButton*)nKernelServer_New_00404770("nguibutton", "nguitrainingscreenVideosButton");
    if (!refVideosButton.targetObject) {
        n_assert_fail("VideosButton.isvalid()", NGUI_TRAINING_FILE, 0x44);
    }

    refXRangeScreen.targetObject = (nGuiWidget*)nKernelServer_New_00404770("nguixrangescreen", "nguitrainingscreenXRangeScreen");
    if (!refXRangeScreen.targetObject) {
        n_assert_fail("XRangeScreen.isvalid()", NGUI_TRAINING_FILE, 0x4E);
    }

    refVideoTrainingScreen.targetObject = (nGuiWidget*)nKernelServer_New_00404770("nguivideotrainingscreen", "nguitrainingscreenVideoTrainingScreen");
    if (!refVideoTrainingScreen.targetObject) {
        n_assert_fail("VideoTrainingScreen.isvalid()", NGUI_TRAINING_FILE, 0x55);
    }

    nKernelServer_PopCwd_00405130();
    nGuiWidget::OnShow();
}

// 0x0066BD20 - OnEvent (verified verbatim against decomp_0066bd20.c)
void nGuiTrainingScreen::OnEvent(const nGuiEvent& ev)
{
    if (ev.type != 2) {
        return;
    }
    nGuiWidget* src = ev.refWidget.targetObject;
    if (refXRangeButton.targetObject && src == refXRangeButton.targetObject && m_iActiveTab != 0) {
        m_iActiveTab = 0;
        if (refXRangeScreen.targetObject)        nGuiXRangeScreen_SetVisible_0065F580(refXRangeScreen.targetObject, true);
        if (refVideoTrainingScreen.targetObject) nGuiVideoTraining_SetVisible_00660C20(refVideoTrainingScreen.targetObject, false);
        refXRangeButton.targetObject->defaultBrush.name.Set("ButtonBackground4");
        refXRangeButton.targetObject->highlightBrush.name.Set("ButtonBackground4");
        if (refVideosButton.targetObject) {
            refVideosButton.targetObject->defaultBrush.name.Set("");
        }
    } else if (refVideosButton.targetObject && src == refVideosButton.targetObject && m_iActiveTab != 1) {
        m_iActiveTab = 1;
        if (refXRangeScreen.targetObject)        nGuiXRangeScreen_SetVisible_0065F580(refXRangeScreen.targetObject, false);
        if (refVideoTrainingScreen.targetObject) nGuiVideoTraining_SetVisible_00660C20(refVideoTrainingScreen.targetObject, true);
        refVideosButton.targetObject->defaultBrush.name.Set("ButtonBackground4");
        refVideosButton.targetObject->highlightBrush.name.Set("ButtonBackground4");
        if (refXRangeButton.targetObject) {
            refXRangeButton.targetObject->defaultBrush.name.Set("");
        }
    }
}

// 0x0066BEC0 - UpdateScreenLayout (vt[33])
void nGuiTrainingScreen::UpdateScreenLayout()
{
    // UNVERIFIED: 104-line resolution-scaling layout recomputation
}
