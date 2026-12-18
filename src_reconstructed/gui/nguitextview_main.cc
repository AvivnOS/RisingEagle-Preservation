// nguitextview_main.cc - Reconstructed from RisingEagle.exe (\Rising Eagle\code\nebula2\src\gui\nguitextview_main.cc)
// Verified functions (vtable 0x009964E8, sizeof 0x3E8):
//   0x0066CCA0 OnButtonUp
//   0x0066CF00 OnHide
//   0x0066CF80 OnButtonDown
//   0x0066D160 OnEvent
//   0x0066E8B0 OnShow
//   0x0066EA10 OnRectChange
//   0x0066EAF0 ScrollDown
//   0x0066EC10 OnFrame
//   0x006702A0 Render
#include "gui_widgets_extra.h"
#include <math.h>
#include <string.h>

#define NGUI_TEXTVIEW_FILE "\\Rising Eagle\\code\\nebula2\\src\\gui\\nguitextview_main.cc"

extern int  nGuiTextView_GetNumVisibleLines_0066DD20(nGuiTextView* view);       // 0x0066DD20 [?]
extern int  nGuiTextView_GetTotalLines_0066DD60(nGuiTextView* view);            // [?]
extern void nGuiTextView_UpdateSlider_0066E6E0(nGuiTextView* view);             // 0x0066E6E0 [?]
extern void nGuiTextView_SyncScrollBar_0066DDB0(nGuiTextView* view);            // 0x0066DDB0 [?]
extern bool nInputServer_GetButton_005416E0(const char* name);                  // 0x005416E0 [?]

nGuiTextView::nGuiTextView()
{
    m_refFont.targetObject = 0;
    refSlider.targetObject = 0;
    m_pCaptureWidget = 0;
    memset(m_pad300, 0, sizeof(m_pad300));
    m_bSelectionEnabled = false;
    memset(m_pad341, 0, sizeof(m_pad341));
    m_iTopLine = 0;
    memset(m_pad348, 0, sizeof(m_pad348));
    m_fSliderWidth = 0.02f;
    m_bFlag3A0 = false;
    m_bFontDirty = true;
    memset(m_pad3A2, 0, sizeof(m_pad3A2));
}

nGuiTextView::~nGuiTextView()
{
    refSlider.targetObject = 0;
    m_refFont.targetObject = 0;
}

// 0x0066CCA0 - OnButtonUp (verified against decomp_0066cca0.c)
bool nGuiTextView::OnButtonUp(const nGuiVec2& pos)
{
    if (isShown && m_pCaptureWidget) {
        m_pCaptureWidget->SetEnabled(false);
    }
    return nGuiWidget::OnButtonUp(pos);
}

// 0x0066CF00 - OnHide (verified verbatim against decomp_0066cf00.c)
void nGuiTextView::OnHide()
{
    nGuiServer::Instance()->UnregisterEventListener(this);
    if (!refSlider.targetObject) {
        n_assert_fail("this->targetObject", "../../code/nebula2/inc\\kernel/nref.h", 0xCC);
    }
    refSlider.targetObject->OnHide();
    refSlider.targetObject->isShown = false;
    nGuiWidget::OnHide();
}

// 0x0066CF80 - OnButtonDown (verified against decomp_0066cf80.c)
bool nGuiTextView::OnButtonDown(const nGuiVec2& pos)
{
    if (!isShown || !Inside(pos)) {
        return false;
    }
    if (m_bSelectionEnabled && refSlider.targetObject &&
        refSlider.targetObject->isShown && refSlider.targetObject->Inside(pos)) {
        return nGuiWidget::OnButtonDown(pos);
    }
    return nGuiWidget::OnButtonDown(pos);
}

