// nguiwidget_main.cc - Reconstructed from RisingEagle.exe (\Rising Eagle\code\nebula2\src\gui\nguiwidget_main.cc)
// Includes nGuiWidget (0x007DDBF0..0x007DFCC0, sizeof 0x2B0) and base nGuiLabel (sizeof 0x2C4 subobject).
#include "gui_widgets.h"
#include <math.h>
#include <string.h>

#define NGUI_WIDGET_FILE "\\Rising Eagle\\code\\nebula2\\src\\gui\\nguiwidget_main.cc"

extern void   nGuiWidget_DrawBorder_007DE3B0(nGuiWidget* w, int color);         // 0x007DE3B0 [?]
extern void*  nGuiBrush_GetResource_007E6280(nGuiBrush* brush, int skinTag);    // 0x007E6280 [?]
extern bool   nGuiResource_IsValid_005AA0B0(void* rsrc);                        // 0x005AA0B0 [?]
extern void   nGuiResource_Unload_007E2B90(void* rsrc);                         // 0x007E2B90 [?]
extern void   nGuiResource_Load_007E2C00(void* rsrc);                           // 0x007E2C00 [?]
extern nRoot* nNode_GetFirstChild_Gui(nRoot* parent);                           // [?]
extern nRoot* nNode_GetNextSibling_Gui(nRoot* node);                            // 0x00404010 [?]

// 0x007DE6B0 - nGuiWidget constructor
nGuiWidget::nGuiWidget()
{
    rect.x0 = 0.0f; rect.y0 = 0.0f; rect.x1 = 1.0f; rect.y1 = 1.0f;
    screenSpaceRect = rect;
    memset(m_pad070, 0, sizeof(m_pad070));
    m_strCommand.Init();
    m_strShowCommand.Init();
    m_strHideCommand.Init();
    m_strToolTip.Init();
    memset(m_pad0E0, 0, sizeof(m_pad0E0));
    m_iBorderColor = 0;
    isShown = true;
    enabled = true;
    m_bFlag106 = false;
    hasFocus = false;
    memset(m_pad108, 0, sizeof(m_pad108));
    minSize.x = 0.0f; minSize.y = 0.0f;
    maxSize.x = 1.0f; maxSize.y = 1.0f;
    blinking = false;
    memset(m_pad191, 0, sizeof(m_pad191));
    border = false;
    memset(m_pad1A9, 0, sizeof(m_pad1A9));
    defaultBrush.name.Init();   defaultBrush.guiResource = 0;
    pressedBrush.name.Init();   pressedBrush.guiResource = 0;
    highlightBrush.name.Init(); highlightBrush.guiResource = 0;
    disabledBrush.name.Init();  disabledBrush.guiResource = 0;
    extraBrush.name.Init();     extraBrush.guiResource = 0;
    m_refAux0.targetObject = 0;
    m_refAux1.targetObject = 0;
    m_iSkinTag = 0;
    m_vRefSize[0] = 0.0f;
    m_vRefSize[1] = 0.0f;
}

// 0x007DE9D0 - nGuiWidget destructor
nGuiWidget::~nGuiWidget()
{
    m_refAux1.targetObject = 0;
    m_refAux0.targetObject = 0;
    extraBrush.name.Free();
    disabledBrush.name.Free();
    highlightBrush.name.Free();
    pressedBrush.name.Free();
    defaultBrush.name.Free();
    m_strToolTip.Free();
    m_strHideCommand.Free();
    m_strShowCommand.Free();
    m_strCommand.Free();
}

// 0x007DEB30 - Render
bool nGuiWidget::Render()
{
    if (!isShown) return false;
    nGuiServer* srv = nGuiServer::Instance();
    for (nGuiWidget* child = (nGuiWidget*)nNode_GetFirstChild_Gui(this);
         child != 0;
         child = (nGuiWidget*)nNode_GetNextSibling_Gui(child)) {
        srv->m_pCurrentRect = &child->rect.x0;
        child->Render();
    }
    srv->m_pCurrentRect = &this->rect.x0;
    if (border && isShown) {
        nGuiWidget_DrawBorder_007DE3B0(this, m_iBorderColor);
    }
    return true;
}

