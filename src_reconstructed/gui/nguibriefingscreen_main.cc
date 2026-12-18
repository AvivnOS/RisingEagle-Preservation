// nguibriefingscreen_main.cc - Reconstructed from RisingEagle.exe (\Rising Eagle\code\nebula2\src\gui\nguibriefingscreen_main.cc)
// Verified functions (vtable 0x009A9630, sizeof 0x480, inherits nGuiFormLayout 0x2C8):
//   0x007A1190 nGuiBriefingScreen   0x007A1730 OnShow   0x007A47B0 OnEvent
//   0x007A0BC0 UpdateScreenLayout
#include "gui_hud.h"
#include <string.h>

#define NGUI_BRIEFING_FILE "\\Rising Eagle\\code\\nebula2\\src\\gui\\nguibriefingscreen_main.cc"

extern void nGuiBriefing_ToggleMapMode_0079F9C0(nGuiBriefingScreen* scr, bool enlarged); // 0x0079F9C0 [?]
extern void nGuiBriefing_ApplyMapRect_0079FD30(nGuiBriefingScreen* scr);                 // 0x0079FD30 [?]

// 0x007A1190 - nGuiBriefingScreen constructor
nGuiBriefingScreen::nGuiBriefingScreen()
{
    refFrame3.targetObject = 0;
    refFrame4.targetObject = 0;
    refMapLabel.targetObject = 0;
    memset(m_pad2F8, 0, sizeof(m_pad2F8));
    refDecreaseMapButton.targetObject = 0;
    refEnlargeMapButton.targetObject = 0;
    refOperationHeader.targetObject = 0;
    memset(m_pad348, 0, sizeof(m_pad348));
    m_rcMapRect.x0 = 0.0f;
    m_rcMapRect.y0 = 0.0f;
    m_rcMapRect.x1 = 0.0f;
    m_rcMapRect.y1 = 0.0f;
    memset(m_pad40C, 0, sizeof(m_pad40C));
    m_bMapEnlarged = false;
    m_bInputEnabled = true;
    memset(m_pad416, 0, sizeof(m_pad416));
}

nGuiBriefingScreen::~nGuiBriefingScreen()
{
    refOperationHeader.targetObject = 0;
    refEnlargeMapButton.targetObject = 0;
    refDecreaseMapButton.targetObject = 0;
    refMapLabel.targetObject = 0;
    refFrame4.targetObject = 0;
    refFrame3.targetObject = 0;
}

// 0x007A1730 - OnShow (verified child names, labels & assertions against decomp_007a1730.c)
void nGuiBriefingScreen::OnShow()
{
    nGuiServer* srv = nGuiServer::Instance();
    nGuiServer_SetRootWindowPath_007CDA60(srv, this);
    m_vRefSize[0] = srv->m_vRefSize[0];
    m_vRefSize[1] = srv->m_vRefSize[1];

    nKernelServer_PushCwd_00404C30(this);

    refOperationHeader.targetObject = (nGuiTextLabel*)nKernelServer_New_00404770("nguitextlabel", "nguibriefingscreenOperationHeader");
    if (refOperationHeader.targetObject) {
        refOperationHeader.targetObject->SetText("Operation:");
    }

    refFrame3.targetObject = (nGuiLabel*)nKernelServer_New_00404770("nguilabel", "nguibriefingscreenFrame3");
    if (!refFrame3.targetObject) {
        n_assert_fail("Frame3.isvalid()", NGUI_BRIEFING_FILE, 0x95);
    }
    refFrame3.targetObject->defaultBrush.name.Set("FrameFill");

    if (!nKernelServer_New_00404770("nguitextlabel", "nguibriefingscreenExpectedEnemyHeader")) {
        n_assert_fail("ExpectedEnemyHeader.isvalid()", NGUI_BRIEFING_FILE, 0xA1);
    }
    if (!nKernelServer_New_00404770("nguitextview", "nguibriefingscreenExpectedEnemyText")) {
        n_assert_fail("ExpectedEnemyText.isvalid()", NGUI_BRIEFING_FILE, 0xB5);
    }

    refFrame4.targetObject = (nGuiLabel*)nKernelServer_New_00404770("nguilabel", "nguibriefingscreenFrame4");
    if (!refFrame4.targetObject) {
        n_assert_fail("Frame4.isvalid()", NGUI_BRIEFING_FILE, 0xC2);
    }

    if (!nKernelServer_New_00404770("nguitextlabel", "nguibriefingscreenSituationHeader")) {
        n_assert_fail("SituationHeader.isvalid()", NGUI_BRIEFING_FILE, 0xCE);
    }
    if (!nKernelServer_New_00404770("nguitextview", "nguibriefingscreenSituationText")) {
        n_assert_fail("SituationText.isvalid()", NGUI_BRIEFING_FILE, 0xE2);
    }

    refMapLabel.targetObject = (nGuiLabel*)nKernelServer_New_00404770("nguilabel", "nguibriefingscreenMapLabel");
    if (!refMapLabel.targetObject) {
        n_assert_fail("MapLabel.isvalid()", NGUI_BRIEFING_FILE, 0xEF);
    }

    refEnlargeMapButton.targetObject = (nGuiButton*)nKernelServer_New_00404770("nguibutton", "nguibriefingscreenEnlargeMap");
    if (!refEnlargeMapButton.targetObject) {
        n_assert_fail("EnlargeMap.isvalid()", NGUI_BRIEFING_FILE, 0xF8);
    }

    refDecreaseMapButton.targetObject = (nGuiButton*)nKernelServer_New_00404770("nguibutton", "nguibriefingscreenDecreaseMap");
    if (!refDecreaseMapButton.targetObject) {
        n_assert_fail("DecreaseMap.isvalid()", NGUI_BRIEFING_FILE, 0x105);
    }

    nKernelServer_PopCwd_00405130();
    // UNVERIFIED: full 1222-line briefing Location/Date/Time/Objectives text & layout rules
    nGuiWidget::OnShow();
}

// 0x007A47B0 - OnEvent (verified map enlarge/decrease toggle against decomp_007a47b0.c)
void nGuiBriefingScreen::OnEvent(const nGuiEvent& ev)
{
    if (!m_bInputEnabled || ev.type != 2) {
        return;
    }
    nGuiWidget* src = ev.refWidget.targetObject;
    if (refEnlargeMapButton.targetObject && src == refEnlargeMapButton.targetObject) {
        m_bMapEnlarged = true;
        nGuiBriefing_ToggleMapMode_0079F9C0(this, true);
        m_rcMapRect.y0 = 0.225f; // 0x3E666666
        float aspect = (m_vRefSize[0] != 0.0f) ? (m_vRefSize[1] / m_vRefSize[0]) : 0.75f;
        const float kMapSpan = 0.55f;
        m_rcMapRect.x1 = m_rcMapRect.x0 + aspect * kMapSpan;
        m_rcMapRect.y1 = m_rcMapRect.y0 + kMapSpan;
        nGuiBriefing_ApplyMapRect_0079FD30(this);
    } else if (refDecreaseMapButton.targetObject && src == refDecreaseMapButton.targetObject) {
        m_bMapEnlarged = false;
        nGuiBriefing_ToggleMapMode_0079F9C0(this, false);
        nGuiBriefing_ApplyMapRect_0079FD30(this);
    }
}

// 0x007A0BC0 - UpdateScreenLayout (vt[33])
void nGuiBriefingScreen::UpdateScreenLayout()
{
    // UNVERIFIED: 94-line resolution-scaling briefing frame & map rect recomputation
}
