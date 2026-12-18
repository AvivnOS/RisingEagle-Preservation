// nguipublicprofilescreen_main.cc - Reconstructed from RisingEagle.exe (\Rising Eagle\code\nebula2\src\gui\nguipublicprofilescreen_main.cc)
// Verified functions (vtable 0x0099D170, sizeof 0x640):
//   0x006D6960 OnFrame
//   0x006DB7E0 OnEvent
//   0x006DBC60 OnShow
#include "gui_screens.h"
#include <string.h>

#define NGUI_PUBPROFILE_FILE "\\Rising Eagle\\code\\nebula2\\src\\gui\\nguipublicprofilescreen_main.cc"

nGuiPublicProfileScreen::nGuiPublicProfileScreen()
{
    memset(m_pad2C8, 0, sizeof(m_pad2C8));
    refProfileLabel.targetObject = 0;
    refMedalsTabButton.targetObject = 0;
    memset(m_pad328, 0, sizeof(m_pad328));
    refCloseButton.targetObject = 0;
    refBackButton.targetObject = 0;
    memset(m_pad5C8, 0, sizeof(m_pad5C8));
    m_iSelectedProfileId = 0;
    m_iViewMode = 0;
    memset(m_pad630, 0, sizeof(m_pad630));
}

nGuiPublicProfileScreen::~nGuiPublicProfileScreen()
{
    refBackButton.targetObject = 0;
    refCloseButton.targetObject = 0;
    refMedalsTabButton.targetObject = 0;
    refProfileLabel.targetObject = 0;
}

// 0x006D6960 - OnFrame
void nGuiPublicProfileScreen::OnFrame()
{
    if (!isShown) return;
    // UNVERIFIED: medal tooltip hover & Sake async profile stats fetch omitted
    nGuiWidget::OnFrame();
}

// 0x006DB7E0 - OnEvent (verified PublicProfileMedalsLabel / PublicProfileLabel mode toggle against decomp_006db7e0.c)
void nGuiPublicProfileScreen::OnEvent(const nGuiEvent& ev)
{
    if (ev.type != 2) return;
    nGuiWidget* src = ev.refWidget.targetObject;

    if (refMedalsTabButton.targetObject && src == refMedalsTabButton.targetObject) {
        m_iViewMode = (m_iViewMode == 0) ? 1 : 0;
        if (refProfileLabel.targetObject) {
            refProfileLabel.targetObject->defaultBrush.name.Set(
                (m_iViewMode == 1) ? "PublicProfileMedalsLabel" : "PublicProfileLabel");
        }
    } else if ((refCloseButton.targetObject && src == refCloseButton.targetObject) ||
               (refBackButton.targetObject && src == refBackButton.targetObject)) {
        Hide();
        nGuiEvent closeEv;
        closeEv.refWidget.targetObject = this;
        closeEv.type = 0x13; // DialogCancel / Close
        nGuiServer::Instance()->PutEvent(closeEv);
    }
}

// 0x006DBC60 - OnShow
void nGuiPublicProfileScreen::OnShow()
{
    nGuiServer* srv = nGuiServer::Instance();
    nGuiServer_SetRootWindowPath_007CDA60(srv, this);
    m_vRefSize[0] = srv->m_vRefSize[0];
    m_vRefSize[1] = srv->m_vRefSize[1];

    nKernelServer_PushCwd_00404C30(this);
    refProfileLabel.targetObject    = (nGuiLabel*)nKernelServer_New_00404770("nguilabel", "PublicProfileLabel");
    refMedalsTabButton.targetObject = (nGuiButton*)nKernelServer_New_00404770("nguibutton", "PublicProfileMedalsButton");
    refCloseButton.targetObject     = (nGuiButton*)nKernelServer_New_00404770("nguibutton", "PublicProfileCloseButton");
    refBackButton.targetObject      = (nGuiButton*)nKernelServer_New_00404770("nguibutton", "PublicProfileBackButton");
    // UNVERIFIED: full public stat grid & badge child widgets omitted
    nKernelServer_PopCwd_00405130();

    nGuiWidget::OnShow();
}
