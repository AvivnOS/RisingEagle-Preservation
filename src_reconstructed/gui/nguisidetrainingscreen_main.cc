// nguisidetrainingscreen_main.cc - Reconstructed from RisingEagle.exe (\Rising Eagle\code\nebula2\src\gui\nguisidetrainingscreen_main.cc)
// Verified functions (vtable 0x00996CF8, sizeof 0x3B0, inherits nGuiFormLayout 0x2C8):
//   0x0067B5D0 nGuiSideTrainingScreen   0x0067CEC0 OnShow   0x0067C080 OnEvent
//   0x0067C4D0 UpdateScreenLayout
#include "gui_hud.h"
#include <stdio.h>
#include <string.h>

#define NGUI_SIDETRAIN_FILE "\\Rising Eagle\\code\\nebula2\\src\\gui\\nguisidetrainingscreen_main.cc"

// 0x0067B5D0 - nGuiSideTrainingScreen constructor
nGuiSideTrainingScreen::nGuiSideTrainingScreen()
{
    refHeaderLabel.targetObject = 0;
    refHeader2Label.targetObject = 0;
    refUsmcHeader.targetObject = 0;
    refEfnHeader.targetObject = 0;
    refPlaHeader.targetObject = 0;
    refPositionHeader.targetObject = 0;
    refTrainAsHeader.targetObject = 0;
    refUsmcButton.targetObject = 0;
    refEfnButton.targetObject = 0;
    refPlaButton.targetObject = 0;
    refCancelButton.targetObject = 0;
    refCancelButtonLabel.targetObject = 0;
    refPositionCombo.targetObject = 0;
    m_iPad398 = 0;
    m_iSelectedSide = 0;
    m_iSelectedPosition = 0;
    memset(m_pad3A4, 0, sizeof(m_pad3A4));
}

nGuiSideTrainingScreen::~nGuiSideTrainingScreen()
{
    refPositionCombo.targetObject = 0;
    refCancelButtonLabel.targetObject = 0;
    refCancelButton.targetObject = 0;
    refPlaButton.targetObject = 0;
    refEfnButton.targetObject = 0;
    refUsmcButton.targetObject = 0;
    refTrainAsHeader.targetObject = 0;
    refPositionHeader.targetObject = 0;
    refPlaHeader.targetObject = 0;
    refEfnHeader.targetObject = 0;
    refUsmcHeader.targetObject = 0;
    refHeader2Label.targetObject = 0;
    refHeaderLabel.targetObject = 0;
}

