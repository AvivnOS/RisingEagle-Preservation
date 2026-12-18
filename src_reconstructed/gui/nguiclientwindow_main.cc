// nguiclientwindow_main.cc - Reconstructed from RisingEagle.exe (\Rising Eagle\code\nebula2\src\gui\nguiclientwindow_main.cc)
// Verified functions:
//   0x00607A20 OnRectChange
//   0x00607AC0 OnEvent
//   0x00607CA0 ~nGuiClientWindow
//   0x006081D0 OnHide
//   0x006084F0 OnShow
#include "gui_widgets.h"
#include <string.h>

#define NGUI_CLIENTWINDOW_FILE "\\Rising Eagle\\code\\nebula2\\src\\gui\\nguiclientwindow_main.cc"

nGuiClientWindow::nGuiClientWindow()
{
    m_strTitle.Init();
    m_iClientFlags = 0;
    refCloseButton.targetObject = 0;
    refSizeButton.targetObject = 0;
    refTitleBar.targetObject = 0;
    refFormLayout.targetObject = 0;
    memset(m_pad3A0, 0, sizeof(m_pad3A0));
}

// 0x00607CA0 - destructor
nGuiClientWindow::~nGuiClientWindow()
{
    refFormLayout.targetObject = 0;
    refTitleBar.targetObject = 0;
    refSizeButton.targetObject = 0;
    refCloseButton.targetObject = 0;
    m_strTitle.Free();
}

// 0x006084F0 - OnShow (verified asserts and skin/brush setup against decomp_006084f0.c)
void nGuiClientWindow::OnShow()
{
    if (refCloseButton.targetObject != 0) {
        n_assert_fail("!this->refCloseButton.isvalid()", NGUI_CLIENTWINDOW_FILE, 0x66);
    }
    if (refSizeButton.targetObject != 0) {
        n_assert_fail("!this->refSizeButton.isvalid()", NGUI_CLIENTWINDOW_FILE, 0x67);
    }
    if (refTitleBar.targetObject != 0) {
        n_assert_fail("!this->refTitleBar.isvalid()", NGUI_CLIENTWINDOW_FILE, 0x68);
    }
    if (refFormLayout.targetObject != 0) {
        n_assert_fail("!this->refFormLayout.isvalid()", NGUI_CLIENTWINDOW_FILE, 0x69);
    }
    nGuiServer* srv = nGuiServer::Instance();
    if (!srv->refSkin.targetObject) {
        n_assert_fail("skin", NGUI_CLIENTWINDOW_FILE, 0x6B);
    }
    if (defaultBrush.name.Get()[0] == '\0') {
        defaultBrush.name.Set("window");
    }

    nKernelServer_PushCwd_00404C30(this);
    refFormLayout.targetObject = (nGuiFormLayout*)nKernelServer_New_00404770("nguiformlayout", "layout");
    if (m_bCloseable) {
        refCloseButton.targetObject = (nGuiWidget*)nKernelServer_New_00404770("nguibutton", "CloseButton");
    }
    if (m_bResizable) {
        refSizeButton.targetObject = (nGuiWidget*)nKernelServer_New_00404770("nguibutton", "SizeButton");
    }
    refTitleBar.targetObject = (nGuiWidget*)nKernelServer_New_00404770("nguitextbutton", "TitleBar");
    nKernelServer_PopCwd_00405130();

    UpdateLayout(rect);
    nGuiWidget::OnShow();
}

// 0x006081D0 - OnHide (verified against decomp_006081d0.c)
void nGuiClientWindow::OnHide()
{
    nGuiServer::Instance()->UnregisterEventListener(this);

    if (refCloseButton.targetObject) {
        delete refCloseButton.targetObject;
        refCloseButton.targetObject = 0;
        if (refCloseButton.targetObject) {
            n_assert_fail("!this->refCloseButton.isvalid()", NGUI_CLIENTWINDOW_FILE, 0xBB);
        }
    }
    if (refSizeButton.targetObject) {
        delete refSizeButton.targetObject;
        refSizeButton.targetObject = 0;
        if (refSizeButton.targetObject) {
            n_assert_fail("!this->refSizeButton.isvalid()", NGUI_CLIENTWINDOW_FILE, 0xC0);
        }
    }
    if (refTitleBar.targetObject) {
        delete refTitleBar.targetObject;
        refTitleBar.targetObject = 0;
        if (refTitleBar.targetObject) {
            n_assert_fail("!this->refTitleBar.isvalid()", NGUI_CLIENTWINDOW_FILE, 0xC5);
        }
    }
    if (refFormLayout.targetObject) {
        delete refFormLayout.targetObject;
        refFormLayout.targetObject = 0;
        if (refFormLayout.targetObject) {
            n_assert_fail("!this->refFormLayout.isvalid()", NGUI_CLIENTWINDOW_FILE, 0xCA);
        }
    }
    nGuiWidget::OnHide();
}

// 0x00607A20 - OnRectChange
void nGuiClientWindow::OnRectChange(const nGuiRect& newRect)
{
    if (isShown) {
        UpdateLayout(newRect);
    }
    nGuiWidget::OnRectChange(newRect);
}

// 0x00607AC0 - OnEvent
void nGuiClientWindow::OnEvent(const nGuiEvent& ev)
{
    if (ev.type == 2 && refCloseButton.targetObject && ev.refWidget.targetObject == refCloseButton.targetObject) {
        Hide();
    }
    nGuiWidget::OnEvent(ev);
}

void nGuiClientWindow::UpdateLayout(const nGuiRect& newRect)
{
    if (refFormLayout.targetObject) {
        refFormLayout.targetObject->SetRect(newRect);
    }
}
