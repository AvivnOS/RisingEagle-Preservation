// nguisessionstatsscreen_main.cc - Reconstructed from RisingEagle.exe (\Rising Eagle\code\nebula2\src\gui\nguisessionstatsscreen_main.cc)
// Verified functions (vtable 0x009972B0, sizeof 0x2230, inherits nGuiFormLayout 0x2C8):
//   0x006822D0 nGuiSessionStatsScreen  0x00682880 OnShow [UNVERIFIED]
//   0x006813D0 OnFrame                 0x006817E0 OnEvent
//   0x0067ED90 UpdateScreenLayout
#include "gui_hud.h"
#include <string.h>

#define NGUI_SESSSTATS_FILE "\\Rising Eagle\\code\\nebula2\\src\\gui\\nguisessionstatsscreen_main.cc"

extern void nGameSpy_RequestPlayerProfile_00432060(int profileId); // 0x00432060 [?]

// 0x006822D0 - nGuiSessionStatsScreen constructor
nGuiSessionStatsScreen::nGuiSessionStatsScreen()
{
    memset(m_pad02C8, 0, sizeof(m_pad02C8));
    refTeamTabA.targetObject = 0;
    refTeamTabB.targetObject = 0;
    memset(m_pad0538, 0, sizeof(m_pad0538));
    refProfileButton.targetObject = 0;
    refCloseButton.targetObject = 0;
    memset(m_pad0648, 0, sizeof(m_pad0648));
    m_bProfileFetchFailed = false;
    m_bProfileFetchActive = false;
    memset(m_pad219A, 0, sizeof(m_pad219A));
    m_iSelectedTeam = 0;
    m_iSelectedRow = 0;
    memset(m_pad21A4, 0, sizeof(m_pad21A4));
    m_dProfileFetchStartTime = 0.0;
    m_iProfileCountdownFrames = -1;
    memset(m_pad21CC, 0, sizeof(m_pad21CC));
}

nGuiSessionStatsScreen::~nGuiSessionStatsScreen()
{
    refCloseButton.targetObject = 0;
    refProfileButton.targetObject = 0;
    refTeamTabB.targetObject = 0;
    refTeamTabA.targetObject = 0;
}

// 0x00682880 - OnShow [UNVERIFIED - Ghidra decompile timed out]
void nGuiSessionStatsScreen::OnShow()
{
    nGuiServer* srv = nGuiServer::Instance();
    nGuiServer_SetRootWindowPath_007CDA60(srv, this);
    m_vRefSize[0] = srv->m_vRefSize[0];
    m_vRefSize[1] = srv->m_vRefSize[1];
    // UNVERIFIED: multi-row scoreboard & session summary table instantiation
    nGuiWidget::OnShow();
}

// 0x006813D0 - OnFrame (verified profile fetch countdown & timeout message against decomp_006813d0.c)
void nGuiSessionStatsScreen::OnFrame()
{
    if (m_iProfileCountdownFrames > 0) {
        m_iProfileCountdownFrames--;
        if (m_iProfileCountdownFrames == 0) {
            m_iProfileCountdownFrames = -1;
            nGuiServer_SetWaitingCursor_007CCC20(true);
            nGameSpy_RequestPlayerProfile_00432060(m_iSelectedRow);
            m_dProfileFetchStartTime = nTimeServer_GetTime_004059B0();
        }
    }
    if (m_bProfileFetchFailed) {
        m_bProfileFetchFailed = false;
        nGuiServer_ShowPopupMsg_00707680_Helper("Failed to retrieve player's profile.\nPlease try again.");
    }
}

// 0x006817E0 - OnEvent (verified brushes & tab/profile dispatch against decomp_006817e0.c)
void nGuiSessionStatsScreen::OnEvent(const nGuiEvent& ev)
{
    if (ev.type != 2) {
        return;
    }
    nGuiWidget* src = ev.refWidget.targetObject;
    if (refTeamTabA.targetObject && src == refTeamTabA.targetObject) {
        m_iSelectedTeam = 0;
        refTeamTabA.targetObject->defaultBrush.name.Set("ButtonBackground1");
        if (refTeamTabB.targetObject) {
            refTeamTabB.targetObject->defaultBrush.name.Set("TableHeaderBackground");
        }
    } else if (refTeamTabB.targetObject && src == refTeamTabB.targetObject) {
        m_iSelectedTeam = 1;
        refTeamTabB.targetObject->defaultBrush.name.Set("ButtonBackground1");
        if (refTeamTabA.targetObject) {
            refTeamTabA.targetObject->defaultBrush.name.Set("TableHeaderBackground");
        }
    } else if (refProfileButton.targetObject && src == refProfileButton.targetObject) {
        m_iProfileCountdownFrames = 2;
    } else if (refCloseButton.targetObject && src == refCloseButton.targetObject) {
        Hide();
    }
}

// 0x0067ED90 - UpdateScreenLayout (vt[33])
void nGuiSessionStatsScreen::UpdateScreenLayout()
{
    // UNVERIFIED: 207-line session scoreboard column & tab layout recomputation
}
