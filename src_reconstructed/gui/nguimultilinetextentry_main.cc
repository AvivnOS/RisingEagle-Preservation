// nguimultilinetextentry_main.cc - Reconstructed from RisingEagle.exe (\Rising Eagle\code\nebula2\src\gui\nguimultilinetextentry_main.cc)
// Verified functions (vtable 0x009AC3A0, sizeof 0x370):
//   0x007D5370 OnButtonUp
//   0x007D56F0 OnEvent
//   0x007D58C0 ~nGuiMultiLineTextEntry
//   0x007D59F0 Render
//   0x007D6750 OnShow
//   0x007D7370 OnKeyUp
#include "gui_widgets_extra.h"
#include <math.h>
#include <string.h>

#define NGUI_MULTILINE_FILE "\\Rising Eagle\\code\\nebula2\\src\\gui\\nguimultilinetextentry_main.cc"

extern void nGuiMultiLineTextEntry_RebuildLines_007D64B0(nGuiMultiLineTextEntry* entry); // 0x007D64B0 [?]
extern void nGuiMultiLineTextEntry_InsertChar_007D71A0(nGuiMultiLineTextEntry* entry, int key); // 0x007D71A0 [?]

nGuiMultiLineTextEntry::nGuiMultiLineTextEntry()
{
    memset(m_pad2C4, 0, sizeof(m_pad2C4));
    m_iScrollLine = 0;
    m_iCursorLine = 0;
    m_bActive = false;
    m_bEditable = true;
    memset(m_pad2E2, 0, sizeof(m_pad2E2));
    m_refFont.targetObject = 0;
    refMultiSlider.targetObject = 0;
    memset(m_pad31C, 0, sizeof(m_pad31C));
}

// 0x007D58C0 - ~nGuiMultiLineTextEntry (verified against decomp_007d58c0.c)
nGuiMultiLineTextEntry::~nGuiMultiLineTextEntry()
{
    refMultiSlider.targetObject = 0;
    m_refFont.targetObject = 0;
}

// 0x007D5370 - OnButtonUp (verified verbatim against decomp_007d5370.c)
bool nGuiMultiLineTextEntry::OnButtonUp(const nGuiVec2& pos)
{
    if (isShown) {
        if (Inside(pos) && m_bEditable) {
            m_bActive = true;
            return false;
        }
        if (!refMultiSlider.targetObject) {
            n_assert_fail("this->targetObject", "../../code/nebula2/inc\\kernel/nref.h", 0xCC);
        }
        if (!refMultiSlider.targetObject->Inside(pos)) {
            m_bActive = false;
        }
    }
    return false;
}

// 0x007D56F0 - OnEvent (verified verbatim against decomp_007d56f0.c)
void nGuiMultiLineTextEntry::OnEvent(const nGuiEvent& ev)
{
    if (ev.type == 0x0F) { // SliderChanged
        if (!refMultiSlider.targetObject) {
            n_assert_fail("this->targetObject", "../../code/nebula2/inc\\kernel/nref.h", 0xFC);
        }
        if (ev.refWidget.targetObject == refMultiSlider.targetObject) {
            m_iScrollLine = (int)floorf(refMultiSlider.targetObject->visibleRangeStart + 0.5f);
        }
    }
}

// 0x007D6750 - OnShow (verified child slider creation against decomp_007d6750.c)
void nGuiMultiLineTextEntry::OnShow()
{
    nGuiServer* srv = nGuiServer::Instance();
    nGuiServer_SetRootWindowPath_007CDA60(srv, this);

    nKernelServer_PushCwd_00404C30(this);
    refMultiSlider.targetObject = (nGuiSlider2*)nKernelServer_New_00404770("nguislider2", "slider");
    if (!refMultiSlider.targetObject) {
        n_assert_fail("MultiSlider.isvalid()", NGUI_MULTILINE_FILE, 0x35);
    }
    refMultiSlider.targetObject->defaultBrush.name.Set("White_Background");
    nKernelServer_PopCwd_00405130();

    nGuiMultiLineTextEntry_RebuildLines_007D64B0(this);
    nGuiWidget::OnShow();
}

// 0x007D7370 - OnKeyUp (verified against decomp_007d7370.c)
void nGuiMultiLineTextEntry::OnKeyUp(int key)
{
    if (!isShown || !m_bActive) {
        return;
    }
    nGuiMultiLineTextEntry_InsertChar_007D71A0(this, key);
}

// 0x007D59F0 - Render (verified against decomp_007d59f0.c)
bool nGuiMultiLineTextEntry::Render()
{
    if (!isShown) {
        return nGuiWidget::Render();
    }
    nGuiServer* srv = nGuiServer::Instance();
    if (defaultBrush.name.Get()[0] != '\0') {
        srv->DrawBrushEx(rect, defaultBrush, m_iSkinTag);
    }
    return nGuiWidget::Render();
}
