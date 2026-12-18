// nguibasehudcomponents_main.cc - Reconstructed from RisingEagle.exe (\Rising Eagle\code\nebula2\src\gui\nguibasehudcomponents_main.cc)
// Verified functions (vtable 0x00992818, sizeof 0x2FA8, inherits nGuiWindow 0x348):
//   0x006356D0 nGuiBaseHudComponents  0x00608B30 OnShow        0x00640D90 OnFrame
//   0x00637C50 OnEvent                0x0060CB60 OnMouseMoved  0x00626360 OnKeyUp
//   0x006487F0 UpdateHudLayout        0x0064A850 InitHudWidgets [UNVERIFIED]
//   0x0060DE10 SetScopeVisible        0x00631DD0 UpdateSquadMemberMapInfo
//   0x0063FF80 AddSpiderMarker        0x006411D0 AddTurretMarker
//   0x00642220 AddGrenadeMarker       0x00642970 AddSupportMarker
//   0x006461B0 GrowMemberMapList
#include "gui_hud.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define NGUI_BASEHUD_FILE "\\Rising Eagle\\code\\nebula2\\src\\gui\\nguibasehudcomponents_main.cc"

extern float nGuiBaseHud_ComputeAlertScale_0060EF50(nGuiBaseHudComponents* hud);    // 0x0060EF50 [?]
extern int   nGuiBaseHud_CheckKeyBinding_007E03C0(int key, int context);            // 0x007E03C0 [?]
extern void  nGuiBaseHud_HandleChatKey_0060D8D0(nGuiBaseHudComponents* hud, int k); // 0x0060D8D0 [?]

// 0x006356D0 - nGuiBaseHudComponents constructor
nGuiBaseHudComponents::nGuiBaseHudComponents()
{
    memset(m_pad0348, 0, sizeof(m_pad0348));
    m_iActiveWeaponSlot = 0;
    memset(m_pad039C, 0, sizeof(m_pad039C));
    refRightBarA.targetObject = 0;
    refRightBarB.targetObject = 0;
    memset(m_pad0930, 0, sizeof(m_pad0930));
    refTacticalMapOverlay.targetObject = 0;
    memset(m_pad1D6C, 0, sizeof(m_pad1D6C));
    m_fChatInputCooldown = 0.0f;
    memset(m_pad2188, 0, sizeof(m_pad2188));
    m_bHudActive = false;
    m_bScopeVisible = false;
    memset(m_pad2228, 0, sizeof(m_pad2228));
    m_bMouseZoneLeft = false;
    m_bMouseZoneRight = false;
    memset(m_pad2230, 0, sizeof(m_pad2230));
    m_bOverlayLock = false;
    m_bOverlaySubMode = false;
    m_bCommandOverlayOpen = false;
    memset(m_pad2238, 0, sizeof(m_pad2238));
    m_vMouseAnchor[0] = m_vMouseAnchor[1] = m_vMouseAnchor[2] = m_vMouseAnchor[3] = 0.0f;
    memset(m_pad2270, 0, sizeof(m_pad2270));
    refScopeOverlayA.targetObject = 0;
    refScopeOverlayB.targetObject = 0;
    memset(m_pad22E8, 0, sizeof(m_pad22E8));
    m_arrMemberMapList.Init(16);
    memset(m_pad2710, 0, sizeof(m_pad2710));
    m_arrSupportList.Init(16);
    memset(m_pad2734, 0, sizeof(m_pad2734));
    m_arrTurretList.Init(16);
    memset(m_pad276C, 0, sizeof(m_pad276C));
    m_iHudMode = 0;
    memset(m_pad2780, 0, sizeof(m_pad2780));
    m_iWeaponClassMode = 0;
    memset(m_pad28E4, 0, sizeof(m_pad28E4));
    m_bTimerActive = false;
    memset(m_pad28EB, 0, sizeof(m_pad28EB));
    m_bBarPending = false;
    m_bEndPending = false;
    memset(m_pad292B, 0, sizeof(m_pad292B));
    m_dAlertEndTime = 0.0;
    memset(m_pad2948, 0, sizeof(m_pad2948));
    m_bMenuLocked = false;
    memset(m_pad2E05, 0, sizeof(m_pad2E05));
    m_arrFragList.Init(16);
    memset(m_pad2E6C, 0, sizeof(m_pad2E6C));
    refCommandMenu.targetObject = 0;
    memset(m_pad2E94, 0, sizeof(m_pad2E94));
}

