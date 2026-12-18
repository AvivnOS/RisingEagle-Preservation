// nguicontrolscommonscreen_main.cc - Reconstructed from RisingEagle.exe (\Rising Eagle\code\nebula2\src\gui\nguicontrolscommonscreen_main.cc)
// Verified functions (vtable 0x009A8038, sizeof 0x460):
//   0x0078A5D0 nGuiControlsCommonScreen
//   0x00789440 OnButtonUp
//   0x00789660 OnRButtonUp
//   0x00789700 OnChar
//   0x0078BAB0 CreateBindLabel
//   0x0078BD90 CreateBindButton
//   0x0078DBA0 OnEvent
//   0x0078E740 OnShow
#include "gui_screens.h"
#include <stdio.h>
#include <string.h>

#define NGUI_CTRLS_COMMON_FILE "\\Rising Eagle\\code\\nebula2\\src\\gui\\nguicontrolscommonscreen_main.cc"

extern void nGuiControls_AssignKey_007805A0(nGuiWidget* screen, int row, int keyCode); // 0x007805A0 [?]
extern void nGuiControls_SaveUserInput_0078DBA0_Helper(const char* path);              // [?]

// 0x0078A5D0 - nGuiControlsCommonScreen constructor
nGuiControlsCommonScreen::nGuiControlsCommonScreen()
{
    memset(m_pad2C8, 0, sizeof(m_pad2C8));
    refKeyBindTable.targetObject = 0;
    refMouseBindWidget.targetObject = 0;
    memset(m_pad3F8, 0, sizeof(m_pad3F8));
    m_bCapturingKey = false;
    memset(m_pad40D, 0, sizeof(m_pad40D));
    m_iSelectedRow = -1;
    memset(m_pad444, 0, sizeof(m_pad444));
}

nGuiControlsCommonScreen::~nGuiControlsCommonScreen()
{
    refMouseBindWidget.targetObject = 0;
    refKeyBindTable.targetObject = 0;
}

// 0x00789440 - OnButtonUp (verified against decomp_00789440.c)
bool nGuiControlsCommonScreen::OnButtonUp(const nGuiVec2& pos)
{
    if (m_bCapturingKey) {
        nGuiControls_AssignKey_007805A0(this, m_iSelectedRow, 0x01); // LMB
        m_bCapturingKey = false;
        return true;
    }
    return nGuiWidget::OnButtonUp(pos);
}

// 0x00789660 - OnRButtonUp (verified against decomp_00789660.c)
bool nGuiControlsCommonScreen::OnRButtonUp(const nGuiVec2& pos)
{
    if (m_bCapturingKey) {
        nGuiControls_AssignKey_007805A0(this, m_iSelectedRow, 0x02); // RMB
        m_bCapturingKey = false;
        return true;
    }
    return nGuiWidget::OnRButtonUp(pos);
}

// 0x00789700 - OnChar (verified against decomp_00789700.c)
bool nGuiControlsCommonScreen::OnChar(unsigned char c)
{
    if (m_bCapturingKey) {
        nGuiControls_AssignKey_007805A0(this, m_iSelectedRow, (int)c);
        m_bCapturingKey = false;
        return true;
    }
    return nGuiWidget::OnChar(c);
}

// 0x0078BAB0 - CreateBindLabel (verified against decomp_0078bab0.c)
nGuiTextLabel* nGuiControlsCommonScreen::CreateBindLabel(const char* name, const char* fontName)
{
    char fullName[128];
    snprintf(fullName, sizeof(fullName), "nGuiControlsCommonScreen%s", name ? name : "");
    nGuiTextLabel* textLabel = (nGuiTextLabel*)nKernelServer_New_00404770("nguitextlabel", fullName);
    if (!textLabel) {
        n_assert_fail("textLabel.isvalid()", NGUI_CTRLS_COMMON_FILE, 0x1A2);
    }
    if (fontName) {
        textLabel->m_strFont.Set(fontName);
    }
    return textLabel;
}

// 0x0078BD90 - CreateBindButton (verified against decomp_0078bd90.c)
nGuiButton* nGuiControlsCommonScreen::CreateBindButton(const char* name, const char* fontName)
{
    char fullName[128];
    snprintf(fullName, sizeof(fullName), "nGuiControlsCommonScreen%sbutton", name ? name : "");
    nGuiButton* button = (nGuiButton*)nKernelServer_New_00404770("nguibutton", fullName);
    if (!button) {
        n_assert_fail("button", NGUI_CTRLS_COMMON_FILE, 0x1C0);
    }
    (void)fontName;
    return button;
}

// 0x0078DBA0 - OnEvent (verified home:bin/userinput.n2 & home:bin/stdinput.tcl save/reset against decomp_0078dba0.c)
void nGuiControlsCommonScreen::OnEvent(const nGuiEvent& ev)
{
    if (ev.type == 2) {
        if (refKeyBindTable.targetObject && ev.refWidget.targetObject == refKeyBindTable.targetObject) {
            m_bCapturingKey = true;
        } else if (refMouseBindWidget.targetObject && ev.refWidget.targetObject == refMouseBindWidget.targetObject) {
            nGuiControls_SaveUserInput_0078DBA0_Helper("home:bin/userinput.n2");
        }
    }
}

// 0x0078E740 - OnShow
void nGuiControlsCommonScreen::OnShow()
{
    nGuiServer* srv = nGuiServer::Instance();
    nGuiServer_SetRootWindowPath_007CDA60(srv, this);
    m_vRefSize[0] = srv->m_vRefSize[0];
    m_vRefSize[1] = srv->m_vRefSize[1];
    nGuiWidget::OnShow();
}