bool nGuiWidget::OnMouseMoved(const nGuiVec2& pos)
{
    if (!isShown) return false;
    for (nGuiWidget* child = (nGuiWidget*)nNode_GetFirstChild_Gui(this);
         child != 0; child = (nGuiWidget*)nNode_GetNextSibling_Gui(child)) {
        if (child->OnMouseMoved(pos)) return true;
    }
    return false;
}

bool nGuiWidget::OnButtonDown(const nGuiVec2& pos)
{
    if (!isShown) return false;
    for (nGuiWidget* child = (nGuiWidget*)nNode_GetFirstChild_Gui(this);
         child != 0; child = (nGuiWidget*)nNode_GetNextSibling_Gui(child)) {
        if (child->OnButtonDown(pos)) return true;
    }
    return false;
}

bool nGuiWidget::OnButtonUp(const nGuiVec2& pos)
{
    if (!isShown) return false;
    for (nGuiWidget* child = (nGuiWidget*)nNode_GetFirstChild_Gui(this);
         child != 0; child = (nGuiWidget*)nNode_GetNextSibling_Gui(child)) {
        if (child->OnButtonUp(pos)) return true;
    }
    return false;
}

bool nGuiWidget::OnRButtonDown(const nGuiVec2& pos)
{
    if (!isShown) return false;
    for (nGuiWidget* child = (nGuiWidget*)nNode_GetFirstChild_Gui(this);
         child != 0; child = (nGuiWidget*)nNode_GetNextSibling_Gui(child)) {
        if (child->OnRButtonDown(pos)) return true;
    }
    return false;
}

bool nGuiWidget::OnRButtonUp(const nGuiVec2& pos)
{
    if (!isShown) return false;
    for (nGuiWidget* child = (nGuiWidget*)nNode_GetFirstChild_Gui(this);
         child != 0; child = (nGuiWidget*)nNode_GetNextSibling_Gui(child)) {
        if (child->OnRButtonUp(pos)) return true;
    }
    return false;
}

void nGuiWidget::OnDoubleClick(const nGuiVec2& pos)
{
    if (!isShown) return;
    for (nGuiWidget* child = (nGuiWidget*)nNode_GetFirstChild_Gui(this);
         child != 0; child = (nGuiWidget*)nNode_GetNextSibling_Gui(child)) {
        child->OnDoubleClick(pos);
    }
}

bool nGuiWidget::OnChar(unsigned char c)
{
    if (!isShown) return false;
    for (nGuiWidget* child = (nGuiWidget*)nNode_GetFirstChild_Gui(this);
         child != 0; child = (nGuiWidget*)nNode_GetNextSibling_Gui(child)) {
        if (child->OnChar(c)) return true;
    }
    return false;
}

bool nGuiWidget::OnKeyDown(int key)
{
    if (!isShown) return false;
    for (nGuiWidget* child = (nGuiWidget*)nNode_GetFirstChild_Gui(this);
         child != 0; child = (nGuiWidget*)nNode_GetNextSibling_Gui(child)) {
        if (child->OnKeyDown(key)) return true;
    }
    return false;
}

void nGuiWidget::OnKeyUp(int key)
{
    if (!isShown) return;
    for (nGuiWidget* child = (nGuiWidget*)nNode_GetFirstChild_Gui(this);
         child != 0; child = (nGuiWidget*)nNode_GetNextSibling_Gui(child)) {
        child->OnKeyUp(key);
    }
}

// 0x007DF580 - OnShow
void nGuiWidget::OnShow()
{
    nGuiServer* srv = nGuiServer::Instance();
    srv->RegisterEventListener(this);
    nGuiEvent ev;
    ev.refWidget.targetObject = this;
    ev.type = 0x0B;
    srv->PutEvent(ev);
    for (nGuiWidget* child = (nGuiWidget*)nNode_GetFirstChild_Gui(this);
         child != 0; child = (nGuiWidget*)nNode_GetNextSibling_Gui(child)) {
        if (child->isShown) child->OnShow();
    }
}

