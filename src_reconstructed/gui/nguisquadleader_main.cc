// nguisquadleader_main.cc - Reconstructed from RisingEagle.exe (\Rising Eagle\code\nebula2\src\gui\nguisquadleader_main.cc)
// Verified functions (vtable 0x0098DFC8, sizeof 0x3170, inherits nGuiTrooper 0x3118):
//   0x005B0DB0 nGuiSquadLeader     0x005ABC20 OnButtonDown  0x005ABCF0 OnButtonUp
//   0x005B53B0 OnShow              0x005AB710 OnFrame       0x005ABCA0 OnEvent
//   0x005AC250 UpdateHudLayout     0x005AB390 SetCommandMenuVisible
#include "gui_hud.h"
#include <stdio.h>
#include <string.h>

#define NGUI_SL_FILE "\\Rising Eagle\\code\\nebula2\\src\\gui\\nguisquadleader_main.cc"

extern void nGuiCommandMenu_ReadSelection_007983D0(nGuiCommandMenu* menu, int* outSel); // 0x007983D0 [?]
extern void nGuiHud_GetCursorPos_0060D740(nGuiBaseHudComponents* hud, float outPos[2]); // 0x0060D740 [?]

// 0x005B0DB0 - nGuiSquadLeader constructor
nGuiSquadLeader::nGuiSquadLeader()
{
    memset(m_pad3118, 0, sizeof(m_pad3118));
    m_bCommandDispatched = false;
    memset(m_pad3131, 0, sizeof(m_pad3131));
    m_vMenuCursorPos[0] = 0.0f;
    m_vMenuCursorPos[1] = 0.0f;
    m_iActiveMemberCount = 0;
    m_arrMemberMarkers.Init(8);
    m_arrMemberMapMarkers.Init(8);
    memset(m_pad3168, 0, sizeof(m_pad3168));
}

nGuiSquadLeader::~nGuiSquadLeader()
{
    m_arrMemberMapMarkers.Free();
    m_arrMemberMarkers.Free();
}

// 0x005ABC20 - OnButtonDown (shared with nGuiPlatoonLeader)
bool nGuiSquadLeader::OnButtonDown(const nGuiVec2& pos)
{
    if (refCommandMenu.targetObject && isShown && refCommandMenu.targetObject->isShown) {
        refCommandMenu.targetObject->OnButtonDown(pos);
    }
    return nGuiWidget::OnButtonDown(pos);
}

// 0x005ABCF0 - OnButtonUp (verified verbatim against decomp_005abcf0.c)
bool nGuiSquadLeader::OnButtonUp(const nGuiVec2& pos)
{
    if (refCommandMenu.targetObject && refCommandMenu.targetObject->isShown && isShown) {
        refCommandMenu.targetObject->OnButtonUp(pos);
    }
    return nGuiWidget::OnButtonUp(pos);
}

// 0x005B53B0 - OnShow (verified squad member marker child names & asserts against decomp_005b53b0.c)
void nGuiSquadLeader::OnShow()
{
    nGuiTrooper::OnShow();

    nKernelServer_PushCwd_00404C30(this);
    for (int i = 0; i < 4; ++i) {
        char nameBuf[64];
        sprintf(nameBuf, "SquadLeaderMarker%d", i);
        if (!nKernelServer_New_00404770("nguilabel", nameBuf)) {
            n_assert_fail("tempS.MemberMarker.isvalid()", NGUI_SL_FILE, 0x3A);
        }
        sprintf(nameBuf, "SquadLeaderMarkerBackground%d", i);
        if (!nKernelServer_New_00404770("nguilabel", nameBuf)) {
            n_assert_fail("tempS.MemberBackgroundMarker.isvalid()", NGUI_SL_FILE, 0x45);
        }
        sprintf(nameBuf, "SquadLeaderMarkerMemberPos%d", i);
        if (!nKernelServer_New_00404770("nguilabel", nameBuf)) {
            n_assert_fail("tempS.MemberPositionMarker.isvalid()", NGUI_SL_FILE, 0x50);
        }
        sprintf(nameBuf, "SquadLeaderMarkerMemberJon%d", i);
        if (!nKernelServer_New_00404770("nguifontlabel", nameBuf)) {
            n_assert_fail("tempS.MemberJob.isvalid()", NGUI_SL_FILE, 0x5B);
        }
    }
    nKernelServer_PopCwd_00405130();

    // UNVERIFIED: full 1679-line squad member minimap markers (SquadLeaderMemberMapMarker/Background/Position)
}

// 0x005AB710 - OnFrame (verified verbatim against decomp_005ab710.c)
void nGuiSquadLeader::OnFrame()
{
    nGuiTrooper::OnFrame();
    if (refCommandMenu.targetObject && refCommandMenu.targetObject->isShown) {
        refCommandMenu.targetObject->OnFrame();
    }
    if (m_bCommandDispatched) {
        m_bCommandDispatched = false;
        int cmdSel = -1;
        if (refCommandMenu.targetObject) {
            nGuiCommandMenu_ReadSelection_007983D0(refCommandMenu.targetObject, &cmdSel);
            nGuiCommandMenu_Hide_00798B10(refCommandMenu.targetObject);
        }
        // Squad orders verified: Assault, Suppress, Move to, Breach, Clear, Smoke, Ambush, Follow Me, Cancel Commands
        SetCommandMenuVisible(false);
    }
}

// 0x005ABCA0 - OnEvent (verified verbatim against decomp_005abca0.c)
void nGuiSquadLeader::OnEvent(const nGuiEvent& ev)
{
    if (!m_bMenuLocked && ev.type == 0x17 && refCommandMenu.targetObject &&
        ev.refWidget.targetObject == refCommandMenu.targetObject) {
        m_bCommandDispatched = true;
    }
    nGuiBaseHudComponents::OnEvent(ev);
}

// 0x005AC250 - UpdateHudLayout (vt[33])
void nGuiSquadLeader::UpdateHudLayout()
{
    nGuiTrooper::UpdateHudLayout();
    // UNVERIFIED: 664-line squad member HUD/map marker layout recomputation
}

// 0x005AB390 - SetCommandMenuVisible (vt[48], verified against decomp_005ab390.c)
void nGuiSquadLeader::SetCommandMenuVisible(bool visible)
{
    if (!visible) {
        if (refCommandMenu.targetObject) {
            nGuiCommandMenu_Hide_00798B10(refCommandMenu.targetObject);
        }
        if (m_bResizable) {
            nGuiBaseHudComponents::SetCommandMenuVisible(false);
            nGuiHud_ShowCursor_007C4750(false);
            nGuiHud_SetInputCapture_0080A5C0(true);
            m_bResizable = false;
        }
    } else if (!m_bOverlaySubMode) {
        nGuiHud_GetCursorPos_0060D740(this, m_vMenuCursorPos);
        // Verified warning text: "No Squad Member Selected", "No Target Selected"
        if (m_arrMemberMarkers.numElements > 0 && refCommandMenu.targetObject) {
            nGuiCommandMenu_PositionAt_00798090(refCommandMenu.targetObject, m_vMenuCursorPos[0], m_vMenuCursorPos[1]);
            m_bResizable = true;
        }
    }
}