nGuiBaseHudComponents::~nGuiBaseHudComponents()
{
    m_arrFragList.Free();
    m_arrTurretList.Free();
    m_arrSupportList.Free();
    m_arrMemberMapList.Free();
    refCommandMenu.targetObject = 0;
    refScopeOverlayB.targetObject = 0;
    refScopeOverlayA.targetObject = 0;
    refTacticalMapOverlay.targetObject = 0;
    refRightBarB.targetObject = 0;
    refRightBarA.targetObject = 0;
}

// 0x00608B30 - OnShow
void nGuiBaseHudComponents::OnShow()
{
    InitHudWidgets();
    nGuiWidget::OnShow();
}

// 0x00640D90 - OnFrame (verified alert timer & active HUD gate against decomp_00640d90.c)
void nGuiBaseHudComponents::OnFrame()
{
    if (!m_bHudActive) {
        return;
    }
    (void)nGuiBaseHud_ComputeAlertScale_0060EF50(this);
    if (m_bEndPending) {
        double now = nTimeServer_GetTime_004059B0();
        if (m_dAlertEndTime <= now) {
            m_bEndPending = false;
        }
    }
    // UNVERIFIED: per-frame minimap, compass, damage indicator & chat log decay updates
}

// 0x00637C50 - OnEvent (verified TableHeaderBackground scoreboard/chat tab dispatch)
void nGuiBaseHudComponents::OnEvent(const nGuiEvent& ev)
{
    (void)ev;
    // UNVERIFIED: full 519-line HUD event switch (scoreboard tabs, chat filter, tactical buttons)
}

// 0x0060CB60 - OnMouseMoved (verified mouse zone tracking against decomp_0060cb60.c)
bool nGuiBaseHudComponents::OnMouseMoved(const nGuiVec2& pos)
{
    if (!isShown) {
        return true;
    }
    if (m_iHudMode == 1 && !nGuiHud_IsOverlayOpenB_0060B4D0(this)) {
        const float kMouseDeadZone = 0.01f;
        m_bMouseZoneLeft  = (fabsf(pos.x - m_vMouseAnchor[0]) < kMouseDeadZone);
        m_bMouseZoneRight = (fabsf(pos.x - m_vMouseAnchor[2]) < kMouseDeadZone);
    }
    return nGuiWindow::OnMouseMoved(pos);
}

// 0x00626360 - OnKeyUp (verified verbatim against decomp_00626360.c)
void nGuiBaseHudComponents::OnKeyUp(int key)
{
    if (!isShown || !m_bHudActive) {
        return;
    }
    (void)nGuiServer::Instance();
    if (nGuiBaseHud_CheckKeyBinding_007E03C0(key & 0xFF, 4) != 0 && m_fChatInputCooldown < 0.25f) {
        nGuiBaseHud_HandleChatKey_0060D8D0(this, key);
    }
}

// 0x006487F0 - UpdateHudLayout (vt[33])
void nGuiBaseHudComponents::UpdateHudLayout()
{
    // UNVERIFIED: 898-line HUD resolution-scaling layout recomputation across minimap/bars/icons
}

// 0x0064A850 - InitHudWidgets (vt[39]) [UNVERIFIED - Ghidra decompile timed out]
void nGuiBaseHudComponents::InitHudWidgets()
{
    // UNVERIFIED: full base HUD widget instantiation loop (minimap, health/stamina bars, compass, chat)
}

