// nguibattlehacker_main.cc - Reconstructed from RisingEagle.exe (\Rising Eagle\code\nebula2\src\gui\nguibattlehacker_main.cc)
// Verified functions (vtable 0x0098EEA0, sizeof 0x3280, inherits nGuiTrooper 0x3118):
//   0x005CC520 nGuiBattleHacker     0x005C7CF0 OnMouseMoved   0x005CC1C0 OnButtonDown
//   0x005CC8F0 OnShow               0x005C7CC0 OnFrame        0x005C7390 OnEvent
//   0x005CB7B0 UpdateHudLayout      0x005C7BA0 SetHackIndicatorVisible
#include "gui_hud.h"
#include <stdio.h>
#include <string.h>

#define NGUI_BH_FILE "\\Rising Eagle\\code\\nebula2\\src\\gui\\nguibattlehacker_main.cc"

extern bool  nGuiBattleHacker_TickHackProgress_005C76B0(nGuiBattleHacker* bh); // 0x005C76B0 [?]
extern void* nBattleHacker_GetActiveEntity_00468680();                         // 0x00468680 [?]
extern void  nBattleHacker_OnGridClick_0046A760(void* bhEntity);               // 0x0046A760 [?]

// 0x005CC520 - nGuiBattleHacker constructor
nGuiBattleHacker::nGuiBattleHacker()
{
    memset(m_pad3118, 0, sizeof(m_pad3118));
    m_bHackProgressActive = false;
    memset(m_pad312D, 0, sizeof(m_pad312D));
    m_iActiveItButtonCount = 0;
    m_arrItButtons.Init(16);
    memset(m_pad3164, 0, sizeof(m_pad3164));
    refHackMenuFrame.targetObject = 0;
    refRepairSign.targetObject = 0;
    refItMap.targetObject = 0;
    refHackingCircle.targetObject = 0;
    memset(m_pad31F4, 0, sizeof(m_pad31F4));
    refSubmitButton.targetObject = 0;
    refRejectMessage.targetObject = 0;
    m_arrHackMenuButtons.Init(16);
    memset(m_pad3268, 0, sizeof(m_pad3268));
}

nGuiBattleHacker::~nGuiBattleHacker()
{
    m_arrHackMenuButtons.Free();
    m_arrItButtons.Free();
    refRejectMessage.targetObject = 0;
    refSubmitButton.targetObject = 0;
    refHackingCircle.targetObject = 0;
    refItMap.targetObject = 0;
    refRepairSign.targetObject = 0;
    refHackMenuFrame.targetObject = 0;
}

// 0x005C7CF0 - OnMouseMoved (verified verbatim against decomp_005c7cf0.c)
bool nGuiBattleHacker::OnMouseMoved(const nGuiVec2& pos)
{
    if (!isShown) {
        return false;
    }
    nGuiBaseHudComponents::OnMouseMoved(pos);
    if (refItMap.targetObject && refItMap.targetObject->isShown) {
        for (int i = 0; i < m_iActiveItButtonCount && i < m_arrItButtons.numElements; ++i) {
            if (m_arrItButtons.elements && m_arrItButtons.elements[i]) {
                m_arrItButtons.elements[i]->OnMouseMoved(pos);
            }
        }
    }
    return true;
}

// 0x005CC1C0 - OnButtonDown (verified IT button click dispatch against decomp_005cc1c0.c)
bool nGuiBattleHacker::OnButtonDown(const nGuiVec2& pos)
{
    if (!isShown) {
        return false;
    }
    if (!m_bMenuLocked && m_arrItButtons.numElements > 0) {
        for (int i = 0; i < m_arrItButtons.numElements; ++i) {
            nGuiWidget* btn = m_arrItButtons.elements ? m_arrItButtons.elements[i] : 0;
            if (btn && btn->Inside(pos) && btn->enabled) {
                void* bhEntity = nBattleHacker_GetActiveEntity_00468680();
                if (bhEntity) {
                    nBattleHacker_OnGridClick_0046A760(bhEntity);
                }
                break;
            }
        }
    }
    return nGuiWidget::OnButtonDown(pos);
}

