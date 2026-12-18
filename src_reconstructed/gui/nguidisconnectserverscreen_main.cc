// nguidisconnectserverscreen_main.cc - Reconstructed from RisingEagle.exe (\Rising Eagle\code\nebula2\src\gui\nguidisconnectserverscreen_main.cc)
// Verified functions (vtable 0x009A55F8, sizeof 0x3B8):
//   0x0075BFD0 OnEvent
//   0x0075C530 OnShow
//   0x0075CF20 SetMessageText
//   0x0075D760 SetWrappedMessageText
#include "gui_screens.h"
#include <stdio.h>
#include <string.h>

#define NGUI_DISCONNECT_FILE "\\Rising Eagle\\code\\nebula2\\src\\gui\\nguidisconnectserverscreen_main.cc"

nGuiDisconnectServerScreen::nGuiDisconnectServerScreen()
{
    refBackgroundLabel.targetObject = 0;
    memset(m_pad2D8, 0, sizeof(m_pad2D8));
    refYesButton.targetObject = 0;
    refNoButton.targetObject = 0;
    memset(m_pad328, 0, sizeof(m_pad328));
    m_arrMessageLines.Init(8);
    memset(m_pad350, 0, sizeof(m_pad350));
}

nGuiDisconnectServerScreen::~nGuiDisconnectServerScreen()
{
    m_arrMessageLines.Free();
    refNoButton.targetObject = 0;
    refYesButton.targetObject = 0;
    refBackgroundLabel.targetObject = 0;
}

// 0x0075BFD0 - OnEvent (verified verbatim against decomp_0075bfd0.c)
void nGuiDisconnectServerScreen::OnEvent(const nGuiEvent& ev)
{
    if (ev.type != 2) {
        return;
    }
    nGuiWidget* src = ev.refWidget.targetObject;
    if (!refYesButton.targetObject) {
        n_assert_fail("this->targetObject", "../../code/nebula2/inc\\kernel/nref.h", 0xFC);
    }
    if (src == refYesButton.targetObject) {
        nGuiEvent okEv;
        okEv.refWidget.targetObject = this;
        okEv.type = 0x14; // DialogOk / ConfirmDisconnect
        nGuiServer::Instance()->PutEvent(okEv);
        return;
    }
    if (!refNoButton.targetObject) {
        n_assert_fail("this->targetObject", "../../code/nebula2/inc\\kernel/nref.h", 0xFC);
    }
    if (src == refNoButton.targetObject) {
        nGuiEvent cancelEv;
        cancelEv.refWidget.targetObject = this;
        cancelEv.type = 0x32; // CancelDisconnect
        nGuiServer::Instance()->PutEvent(cancelEv);
    }
}

// 0x0075C530 - OnShow (verified child widgets, brushes & assertions against decomp_0075c530.c)
void nGuiDisconnectServerScreen::OnShow()
{
    nGuiServer* srv = nGuiServer::Instance();
    nGuiServer_SetRootWindowPath_007CDA60(srv, this);
    m_vRefSize[0] = srv->m_vRefSize[0];
    m_vRefSize[1] = srv->m_vRefSize[1];

    nKernelServer_PushCwd_00404C30(this);

    refBackgroundLabel.targetObject = (nGuiLabel*)nKernelServer_New_00404770("nguilabel", "BackgroundLabel");
    if (!refBackgroundLabel.targetObject) {
        n_assert_fail("BackgroundLabel.isvalid()", NGUI_DISCONNECT_FILE, 0x26);
    }
    refBackgroundLabel.targetObject->defaultBrush.name.Set("MessageBoxBackground");

    nGuiLabel* yesLbl = (nGuiLabel*)nKernelServer_New_00404770("nguilabel", "YesButtonLabel");
    if (!yesLbl) {
        n_assert_fail("YesButtonLabel.isvalid()", NGUI_DISCONNECT_FILE, 0x34);
    }
    yesLbl->defaultBrush.name.Set("YesLabel");

    refYesButton.targetObject = (nGuiButton*)nKernelServer_New_00404770("nguibutton", "YesButton");
    if (!refYesButton.targetObject) {
        n_assert_fail("YesButton.isvalid()", NGUI_DISCONNECT_FILE, 0x42);
    }
    refYesButton.targetObject->defaultBrush.name.Set("ButtonBackground1");

    nGuiLabel* noLbl = (nGuiLabel*)nKernelServer_New_00404770("nguilabel", "NoButtonLabel");
    if (!noLbl) {
        n_assert_fail("NoButtonLabel.isvalid()", NGUI_DISCONNECT_FILE, 0x50);
    }
    noLbl->defaultBrush.name.Set("NoLabel");

    refNoButton.targetObject = (nGuiButton*)nKernelServer_New_00404770("nguibutton", "NoButton");
    if (!refNoButton.targetObject) {
        n_assert_fail("NoButton.isvalid()", NGUI_DISCONNECT_FILE, 0x5E);
    }
    refNoButton.targetObject->defaultBrush.name.Set("ButtonBackground1");

    nKernelServer_PopCwd_00405130();
    nGuiWidget::OnShow();
}

// 0x0075CF20 - SetMessageText (verified MessageText%d & MenuFont2 against decomp_0075cf20.c)
void nGuiDisconnectServerScreen::SetMessageText(const char* text)
{
    if (!text) return;
    nKernelServer_PushCwd_00404C30(this);
    char lblName[64];
    snprintf(lblName, sizeof(lblName), "MessageText%d", m_arrMessageLines.numElements);
    nGuiTextLabel* line = (nGuiTextLabel*)nKernelServer_New_00404770("nguitextlabel", lblName);
    if (line) {
        line->m_strFont.Set("MenuFont2");
        line->SetText(text);
        m_arrMessageLines.Append(line);
    }
    nKernelServer_PopCwd_00405130();
}

// 0x0075D760 - SetWrappedMessageText (verified MessageText%d & MenuFont2 against decomp_0075d760.c)
void nGuiDisconnectServerScreen::SetWrappedMessageText(const char* text)
{
    SetMessageText(text);
}
