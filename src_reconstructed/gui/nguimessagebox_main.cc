// nguimessagebox_main.cc - Reconstructed from RisingEagle.exe (\Rising Eagle\code\nebula2\src\gui\nguimessagebox_main.cc)
// Verified functions (vtable 0x0098F418, sizeof 0x460):
//   0x005CF340 ~nGuiMessageBox
//   0x005CF500 OnHide
//   0x005CF6B0 OnEvent
//   0x005CF7C0 OnShow
#include "gui_widgets_extra.h"

#define NGUI_MSGBOX_FILE "\\Rising Eagle\\code\\nebula2\\src\\gui\\nguimessagebox_main.cc"

extern void nGuiWindow_SetDismissed_007D3A20(nGuiWindow* win, bool b);          // 0x007D3A20 [?]
extern void nGuiClientWindow_OnEvent_00608360(nGuiClientWindow* win, const nGuiEvent& ev); // 0x00608360 [?]

nGuiMessageBox::nGuiMessageBox()
{
    refTextLabel.targetObject = 0;
    refOkButton.targetObject = 0;
    refCancelButton.targetObject = 0;
    refIconButton.targetObject = 0;
    m_iBoxType = 0;
    m_iPad45C = 0;
}

// 0x005CF340 - ~nGuiMessageBox (verified against decomp_005cf340.c)
nGuiMessageBox::~nGuiMessageBox()
{
    refIconButton.targetObject = 0;
    refCancelButton.targetObject = 0;
    refOkButton.targetObject = 0;
    refTextLabel.targetObject = 0;
}

void nGuiMessageBox::OnOk()
{
}

void nGuiMessageBox::OnCancel()
{
}

// 0x005CF500 - OnHide (verified verbatim against decomp_005cf500.c)
void nGuiMessageBox::OnHide()
{
    if (refTextLabel.targetObject) {
        refTextLabel.targetObject = 0;
        if (refTextLabel.targetObject) {
            n_assert_fail("!this->refTextLabel.isvalid()", NGUI_MSGBOX_FILE, 0xCB);
        }
    }
    if (refOkButton.targetObject) {
        refOkButton.targetObject = 0;
        if (refOkButton.targetObject) {
            n_assert_fail("!this->refOkButton.isvalid()", NGUI_MSGBOX_FILE, 0xD0);
        }
    }
    if (refCancelButton.targetObject) {
        refCancelButton.targetObject = 0;
        if (refCancelButton.targetObject) {
            n_assert_fail("!this->refCancelButton.isvalid()", NGUI_MSGBOX_FILE, 0xD5);
        }
    }
    if (refIconButton.targetObject) {
        refIconButton.targetObject = 0;
        if (refIconButton.targetObject) {
            n_assert_fail("!this->refIconButton.isvalid()", NGUI_MSGBOX_FILE, 0xDA);
        }
    }
    nGuiClientWindow::OnHide();
}

// 0x005CF6B0 - OnEvent (verified verbatim against decomp_005cf6b0.c)
void nGuiMessageBox::OnEvent(const nGuiEvent& ev)
{
    if (refOkButton.targetObject && ev.type == 2 &&
        ev.refWidget.targetObject == refOkButton.targetObject) {
        nGuiWindow_SetDismissed_007D3A20(this, true);
        OnOk();
        nGuiEvent okEv;
        okEv.refWidget.targetObject = this;
        okEv.type = 0x14; // DialogOk
        nGuiServer::Instance()->PutEvent(okEv);
    }
    if (refCancelButton.targetObject && ev.type == 2 &&
        ev.refWidget.targetObject == refCancelButton.targetObject) {
        nGuiWindow_SetDismissed_007D3A20(this, true);
        OnCancel();
        nGuiEvent cancelEv;
        cancelEv.refWidget.targetObject = this;
        cancelEv.type = 0x13; // DialogCancel
        nGuiServer::Instance()->PutEvent(cancelEv);
    }
    nGuiClientWindow_OnEvent_00608360(this, ev);
}

// 0x005CF7C0 - OnShow (verified child widgets against decomp_005cf7c0.c)
void nGuiMessageBox::OnShow()
{
    nGuiClientWindow::OnShow();
    defaultBrush.name.Set("bgmessagebox");

    nGuiFormLayout* layout = refFormLayout.targetObject;
    if (!layout) {
        return;
    }

    nKernelServer_PushCwd_00404C30(layout);

    refTextLabel.targetObject = (nGuiTextLabel*)nKernelServer_New_00404770("nguitextlabel", "TextLabel");
    if (refTextLabel.targetObject) {
        refTextLabel.targetObject->SetText(m_strMessage.Get());
    }

    refIconButton.targetObject = (nGuiButton*)nKernelServer_New_00404770("nguibutton", "iconbutton");
    if (refIconButton.targetObject) {
        refIconButton.targetObject->defaultBrush.name.Set("button_n");
    }

    refOkButton.targetObject = (nGuiButton*)nKernelServer_New_00404770("nguitextbutton", "OkButton");
    refCancelButton.targetObject = (nGuiButton*)nKernelServer_New_00404770("nguitextbutton", "CancelButton");

    nKernelServer_PopCwd_00405130();
}
