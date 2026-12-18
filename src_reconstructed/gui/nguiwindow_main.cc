// nguiwindow_main.cc - Reconstructed from RisingEagle.exe (\Rising Eagle\code\nebula2\src\gui\nguiwindow_main.cc)
// Verified functions:
//   0x007D32A0 nGuiWindow::nGuiWindow
//   0x007D33E0 nGuiWindow::~nGuiWindow
//   0x007D3480 nGuiWindow::SetFocusWindow
//   0x007D3690 nGuiWindow::OnMouseMoved
//   0x007D3D20 nGuiWindow::Render
#include "gui_widgets.h"
#include <string.h>

#define NGUI_WINDOW_FILE "\\Rising Eagle\\code\\nebula2\\src\\gui\\nguiwindow_main.cc"

void* nGuiWindow::s_windowClass = 0;                                            // 0x00A6F420

extern void nGuiWindow_UpdateFade_007D3AB0(nGuiWindow* win);                    // 0x007D3AB0 [?]

// 0x007D32A0 - constructor (verified against decomp_007d32a0.c)
nGuiWindow::nGuiWindow()
{
    m_strAltBrush.Init();
    m_bModal = false;
    m_bDismissed = false;
    m_bMovable = false;
    m_bResizable = true;
    m_bCloseable = true;
    m_bFadePending = false;
    memset(m_pad2CA, 0, sizeof(m_pad2CA));
    m_dFadeInTime = 0.0;
    m_dFadeOutTime = 0.0;
    m_dOpenedTime = 0.0;
    m_dFadeStartTime = 0.0;
    m_vModColor[0] = 1.0f;
    m_vModColor[1] = 1.0f;
    m_vModColor[2] = 1.0f;
    m_vModColor[3] = 1.0f;
    m_strWindowId.Init();
    m_iWindowMode = 4;
    m_iField318 = 0;
    m_iField31C = -1;
    memset(m_pad320, 0, sizeof(m_pad320));
    isShown = false;

    s_windowClass = nKernelServer_FindClass_00404700("nguiwindow");
    if (!s_windowClass) {
        n_assert_fail("this->windowClass", NGUI_WINDOW_FILE, 0x21);
    }
}

// 0x007D33E0 - destructor (verified against decomp_007d33e0.c)
nGuiWindow::~nGuiWindow()
{
    m_strWindowId.Free();
    m_strAltBrush.Free();
}

// 0x007D3480 - SetFocusWindow (verified against decomp_007d3480.c)
void nGuiWindow::SetFocusWindow(nGuiWindow* window)
{
    if (!window) {
        n_assert_fail("window", NGUI_WINDOW_FILE, 0x38);
    }
    if (!nRoot_IsA_0040F3F0(window, s_windowClass)) {
        n_assert_fail("window->IsA(this->windowClass)", NGUI_WINDOW_FILE, 0x39);
    }
    if (this == window) {
        n_assert_fail("this != window", NGUI_WINDOW_FILE, 0x3D);
    }
    window->hasFocus = true;
}

// 0x007D3690 - OnMouseMoved (verified against decomp_007d3690.c)
bool nGuiWindow::OnMouseMoved(const nGuiVec2& pos)
{
    if (isShown) {
        return nGuiWidget::OnMouseMoved(pos);
    }
    return false;
}

// 0x007D3D20 - Render (verified against decomp_007d3d20.c)
bool nGuiWindow::Render()
{
    if (!isShown) return false;
    nGuiServer* srv = nGuiServer::Instance();
    nGuiWindow_UpdateFade_007D3AB0(this);

    float prevColor[4];
    prevColor[0] = srv->globalColor[0];
    prevColor[1] = srv->globalColor[1];
    prevColor[2] = srv->globalColor[2];
    prevColor[3] = srv->globalColor[3];

    srv->globalColor[0] = m_vModColor[0];
    srv->globalColor[1] = m_vModColor[1];
    srv->globalColor[2] = m_vModColor[2];
    srv->globalColor[3] = m_vModColor[3];

    srv->DrawBrushEx(rect, defaultBrush, m_iSkinTag);
    if (m_bFadePending) {
        m_dOpenedTime = nTimeServer_GetTime();
        m_bFadePending = false;
    }

    nGuiWidget::Render();

    srv->globalColor[0] = prevColor[0];
    srv->globalColor[1] = prevColor[1];
    srv->globalColor[2] = prevColor[2];
    srv->globalColor[3] = prevColor[3];
    return true;
}