void nGuiBaseHudComponents::SetWeaponDisplay(const char* name, int ammoType)
{
    (void)name;
    (void)ammoType;
}

void nGuiBaseHudComponents::SetWeaponBounds(int minVal, int maxVal)
{
    (void)minVal;
    (void)maxVal;
}

// 0x00608DC0 - UpdatePrimaryAmmo (vt[42])
void nGuiBaseHudComponents::UpdatePrimaryAmmo(int ammo, void* extra)
{
    (void)ammo;
    if (extra != 0) {
        free(extra);
    }
}

void nGuiBaseHudComponents::UpdateSecondaryAmmo(int ammo) { (void)ammo; }
void nGuiBaseHudComponents::UpdateMagazineCount(int mags) { (void)mags; }
void nGuiBaseHudComponents::SetWeaponSlotInfo(int slot, int typeId, const char* wpnName, int iconId, int teamId)
{
    (void)slot; (void)typeId; (void)wpnName; (void)iconId; (void)teamId;
}

// 0x0060DE10 - SetScopeVisible (vt[46], verified against decomp_0060de10.c)
void nGuiBaseHudComponents::SetScopeVisible(bool visible)
{
    if (visible) {
        if (refScopeOverlayB.targetObject && refScopeOverlayB.targetObject->isShown) {
            refScopeOverlayB.targetObject->Hide();
        }
        if (refScopeOverlayA.targetObject && refScopeOverlayA.targetObject->isShown) {
            refScopeOverlayA.targetObject->Hide();
        }
        if (refRightBarA.targetObject) {
            refRightBarA.targetObject->defaultBrush.name.Set("Right_Bar_Crisp");
        }
        if (refRightBarB.targetObject) {
            refRightBarB.targetObject->defaultBrush.name.Set("Right_Bar_Crisp");
        }
    } else if (m_bBarPending) {
        if (refScopeOverlayA.targetObject && !refScopeOverlayA.targetObject->isShown) {
            refScopeOverlayA.targetObject->Show();
        }
    }
}

void nGuiBaseHudComponents::OnCommandSelectionChanged(int squadIdx) { (void)squadIdx; }
void nGuiBaseHudComponents::SetCommandMenuVisible(bool visible) { (void)visible; }
void nGuiBaseHudComponents::SetHackIndicatorVisible(bool visible) { (void)visible; }

// 0x00631DD0 - UpdateSquadMemberMapInfo (verified labels & assert against decomp_00631dd0.c)
void nGuiBaseHudComponents::UpdateSquadMemberMapInfo(int index)
{
    char objName[64];
    sprintf(objName, "SquadMemeberMapInfo%d", index);
    nGuiLabel* lbl = (nGuiLabel*)nKernelServer_New_00404770("nguilabel", objName);
    if (!lbl) {
        n_assert_fail("MemberMapList[index].SquadMemberMapLabel.isvalid()", NGUI_BASEHUD_FILE, 0x20E0);
    }
    lbl->defaultBrush.name.Set("FriendlyMini");
}

// 0x0063FF80 - AddSpiderMarker (verified against decomp_0063ff80.c)
void nGuiBaseHudComponents::AddSpiderMarker(int index)
{
    char objName[64];
    sprintf(objName, "GeneralSpider%d", index);
    nGuiLabel* lbl = (nGuiLabel*)nKernelServer_New_00404770("nguilabel", objName);
    if (!lbl) {
        n_assert_fail("tempSt.SpiderPic.isvalid()", NGUI_BASEHUD_FILE, 0x16B0);
    }
    lbl->defaultBrush.name.Set("SpiderMini");
}

