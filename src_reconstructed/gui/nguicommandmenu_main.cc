// nguicommandmenu_main.cc - Reconstructed from RisingEagle.exe (\Rising Eagle\code\nebula2\src\gui\nguicommandmenu_main.cc)
// Verified functions (vtable 0x009A9238, sizeof 0x3C0, inherits nGuiFormLayout 0x2C8):
//   0x0079AC40 nGuiCommandMenu   0x00798E60 OnButtonDown  0x00798F40 OnButtonUp
//   0x0079A470 OnShow            0x00798500 OnFrame       0x0079A1C0 OnEvent
//   0x0079ADB0 AddCommand        0x0079B860 AddSupportCommand
#include "gui_hud.h"
#include <stdio.h>
#include <string.h>

#define NGUI_CMDMENU_FILE "\\Rising Eagle\\code\\nebula2\\src\\gui\\nguicommandmenu_main.cc"

// 0x0079AC40 - nGuiCommandMenu constructor
nGuiCommandMenu::nGuiCommandMenu()
{
    m_arrCommands.Init(16);
    memset(m_pad2DC, 0, sizeof(m_pad2DC));
    refWidgetBG.targetObject = 0;
    refBackground.targetObject = 0;
    refCancelButton.targetObject = 0;
    refCancelName.targetObject = 0;
    memset(m_pad344, 0, sizeof(m_pad344));
    m_iSelectedCommand = -1;
    memset(m_pad38C, 0, sizeof(m_pad38C));
}

nGuiCommandMenu::~nGuiCommandMenu()
{
    m_arrCommands.Free();
    refCancelName.targetObject = 0;
    refCancelButton.targetObject = 0;
    refBackground.targetObject = 0;
    refWidgetBG.targetObject = 0;
}

// 0x00798E60 - OnButtonDown (verified verbatim against decomp_00798e60.c)
bool nGuiCommandMenu::OnButtonDown(const nGuiVec2& pos)
{
    if (!isShown) {
        return false;
    }
    for (int i = 0; i < m_arrCommands.numElements; ++i) {
        if (!m_arrCommands.elements || i < 0 || i >= m_arrCommands.numElements) {
            n_assert_fail("this->elements && (index >= 0) && (index < this->numElements)",
                          "../../code/nebula2/inc\\util/narray.h", 0x168);
        }
        nGuiButton* btn = m_arrCommands.elements[i].command.targetObject;
        if (!btn) {
            n_assert_fail("this->targetObject", "../../code/nebula2/inc\\kernel/nref.h", 0xCC);
        }
        btn->OnButtonDown(pos);
    }
    if (refCancelButton.targetObject) {
        refCancelButton.targetObject->OnButtonDown(pos);
    }
    return true;
}

// 0x00798F40 - OnButtonUp (verified verbatim against decomp_00798f40.c)
bool nGuiCommandMenu::OnButtonUp(const nGuiVec2& pos)
{
    if (!isShown) {
        return false;
    }
    for (int i = 0; i < m_arrCommands.numElements; ++i) {
        if (!m_arrCommands.elements || i < 0 || i >= m_arrCommands.numElements) {
            n_assert_fail("this->elements && (index >= 0) && (index < this->numElements)",
                          "../../code/nebula2/inc\\util/narray.h", 0x168);
        }
        nGuiButton* btn = m_arrCommands.elements[i].command.targetObject;
        if (!btn) {
            n_assert_fail("this->targetObject", "../../code/nebula2/inc\\kernel/nref.h", 0xCC);
        }
        btn->OnButtonUp(pos);
    }
    if (refCancelButton.targetObject) {
        refCancelButton.targetObject->OnButtonUp(pos);
    }
    return true;
}

// 0x0079A470 - OnShow (verified child names, brushes & asserts against decomp_0079a470.c)
void nGuiCommandMenu::OnShow()
{
    nGuiServer* srv = nGuiServer::Instance();
    nGuiServer_SetRootWindowPath_007CDA60(srv, this);
    m_vRefSize[0] = srv->m_vRefSize[0];
    m_vRefSize[1] = srv->m_vRefSize[1];

    nKernelServer_PushCwd_00404C30(this);

    refWidgetBG.targetObject = (nGuiLabel*)nKernelServer_New_00404770("nguilabel", "WidgetBG");
    if (!refWidgetBG.targetObject) {
        n_assert_fail("WidgetBG.isvalid()", NGUI_CMDMENU_FILE, 0x27);
    }

    refBackground.targetObject = (nGuiLabel*)nKernelServer_New_00404770("nguilabel", "ComandMenuBackground");
    if (!refBackground.targetObject) {
        n_assert_fail("background.isvalid()", NGUI_CMDMENU_FILE, 0x2C);
    }

    refCancelButton.targetObject = (nGuiButton*)nKernelServer_New_00404770("nguibutton", "CommandMenuCancelButton");
    if (!refCancelButton.targetObject) {
        n_assert_fail("CancelCommand.command.isvalid()", NGUI_CMDMENU_FILE, 0x32);
    }
    refCancelButton.targetObject->defaultBrush.name.Set("SL_CommandTableButtonBackground");

    refCancelName.targetObject = (nGuiLabel*)nKernelServer_New_00404770("nguilabel", "CommandMenuCancelName");
    if (!refCancelName.targetObject) {
        n_assert_fail("CancelCommand.commandName.isvalid()", NGUI_CMDMENU_FILE, 0x3A);
    }
    refCancelName.targetObject->defaultBrush.name.Set("PL_CancelCommand");

    nKernelServer_PopCwd_00405130();
    nGuiWidget::OnShow();
}