// 0x007DDE50 - OnHide
void nGuiWidget::OnHide()
{
    for (nGuiWidget* child = (nGuiWidget*)nNode_GetFirstChild_Gui(this);
         child != 0; child = (nGuiWidget*)nNode_GetNextSibling_Gui(child)) {
        if (child->isShown) child->OnHide();
    }
}

// 0x007DF6F0 - OnFrame
void nGuiWidget::OnFrame()
{
    if (!isShown) return;
    for (nGuiWidget* child = (nGuiWidget*)nNode_GetFirstChild_Gui(this);
         child != 0; child = (nGuiWidget*)nNode_GetNextSibling_Gui(child)) {
        if (child->isShown) child->OnFrame();
    }
}

// 0x007DF940 - OnAction
void nGuiWidget::OnAction()
{
    nGuiEvent ev;
    ev.refWidget.targetObject = this;
    ev.type = 2;
    nGuiServer::Instance()->PutEvent(ev);
}

void nGuiWidget::OnRectChange(const nGuiRect& newRect) { rect = newRect; }
void nGuiWidget::OnEvent(const nGuiEvent& ev) { (void)ev; }

bool nGuiWidget::Inside(const nGuiVec2& pos) const
{
    return (pos.x >= screenSpaceRect.x0 && pos.x <= screenSpaceRect.x1 &&
            pos.y >= screenSpaceRect.y0 && pos.y <= screenSpaceRect.y1);
}

void nGuiWidget::Show()
{
    if (!isShown) { isShown = true; OnShow(); }
}

void nGuiWidget::Hide()
{
    if (isShown) { OnHide(); isShown = false; }
}

void nGuiWidget::SetRect(const nGuiRect& r) { OnRectChange(r); }

// 0x007DFCC0 - LoadBrushTexture
void nGuiWidget::LoadBrushTexture(const char* texPath, unsigned int* outW, unsigned int* outH)
{
    unsigned char* mapRes = (unsigned char*)nGuiBrush_GetResource_007E6280(&defaultBrush, m_iSkinTag);
    if (!mapRes) {
        n_assert_fail("MapResource", NGUI_WIDGET_FILE, 0x344);
    }
    if (nGuiResource_IsValid_005AA0B0(mapRes)) {
        nGuiResource_Unload_007E2B90(mapRes);
    }
    if (texPath && texPath[0] != '\0') {
        if (nGuiResource_IsValid_005AA0B0(mapRes)) {
            nGuiResource_Unload_007E2B90(mapRes);
        }
        NStr* resName = (NStr*)(mapRes + 0x04);
        resName->Set(texPath);
        nGuiResource_Load_007E2C00(mapRes);
        if (!nGuiResource_IsValid_005AA0B0(mapRes)) {
            nGuiResource_Load_007E2C00(mapRes);
        }
        unsigned char* texObj = *(unsigned char**)(mapRes + 0x74);
        if (!texObj) {
            n_assert_fail("this->targetObject", "../../code/nebula2/inc\\kernel/nref.h", 0xCC);
        }
        unsigned int w = (unsigned int)(*(unsigned short*)(texObj + 0xCA));
        unsigned int h = (unsigned int)(*(unsigned short*)(texObj + 0xCC));
        if (outW) *outW = w;
        if (outH) *outH = h;
        *(float*)(mapRes + 0x28) = 0.0f;
        *(float*)(mapRes + 0x2C) = 0.0f;
        *(float*)(mapRes + 0x30) = (float)(int)w;
        *(float*)(mapRes + 0x34) = (float)(int)h;
        *(float*)(mapRes + 0x38) = fabsf(-(float)(int)w * (1.0f / 1024.0f));
        *(float*)(mapRes + 0x3C) = fabsf(-(float)(int)h * (1.0f / 1024.0f));
    }
}

nGuiLabel::nGuiLabel()
{
    mouseOver = false;
    pressed = false;
    m_bClickGateA = true;
    m_bClickGateB = true;
    color[0] = 1.0f; color[1] = 1.0f; color[2] = 1.0f; color[3] = 1.0f;
}

nGuiLabel::~nGuiLabel() {}

bool nGuiLabel::Render()
{
    if (!isShown) return false;
    nGuiServer::Instance()->DrawBrushColor(rect, defaultBrush, color);
    return nGuiWidget::Render();
}
