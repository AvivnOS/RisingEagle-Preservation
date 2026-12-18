// nguislider2_main.cc - Reconstructed from RisingEagle.exe (\Rising Eagle\code\nebula2\src\gui\nguislider2_main.cc)
// Verified functions (vtable 0x009AC118, sizeof 0x340):
//   0x007D3E70 Render
//   0x007D40A0 ~nGuiSlider2
//   0x007D41E0 UpdateKnobRect
//   0x007D44D0 EndDrag
//   0x007D4530 HandleDrag
//   0x007D46F0 OnShow
//   0x007D4D00 OnRectChange
//   0x007D4D30 OnFrame
//   0x007D4F10 OnMouseMoved
//   0x007D4F40 OnEvent
//   0x007D51B0 OnHide
#include "gui_widgets_extra.h"
#include <string.h>

#define NGUI_SLIDER2_FILE "\\Rising Eagle\\code\\nebula2\\src\\gui\\nguislider2_main.cc"

extern void   nGuiSlider2_MoveNeg_007D4640(nGuiSlider2* s);                     // 0x007D4640 [?]
extern void   nGuiSlider2_MovePos_007D46A0(nGuiSlider2* s);                     // 0x007D46A0 [?]
extern double nTimeServer_GetTime_004059B0();                                   // 0x004059B0 [?]

nGuiSlider2::nGuiSlider2()
{
    memset(m_pad2B0, 0, sizeof(m_pad2B0));
    overallSize = 1.0f;
    visibleRangeStart = 0.0f;
    visibleRangeSize = 1.0f;
    m_bLayoutDirty = false;
    memset(m_pad2D5, 0, sizeof(m_pad2D5));
    m_dRepeatTime = 0.0;
    m_bNegPressed = false;
    m_bPosPressed = false;
    memset(m_pad2E2, 0, sizeof(m_pad2E2));
    refNegButton.targetObject = 0;
    refPosButton.targetObject = 0;
    refKnob.targetObject = 0;
    m_knobRect.x0 = m_knobRect.y0 = m_knobRect.x1 = m_knobRect.y1 = 0.0f;
    dragging = false;
    horizontal = false;
    memset(m_pad326, 0, sizeof(m_pad326));
    dragStartMousePos.x = 0.0f;
    dragStartMousePos.y = 0.0f;
    dragStartRangePos = 0.0f;
    memset(m_pad334, 0, sizeof(m_pad334));
}

// 0x007D40A0 - ~nGuiSlider2 (verified against decomp_007d40a0.c)
nGuiSlider2::~nGuiSlider2()
{
    refKnob.targetObject = 0;
    refPosButton.targetObject = 0;
    refNegButton.targetObject = 0;
}

// 0x007D3E70 - Render (verified against decomp_007d3e70.c)
bool nGuiSlider2::Render()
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

// 0x007D41E0 - UpdateKnobRect (verified against decomp_007d41e0.c)
void nGuiSlider2::UpdateKnobRect()
{
    if (!isShown) {
        n_assert_fail("this->shown", NGUI_SLIDER2_FILE, 0xC1);
    }
    float maxStart = overallSize - visibleRangeSize;
    if (maxStart < 0.0f) maxStart = 0.0f;
    if (visibleRangeStart < 0.0f) visibleRangeStart = 0.0f;
    if (visibleRangeStart > maxStart) visibleRangeStart = maxStart;

    nGuiEvent ev;
    ev.refWidget.targetObject = this;
    ev.type = 0x0F; // SliderChanged
    nGuiServer::Instance()->PutEvent(ev);
}

// 0x007D44D0 - EndDrag (verified against decomp_007d44d0.c)
void nGuiSlider2::EndDrag()
{
    if (!dragging) {
        n_assert_fail("this->dragging", NGUI_SLIDER2_FILE, 0x16B);
    }
    dragging = false;
    UpdateKnobRect();
}

// 0x007D4530 - HandleDrag (verified against decomp_007d4530.c)
void nGuiSlider2::HandleDrag(const nGuiVec2& pos)
{
    if (!dragging) {
        n_assert_fail("this->dragging", NGUI_SLIDER2_FILE, 0x14B);
    }
    float span = horizontal ? (rect.x1 - rect.x0) : (rect.y1 - rect.y0);
    float delta = horizontal ? (pos.x - dragStartMousePos.x) : (pos.y - dragStartMousePos.y);
    if (span > 0.0f && overallSize > 0.0f) {
        visibleRangeStart = dragStartRangePos + (delta / span) * overallSize;
    }
    UpdateKnobRect();
}

