// nguiplatoonleader_main.cc - Reconstructed from RisingEagle.exe (\Rising Eagle\code\nebula2\src\gui\nguiplatoonleader_main.cc)
// Verified functions (vtable 0x0098E730, sizeof 0x3220, inherits nGuiTrooper 0x3118):
//   0x005C2A90 nGuiPlatoonLeader   0x005ABC20 OnButtonDown  0x005B90D0 OnButtonUp
//   0x005C2C60 OnShow              0x005C07D0 OnFrame       0x005B9080 OnEvent
//   0x005BB400 UpdateHudLayout     0x005B8E70 OnCommandSelectionChanged
//   0x005C19F0 SetCommandMenuVisible
#include "gui_hud.h"
#include <stdio.h>
#include <string.h>

#define NGUI_PL_FILE "\\Rising Eagle\\code\\nebula2\\src\\gui\\nguiplatoonleader_main.cc"

// 0x005C2A90 - nGuiPlatoonLeader constructor
nGuiPlatoonLeader::nGuiPlatoonLeader()
{
    m_arrSquadMarkers.Init(8);
    m_arrSquadMapMarkers.Init(8);
    m_arrSupportMarkers.Init(8);
    memset(m_pad3154, 0, sizeof(m_pad3154));
    m_bCommandDispatched = false;
    memset(m_pad3195, 0, sizeof(m_pad3195));
    m_bSelectionDirty = false;
    m_bSquadMenuDirty = false;
    memset(m_pad3199, 0, sizeof(m_pad3199));
}

nGuiPlatoonLeader::~nGuiPlatoonLeader()
{
    m_arrSupportMarkers.Free();
    m_arrSquadMapMarkers.Free();
    m_arrSquadMarkers.Free();
}

// 0x005ABC20 - OnButtonDown (shared with nGuiSquadLeader, verified verbatim against decomp_005abc20.c)
bool nGuiPlatoonLeader::OnButtonDown(const nGuiVec2& pos)
{
    if (refCommandMenu.targetObject && isShown && refCommandMenu.targetObject->isShown) {
        refCommandMenu.targetObject->OnButtonDown(pos);
    }
    return nGuiWidget::OnButtonDown(pos);
}

// 0x005B90D0 - OnButtonUp (verified verbatim against decomp_005b90d0.c)
bool nGuiPlatoonLeader::OnButtonUp(const nGuiVec2& pos)
{
    if (refCommandMenu.targetObject && isShown && refCommandMenu.targetObject->isShown) {
        refCommandMenu.targetObject->OnButtonUp(pos);
    }
    return nGuiWidget::OnButtonUp(pos);
}

// 0x005C2C60 - OnShow (verified squad & support markers against decomp_005c2c60.c)
void nGuiPlatoonLeader::OnShow()
{
    nGuiTrooper::OnShow();

    nKernelServer_PushCwd_00404C30(this);

    for (int i = 0; i < 3; ++i) {
        char nameBuf[64];
        sprintf(nameBuf, "SquadMarkerBackground%d", i);
        if (!nKernelServer_New_00404770("nguilabel", nameBuf)) {
            n_assert_fail("newSquad.SquadLabelBackground.isvalid()", NGUI_PL_FILE, 0x41);
        }
        sprintf(nameBuf, "SquadMarker%d", i + 1);
        if (!nKernelServer_New_00404770("nguilabel", nameBuf)) {
            n_assert_fail("newSquad.SquadLabel.isvalid()", NGUI_PL_FILE, 0x4C);
        }
        sprintf(nameBuf, "MapSquadBackground%d", i);
        if (!nKernelServer_New_00404770("nguilabel", nameBuf)) {
            n_assert_fail("TempSquadMap.SquadLabelMapBackground.isvalid()", NGUI_PL_FILE, 0x70);
        }
    }

    (void)nKernelServer_New_00404770("nguifontlabel", "PlatoonLeaderCommandSelected");
    nKernelServer_PopCwd_00405130();

    // UNVERIFIED: full 2216-line squad & support marker layout loop (SquadMapMarker1..3, SupportBackgroundLabel)
}

// 0x005C07D0 - OnFrame (verified command dispatch labels against decomp_005c07d0.c)
void nGuiPlatoonLeader::OnFrame()
{
    nGuiTrooper::OnFrame();
    if (refCommandMenu.targetObject && refCommandMenu.targetObject->isShown) {
        refCommandMenu.targetObject->OnFrame();
    }
    if (m_bCommandDispatched) {
        m_bCommandDispatched = false;
        // Command labels verified: Assault, Suppress, Move to, Defend, Hold Position,
        // Cancel Commands, Air Strike - EMP, Air Strike, Smoke Screen, Visual Scan,
        // No Target Selected, No Squad Selected
        SetCommandMenuVisible(false);
    }
    // UNVERIFIED: full 496-line tactical support timer & squad status bar update
}

// 0x005B9080 - OnEvent (verified verbatim against decomp_005b9080.c)
void nGuiPlatoonLeader::OnEvent(const nGuiEvent& ev)
{
    if (!m_bMenuLocked && ev.type == 0x17 && refCommandMenu.targetObject &&
        ev.refWidget.targetObject == refCommandMenu.targetObject) {
        m_bCommandDispatched = true;
    }
    nGuiBaseHudComponents::OnEvent(ev);
}

// 0x005BB400 - UpdateHudLayout (vt[33])
void nGuiPlatoonLeader::UpdateHudLayout()
{
    nGuiTrooper::UpdateHudLayout();
    // UNVERIFIED: 632-line SquadBarColor & platoon squad/support marker layout recomputation
}

// 0x005B8E70 - OnCommandSelectionChanged (vt[47], verified verbatim against decomp_005b8e70.c)
void nGuiPlatoonLeader::OnCommandSelectionChanged(int squadIdx)
{
    nGuiBaseHudComponents::OnCommandSelectionChanged(squadIdx);
    m_bSquadMenuDirty = true;
    m_bSelectionDirty = true;
}

// 0x005C19F0 - SetCommandMenuVisible (vt[48], verified against decomp_005c19f0.c)
void nGuiPlatoonLeader::SetCommandMenuVisible(bool visible)
{
    nGuiBaseHudComponents::SetCommandMenuVisible(visible);
    if (!visible) {
        if (refCommandMenu.targetObject) {
            nGuiCommandMenu_Hide_00798B10(refCommandMenu.targetObject);
        }
        if (m_iHudMode != 1) {
            nGuiHud_ShowCursor_007C4750(false);
            nGuiHud_SetInputCapture_0080A5C0(true);
            m_bResizable = false;
        }
    } else if (refCommandMenu.targetObject) {
        if (m_iHudMode == 1) {
            nGuiCommandMenu_PositionAt_00798090(refCommandMenu.targetObject, m_vMouseAnchor[0], m_vMouseAnchor[1]);
        }
    }
}