// 0x00798500 - OnFrame (verified verbatim against decomp_00798500.c)
void nGuiCommandMenu::OnFrame()
{
    for (int i = 0; i < m_arrCommands.numElements; ++i) {
        if (!m_arrCommands.elements || i < 0 || i >= m_arrCommands.numElements) {
            n_assert_fail("this->elements && (index >= 0) && (index < this->numElements)",
                          "../../code/nebula2/inc\\util/narray.h", 0x168);
        }
        nGuiButton* btn = m_arrCommands.elements[i].command.targetObject;
        if (!btn) {
            n_assert_fail("this->targetObject", "../../code/nebula2/inc\\kernel/nref.h", 0xCC);
        }
        btn->OnFrame();
    }
    if (refCancelButton.targetObject) {
        refCancelButton.targetObject->OnFrame();
    }
}

// 0x0079A1C0 - OnEvent (verified verbatim against decomp_0079a1c0.c)
void nGuiCommandMenu::OnEvent(const nGuiEvent& ev)
{
    if (ev.type != 2) {
        return;
    }
    nGuiWidget* src = ev.refWidget.targetObject;
    bool matched = false;
    for (int i = 0; i < m_arrCommands.numElements; ++i) {
        nGuiButton* btn = m_arrCommands.elements[i].command.targetObject;
        if (btn && src == btn) {
            m_iSelectedCommand = i;
            matched = true;
            break;
        }
    }
    if (refCancelButton.targetObject && src == refCancelButton.targetObject) {
        m_iSelectedCommand = -1;
        matched = true;
    }
    if (matched) {
        nGuiEvent outEv;
        outEv.refWidget.targetObject = this;
        outEv.type = 0x17;
        nGuiServer::Instance()->PutEvent(outEv);
    }
}

// 0x0079ADB0 - AddCommand (verified child names, brushes & asserts against decomp_0079adb0.c)
void nGuiCommandMenu::AddCommand(const char* cmdBrush, const char* colorBrush, bool isPlatoonLeader)
{
    int idx = m_arrCommands.numElements;
    char nameBuf[64];

    nKernelServer_PushCwd_00404C30(this);

    sprintf(nameBuf, "MenuCommand%d", idx);
    nGuiButton* btn = (nGuiButton*)nKernelServer_New_00404770("nguibutton", nameBuf);
    if (!btn) {
        n_assert_fail("tempCpmmand.command.isvalid()", NGUI_CMDMENU_FILE, 0xFA);
    }
    btn->defaultBrush.name.Set(isPlatoonLeader ? "PL_CommandTableButtonBackground" : "SL_CommandTableButtonBackground");

    sprintf(nameBuf, "MenuCommandColor%d", idx);
    nGuiLabel* infoLbl = (nGuiLabel*)nKernelServer_New_00404770("nguilabel", nameBuf);
    if (!infoLbl) {
        n_assert_fail("tempCpmmand.commandInfoC.isvalid()", NGUI_CMDMENU_FILE, 0x110);
    }
    infoLbl->defaultBrush.name.Set(colorBrush ? colorBrush : (isPlatoonLeader ? "PL_ButtonColor" : "SL_ButtonColor"));

    sprintf(nameBuf, "MenuCommandName%d", idx);
    nGuiLabel* nameLbl = (nGuiLabel*)nKernelServer_New_00404770("nguilabel", nameBuf);
    if (!nameLbl) {
        n_assert_fail("tempCpmmand.commandName.isvalid()", NGUI_CMDMENU_FILE, 0x11A);
    }
    if (cmdBrush) {
        nameLbl->defaultBrush.name.Set(cmdBrush);
    }

    nKernelServer_PopCwd_00405130();
    // UNVERIFIED: per-entry rect attachment & array append into m_arrCommands
}

// 0x0079B860 - AddSupportCommand (verified against decomp_0079b860.c)
void nGuiCommandMenu::AddSupportCommand(const char* supportBrush, bool isPlatoonLeader)
{
    int idx = m_arrCommands.numElements;
    char nameBuf[64];

    nKernelServer_PushCwd_00404C30(this);

    sprintf(nameBuf, "MenuSupport%d", idx);
    nGuiLabel* nameLbl = (nGuiLabel*)nKernelServer_New_00404770("nguilabel", nameBuf);
    if (!nameLbl) {
        n_assert_fail("tempCpmmand.commandName.isvalid()", NGUI_CMDMENU_FILE, 0x180);
    }
    if (supportBrush) {
        nameLbl->defaultBrush.name.Set(supportBrush);
    }

    sprintf(nameBuf, "SupportMenuCommand%d", idx);
    nGuiButton* btn = (nGuiButton*)nKernelServer_New_00404770("nguibutton", nameBuf);
    if (!btn) {
        n_assert_fail("tempCpmmand.command.isvalid()", NGUI_CMDMENU_FILE, 0x18B);
    }
    btn->defaultBrush.name.Set(isPlatoonLeader ? "PL_CommandTableButtonBackground" : "SL_CommandTableButtonBackground");

    sprintf(nameBuf, "SupportLeftMenuCommand%d", idx);
    nGuiWidget* leftLbl = (nGuiWidget*)nKernelServer_New_00404770("nguifontlabel", nameBuf);
    if (!leftLbl) {
        n_assert_fail("tempCpmmand.commandInfoS.isvalid()", NGUI_CMDMENU_FILE, 0x1A3);
    }

    nKernelServer_PopCwd_00405130();
    // UNVERIFIED: support cooldown counter binding & array append into m_arrCommands
}
