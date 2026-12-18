// nguislider_main.cc - Reconstructed from RisingEagle.exe (\Rising Eagle\code\nebula2\src\gui\nguislider_main.cc)
// Verified functions:
//   0x0067A7D0 ~nGuiSlider
//   0x0067AB00 OnButtonDown
//   0x0067AB40 HandleDrag
//   0x0067ACD0 EndDrag
//   0x0067AE60 OnMouseMoved
//   0x0067AE90 OnButtonUp
//   0x0067AF20 OnEvent
//   0x0067AF90 OnShow
#include "gui_widgets.h"
#include <string.h>

#define NGUI_SLIDER_FILE "\\Rising Eagle\\code\\nebula2\\src\\gui\\nguislider_main.cc"

nGuiSlider::nGuiSlider()
{
    memset(m_pad2C8, 0, sizeof(m_pad2C8));
    m_fMinVal = 0.0f;
    m_fMaxVal = 1.0f;
    m_fRange = 1.0f;
    m_fValue = 0.0f;
    m_fField300 = 0.0f;
    m_fDragStartVal = 0.0f;
    memset(m_pad308, 0, sizeof(m_pad308));
    refKnob.targetObject = 0;
    memset(m_pad328, 0, sizeof(m_pad328));
    m_fDragStartX = 0.0f;
    m_fDragStartY = 0.0f;
    m_fTrackMin = 0.0f;
    m_fTrackY0 = 0.0f;
    m_fTrackMax = 1.0f;
    memset(m_pad344, 0, sizeof(m_pad344));
    dragging = false;
    m_bKnobPressed = false;
    memset(m_pad356, 0, sizeof(m_pad356));
}

// 0x0067A7D0 - destructor
nGuiSlider::~nGuiSlider()
{
    refKnob.targetObject = 0;
}

// 0x0067A8C0 - UpdateKnobLayout [UNVERIFIED]
void nGuiSlider::UpdateKnobLayout() {}

// 0x0067AB00 - OnButtonDown
bool nGuiSlider::OnButtonDown(const nGuiVec2& pos)
{
    if (!isShown) return false;
    return nGuiWidget::OnButtonDown(pos);
}

// 0x0067AB40 - HandleDrag (verified verbatim against decomp_0067ab40.c)
void nGuiSlider::HandleDrag(const nGuiVec2& mousePos)
{
    if (!dragging) {
        n_assert_fail("this->dragging", NGUI_SLIDER_FILE, 0x123);
    }
    float trackLen = m_fTrackMax - m_fTrackMin;
    const float eps = 1e-4f;
    if (trackLen >= eps) {
        float denom = (trackLen > 1.0f) ? 1.0f : trackLen;
        float v = ((mousePos.x - m_fDragStartX) / denom) * m_fRange + m_fDragStartVal;
        if (v > m_fMaxVal) v = m_fMaxVal;
        if (v < m_fMinVal) v = m_fMinVal;
        m_fValue = v;
        UpdateKnobLayout();

        nGuiEvent ev;
        ev.refWidget.targetObject = this;
        ev.type = 0x0F; // SliderChanged
        nGuiServer::Instance()->PutEvent(ev);
    }
}

// 0x0067ACD0 - EndDrag (verified verbatim against decomp_0067acd0.c)
void nGuiSlider::EndDrag()
{
    if (!dragging) {
        n_assert_fail("this->dragging", NGUI_SLIDER_FILE, 0x14D);
    }
    dragging = false;

    nGuiEvent ev;
    ev.refWidget.targetObject = this;
    ev.type = 0x10; // SliderReleased
    nGuiServer::Instance()->PutEvent(ev);
}

// 0x0067AE60 - OnMouseMoved
bool nGuiSlider::OnMouseMoved(const nGuiVec2& pos)
{
    if (dragging) {
        HandleDrag(pos);
        return true;
    }
    return nGuiWidget::OnMouseMoved(pos);
}

// 0x0067AE90 - OnButtonUp
bool nGuiSlider::OnButtonUp(const nGuiVec2& pos)
{
    if (!isShown) return false;
    if (dragging) {
        EndDrag();
    }
    m_bKnobPressed = false;
    return nGuiWidget::OnButtonUp(pos);
}

// 0x0067AF20 - OnEvent
void nGuiSlider::OnEvent(const nGuiEvent& ev)
{
    if (refKnob.targetObject && ev.refWidget.targetObject == refKnob.targetObject) {
        if (ev.type == 2 && dragging) {
            EndDrag();
        }
    }
    nGuiWidget::OnEvent(ev);
}

// 0x0067AF90 - OnShow
void nGuiSlider::OnShow()
{
    nGuiServer* srv = nGuiServer::Instance();
    nGuiServer_SetRootWindowPath_007CDA60(srv, this);
    if (!refKnob.targetObject) {
        nKernelServer_PushCwd_00404C30(this);
        refKnob.targetObject = (nGuiButton*)nKernelServer_New_00404770("nguibutton", "Knob");
        nKernelServer_PopCwd_00405130();
    }
    UpdateKnobLayout();
    nGuiWidget::OnShow();
}
