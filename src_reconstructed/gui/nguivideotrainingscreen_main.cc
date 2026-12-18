// nguivideotrainingscreen_main.cc - Reconstructed from RisingEagle.exe (\Rising Eagle\code\nebula2\src\gui\nguivideotrainingscreen_main.cc)
// Verified functions (vtable 0x009954C0, sizeof 0x320, inherits nGuiFormLayout 0x2C8):
//   0x006608A0 nGuiVideoTrainingScreen   0x00660F80 OnShow   0x00660EC0 OnEvent
//   0x00670990 UpdateScreenLayout
#include "gui_hud.h"
#include <string.h>

#define NGUI_VIDTRAIN_FILE "\\Rising Eagle\\code\\nebula2\\src\\gui\\nguivideotrainingscreen_main.cc"

// 0x006608A0 - nGuiVideoTrainingScreen constructor
nGuiVideoTrainingScreen::nGuiVideoTrainingScreen()
{
    refFrameLabel.targetObject = 0;
    refSelectVideoHeader.targetObject = 0;
    refPlayButton.targetObject = 0;
    refPlayLabel.targetObject = 0;
    refSelectVideoCombo.targetObject = 0;
    m_iPad318 = 0;
    m_bPlaying = false;
    memset(m_pad31D, 0, sizeof(m_pad31D));
}

nGuiVideoTrainingScreen::~nGuiVideoTrainingScreen()
{
    refSelectVideoCombo.targetObject = 0;
    refPlayLabel.targetObject = 0;
    refPlayButton.targetObject = 0;
    refSelectVideoHeader.targetObject = 0;
    refFrameLabel.targetObject = 0;
}

// 0x00660F80 - OnShow (verified verbatim child names, labels & assertions against decomp_00660f80.c)
void nGuiVideoTrainingScreen::OnShow()
{
    nGuiServer* srv = nGuiServer::Instance();
    nGuiServer_SetRootWindowPath_007CDA60(srv, this);
    m_vRefSize[0] = srv->m_vRefSize[0];
    m_vRefSize[1] = srv->m_vRefSize[1];

    nKernelServer_PushCwd_00404C30(this);

    refFrameLabel.targetObject = (nGuiLabel*)nKernelServer_New_00404770("nguilabel", "nguivideotrainingscreenframelabel");
    if (!refFrameLabel.targetObject) {
        n_assert_fail("FrameLabel.isvalid()", NGUI_VIDTRAIN_FILE, 0x23);
    }
    refFrameLabel.targetObject->defaultBrush.name.Set("White_Background");

    refSelectVideoHeader.targetObject = (nGuiTextLabel*)nKernelServer_New_00404770("nguitextlabel", "nguivideotrainingscreenSelectVideoHeader");
    if (!refSelectVideoHeader.targetObject) {
        n_assert_fail("SelectVideoHeader.isvalid()", NGUI_VIDTRAIN_FILE, 0x2E);
    }
    refSelectVideoHeader.targetObject->SetText("Select video:");

    refSelectVideoCombo.targetObject = (nGuiComboBox*)nKernelServer_New_00404770("nguicombobox", "nguivideotrainingscreenSelectVideoComboBox");
    if (!refSelectVideoCombo.targetObject) {
        n_assert_fail("SelectVideoComboBox.isvalid()", NGUI_VIDTRAIN_FILE, 0x3E);
    }

    refPlayLabel.targetObject = (nGuiLabel*)nKernelServer_New_00404770("nguilabel", "nguivideotrainingscreenPlayLabel");
    if (!refPlayLabel.targetObject) {
        n_assert_fail("PlayLabel.isvalid()", NGUI_VIDTRAIN_FILE, 0x4C);
    }

    refPlayButton.targetObject = (nGuiButton*)nKernelServer_New_00404770("nguibutton", "nguivideotrainingscreenPlayButton");
    if (!refPlayButton.targetObject) {
        n_assert_fail("PlayButton.isvalid()", NGUI_VIDTRAIN_FILE, 0x56);
    }

    nKernelServer_PopCwd_00405130();
    nGuiWidget::OnShow();
}

// 0x00660EC0 - OnEvent (verified verbatim toggle against decomp_00660ec0.c)
void nGuiVideoTrainingScreen::OnEvent(const nGuiEvent& ev)
{
    if (ev.type != 2) {
        return;
    }
    nGuiWidget* src = ev.refWidget.targetObject;
    if (refPlayButton.targetObject && src == refPlayButton.targetObject) {
        m_bPlaying = !m_bPlaying;
        if (refPlayLabel.targetObject) {
            refPlayLabel.targetObject->defaultBrush.name.Set(m_bPlaying ? "StopButton" : "PlayButton");
        }
    }
}

// 0x00670990 - UpdateScreenLayout (vt[33])
void nGuiVideoTrainingScreen::UpdateScreenLayout()
{
    (void)nGuiServer::Instance();
}
