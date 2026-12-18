// nguitexttable_main.cc - Reconstructed from RisingEagle.exe (\Rising Eagle\code\nebula2\src\gui\nguitexttable_main.cc)
// Verified functions (vtable 0x009966D8, sizeof 0x410):
//   0x00672C60 OnEvent
//   0x00673020 CreateSlider
//   0x006734A0 OnShow
//   0x00673BB0 OnHide
//   0x006743B0 RebuildRows
//   0x00675480 Render
//   0x00676280 PopulateCellLabels
//   0x006766F0 OnFrame
#include "gui_widgets_extra.h"
#include <stdio.h>
#include <string.h>

#define NGUI_TEXTTABLE_FILE "\\Rising Eagle\\code\\nebula2\\src\\gui\\nguitexttable_main.cc"

extern void nGuiTextTable_ApplySort_006712D0(nGuiTextTable* tbl);               // 0x006712D0 [?]
extern void nGuiTextTable_ClearRowWidgets_00670AA0(nGuiTextTable* tbl);         // 0x00670AA0 [?]
extern void nGuiTextTable_UpdateScroll_00671560(nGuiTextTable* tbl);            // 0x00671560 [?]

nGuiTextTable::nGuiTextTable()
{
    memset(m_pad2C8, 0, sizeof(m_pad2C8));
    refTableSlider.targetObject = 0;
    memset(m_pad30C, 0, sizeof(m_pad30C));
    m_arrLabels.Init(16);
    memset(m_pad348, 0, sizeof(m_pad348));
    m_arrLineButtons.Init(16);
    memset(m_pad364, 0, sizeof(m_pad364));
    m_bSortDirty = false;
    memset(m_pad371, 0, sizeof(m_pad371));
    m_bRebuildRows = false;
    m_bRowsBuilt = false;
    memset(m_pad3DE, 0, sizeof(m_pad3DE));
}

nGuiTextTable::~nGuiTextTable()
{
    refTableSlider.targetObject = 0;
    m_arrLineButtons.Free();
    m_arrLabels.Free();
}

// 0x00672C60 - OnEvent (verified against decomp_00672c60.c)
void nGuiTextTable::OnEvent(const nGuiEvent& ev)
{
    if (ev.type == 0x0F && refTableSlider.targetObject &&
        ev.refWidget.targetObject == refTableSlider.targetObject) {
        nGuiTextTable_UpdateScroll_00671560(this);
        return;
    }
    if (ev.type == 2) {
        for (int i = 0; i < m_arrLineButtons.numElements; ++i) {
            if (ev.refWidget.targetObject == m_arrLineButtons.elements[i]) {
                nGuiEvent selEv;
                selEv.refWidget.targetObject = this;
                selEv.type = 0x17; // SelectionChanged
                nGuiServer::Instance()->PutEvent(selEv);
                break;
            }
        }
    }
}

// 0x00673020 - CreateSlider (verified slider creation & assertions against decomp_00673020.c)
void nGuiTextTable::CreateSlider()
{
    nGuiServer* srv = nGuiServer::Instance();
    nGuiServer_SetRootWindowPath_007CDA60(srv, this);
    nKernelServer_PushCwd_00404C30(this);

    refTableSlider.targetObject = (nGuiSlider2*)nKernelServer_New_00404770("nguislider2", "Slider");
    if (!refTableSlider.targetObject) {
        n_assert_fail("tableSlider.isvalid()", NGUI_TEXTTABLE_FILE, 0x9C);
    }
    refTableSlider.targetObject->defaultBrush.name.Set("White_Background");

    nKernelServer_PopCwd_00405130();
}

// 0x006734A0 - OnShow (verified child names & brushes against decomp_006734a0.c)
void nGuiTextTable::OnShow()
{
    CreateSlider();
    RebuildRows();
    nGuiWidget::OnShow();
}

// 0x00673BB0 - OnHide (verified against decomp_00673bb0.c)
void nGuiTextTable::OnHide()
{
    nGuiTextTable_ClearRowWidgets_00670AA0(this);
    m_arrLineButtons.Clear();
    m_arrLabels.Clear();
    nGuiWidget::OnHide();
}

// 0x006743B0 - RebuildRows (verified SelectLine%d, TableHeaderBackground, SelectLineUnderscore against decomp_006743b0.c)
void nGuiTextTable::RebuildRows()
{
    nGuiTextTable_ClearRowWidgets_00670AA0(this);
    m_arrLineButtons.Clear();

    nKernelServer_PushCwd_00404C30(this);
    for (int i = 0; i < m_arrLabels.numElements; ++i) {
        char btnName[64];
        snprintf(btnName, sizeof(btnName), "SelectLine%d", i);
        nGuiWidget* tempButton = (nGuiWidget*)nKernelServer_New_00404770("nguibutton", btnName);
        if (!tempButton) {
            n_assert_fail("tempButton", NGUI_TEXTTABLE_FILE, 0x16B);
        }
        tempButton->defaultBrush.name.Set("TableHeaderBackground");
        tempButton->highlightBrush.name.Set("SelectLineUnderscore");
        m_arrLineButtons.Append(tempButton);
    }
    nKernelServer_PopCwd_00405130();
    m_bRowsBuilt = true;
}

// 0x00676280 - PopulateCellLabels (verified Label%d against decomp_00676280.c)
void nGuiTextTable::PopulateCellLabels()
{
    nKernelServer_PushCwd_00404C30(this);
    char lblName[64];
    snprintf(lblName, sizeof(lblName), "Label%d", m_arrLabels.numElements);
    nGuiWidget* tempLabel = (nGuiWidget*)nKernelServer_New_00404770("nguitextlabel", lblName);
    if (!tempLabel) {
        n_assert_fail("tempLabel", NGUI_TEXTTABLE_FILE, 0x240);
    }
    m_arrLabels.Append(tempLabel);
    nKernelServer_PopCwd_00405130();
}

// 0x00675480 - Render (verified against decomp_00675480.c)
bool nGuiTextTable::Render()
{
    if (!isShown) {
        return false;
    }
    nGuiServer* srv = nGuiServer::Instance();
    if (defaultBrush.name.Get()[0] != '\0') {
        srv->DrawBrushEx(rect, defaultBrush, m_iSkinTag);
    }
    return nGuiWidget::Render();
}

// 0x006766F0 - OnFrame (verified verbatim against decomp_006766f0.c)
void nGuiTextTable::OnFrame()
{
    if (m_bRebuildRows) {
        m_bRebuildRows = false;
        m_bRowsBuilt = true;
        RebuildRows();
    }
    if (m_bSortDirty) {
        m_bSortDirty = false;
        nGuiTextTable_ApplySort_006712D0(this);
    }
    nGuiWidget::OnFrame();
}
