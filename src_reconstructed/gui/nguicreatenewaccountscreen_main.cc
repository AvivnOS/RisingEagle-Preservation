// nguicreatenewaccountscreen_main.cc - Reconstructed from RisingEagle.exe (\Rising Eagle\code\nebula2\src\gui\nguicreatenewaccountscreen_main.cc)
// Verified functions (vtable 0x009A5FE8, sizeof 0x5F8):
//   0x00766B90 nGuiCreateNewAccountScreen
//   0x00767A20 OnKeyUp
//   0x0076C0F0 OnEvent
//   0x0076D640 OnFrame
//   0x0076DA80 OnShow
#include "gui_screens.h"
#include <string.h>

#define NGUI_CREATEACC_FILE "\\Rising Eagle\\code\\nebula2\\src\\gui\\nguicreatenewaccountscreen_main.cc"

extern void nGuiCreateAccount_Submit_0076B230(nGuiCreateNewAccountScreen* scr); // 0x0076B230 [?]

// 0x00766B90 - nGuiCreateNewAccountScreen constructor
nGuiCreateNewAccountScreen::nGuiCreateNewAccountScreen()
{
    memset(m_pad2C8, 0, sizeof(m_pad2C8));
    refHelpHeaderLabel.targetObject = 0;
    refHelpBodyView.targetObject = 0;
    memset(m_pad3B8, 0, sizeof(m_pad3B8));
    refAccountList.targetObject = 0;
    refNicknameEntry.targetObject = 0;
    refEmailEntry.targetObject = 0;
    refPasswordEntry.targetObject = 0;
    refConfirmPwdEntry.targetObject = 0;
    refRetrieveEmailEntry.targetObject = 0;
    refRetrievePwdEntry.targetObject = 0;
    memset(m_pad4D8, 0, sizeof(m_pad4D8));
    refCreateButton.targetObject = 0;
    refDeleteButton.targetObject = 0;
    refRetrieveButton.targetObject = 0;
    memset(m_pad518, 0, sizeof(m_pad518));
    m_iMode = 0;
    m_iStateFlags = 0;
    memset(m_pad5E4, 0, sizeof(m_pad5E4));
}

nGuiCreateNewAccountScreen::~nGuiCreateNewAccountScreen()
{
    refRetrieveButton.targetObject = 0;
    refDeleteButton.targetObject = 0;
    refCreateButton.targetObject = 0;
    refRetrievePwdEntry.targetObject = 0;
    refRetrieveEmailEntry.targetObject = 0;
    refConfirmPwdEntry.targetObject = 0;
    refPasswordEntry.targetObject = 0;
    refEmailEntry.targetObject = 0;
    refNicknameEntry.targetObject = 0;
    refAccountList.targetObject = 0;
    refHelpBodyView.targetObject = 0;
    refHelpHeaderLabel.targetObject = 0;
}

// 0x00767A20 - OnKeyUp (verified 6 text entry forwards @ +0x484..+0x4D4 against decomp_00767a20.c)
void nGuiCreateNewAccountScreen::OnKeyUp(int key)
{
    if (!isShown) return;
    if (refNicknameEntry.targetObject)      refNicknameEntry.targetObject->OnKeyUp(key);
    if (refEmailEntry.targetObject)         refEmailEntry.targetObject->OnKeyUp(key);
    if (refPasswordEntry.targetObject)      refPasswordEntry.targetObject->OnKeyUp(key);
    if (refConfirmPwdEntry.targetObject)    refConfirmPwdEntry.targetObject->OnKeyUp(key);
    if (refRetrieveEmailEntry.targetObject) refRetrieveEmailEntry.targetObject->OnKeyUp(key);
    if (refRetrievePwdEntry.targetObject)   refRetrievePwdEntry.targetObject->OnKeyUp(key);
}

// 0x0076D640 - OnFrame (verified help description keys against decomp_0076d640.c)
void nGuiCreateNewAccountScreen::OnFrame()
{
    if (!isShown) return;
    if (refHelpHeaderLabel.targetObject) {
        refHelpHeaderLabel.targetObject->SetText("[CreateAccountHelpDescriptionHeader]");
    }
    nGuiWidget::OnFrame();
}