// 0x0067CEC0 - OnShow (verified child names, labels & assertions against decomp_0067cec0.c)
void nGuiSideTrainingScreen::OnShow()
{
    nGuiServer* srv = nGuiServer::Instance();
    nGuiServer_SetRootWindowPath_007CDA60(srv, this);
    m_vRefSize[0] = srv->m_vRefSize[0];
    m_vRefSize[1] = srv->m_vRefSize[1];

    nKernelServer_PushCwd_00404C30(this);

    refHeaderLabel.targetObject = (nGuiTextLabel*)nKernelServer_New_00404770("nguitextlabel", "nguisidetrainingscreenHeaderLabel");
    if (!refHeaderLabel.targetObject) {
        n_assert_fail("HeaderLabel.isvalid()", NGUI_SIDETRAIN_FILE, 0x30);
    }
    refHeaderLabel.targetObject->SetText("X-Range");

    refHeader2Label.targetObject = (nGuiTextLabel*)nKernelServer_New_00404770("nguitextlabel", "nguisidetrainingscreenHeader2Label");
    if (refHeader2Label.targetObject) {
        refHeader2Label.targetObject->SetText("Select side and position for training");
    }

    refUsmcHeader.targetObject = (nGuiTextLabel*)nKernelServer_New_00404770("nguitextlabel", "nguisidetrainingscreenUsmcHeader");
    if (!refUsmcHeader.targetObject) {
        n_assert_fail("UsmcHeader.isvalid()", NGUI_SIDETRAIN_FILE, 0x6A);
    }
    refUsmcHeader.targetObject->SetText("USMC");

    refEfnHeader.targetObject = (nGuiTextLabel*)nKernelServer_New_00404770("nguitextlabel", "nguisidetrainingscreenEfnHeader");
    if (!refEfnHeader.targetObject) {
        n_assert_fail("EfnHeader.isvalid()", NGUI_SIDETRAIN_FILE, 0x7A);
    }
    refEfnHeader.targetObject->SetText("EFN");

    refPlaHeader.targetObject = (nGuiTextLabel*)nKernelServer_New_00404770("nguitextlabel", "nguisidetrainingscreenPlaHeader");
    if (!refPlaHeader.targetObject) {
        n_assert_fail("PlaHeader.isvalid()", NGUI_SIDETRAIN_FILE, 0x8A);
    }
    refPlaHeader.targetObject->SetText("PLA");

    refPositionHeader.targetObject = (nGuiTextLabel*)nKernelServer_New_00404770("nguitextlabel", "nguisidetrainingscreenPositionHeader");
    if (!refPositionHeader.targetObject) {
        n_assert_fail("PositionHeader.isvalid()", NGUI_SIDETRAIN_FILE, 0x9A);
    }

    refTrainAsHeader.targetObject = (nGuiTextLabel*)nKernelServer_New_00404770("nguitextlabel", "nguisidetrainingscreenTrainAsHeader");
    if (!refTrainAsHeader.targetObject) {
        n_assert_fail("PositionHeader.isvalid()", NGUI_SIDETRAIN_FILE, 0xAA);
    }

    refCancelButtonLabel.targetObject = (nGuiLabel*)nKernelServer_New_00404770("nguilabel", "nguisidetrainingscreenCancelButtonLabel");
    if (!refCancelButtonLabel.targetObject) {
        n_assert_fail("CancelButtonLabel.isvalid()", NGUI_SIDETRAIN_FILE, 0xBA);
    }

    refCancelButton.targetObject = (nGuiButton*)nKernelServer_New_00404770("nguibutton", "nguisidetrainingscreenCancelButton");
    if (!refCancelButton.targetObject) {
        n_assert_fail("CancelButton.isvalid()", NGUI_SIDETRAIN_FILE, 0xC4);
    }

    refPositionCombo.targetObject = (nGuiComboBox*)nKernelServer_New_00404770("nguicombobox", "nguisidetrainingscreenPositionCombo");
    if (!refPositionCombo.targetObject) {
        n_assert_fail("PositionCombo.isvalid()", NGUI_SIDETRAIN_FILE, 0xCF);
    }

    refUsmcButton.targetObject = (nGuiButton*)nKernelServer_New_00404770("nguibutton", "nguisidetrainingscreenUsmcButton");
    refEfnButton.targetObject  = (nGuiButton*)nKernelServer_New_00404770("nguibutton", "nguisidetrainingscreenEfnButton");
    if (!refEfnButton.targetObject) {
        n_assert_fail("EfnButton.isvalid()", NGUI_SIDETRAIN_FILE, 0x58);
    }
    refPlaButton.targetObject  = (nGuiButton*)nKernelServer_New_00404770("nguibutton", "nguisidetrainingscreenPlaButton");

    nKernelServer_PopCwd_00405130();
    // UNVERIFIED: full 1095-line faction emblems & position combo list population
    nGuiWidget::OnShow();
}

// 0x0067C080 - OnEvent (verified "Train as: USMC/EFN/PLA, " formatting against decomp_0067c080.c)
void nGuiSideTrainingScreen::OnEvent(const nGuiEvent& ev)
{
    if (ev.type != 2) {
        return;
    }
    nGuiWidget* src = ev.refWidget.targetObject;
    const char* posText = refPositionCombo.targetObject ? refPositionCombo.targetObject->GetSelectedText() : "";
    char trainBuf[128];

    if (refUsmcButton.targetObject && src == refUsmcButton.targetObject && m_iSelectedSide != 0) {
        m_iSelectedSide = 0;
        sprintf(trainBuf, "Train as: USMC, %s", posText ? posText : "");
        if (refTrainAsHeader.targetObject) refTrainAsHeader.targetObject->SetText(trainBuf);
    } else if (refEfnButton.targetObject && src == refEfnButton.targetObject && m_iSelectedSide != 1) {
        m_iSelectedSide = 1;
        sprintf(trainBuf, "Train as: EFN, %s", posText ? posText : "");
        if (refTrainAsHeader.targetObject) refTrainAsHeader.targetObject->SetText(trainBuf);
    } else if (refPlaButton.targetObject && src == refPlaButton.targetObject && m_iSelectedSide != 2) {
        m_iSelectedSide = 2;
        sprintf(trainBuf, "Train as: PLA, %s", posText ? posText : "");
        if (refTrainAsHeader.targetObject) refTrainAsHeader.targetObject->SetText(trainBuf);
    } else if (refCancelButton.targetObject && src == refCancelButton.targetObject) {
        Hide();
    }
}

// 0x0067C4D0 - UpdateScreenLayout (vt[33])
void nGuiSideTrainingScreen::UpdateScreenLayout()
{
    // UNVERIFIED: 217-line resolution-scaling layout recomputation
}