// 0x0066D160 - OnEvent (verified against decomp_0066d160.c)
void nGuiTextView::OnEvent(const nGuiEvent& ev)
{
    if (!refSlider.targetObject) {
        n_assert_fail("this->targetObject", "../../code/nebula2/inc\\kernel/nref.h", 0xAA);
    }
    if (ev.refWidget.targetObject == refSlider.targetObject && ev.type == 0x0F) {
        m_iTopLine = (int)floorf(refSlider.targetObject->visibleRangeStart + 0.5f);
    }
}

// 0x0066E8B0 - OnShow (verified child slider creation against decomp_0066e8b0.c)
void nGuiTextView::OnShow()
{
    nGuiServer* srv = nGuiServer::Instance();
    nGuiServer_SetRootWindowPath_007CDA60(srv, this);
    nKernelServer_PushCwd_00404C30(this);
    refSlider.targetObject = (nGuiSlider2*)nKernelServer_New_00404770("nguislider2", "slider");
    nKernelServer_PopCwd_00405130();
    nGuiTextView_UpdateSlider_0066E6E0(this);
    nGuiWidget::OnShow();
}

// 0x0066EA10 - OnRectChange (verified verbatim against decomp_0066ea10.c)
void nGuiTextView::OnRectChange(const nGuiRect& newRect)
{
    nGuiFormLayout::OnRectChange(newRect);

    nGuiRect sliderRect;
    sliderRect.x0 = newRect.x1 - m_fSliderWidth;
    sliderRect.y0 = newRect.y0;
    sliderRect.x1 = newRect.x1;
    sliderRect.y1 = newRect.y1;

    if (!refSlider.targetObject) {
        OnShow();
        if (!refSlider.targetObject) {
            n_assert_fail("this->targetObject", "../../code/nebula2/inc\\kernel/nref.h", 0xCC);
        }
    }
    refSlider.targetObject->OnShow();
    refSlider.targetObject->OnRectChange(sliderRect);

    if (isShown) {
        nGuiTextView_UpdateSlider_0066E6E0(this);
    }
}

// 0x0066EAF0 - ScrollDown (verified verbatim against decomp_0066eaf0.c)
void nGuiTextView::ScrollDown(int numLines)
{
    if (numLines < 1) {
        n_assert_fail("numLines > 0", NGUI_TEXTVIEW_FILE, 0x1B2);
    }
    m_iTopLine += numLines;
    int visible = nGuiTextView_GetNumVisibleLines_0066DD20(this);
    int total = nGuiTextView_GetTotalLines_0066DD60(this);
    if (m_iTopLine + visible > total) {
        m_iTopLine = total - visible;
        if (m_iTopLine < 0) {
            m_iTopLine = 0;
        }
    }
    nGuiTextView_UpdateSlider_0066E6E0(this);
}

// 0x0066EC10 - OnFrame (verified ScrollUp/ScrollDown handling against decomp_0066ec10.c)
void nGuiTextView::OnFrame()
{
    if (!isShown) {
        return;
    }
    if (hasFocus) {
        if (nInputServer_GetButton_005416E0("ScrollUp")) {
            ScrollDown(3);
        } else if (nInputServer_GetButton_005416E0("ScrollDown")) {
            m_iTopLine -= 3;
            if (m_iTopLine < 0) {
                m_iTopLine = 0;
            }
            nGuiTextView_UpdateSlider_0066E6E0(this);
        }
    }
    if (refSlider.targetObject) {
        nGuiTextView_SyncScrollBar_0066DDB0(this);
    }
    nGuiWidget::OnFrame();
}

// 0x006702A0 - Render (verified against decomp_006702a0.c)
bool nGuiTextView::Render()
{
    if (!isShown) {
        return false;
    }
    if (m_bFontDirty) {
        m_bFontDirty = false;
    }
    nGuiServer* srv = nGuiServer::Instance();
    if (defaultBrush.name.Get()[0] != '\0') {
        srv->DrawBrushEx(rect, defaultBrush, m_iSkinTag);
    }
    return nGuiWidget::Render();
}
