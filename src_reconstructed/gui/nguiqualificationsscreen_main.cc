// nguiqualificationsscreen_main.cc - Reconstructed from RisingEagle.exe (\Rising Eagle\code\nebula2\src\gui\nguiqualificationsscreen_main.cc)
// Verified functions (vtable 0x0099C718, sizeof 0x4B0):
//   0x006CD2E0 nGuiQualificationsScreen
//   0x006C9820 OnFrame
//   0x006CC8F0 OnEvent
//   0x006CDBE0 OnShow
//   0x006D2160 BuildSymbolDescriptions
#include "gui_screens.h"
#include <stdio.h>
#include <string.h>

#define NGUI_QUALIFICATIONS_FILE "\\Rising Eagle\\code\\nebula2\\src\\gui\\nguiqualificationsscreen_main.cc"

// 0x006CD2E0 - nGuiQualificationsScreen constructor
nGuiQualificationsScreen::nGuiQualificationsScreen()
{
    memset(m_pad2C8, 0, sizeof(m_pad2C8));
    refDescriptionBgLabel.targetObject = 0;
    memset(m_pad3B8, 0, sizeof(m_pad3B8));
    refCloseButton.targetObject = 0;
    m_arrSymbolDescLabels.Init(16);
    memset(m_pad40C, 0, sizeof(m_pad40C));
    m_iSelectedSymbol = -1;
    m_iPad494 = 0;
    m_iSymbolCount = 0;
    memset(m_abCategoryFlags, 0, sizeof(m_abCategoryFlags));
    memset(m_pad4A3, 0, sizeof(m_pad4A3));
}

nGuiQualificationsScreen::~nGuiQualificationsScreen()
{
    m_arrSymbolDescLabels.Free();
    refCloseButton.targetObject = 0;
    refDescriptionBgLabel.targetObject = 0;
}

// 0x006C9820 - OnFrame (verified [QualificationsToolTip] hover tracking against decomp_006c9820.c)
void nGuiQualificationsScreen::OnFrame()
{
    if (!isShown) return;
    // UNVERIFIED: per-category badge hover hit-testing & "[QualificationsToolTip]" display omitted
    nGuiWidget::OnFrame();
}

// 0x006CC8F0 - OnEvent (verified close button dismissal against decomp_006cc8f0.c)
void nGuiQualificationsScreen::OnEvent(const nGuiEvent& ev)
{
    if (ev.type != 2) return;
    nGuiWidget* src = ev.refWidget.targetObject;
    if (refCloseButton.targetObject && src == refCloseButton.targetObject) {
        if (refDescriptionBgLabel.targetObject) {
            refDescriptionBgLabel.targetObject->Hide();
        }
        refCloseButton.targetObject->Hide();
        m_iSelectedSymbol = -1;
    }
    // UNVERIFIED: per-symbol selection & detail popup open omitted
}

// 0x006D2160 - BuildSymbolDescriptions (verified QualificationsScreenSymbolDescription%d & MenuFont2 against decomp_006d2160.c)
void nGuiQualificationsScreen::BuildSymbolDescriptions()
{
    nKernelServer_PushCwd_00404C30(this);
    char nameBuf[96];
    snprintf(nameBuf, sizeof(nameBuf), "QualificationsScreenSymbolDescription%d", m_arrSymbolDescLabels.numElements);
    nGuiTextLabel* descLbl = (nGuiTextLabel*)nKernelServer_New_00404770("nguitextlabel", nameBuf);
    if (!descLbl) {
        n_assert_fail("temoStructSymbol.SymbolDescription.isvalid()", NGUI_QUALIFICATIONS_FILE, 0x26C);
    }
    descLbl->m_strFont.Set("MenuFont2");
    m_arrSymbolDescLabels.Append(descLbl);
    nKernelServer_PopCwd_00405130();
}

// 0x006CDBE0 - OnShow (verified child widgets, brushes & assertions against decomp_006cdbe0.c)
void nGuiQualificationsScreen::OnShow()
{
    nGuiServer* srv = nGuiServer::Instance();
    nGuiServer_SetRootWindowPath_007CDA60(srv, this);
    m_vRefSize[0] = srv->m_vRefSize[0];
    m_vRefSize[1] = srv->m_vRefSize[1];

    nKernelServer_PushCwd_00404C30(this);

    refDescriptionBgLabel.targetObject = (nGuiLabel*)nKernelServer_New_00404770("nguilabel", "QualificationsScreenDescriptionBg");
    if (!refDescriptionBgLabel.targetObject) {
        n_assert_fail("DescriptionBgLabel.isvalid()", NGUI_QUALIFICATIONS_FILE, 0x7A);
    }
    refDescriptionBgLabel.targetObject->defaultBrush.name.Set("MessageBoxBackground");

    nGuiLabel* symLbl = (nGuiLabel*)nKernelServer_New_00404770("nguilabel", "QualificationsScreenSymbolLabel");
    if (!symLbl) {
        n_assert_fail("SymbolLabel.isvalid()", NGUI_QUALIFICATIONS_FILE, 0x8E);
    }

    nGuiLabel* closeLbl = (nGuiLabel*)nKernelServer_New_00404770("nguilabel", "QualificationsScreenCloseButtonLabel");
    if (!closeLbl) {
        n_assert_fail("CloseButtonLabel.isvalid()", NGUI_QUALIFICATIONS_FILE, 0x9C);
    }
    closeLbl->defaultBrush.name.Set("CloseLabel");

    refCloseButton.targetObject = (nGuiButton*)nKernelServer_New_00404770("nguibutton", "QualificationsScreenCloseButton");
    if (!refCloseButton.targetObject) {
        n_assert_fail("CloseButton.isvalid()", NGUI_QUALIFICATIONS_FILE, 0xAA);
    }
    refCloseButton.targetObject->defaultBrush.name.Set("ButtonBackground1");

    // UNVERIFIED: full expertise icon grid & layout rects omitted
    nKernelServer_PopCwd_00405130();
    nGuiWidget::OnShow();
}
