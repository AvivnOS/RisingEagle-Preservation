// nguiselectionbox_main.cc - Reconstructed from RisingEagle.exe (\Rising Eagle\code\nebula2\src\gui\nguiselectionbox_main.cc)
// Verified functions (vtable 0x0099C138, sizeof 0x3B0):
//   0x006C84F0 ~nGuiSelectionBox
//   0x006C7D00 OnShow
//   0x006C7E30 OnButtonDown
//   0x006C7F10 OnButtonUp
//   0x006C7FF0 OnEvent
//   0x006C82C0 OnFrame
#include "gui_widgets_extra.h"
#include <math.h>
#include <string.h>

#define NGUI_SELBOX_FILE "\\Rising Eagle\\code\\nebula2\\src\\gui\\nguiselectionbox_main.cc"

extern void nGuiSelectionBox_UpdateVisibleItems_006C8190(nGuiSelectionBox* box); // 0x006C8190 [?]

nGuiSelectionBox::nGuiSelectionBox()
{
    refBackground.targetObject = 0;
    memset(m_pad2D8, 0, sizeof(m_pad2D8));
    m_arrItemButtons.allocSize = 0;
    m_arrItemButtons.numElements = 0;
    m_arrItemButtons.growSize = 16;
    m_arrItemButtons.elements = 0;
    memset(m_pad304, 0, sizeof(m_pad304));
    m_iTopIndex = 0;
    m_iPad374 = 0;
    m_iSelectedIndex = -1;
    m_iPad37C = 0;
    refSlider.targetObject = 0;
    m_iPad390 = 0;
    m_bNeedsUpdate = false;
    m_bSelectionChanged = false;
    memset(m_pad396, 0, sizeof(m_pad396));
}

// 0x006C84F0 - ~nGuiSelectionBox (verified against decomp_006c84f0.c)
nGuiSelectionBox::~nGuiSelectionBox()
{
    refSlider.targetObject = 0;
    refBackground.targetObject = 0;
}

// 0x006C7D00 - OnShow (verified against decomp_006c7d00.c)
void nGuiSelectionBox::OnShow()
{
    nGuiServer* srv = nGuiServer::Instance();
    nGuiServer_SetRootWindowPath_007CDA60(srv, this);
    nKernelServer_PushCwd_00404C30(this);
    refBackground.targetObject = (nGuiLabel*)nKernelServer_New_00404770("nguilabel", "Background");
    if (!refBackground.targetObject) {
        n_assert_fail("Background.isvalid()", NGUI_SELBOX_FILE, 0x26);
    }
    nKernelServer_PopCwd_00405130();
    nGuiWidget::OnShow();
}

// 0x006C7E30 - OnButtonDown (verified verbatim against decomp_006c7e30.c)
bool nGuiSelectionBox::OnButtonDown(const nGuiVec2& pos)
{
    if (isShown) {
        for (int i = 0; i < m_arrItemButtons.numElements; ++i) {
            if (!m_arrItemButtons.elements || i < 0 || i >= m_arrItemButtons.numElements) {
                n_assert_fail("this->elements && (index >= 0) && (index < this->numElements)",
                              "../../code/nebula2/inc\\util/narray.h", 0x25C);
            }
            nGuiWidget* btn = m_arrItemButtons.elements[i].targetObject;
            if (!btn) {
                n_assert_fail("this->targetObject", "../../code/nebula2/inc\\kernel/nref.h", 0xCC);
            }
            btn->OnButtonDown(pos);
        }
        if (refSlider.targetObject) {
            refSlider.targetObject->OnButtonDown(pos);
        }
    }
    return true;
}

// 0x006C7F10 - OnButtonUp (verified verbatim against decomp_006c7f10.c)
bool nGuiSelectionBox::OnButtonUp(const nGuiVec2& pos)
{
    if (isShown) {
        for (int i = 0; i < m_arrItemButtons.numElements; ++i) {
            if (!m_arrItemButtons.elements || i < 0 || i >= m_arrItemButtons.numElements) {
                n_assert_fail("this->elements && (index >= 0) && (index < this->numElements)",
                              "../../code/nebula2/inc\\util/narray.h", 0x25C);
            }
            nGuiWidget* btn = m_arrItemButtons.elements[i].targetObject;
            if (!btn) {
                n_assert_fail("this->targetObject", "../../code/nebula2/inc\\kernel/nref.h", 0xCC);
            }
            btn->OnButtonUp(pos);
        }
        if (refSlider.targetObject) {
            refSlider.targetObject->OnButtonUp(pos);
        }
    }
    return true;
}

// 0x006C7FF0 - OnEvent (verified against decomp_006c7ff0.c)
void nGuiSelectionBox::OnEvent(const nGuiEvent& ev)
{
    if (ev.type == 0x0F && refSlider.targetObject) { // SliderChanged
        float raw = refSlider.targetObject->visibleRangeStart;
        int snapped = (int)floorf(raw + 0.5f);
        if (m_iTopIndex != snapped) {
            m_iTopIndex = snapped;
            m_bNeedsUpdate = true;
            if ((float)snapped != refSlider.targetObject->visibleRangeStart) {
                refSlider.targetObject->visibleRangeStart = (float)snapped;
                refSlider.targetObject->m_bLayoutDirty = true;
            }
        }
    } else if (ev.type == 2) {
        for (int i = 0; i < m_arrItemButtons.numElements; ++i) {
            if (ev.refWidget.targetObject == m_arrItemButtons.elements[i].targetObject) {
                m_iSelectedIndex = m_iTopIndex + i;
                m_bSelectionChanged = true;
                break;
            }
        }
    }
}

// 0x006C82C0 - OnFrame (verified verbatim against decomp_006c82c0.c)
void nGuiSelectionBox::OnFrame()
{
    nGuiWidget::OnFrame();
    if (m_bNeedsUpdate) {
        m_bNeedsUpdate = false;
        nGuiSelectionBox_UpdateVisibleItems_006C8190(this);
    }
    if (m_bSelectionChanged) {
        m_bSelectionChanged = false;
        nGuiEvent ev;
        ev.refWidget.targetObject = this;
        ev.type = 0x17; // SelectionChanged
        nGuiServer::Instance()->PutEvent(ev);
    }
}
