// nguidragbox_main.cc - Reconstructed from RisingEagle.exe (\Rising Eagle\code\nebula2\src\gui\nguidragbox_main.cc)
// Verified functions (vtable 0x009AC6F0, sizeof 0x2D8):
//   0x007DC5B0 nGuiDragBox
//   0x007DC1F0 OnShow
//   0x007DC230 OnHide
//   0x007DC270 OnButtonDown
//   0x007DC2B0 Render
//   0x007DC3B0 UpdateDragBox
//   0x007DC650 OnRButtonDown
//   0x007DC6D0 OnMouseMoved
//   0x007DC790 OnButtonUp
#include "gui_widgets_extra.h"

#define NGUI_DRAGBOX_FILE "\\Rising Eagle\\code\\nebula2\\src\\gui\\nguidragbox_main.cc"

// 0x007DC5B0 - nGuiDragBox constructor (verified verbatim against decomp_007dc600.c)
nGuiDragBox::nGuiDragBox()
{
    m_fDragThreshold = 0.029296875f; // 0x3CF00000
    dragging = false;
    dragBoxValid = false;
    dragStartedSent = false;
    m_pad2B7 = 0;
    dragStartPos.x = 0.0f;
    dragStartPos.y = 0.0f;
    dragRect.x0 = dragRect.y0 = dragRect.x1 = dragRect.y1 = 0.0f;
    dragEndPos.x = 0.0f;
    dragEndPos.y = 0.0f;
    defaultBrush.name.Set("dragbox");
}

nGuiDragBox::~nGuiDragBox()
{
}

// 0x007DC1F0 - OnShow
void nGuiDragBox::OnShow()
{
    nGuiServer* srv = nGuiServer::Instance();
    nGuiServer_SetRootWindowPath_007CDA60(srv, this);
    nGuiWidget::OnShow();
}

// 0x007DC230 - OnHide
void nGuiDragBox::OnHide()
{
    nGuiServer* srv = nGuiServer::Instance();
    srv->UnregisterEventListener(this);
    nGuiWidget::OnHide();
}

// 0x007DC270 - OnButtonDown (verified verbatim against decomp_007dc270.c)
bool nGuiDragBox::OnButtonDown(const nGuiVec2& pos)
{
    if (enabled) {
        dragging = true;
        dragStartPos = pos;
        dragBoxValid = false;
        dragStartedSent = false;
    }
    return nGuiWidget::OnButtonDown(pos);
}

// 0x007DC2B0 - Render (verified verbatim against decomp_007dc2b0.c)
bool nGuiDragBox::Render()
{
    if (enabled && dragging && dragBoxValid && isShown) {
        nGuiServer* srv = nGuiServer::Instance();
        float savedColor[4];
        for (int i = 0; i < 4; ++i) {
            savedColor[i] = srv->globalColor[i];
            srv->globalColor[i] = 1.0f;
        }
        srv->DrawBrushEx(dragRect, defaultBrush, m_iSkinTag);
        for (int i = 0; i < 4; ++i) {
            srv->globalColor[i] = savedColor[i];
        }
        return true;
    }
    return false;
}

static float Clamp01(float v)
{
    if (v < 0.0f) return 0.0f;
    if (v > 1.0f) return 1.0f;
    return v;
}

// 0x007DC3B0 - UpdateDragBox (verified against decomp_007dc3b0.c)
void nGuiDragBox::UpdateDragBox(const nGuiVec2& mousePos)
{
    if (!dragging) {
        n_assert_fail("this->dragging", NGUI_DRAGBOX_FILE, 0xA9);
    }
    float dx = mousePos.x - dragStartPos.x;
    float dy = mousePos.y - dragStartPos.y;
    if (dx < 0.0f) dx = -dx;
    if (dy < 0.0f) dy = -dy;

    if (dx > m_fDragThreshold && dy > m_fDragThreshold) {
        dragBoxValid = true;
        float xMin = (dragStartPos.x <= mousePos.x) ? dragStartPos.x : mousePos.x;
        float yMin = (dragStartPos.y <= mousePos.y) ? dragStartPos.y : mousePos.y;
        float xMax = (dragStartPos.x >= mousePos.x) ? dragStartPos.x : mousePos.x;
        float yMax = (dragStartPos.y >= mousePos.y) ? dragStartPos.y : mousePos.y;
        dragRect.x0 = Clamp01(xMin);
        dragRect.y0 = Clamp01(yMin);
        dragRect.x1 = Clamp01(xMax);
        dragRect.y1 = Clamp01(yMax);
        dragEndPos = mousePos;
    }
}

// 0x007DC650 - OnRButtonDown (verified verbatim against decomp_007dc650.c)
bool nGuiDragBox::OnRButtonDown(const nGuiVec2& pos)
{
    if (enabled && dragging) {
        dragging = false;
        nGuiEvent ev;
        ev.refWidget.targetObject = this;
        ev.type = 0x1A; // DragBoxCancelled
        nGuiServer::Instance()->PutEvent(ev);
    }
    return nGuiWidget::OnRButtonDown(pos);
}

// 0x007DC6D0 - OnMouseMoved (verified verbatim against decomp_007dc6d0.c)
bool nGuiDragBox::OnMouseMoved(const nGuiVec2& pos)
{
    if (enabled && dragging) {
        UpdateDragBox(pos);
        if (dragBoxValid) {
            if (!dragStartedSent) {
                nGuiEvent evStart;
                evStart.refWidget.targetObject = this;
                evStart.type = 0x18; // DragBoxStarted
                nGuiServer::Instance()->PutEvent(evStart);
                dragStartedSent = true;
            }
            nGuiEvent evUpd;
            evUpd.refWidget.targetObject = this;
            evUpd.type = 0x1B; // DragBoxUpdated
            nGuiServer::Instance()->PutEvent(evUpd);
        }
    }
    return nGuiWidget::OnMouseMoved(pos);
}

// 0x007DC790 - OnButtonUp (verified verbatim against decomp_007dc790.c)
bool nGuiDragBox::OnButtonUp(const nGuiVec2& pos)
{
    if (enabled && dragging) {
        UpdateDragBox(pos);
        dragging = false;
        if (dragBoxValid) {
            nGuiEvent evFin;
            evFin.refWidget.targetObject = this;
            evFin.type = 0x19; // DragBoxFinished
            nGuiServer::Instance()->PutEvent(evFin);
        }
    }
    return nGuiWidget::OnButtonUp(pos);
}
