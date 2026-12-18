// nguiprogressbar_main.cc - Reconstructed from RisingEagle.exe (\Rising Eagle\code\nebula2\src\gui\nguiprogressbar_main.cc)
// Verified functions (vtable 0x0099DFC8, sizeof 0x2E8):
//   0x006E2B60 nGuiProgressBar
//   0x006E2CA0 OnShow
#include "gui_widgets_extra.h"

#define NGUI_PROGRESSBAR_FILE "\\Rising Eagle\\code\\nebula2\\src\\gui\\nguiprogressbar_main.cc"

// 0x006E2B60 - nGuiProgressBar constructor (verified verbatim against decomp_006e2b90.c)
nGuiProgressBar::nGuiProgressBar()
{
    refBarBackground.targetObject = 0;
    refBarProgress.targetObject = 0;
}

nGuiProgressBar::~nGuiProgressBar()
{
    refBarProgress.targetObject = 0;
    refBarBackground.targetObject = 0;
}

// 0x006E2CA0 - OnShow (verified child names, brushes & assertions against decomp_006e2ca0.c)
void nGuiProgressBar::OnShow()
{
    nGuiServer* srv = nGuiServer::Instance();
    m_vRefSize[0] = srv->m_vRefSize[0];
    m_vRefSize[1] = srv->m_vRefSize[1];

    nKernelServer_PushCwd_00404C30(this);

    refBarBackground.targetObject = (nGuiLabel*)nKernelServer_New_00404770("nguilabel", "BarBckground");
    if (!refBarBackground.targetObject) {
        n_assert_fail("BarBackground.isvalid()", NGUI_PROGRESSBAR_FILE, 0x22);
    }
    refBarBackground.targetObject->defaultBrush.name.Set("ProgressBar_Background");

    refBarProgress.targetObject = (nGuiLabel*)nKernelServer_New_00404770("nguilabel", "BarProgress");
    if (!refBarProgress.targetObject) {
        n_assert_fail("BarProgress.isvalid()", NGUI_PROGRESSBAR_FILE, 0x30);
    }
    refBarProgress.targetObject->defaultBrush.name.Set("ProgressBar_progress");

    nKernelServer_PopCwd_00405130();
    nGuiWidget::OnShow();
}
