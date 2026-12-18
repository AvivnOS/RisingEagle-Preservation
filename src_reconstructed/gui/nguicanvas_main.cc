// nguicanvas_main.cc - Reconstructed from RisingEagle.exe (\Rising Eagle\code\nebula2\src\gui\nguicanvas_main.cc)
// Verified functions (vtable 0x009AC810, sizeof 0x310):
//   0x007DC830 EndCurve
//   0x007DC890 OnHide
//   0x007DC8A0 OnRectChange
//   0x007DCD20 UpdateCurves
//   0x007DD4A0 Render
#include "gui_widgets_extra.h"
#include <string.h>

#define NGUI_CANVAS_FILE "\\Rising Eagle\\code\\nebula2\\src\\gui\\nguicanvas_main.cc"

extern void nGuiCanvas_LockAndBuildLines_007DCB80(nGuiCanvas* canvas);          // 0x007DCB80 [?]
extern void nGuiCanvas_DrawCurves_007DCA80(nGuiCanvas* canvas);                 // 0x007DCA80 [?]

nGuiCanvas::nGuiCanvas()
{
    m_arrCurveVerts.allocSize = 0;
    m_arrCurveVerts.numElements = 0;
    m_arrCurveVerts.growSize = 16;
    m_arrCurveVerts.elements = 0;
    memset(m_pad2C4, 0, sizeof(m_pad2C4));
    m_pTextFont = 0;
    memset(m_pad2D0, 0, sizeof(m_pad2D0));
    inCurve = false;
    m_bDirty = false;
    memset(m_pad2EE, 0, sizeof(m_pad2EE));
    activeCurveID = -1;
    memset(m_pad2F4, 0, sizeof(m_pad2F4));
}

nGuiCanvas::~nGuiCanvas()
{
}

// 0x007DC830 - EndCurve (verified verbatim against decomp_007dc830.c)
void nGuiCanvas::EndCurve()
{
    if (!inCurve) {
        n_assert_fail("inCurve", NGUI_CANVAS_FILE, 0x37);
    }
    if (activeCurveID < 0) {
        n_assert_fail("this->activeCurveID >= 0", NGUI_CANVAS_FILE, 0x38);
    }
    activeCurveID = -1;
    inCurve = false;
    m_bDirty = true;
}

// 0x007DC890 - OnHide (verified against decomp_007dc890.c)
void nGuiCanvas::OnHide()
{
    nGuiWidget::OnHide();
}

// 0x007DC8A0 - OnRectChange (verified verbatim against decomp_007dc8a0.c)
void nGuiCanvas::OnRectChange(const nGuiRect& newRect)
{
    nGuiWidget::OnRectChange(newRect);
    m_bDirty = true;
}

// 0x007DCD20 - UpdateCurves (verified against decomp_007dcd20.c)
void nGuiCanvas::UpdateCurves()
{
    nGuiCanvas_LockAndBuildLines_007DCB80(this);
    m_bDirty = false;
}

// 0x007DD4A0 - Render (verified against decomp_007dd4a0.c)
bool nGuiCanvas::Render()
{
    if (!isShown) {
        return false;
    }
    if (m_bDirty) {
        UpdateCurves();
    }
    nGuiServer* srv = nGuiServer::Instance();
    if (defaultBrush.name.Get()[0] != '\0') {
        srv->DrawBrushEx(rect, defaultBrush, m_iSkinTag);
    }
    nGuiCanvas_DrawCurves_007DCA80(this);
    return nGuiWidget::Render();
}
