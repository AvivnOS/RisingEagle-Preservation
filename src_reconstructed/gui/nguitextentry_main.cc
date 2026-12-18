// nguitextentry_main.cc - Reconstructed from RisingEagle.exe (\Rising Eagle\code\nebula2\src\gui\nguitextentry_main.cc)
// Verified functions (vtable 0x00990748, sizeof 0x410):
//   0x005EEAA0 SyncFromLineEditor
//   0x005EEAE0 SetContent
//   0x005EEB70 OnMouseMoved
//   0x005EEBB0 HandleEditKey
//   0x005EF490 OnButtonDown
//   0x005EF5A0 OnHide
//   0x005EF5D0 OnKeyUp
//   0x005EFB00 ~nGuiTextEntry
//   0x005F0070 Render
#include "gui_widgets_extra.h"
#include <string.h>

#define NGUI_TEXTENTRY_FILE "\\Rising Eagle\\code\\nebula2\\src\\gui\\nguitextentry_main.cc"

extern void   nGuiTextEntry_SetActive_005EF070(nGuiTextEntry* entry, bool active); // 0x005EF070 [?]
extern void   nGuiTextEntry_CursorLeft_005EE820(nGuiTextEntry* entry);             // 0x005EE820 [?]
extern void   nGuiTextEntry_CursorRight_005EE860(nGuiTextEntry* entry);            // 0x005EE860 [?]
extern void   nGuiTextEntry_Backspace_005EE8A0(nGuiTextEntry* entry);              // 0x005EE8A0 [?]
extern void   nGuiTextEntry_DeleteChar_005EE8E0(nGuiTextEntry* entry);             // 0x005EE8E0 [?]
extern void   nGuiTextEntry_EditLineSet_005EEAE0_Helper(void* ed, const char* s);  // [?]
extern const char* nGuiTextEntry_EditLineGet_005EEAA0_Helper(void* ed);            // [?]

nGuiTextEntry::nGuiTextEntry()
{
    memset(m_pad360, 0, sizeof(m_pad360));
    m_bMouseOverEntry = false;
    m_bEditing = false;
    m_bFlag376 = false;
    m_bPasswordMode = false;
    m_iPad378 = 0;
    lineEditor = 0;
    m_iMaxLength = 256;
    m_iCursorPos = 0;
    memset(m_pad388, 0, sizeof(m_pad388));
}

// 0x005EFB00 - ~nGuiTextEntry (verified against decomp_005efb00.c)
nGuiTextEntry::~nGuiTextEntry()
{
    lineEditor = 0;
}

// 0x005EEAA0 - SyncFromLineEditor (verified against decomp_005eeaa0.c)
void nGuiTextEntry::SyncFromLineEditor()
{
    if (!lineEditor) {
        n_assert_fail("this->lineEditor", NGUI_TEXTENTRY_FILE, 0x3C);
    }
    const char* s = nGuiTextEntry_EditLineGet_005EEAA0_Helper(lineEditor);
    if (s) {
        SetText(s);
    }
}

// 0x005EEAE0 - SetContent (verified against decomp_005eeae0.c)
void nGuiTextEntry::SetContent(const char* content)
{
    if (!content) {
        n_assert_fail("content", NGUI_TEXTENTRY_FILE, 0x45);
    }
    if (lineEditor) {
        nGuiTextEntry_EditLineSet_005EEAE0_Helper(lineEditor, content);
    }
    SetText(content);
}

// 0x005EEB70 - OnMouseMoved (verified verbatim against decomp_005eeb70.c)
bool nGuiTextEntry::OnMouseMoved(const nGuiVec2& pos)
{
    if (!isShown) {
        return false;
    }
    m_bMouseOverEntry = Inside(pos);
    return nGuiWidget::OnMouseMoved(pos);
}

// 0x005EEBB0 - HandleEditKey (verified against decomp_005eebb0.c)
void nGuiTextEntry::HandleEditKey(int key)
{
    if (!lineEditor) {
        n_assert_fail("this->lineEditor", NGUI_TEXTENTRY_FILE, 0x7A);
    }
    switch (key) {
    case 0x08: // Backspace
        nGuiTextEntry_Backspace_005EE8A0(this);
        break;
    case 0x2E: // Delete
        nGuiTextEntry_DeleteChar_005EE8E0(this);
        break;
    case 0x25: // Left
        nGuiTextEntry_CursorLeft_005EE820(this);
        break;
    case 0x27: // Right
        nGuiTextEntry_CursorRight_005EE860(this);
        break;
    default:
        break;
    }
    SyncFromLineEditor();
}

// 0x005EF490 - OnButtonDown (verified against decomp_005ef490.c)
bool nGuiTextEntry::OnButtonDown(const nGuiVec2& pos)
{
    if (!isShown) {
        return false;
    }
    if (Inside(pos)) {
        m_bEditing = true;
        nGuiTextEntry_SetActive_005EF070(this, true);
        return true;
    }
    if (m_bEditing) {
        SyncFromLineEditor();
        m_bEditing = false;
        nGuiTextEntry_SetActive_005EF070(this, false);
    }
    return false;
}

// 0x005EF5A0 - OnHide (verified verbatim against decomp_005ef5a0.c)
void nGuiTextEntry::OnHide()
{
    if (m_bEditing) {
        SyncFromLineEditor();
        OnAction();
        nGuiTextEntry_SetActive_005EF070(this, false);
        m_bEditing = false;
    }
}

// 0x005EF5D0 - OnKeyUp (verified against decomp_005ef5d0.c)
void nGuiTextEntry::OnKeyUp(int key)
{
    if (!isShown || !m_bEditing) {
        return;
    }
    if (key == 0x0D) { // Enter
        SyncFromLineEditor();
        m_bEditing = false;
        OnAction();
        nGuiTextEntry_SetActive_005EF070(this, false);
        return;
    }
    HandleEditKey(key);
}

// 0x005F0070 - Render (verified against decomp_005f0070.c)
bool nGuiTextEntry::Render()
{
    if (!isShown) {
        return false;
    }
    nGuiServer* srv = nGuiServer::Instance();
    if (defaultBrush.name.Get()[0] != '\0') {
        srv->DrawBrushColor(rect, defaultBrush, color);
    }
    RenderText(true);
    return nGuiWidget::Render();
}