// 0x005CC8F0 - OnShow (verified child names & assertions against decomp_005cc8f0.c)
void nGuiBattleHacker::OnShow()
{
    nGuiTrooper::OnShow();

    nKernelServer_PushCwd_00404C30(this);

    refHackMenuFrame.targetObject = (nGuiLabel*)nKernelServer_New_00404770("nguilabel", "HackMenuFrame");
    if (!refHackMenuFrame.targetObject) {
        n_assert_fail("HackMenuFrame.isvalid()", NGUI_BH_FILE, 0x35);
    }

    refRepairSign.targetObject = (nGuiLabel*)nKernelServer_New_00404770("nguilabel", "RepairSign");
    if (!refRepairSign.targetObject) {
        n_assert_fail("RepairSign.isvalid()", NGUI_BH_FILE, 0x40);
    }

    refItMap.targetObject = (nGuiLabel*)nKernelServer_New_00404770("nguilabel", "ItMap");
    if (!refItMap.targetObject) {
        n_assert_fail("ItMap.isvalid()", NGUI_BH_FILE, 0x52);
    }

    refHackingCircle.targetObject = (nGuiLabel*)nKernelServer_New_00404770("nguilabel", "HackingCircle");
    if (!refHackingCircle.targetObject) {
        n_assert_fail("hackingCircle.isvalid()", NGUI_BH_FILE, 0x66);
    }

    if (!nKernelServer_New_00404770("nguifontlabel", "ITClock")) {
        n_assert_fail("ITClock", NGUI_BH_FILE, 0x72);
    }
    if (!nKernelServer_New_00404770("nguifontlabel", "ITDescription")) {
        n_assert_fail("ITDescription", NGUI_BH_FILE, 0x77);
    }
    if (!nKernelServer_New_00404770("nguifontlabel", "ITLevel")) {
        n_assert_fail("ITLevelString", NGUI_BH_FILE, 0x7C);
    }

    refSubmitButton.targetObject = (nGuiButton*)nKernelServer_New_00404770("nguibutton", "SubmitButton");
    if (!refSubmitButton.targetObject) {
        n_assert_fail("SubmitButton.isvalid()", NGUI_BH_FILE, 0x81);
    }

    refRejectMessage.targetObject = (nGuiLabel*)nKernelServer_New_00404770("nguilabel", "RejectMessage");
    if (!refRejectMessage.targetObject) {
        n_assert_fail("RejectMessage.isvalid()", NGUI_BH_FILE, 0xD9);
    }

    nKernelServer_PopCwd_00405130();
    // UNVERIFIED: full 1279-line security grid node (ItButton%d / CheckButton) layout loop
}

// 0x005C7CC0 - OnFrame (verified verbatim against decomp_005c7cc0.c)
void nGuiBattleHacker::OnFrame()
{
    nGuiTrooper::OnFrame();
    if (m_bHackProgressActive) {
        m_bHackProgressActive = nGuiBattleHacker_TickHackProgress_005C76B0(this);
    }
}

// 0x005C7390 - OnEvent (verified hack menu button dispatch against decomp_005c7390.c)
void nGuiBattleHacker::OnEvent(const nGuiEvent& ev)
{
    if (ev.type != 2 || m_bMenuLocked) {
        nGuiBaseHudComponents::OnEvent(ev);
        return;
    }
    nGuiWidget* src = ev.refWidget.targetObject;
    for (int i = 0; i < m_arrHackMenuButtons.numElements; ++i) {
        nGuiButton* btn = m_arrHackMenuButtons.elements ? m_arrHackMenuButtons.elements[i].command.targetObject : 0;
        if (btn && src == btn) {
            (void)nBattleHacker_GetActiveEntity_00468680();
            return;
        }
    }
    if (refSubmitButton.targetObject && src == refSubmitButton.targetObject) {
        m_bHackProgressActive = true;
    }
}

// 0x005CB7B0 - UpdateHudLayout (vt[33])
void nGuiBattleHacker::UpdateHudLayout()
{
    nGuiTrooper::UpdateHudLayout();
    // UNVERIFIED: 254-line BattleHacker security grid & hacking circle layout update
}

// 0x005C7BA0 - SetHackIndicatorVisible (vt[49], verified verbatim against decomp_005c7ba0.c)
void nGuiBattleHacker::SetHackIndicatorVisible(bool visible)
{
    if (!refHackingCircle.targetObject) {
        n_assert_fail("this->targetObject", "../../code/nebula2/inc\\kernel/nref.h", 0xCC);
    }
    if (!visible) {
        refHackingCircle.targetObject->Hide();
    } else if (!refHackingCircle.targetObject->isShown) {
        refHackingCircle.targetObject->Show();
    }
}
