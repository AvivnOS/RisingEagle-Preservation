// nguicontrolsspeceficscreen_main.cc - Reconstructed from RisingEagle.exe (\Rising Eagle\code\nebula2\src\gui\nguicontrolsspeceficscreen_main.cc)
// Verified functions (vtable 0x009A70F0, sizeof 0x360):
//   0x00776A10 nGuiControlsSpeceficScreen
//   0x00775B90 OnButtonUp
//   0x00775CE0 OnRButtonUp
//   0x00775D80 OnChar
//   0x00777780 CreateBindLabel
//   0x00777A60 CreateBindButton
//   0x007798F0 OnEvent
//   0x0077A230 OnShow
#include "gui_screens.h"
#include <stdio.h>
#include <string.h>

#define NGUI_CTRLS_SPEC_FILE "\\Rising Eagle\\code\\nebula2\\src\\gui\\nguicontrolsspeceficscreen_main.cc"

extern void nGuiControls_AssignKey_007805A0(nGuiWidget* screen, int row, int keyCode); // 0x007805A0 [?]
extern void nGuiControlsSpec_ResetBinds_007756B0(nGuiControlsSpeceficScreen* scr);     // 0x007756B0 [?]

// 0x00776A10 - nGuiControlsSpeceficScreen constructor
nGuiControlsSpeceficScreen::nGuiControlsSpeceficScreen()
{
    refHeaderLabel.targetObject = 0;
    refKeyBindTable.targetObject = 0;
    refMouseBindWidget.targetObject = 0;
    memset(m_pad2F8, 0, sizeof(m_pad2F8));
    m_bCapturingKey = false;
    memset(m_pad30D, 0, sizeof(m_pad30D));
    m_iSelectedRow = -1;
    memset(m_pad344, 0, sizeof(m_pad344));
}

nGuiControlsSpeceficScreen::~nGuiControlsSpeceficScreen()
{
    refMouseBindWidget.targetObject = 0;
    refKeyBindTable.targetObject = 0;
    refHeaderLabel.targetObject = 0;
}

// 0x00775B90 - OnButtonUp (verified against decomp_00775b90.c)
bool nGuiControlsSpeceficScreen::OnButtonUp(const nGuiVec2& pos)
{
    if (m_bCapturingKey) {
        nGuiControls_AssignKey_007805A0(this, m_iSelectedRow, 0x01);
        m_bCapturingKey = false;
        return true;
    }
    return nGuiWidget::OnButtonUp(pos);
}

// 0x00775CE0 - OnRButtonUp (verified against decomp_00775ce0.c)
bool nGuiControlsSpeceficScreen::OnRButtonUp(const nGuiVec2& pos)
{
    if (m_bCapturingKey) {
        nGuiControls_AssignKey_007805A0(this, m_iSelectedRow, 0x02);
        m_bCapturingKey = false;
        return true;
    }
    return nGuiWidget::OnRButtonUp(pos);
}

// 0x00775D80 - OnChar (verified against decomp_00775d80.c)
bool nGuiControlsSpeceficScreen::OnChar(unsigned char c)
{
    if (m_bCapturingKey) {
        nGuiControls_AssignKey_007805A0(this, m_iSelectedRow, (int)c);
        m_bCapturingKey = false;
        return true;
    }
    return nGuiWidget::OnChar(c);
}

// 0x00777780 - CreateBindLabel (verified against decomp_00777780.c)
nGuiTextLabel* nGuiControlsSpeceficScreen::CreateBindLabel(const char* name, const char* fontName)
{
    char fullName[128];
    snprintf(fullName, sizeof(fullName), "nGuiControlsSpeceficScreen%s", name ? name : "");
    nGuiTextLabel* textLabel = (nGuiTextLabel*)nKernelServer_New_00404770("nguitextlabel", fullName);
    if (!textLabel) {
        n_assert_fail("textLabel.isvalid()", NGUI_CTRLS_SPEC_FILE, 0x1A2);
    }
    if (fontName) {
        textLabel->m_strFont.Set(fontName);
    }
    return textLabel;
}

// 0x00777A60 - CreateBindButton (verified against decomp_00777a60.c)
nGuiButton* nGuiControlsSpeceficScreen::CreateBindButton(const char* name, const char* fontName)
{
    char fullName[128];
    snprintf(fullName, sizeof(fullName), "nGuiControlsSpeceficScreen%sbutton", name ? name : "");
    nGuiButton* button = (nGuiButton*)nKernelServer_New_00404770("nguibutton", fullName);
    if (!button) {
        n_assert_fail("button", NGUI_CTRLS_SPEC_FILE, 0x1C0);
    }
    (void)fontName;
    return button;
}

// 0x007798F0 - OnEvent (verified against decomp_007798f0.c)
void nGuiControlsSpeceficScreen::OnEvent(const nGuiEvent& ev)
{
    if (ev.type == 2) {
        if (refKeyBindTable.targetObject && ev.refWidget.targetObject == refKeyBindTable.targetObject) {
            m_bCapturingKey = true;
            refKeyBindTable.targetObject->defaultBrush.name.Set("TableHeaderBackground");
        } else if (refMouseBindWidget.targetObject && ev.refWidget.targetObject == refMouseBindWidget.targetObject) {
            nGuiControlsSpec_ResetBinds_007756B0(this);
        }
    }
}

// 0x0077A230 - OnShow (verified action rows: [ControlsAccessIT], [ControlsDisconnectIT], [ControlsFireLeftWpn] against decomp_0077a230.c)
void nGuiControlsSpeceficScreen::OnShow()
{
    nGuiServer* srv = nGuiServer::Instance();
    nGuiServer_SetRootWindowPath_007CDA60(srv, this);
    m_vRefSize[0] = srv->m_vRefSize[0];
    m_vRefSize[1] = srv->m_vRefSize[1];

    nKernelServer_PushCwd_00404C30(this);

    refHeaderLabel.targetObject = (nGuiTextLabel*)nKernelServer_New_00404770("nguitextlabel", "nGuiControlsCommonScreentextLenheader");
    if (!refHeaderLabel.targetObject) {
        n_assert_fail("textLenheader.isvalid()", NGUI_CTRLS_SPEC_FILE, 0x3C);
    }
    refHeaderLabel.targetObject->m_strFont.Set("MenuFont3");

    nGuiTextLabel* accessIt = CreateBindLabel("AccessITD", "MenuFont3");
    accessIt->SetText("[ControlsAccessIT]");
    nGuiTextLabel* discIt = CreateBindLabel("DisconnectfromITD", "MenuFont3");
    discIt->SetText("[ControlsDisconnectIT]");
    nGuiTextLabel* fireLeft = CreateBindLabel("FireLeftWpnD", "MenuFont3");
    fireLeft->SetText("[ControlsFireLeftWpn]");

    nKernelServer_PopCwd_00405130();
    nGuiWidget::OnShow();
}