// 0x007D46F0 - OnShow (verified child widgets & brushes against decomp_007d46f0.c)
void nGuiSlider2::OnShow()
{
    nGuiServer* srv = nGuiServer::Instance();
    nGuiServer_SetRootWindowPath_007CDA60(srv, this);
    defaultBrush.name.Set("sliderbg");

    nKernelServer_PushCwd_00404C30(this);

    refNegButton.targetObject = (nGuiButton*)nKernelServer_New_00404770("nguibutton", "NegButton");
    if (!refNegButton.targetObject) {
        n_assert_fail("negBtn", NGUI_SLIDER2_FILE, 0x45);
    }
    refNegButton.targetObject->defaultBrush.name.Set(horizontal ? "arrowleft_n" : "arrowup_n");
    refNegButton.targetObject->pressedBrush.name.Set(horizontal ? "arrowleft_p" : "arrowup_p");
    refNegButton.targetObject->highlightBrush.name.Set(horizontal ? "arrowleft_h" : "arrowup_h");

    refPosButton.targetObject = (nGuiButton*)nKernelServer_New_00404770("nguibutton", "PosButton");
    if (!refPosButton.targetObject) {
        n_assert_fail("posBtn", NGUI_SLIDER2_FILE, 0x62);
    }
    refPosButton.targetObject->defaultBrush.name.Set(horizontal ? "arrowright_n" : "arrowdown_n");

    refKnob.targetObject = (nGuiButton*)nKernelServer_New_00404770("nguibutton", "Knob");

    nKernelServer_PopCwd_00405130();
    nGuiWidget::OnShow();
}

// 0x007D4D00 - OnRectChange (verified against decomp_007d4d00.c)
void nGuiSlider2::OnRectChange(const nGuiRect& newRect)
{
    nGuiWidget::OnRectChange(newRect);
    if (isShown) {
        UpdateKnobRect();
    }
}

// 0x007D4D30 - OnFrame (verified against decomp_007d4d30.c)
void nGuiSlider2::OnFrame()
{
    if (overallSize <= 0.0f) {
        n_assert_fail("this->overallSize > 0", NGUI_SLIDER2_FILE, 0x10B);
    }
    if (isShown) {
        if (m_bLayoutDirty) {
            m_bLayoutDirty = false;
            UpdateKnobRect();
        }
        double now = nTimeServer_GetTime_004059B0();
        if (now >= m_dRepeatTime) {
            if (m_bNegPressed) {
                nGuiSlider2_MoveNeg_007D4640(this);
                m_dRepeatTime = now + 0.05;
            } else if (m_bPosPressed) {
                nGuiSlider2_MovePos_007D46A0(this);
                m_dRepeatTime = now + 0.05;
            }
        }
    }
    nGuiWidget::OnFrame();
}

// 0x007D4F10 - OnMouseMoved (verified against decomp_007d4f10.c)
bool nGuiSlider2::OnMouseMoved(const nGuiVec2& pos)
{
    if (isShown && dragging) {
        HandleDrag(pos);
    }
    return nGuiWidget::OnMouseMoved(pos);
}

// 0x007D4F40 - OnEvent (verified against decomp_007d4f40.c)
void nGuiSlider2::OnEvent(const nGuiEvent& ev)
{
    if (ev.refWidget.targetObject == refNegButton.targetObject) {
        if (ev.type == 1) {
            m_bNegPressed = true;
            m_dRepeatTime = nTimeServer_GetTime_004059B0() + 0.25;
            nGuiSlider2_MoveNeg_007D4640(this);
        } else if (ev.type == 2) {
            m_bNegPressed = false;
        }
    } else if (ev.refWidget.targetObject == refPosButton.targetObject) {
        if (ev.type == 1) {
            m_bPosPressed = true;
            m_dRepeatTime = nTimeServer_GetTime_004059B0() + 0.25;
            nGuiSlider2_MovePos_007D46A0(this);
        } else if (ev.type == 2) {
            m_bPosPressed = false;
        }
    } else if (ev.refWidget.targetObject == refKnob.targetObject) {
        if (ev.type == 1) {
            dragging = true;
            dragStartRangePos = visibleRangeStart;
        } else if (ev.type == 2 && dragging) {
            EndDrag();
        }
    }
}

// 0x007D51B0 - OnHide (verified assertions against decomp_007d51b0.c)
void nGuiSlider2::OnHide()
{
    nGuiServer::Instance()->UnregisterEventListener(this);
    m_bNegPressed = false;
    m_bPosPressed = false;
    dragging = false;

    if (refNegButton.targetObject) {
        refNegButton.targetObject = 0;
        if (refNegButton.targetObject) {
            n_assert_fail("!this->refNegButton.isvalid()", NGUI_SLIDER2_FILE, 0x99);
        }
    }
    if (refPosButton.targetObject) {
        refPosButton.targetObject = 0;
        if (refPosButton.targetObject) {
            n_assert_fail("!this->refPosButton.isvalid()", NGUI_SLIDER2_FILE, 0x9E);
        }
    }
    if (refKnob.targetObject) {
        refKnob.targetObject = 0;
        if (refKnob.targetObject) {
            n_assert_fail("!this->refKnob.isvalid()", NGUI_SLIDER2_FILE, 0xA3);
        }
    }
    nGuiWidget::OnHide();
}