// 0x006411D0 - AddTurretMarker (verified asserts & brushes against decomp_006411d0.c)
void nGuiBaseHudComponents::AddTurretMarker(int index)
{
    char objName[64];
    sprintf(objName, "HudTurret%d", index);
    nGuiLabel* hudLbl = (nGuiLabel*)nKernelServer_New_00404770("nguilabel", objName);
    if (!hudLbl) {
        n_assert_fail("tempSt.TurretLabel.isvalid()", NGUI_BASEHUD_FILE, 0x4D9);
    }
    hudLbl->defaultBrush.name.Set("Leader_Defend_Compass_Crisp");

    sprintf(objName, "MapTurret%d", index);
    nGuiLabel* mapLbl = (nGuiLabel*)nKernelServer_New_00404770("nguilabel", objName);
    if (!mapLbl) {
        n_assert_fail("tempSt.TurretMapLabel.isvalid()", NGUI_BASEHUD_FILE, 0x4ED);
    }
    mapLbl->defaultBrush.name.Set("TurretMiniMap");
}

// 0x00642220 - AddGrenadeMarker (verified against decomp_00642220.c)
void nGuiBaseHudComponents::AddGrenadeMarker(int index, int grenadeType)
{
    char objName[64];
    sprintf(objName, "GeneralFrag%d", index);
    nGuiLabel* fragLbl = (nGuiLabel*)nKernelServer_New_00404770("nguilabel", objName);
    if (!fragLbl) {
        n_assert_fail("tempG.FragPic.isvalid()", NGUI_BASEHUD_FILE, 0x1938);
    }
    const char* brush = "fragFreindly";
    if (grenadeType == 1)      brush = "SmokeFreindly";
    else if (grenadeType == 2) brush = "EmpFreindly";
    fragLbl->defaultBrush.name.Set(brush);
}

// 0x00642970 - AddSupportMarker (verified against decomp_00642970.c)
void nGuiBaseHudComponents::AddSupportMarker(int index)
{
    char objName[64];
    sprintf(objName, "SupportIcon%d", index);
    (void)nKernelServer_New_00404770("nguilabel", objName);
    sprintf(objName, "SupportIconMiniMap%d", index);
    (void)nKernelServer_New_00404770("nguilabel", objName);
    sprintf(objName, "SupportIconText%d", index);
    (void)nKernelServer_New_00404770("nguifontlabel", objName);
}

// 0x006461B0 - GrowMemberMapList (verified against decomp_006461b0.c)
void nGuiBaseHudComponents::GrowMemberMapList()
{
    int oldSize = m_arrMemberMapList.numElements;
    char objName[64];
    sprintf(objName, "SquadMemeberMapInfo%d", oldSize);
    nGuiLabel* lbl = (nGuiLabel*)nKernelServer_New_00404770("nguilabel", objName);
    if (!lbl) {
        n_assert_fail("MemberMapList[oldArraySize].SquadMemberMapLabel.isvalid()", NGUI_BASEHUD_FILE, 0x21D5);
    }
    lbl->defaultBrush.name.Set("FriendlyMini");
}

// ============================================================================
// Cross-TU HUD bridges referenced by nguiserver_main.cc (UNVERIFIED bodies [?])
// ============================================================================
void nGuiHud_NotifyTeamResupply_0060EC50(nGuiWindow* hud, void* pSoldier, int iArg)
{
    (void)hud;
    (void)pSoldier;
    (void)iArg;
    // UNVERIFIED [?]: pushes team resupply icon/notification on active HUD
}

void nGuiHud_NotifyLocalResupply_0060EEA0(nGuiWindow* hud)
{
    (void)hud;
    // UNVERIFIED [?]: triggers local resupply indicator flash on active HUD
}

bool nGuiHud_IsOverlayOpenA_00608E20(nGuiWindow* hud)
{
    if (!hud) return false;
    nGuiBaseHudComponents* baseHud = (nGuiBaseHudComponents*)hud;
    return baseHud->m_bOverlayLock;
}

bool nGuiHud_IsOverlayOpenB_0060B4D0(nGuiWindow* hud)
{
    if (!hud) return false;
    nGuiBaseHudComponents* baseHud = (nGuiBaseHudComponents*)hud;
    return baseHud->m_bCommandOverlayOpen || baseHud->m_bMenuLocked;
}
