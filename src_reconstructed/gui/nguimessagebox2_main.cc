// nguimessagebox2_main.cc - Reconstructed from RisingEagle.exe (\Rising Eagle\code\nebula2\src\gui\nguimessagebox2_main.cc)
// Verified functions (vtable 0x00990988, sizeof 0x3C8):
//   0x005F11E0 OnButtonDown
//   0x005F1230 OnButtonUp
//   0x005F1280 OnHide
//   0x005F1480 OnEvent
//   0x005F1520 OnShow
#include "gui_widgets_extra.h"
#include <stdio.h>
#include <string.h>

#define NGUI_MSGBOX2_FILE "\\Rising Eagle\\code\\nebula2\\src\\gui\\nguimessagebox2_main.cc"

extern void        nGuiWindow_SetDismissed_007D3A20(nGuiWindow* win, bool b);   // 0x007D3A20 [?]
extern const char* nRoot_GetName_00405A20(const nRoot* node);                   // 0x00405A20 [?]

nGuiMessageBox2::nGuiMessageBox2()
{
    memset(m_pad348, 0, sizeof(m_pad348));
    backGround.targetObject = 0;
    ShownText.targetObject = 0;
    OkButton.targetObject = 0;
    memset(m_pad3A0, 0, sizeof(m_pad3A0));
}

nGuiMessageBox2::~nGuiMessageBox2()
{
    OkButton.targetObject = 0;
    ShownText.targetObject = 0;
    backGround.targetObject = 0;
}

// 0x005F11E0 - OnButtonDown (verified against decomp_005f11e0.c)
bool nGuiMessageBox2::OnButtonDown(const nGuiVec2& pos)
{
    if (!isShown) return false;
    if (OkButton.targetObject) {
        return OkButton.targetObject->OnButtonDown(pos);
    }
    return false;
}

// 0x005F1230 - OnButtonUp (verified against decomp_005f1230.c)
bool nGuiMessageBox2::OnButtonUp(const nGuiVec2& pos)
{
    if (!isShown) return false;
    if (OkButton.targetObject) {
        return OkButton.targetObject->OnButtonUp(pos);
    }
    return false;
}

// 0x005F1280 - OnHide (verified verbatim against decomp_005f1280.c)
void nGuiMessageBox2::OnHide()
{
    if (backGround.targetObject) {
        backGround.targetObject = 0;
        if (backGround.targetObject) {
            n_assert_fail("!this->backGround.isvalid()", NGUI_MSGBOX2_FILE, 0xB7);
        }
    }
    if (OkButton.targetObject) {
        OkButton.targetObject = 0;
        if (OkButton.targetObject) {
            n_assert_fail("!this->OkButton.isvalid()", NGUI_MSGBOX2_FILE, 0xBC);
        }
    }
    if (ShownText.targetObject) {
        ShownText.targetObject = 0;
        if (ShownText.targetObject) {
            n_assert_fail("!this->ShownText.isvalid()", NGUI_MSGBOX2_FILE, 0xC1);
        }
    }
    nGuiWidget::OnHide();
}

// 0x005F1480 - OnEvent (verified verbatim against decomp_005f1480.c)
void nGuiMessageBox2::OnEvent(const nGuiEvent& ev)
{
    if (OkButton.targetObject && ev.type == 2 &&
        ev.refWidget.targetObject == OkButton.targetObject) {
        nGuiWindow_SetDismissed_007D3A20(this, true);
        nGuiEvent okEv;
        okEv.refWidget.targetObject = this;
        okEv.type = 0x14; // DialogOk
        nGuiServer::Instance()->PutEvent(okEv);
    }
}

// 0x005F1520 - OnShow (verified child widgets & assertions against decomp_005f1520.c)
void nGuiMessageBox2::OnShow()
{
    nGuiServer* srv = nGuiServer::Instance();
    nGuiServer_SetRootWindowPath_007CDA60(srv, this);
    nKernelServer_PushCwd_00404C30(this);

    const char* baseName = nRoot_GetName_00405A20(this);
    char nameBuf[128];

    snprintf(nameBuf, sizeof(nameBuf), "%sBackground", baseName);
    backGround.targetObject = (nGuiLabel*)nKernelServer_New_00404770("nguilabel", nameBuf);
    if (!backGround.targetObject) {
        n_assert_fail("backGround.isvalid()", NGUI_MSGBOX2_FILE, 0x26);
    }

    snprintf(nameBuf, sizeof(nameBuf), "%sShownText", baseName);
    ShownText.targetObject = (nGuiWidget*)nKernelServer_New_00404770("nguifontlabel", nameBuf);
    if (!ShownText.targetObject) {
        n_assert_fail("ShownText.isvalid()", NGUI_MSGBOX2_FILE, 0x34);
    }

    snprintf(nameBuf, sizeof(nameBuf), "%sOkButton", baseName);
    OkButton.targetObject = (nGuiButton*)nKernelServer_New_00404770("nguibutton", nameBuf);
    if (!OkButton.targetObject) {
        n_assert_fail("OkButton.isvalid()", NGUI_MSGBOX2_FILE, 0x42);
    }

    nKernelServer_PopCwd_00405130();
    nGuiWidget::OnShow();
}