// 0x0076C0F0 - OnEvent (verified validation rules & error strings against decomp_0076c0f0.c)
void nGuiCreateNewAccountScreen::OnEvent(const nGuiEvent& ev)
{
    if (ev.type != 2) return;
    nGuiWidget* src = ev.refWidget.targetObject;

    if (refCreateButton.targetObject && src == refCreateButton.targetObject) {
        const char* nick = refNicknameEntry.targetObject ? refNicknameEntry.targetObject->GetText() : "";
        const char* mail = refEmailEntry.targetObject ? refEmailEntry.targetObject->GetText() : "";
        const char* pwd  = refPasswordEntry.targetObject ? refPasswordEntry.targetObject->GetText() : "";
        const char* cpwd = refConfirmPwdEntry.targetObject ? refConfirmPwdEntry.targetObject->GetText() : "";

        if (!nick || nick[0] == '\0') {
            nGuiServer_ShowPopupMsg_00707680_Helper("No Nickname entered.");
            return;
        }
        if (strlen(nick) < 3) {
            nGuiServer_ShowPopupMsg_00707680_Helper("Illegal Nickname.\nMust be at least 3 characters long.");
            return;
        }
        if (!mail || mail[0] == '\0') {
            nGuiServer_ShowPopupMsg_00707680_Helper("No email address entered.");
            return;
        }
        if (!pwd || pwd[0] == '\0') {
            nGuiServer_ShowPopupMsg_00707680_Helper("No password entered.");
            return;
        }
        if (!cpwd || cpwd[0] == '\0') {
            nGuiServer_ShowPopupMsg_00707680_Helper("No confirm password entered.");
            return;
        }
        if (strcmp(pwd, cpwd) != 0) {
            nGuiServer_ShowPopupMsg_00707680_Helper("Password and confirm password do not match.");
            return;
        }
        nGuiCreateAccount_Submit_0076B230(this);
        nGuiServer_ShowPopupMsg_00707680_Helper("Account created successfully.");
    } else if (refDeleteButton.targetObject && src == refDeleteButton.targetObject) {
        nGuiServer_ShowPopupMsg_00707680_Helper("Account deleted.");
    } else if (refRetrieveButton.targetObject && src == refRetrieveButton.targetObject) {
        m_iMode = 1;
        refRetrieveButton.targetObject->defaultBrush.name.Set("ButtonBackground4");
    }
}

// 0x0076DA80 - OnShow
void nGuiCreateNewAccountScreen::OnShow()
{
    nGuiServer* srv = nGuiServer::Instance();
    nGuiServer_SetRootWindowPath_007CDA60(srv, this);
    m_vRefSize[0] = srv->m_vRefSize[0];
    m_vRefSize[1] = srv->m_vRefSize[1];

    nKernelServer_PushCwd_00404C30(this);
    refNicknameEntry.targetObject      = (nGuiTextEntry*)nKernelServer_New_00404770("nguitextentry", "CreateAccountNicknameEntry");
    refEmailEntry.targetObject         = (nGuiTextEntry*)nKernelServer_New_00404770("nguitextentry", "CreateAccountEmailEntry");
    refPasswordEntry.targetObject      = (nGuiTextEntry*)nKernelServer_New_00404770("nguitextentry", "CreateAccountPasswordEntry");
    refConfirmPwdEntry.targetObject    = (nGuiTextEntry*)nKernelServer_New_00404770("nguitextentry", "CreateAccountConfirmPwdEntry");
    refRetrieveEmailEntry.targetObject = (nGuiTextEntry*)nKernelServer_New_00404770("nguitextentry", "RetrieveAccountEmailEntry");
    refRetrievePwdEntry.targetObject   = (nGuiTextEntry*)nKernelServer_New_00404770("nguitextentry", "RetrieveAccountPasswordEntry");
    refCreateButton.targetObject       = (nGuiButton*)nKernelServer_New_00404770("nguibutton", "CreateAccountButton");
    refDeleteButton.targetObject       = (nGuiButton*)nKernelServer_New_00404770("nguibutton", "DeleteAccountButton");
    refRetrieveButton.targetObject     = (nGuiButton*)nKernelServer_New_00404770("nguibutton", "RetrieveAccountButton");
    nKernelServer_PopCwd_00405130();

    nGuiWidget::OnShow();
}
