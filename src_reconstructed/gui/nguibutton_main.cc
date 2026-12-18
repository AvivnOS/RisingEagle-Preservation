// nguibutton_main.cc - Reconstructed from RisingEagle.exe (AddModule "nguibutton" @ 0x004031F3, vtable 0x00995178)
// Verified functions:
//   0x0065E7E0 Render
//   0x0065E9E0 OnFrame
//   0x0065EA90 OnButtonDown
//   0x0065EB10 OnButtonUp
//   0x0065EBC0 ~nGuiButton
#include "gui_widgets.h"
#include <math.h>

extern nGuiWindow* nGuiWidget_GetOwnerWindow_007DDC30(nGuiWidget* w);           // 0x007DDC30 [?]

nGuiButton::nGuiButton()
{
    m_refClickTarget.targetObject = 0;
    m_iButtonFlags = 0;
}

// 0x0065EBC0 - destructor (verified against decomp_0065ebc0.c)
nGuiButton::~nGuiButton()
{
    m_refClickTarget.targetObject = 0;
}

// 0x0065E7E0 - Render (verified against decomp_0065e7e0.c)
bool nGuiButton::Render()
{
    if (!isShown) return false;
    nGuiServer* srv = nGuiServer::Instance();

    nGuiBrush* brush = &defaultBrush;
    if (!enabled) {
        brush = &disabledBrush;
    } else if (pressed) {
        brush = &pressedBrush;
    }

    if (!mouseOver || !enabled) {
        if (blinking) {
            double t = nGuiServer_GetBlinkTime_007C4730(srv);
            if (sin(t) > 0.0) {
                brush = &highlightBrush;
            }
        }
    } else {
        if (highlightBrush.name.Get()[0] != '\0') {
            srv->DrawBrushColor(rect, highlightBrush, color);
        }
    }

    if (brush->name.Get()[0] != '\0' && brush->name.len != 0) {
        srv->DrawBrushColor(rect, *brush, color);
    }
    return nGuiWidget::Render();
}

// 0x0065EA90 - OnButtonDown (verified against decomp_0065ea90.c)
bool nGuiButton::OnButtonDown(const nGuiVec2& pos)
{
    if (!isShown) return false;
    if (Inside(pos)) {
        nGuiWindow* owner = nGuiWidget_GetOwnerWindow_007DDC30(this);
        if (owner && owner->hasFocus) {
            if (enabled && m_bClickGateA && m_bClickGateB) {
                mouseOver = true;
                pressed = true;
                nGuiWidget::OnButtonDown(pos);
                return true;
            }
        }
    }
    return false;
}

// 0x0065EB10 - OnButtonUp (verified against decomp_0065eb10.c)
bool nGuiButton::OnButtonUp(const nGuiVec2& pos)
{
    if (!isShown) return false;
    if (pressed) {
        pressed = false;
        mouseOver = false;
        nGuiWidget::OnButtonUp(pos);
        OnAction();
    }
    return Inside(pos);
}

// 0x0065E9E0 - OnFrame
void nGuiButton::OnFrame()
{
    nGuiWidget::OnFrame();
}
