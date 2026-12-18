// nguileaderboardsscreen_main.cc - Reconstructed from RisingEagle.exe (\Rising Eagle\code\nebula2\src\gui\nguileaderboardsscreen_main.cc)
// Verified functions (vtable 0x009A1FF8, sizeof 0x5C0):
//   0x00723A90 nGuiLeaderBoardsScreen
//   0x0071DA60 OnMouseMoved
//   0x0071FA70 OnShow
//   0x00723E70 OnFrame
//   0x007246E0 OnEvent
#include "gui_screens.h"
#include <string.h>

#define NGUI_LEADERBOARDS_FILE "\\Rising Eagle\\code\\nebula2\\src\\gui\\nguileaderboardsscreen_main.cc"

extern void nGuiLeaderBoards_RequestSort_00432D30(const char* colName);         // 0x00432D30 [?]

// 0x00723A90 - nGuiLeaderBoardsScreen constructor
nGuiLeaderBoardsScreen::nGuiLeaderBoardsScreen()
{
    refBoardTable.targetObject = 0;
    refStatusLabel.targetObject = 0;
    refHeader1Button.targetObject = 0;
    memset(m_pad2F8, 0, sizeof(m_pad2F8));
    m_bFlag590 = false;
    m_bQueryPending = false;
    m_bQueryTimedOut = false;
    memset(m_pad593, 0, sizeof(m_pad593));
}

nGuiLeaderBoardsScreen::~nGuiLeaderBoardsScreen()
{
    refHeader1Button.targetObject = 0;
    refStatusLabel.targetObject = 0;
    refBoardTable.targetObject = 0;
}

// 0x0071DA60 - OnMouseMoved
bool nGuiLeaderBoardsScreen::OnMouseMoved(const nGuiVec2& pos)
{
    if (!isShown) return false;
    // UNVERIFIED: per-column header hover highlight loop (+0x2F4..+0x439) omitted
    return nGuiWidget::OnMouseMoved(pos);
}

// 0x00723E70 - OnFrame (verified timeout status message & TotalSkill query against decomp_00723e70.c)
void nGuiLeaderBoardsScreen::OnFrame()
{
    if (!isShown) return;
    if (m_bQueryTimedOut && refStatusLabel.targetObject) {
        refStatusLabel.targetObject->SetText("Operation timed out, please try again");
        m_bQueryPending = false;
    }
    // UNVERIFIED: full Sake leaderboard response polling & row fill omitted
    nGuiWidget::OnFrame();
}

// 0x007246E0 - OnEvent (verified Header1 sort & arrow brushes against decomp_007246e0.c)
void nGuiLeaderBoardsScreen::OnEvent(const nGuiEvent& ev)
{
    if (ev.type != 2) return;
    nGuiWidget* src = ev.refWidget.targetObject;
    if (refHeader1Button.targetObject && src == refHeader1Button.targetObject) {
        m_bFlag590 = !m_bFlag590;
        refHeader1Button.targetObject->defaultBrush.name.Set(
            m_bFlag590 ? "TableHeaderUpArrow" : "TableHeaderDownArrow");
        m_bQueryPending = true;
        m_bQueryTimedOut = false;
        nGuiLeaderBoards_RequestSort_00432D30("TotalSkill");
    }
}

// 0x0071FA70 - OnShow (verified LeaderBoardHeader1 assertion against decomp_0071fa70.c)
void nGuiLeaderBoardsScreen::OnShow()
{
    nGuiServer* srv = nGuiServer::Instance();
    nGuiServer_SetRootWindowPath_007CDA60(srv, this);
    m_vRefSize[0] = srv->m_vRefSize[0];
    m_vRefSize[1] = srv->m_vRefSize[1];

    nKernelServer_PushCwd_00404C30(this);
    refBoardTable.targetObject = (nGuiTextTable*)nKernelServer_New_00404770("nguitexttable", "LeaderBoardTable");
    refStatusLabel.targetObject = (nGuiTextLabel*)nKernelServer_New_00404770("nguitextlabel", "SerialNumberHeader");
    refHeader1Button.targetObject = (nGuiButton*)nKernelServer_New_00404770("nguibutton", "LeaderBoardHeader1");
    if (!refHeader1Button.targetObject) {
        n_assert_fail("Header1.TableHeaderButton.isvalid()", NGUI_LEADERBOARDS_FILE, 0x7E);
    }
    // UNVERIFIED: remaining leaderboard header/filter widgets omitted
    nKernelServer_PopCwd_00405130();

    nGuiWidget::OnShow();
}
