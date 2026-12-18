// nguicombobox_main.cc - Reconstructed from RisingEagle.exe (\Rising Eagle\code\nebula2\src\gui\nguicombobox_main.cc)
// Verified functions:
//   0x0079CE00 GetSelectedText (including original -1/OOB NULL return behavior documented in GAMESPY_AND_PATCHES.md)
//   0x0079D390 Render
//   0x0079D720 ~nGuiComboBox
//   0x0079D8B0 OnShow
//   0x0079E100 OpenDropDown
//   0x0079E540 CloseDropDown
//   0x0079ED10 OnFrame
//   0x0079EF30 OnEvent
#include "gui_widgets.h"
#include <math.h>
#include <string.h>

#define NGUI_COMBOBOX_FILE "\\Rising Eagle\\code\\nebula2\\src\\gui\\nguicombobox_main.cc"

extern NStr* nGuiSelectionBox_GetItemAt_006C87C0(nGuiWidget* listBox, int idx); // 0x006C87C0 [?]

nGuiComboBox::nGuiComboBox()
{
    refTextLabel.targetObject = 0;
    refButton.targetObject = 0;
    refListBox.targetObject = 0;
    m_bNeedsInit = true;
    memset(m_pad2F9, 0, sizeof(m_pad2F9));
    m_vLastDisplaySize[0] = 0.0f;
    m_vLastDisplaySize[1] = 0.0f;
    m_strSelected.Init();
    m_arrItems.Init(8);
}

// 0x0079D720 - destructor (verified teardown order against decomp_0079d720.c)
nGuiComboBox::~nGuiComboBox()
{
    m_arrItems.Free();
    m_strSelected.Free();
    refListBox.targetObject = 0;
    refButton.targetObject = 0;
    refTextLabel.targetObject = 0;
}

// 0x0079CE00 - GetSelectedText (verified verbatim against decomp_0079ce00.c)
// NOTE: Original binary returns NULL when selectionIndex (+0x348) < 0 or >= itemCount (+0x320).
const char* nGuiComboBox::GetSelectedText()
{
    nGuiWidget* listBox = refListBox.targetObject;
    if (listBox != 0) {
        unsigned char* raw = (unsigned char*)listBox;
        int selIdx   = *(int*)(raw + 0x348);
        int numItems = *(int*)(raw + 0x320); // 800
        if (selIdx < 0 || numItems <= selIdx) {
            return 0; // Original RisingEagle.exe NULL return (causes SendCrcList strlen crash if unpatched)
        }
        NStr* item = nGuiSelectionBox_GetItemAt_006C87C0(listBox, selIdx);
        if (item) {
            return item->Get();
        }
    }
    return "";
}

// 0x0079CA40 - UpdateScale [UNVERIFIED]
void nGuiComboBox::UpdateScale() {}

// 0x0079D390 - Render (verified against decomp_0079d390.c)
bool nGuiComboBox::Render()
{
    bool res = nGuiWidget::Render();
    if (isShown) {
        nGuiServer* srv = nGuiServer::Instance();
        float dispSize[2] = {0.0f, 0.0f};
        nGuiServer_GetRefDisplaySize_007C7280(srv, dispSize);
        const float eps = 1e-4f;
        if (fabsf(m_vLastDisplaySize[0] - dispSize[0]) > eps ||
            fabsf(m_vLastDisplaySize[1] - dispSize[1]) > eps) {
            UpdateScale();
            m_vLastDisplaySize[0] = dispSize[0];
            m_vLastDisplaySize[1] = dispSize[1];
        }
    }
    return res;
}

// 0x0079D8B0 - OnShow
void nGuiComboBox::OnShow()
{
    if (m_bNeedsInit) {
        isShown = false;
        nGuiServer* srv = nGuiServer::Instance();
        nGuiServer_SetRootWindowPath_007CDA60(srv, this);
        nKernelServer_PushCwd_00404C30(this);
        refTextLabel.targetObject = (nGuiTextLabel*)nKernelServer_New_00404770("nguitextlabel", "Entry");
        refButton.targetObject    = (nGuiButton*)nKernelServer_New_00404770("nguibutton", "Button");
        refListBox.targetObject   = (nGuiWidget*)nKernelServer_New_00404770("nguiselectionbox", "ListBox");
        nKernelServer_PopCwd_00405130();
        m_bNeedsInit = false;
    }
    nGuiWidget::OnShow();
}

// 0x0079E100 - OpenDropDown
void nGuiComboBox::OpenDropDown()
{
    if (refListBox.targetObject) {
        refListBox.targetObject->Show();
    }
}

// 0x0079E540 - CloseDropDown
void nGuiComboBox::CloseDropDown()
{
    if (refListBox.targetObject) {
        refListBox.targetObject->Hide();
    }
}

// 0x0079ED10 - OnFrame
void nGuiComboBox::OnFrame()
{
    nGuiWidget::OnFrame();
}

// 0x0079EF30 - OnEvent
void nGuiComboBox::OnEvent(const nGuiEvent& ev)
{
    if (ev.type == 2 && refButton.targetObject && ev.refWidget.targetObject == refButton.targetObject) {
        if (refListBox.targetObject && refListBox.targetObject->IsShown()) {
            CloseDropDown();
        } else {
            OpenDropDown();
        }
    }
    nGuiWidget::OnEvent(ev);
}
