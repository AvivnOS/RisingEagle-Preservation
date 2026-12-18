// nguiserver_main.cc - Reconstructed from RisingEagle.exe (\Rising Eagle\code\nebula2\src\gui\nguiserver_main.cc)
// Verified functions:
//   0x007C4410 n_init_nguiserver      0x007C4450 AddSystemFont          0x007C45A0 AddCustomFont
//   0x007C4920 GetNickname            0x007C5140 GetSelectedServerIndex 0x007C51C0 NotifyConnectionError
//   0x007C53B0 GetNetNickname         0x007C5530 GetClanTag             0x007C5550 OnEndSession
//   0x007C5600 NotifyTeamResupply     0x007C5620 NotifyLocalResupply    0x007C57B0 AdjustTimers
//   0x007C5850 IsInGameplay           0x007C5E40 NewSkin                0x007C84B0 NewWindow
//   0x007CB260 SetRootPath            0x007CBF30 SetDragBox             0x007CDEC0 PushGameEvent
//   0x007CDF10 LookupLevelTipByPath   0x007CE020 LookupLevelTipByName   0x007CE9E0 Close
//   0x007D2DF0 Open
#include "nguiserver.h"
#include "gui_widgets.h"
#include <stdio.h>
#include <string.h>

// Global singleton storage matching extern void* g_nGuiServer across frontline/ and crowd/
void*         g_nGuiServer = 0;                                                 // 0x00A6F3E0
unsigned char g_aGlobalStanceGuiEv[0x70] = {0};                                 // 0x00A26948 (crowd/soldier_main.cc)

// Unverified external helpers called by nGuiServer methods
extern const char* nGuiLoginScreen_GetNickname_005F29B0(nGuiLoginScreen* scr);  // 0x005F29B0 [?]
extern int         nGuiLoginScreen_GetSelServer_005F8010(nGuiLoginScreen* scr); // 0x005F8010 [?]
extern void        nGuiLoginScreen_OnConnError_005F3C00(nGuiLoginScreen* scr);  // 0x005F3C00 [?]
extern const char* nGuiLoginScreen_GetNetNick_005F24F0(nGuiLoginScreen* scr);   // 0x005F24F0 [?]
extern const char* nGuiLoginScreen_GetClanTag_005F59F0(nGuiLoginScreen* scr);   // 0x005F59F0 [?]
extern void        nGuiLoginScreen_OnEndSession_005F38D0(nGuiLoginScreen* scr, int winnerTeam); // 0x005F38D0 [?]
extern void        nGuiLoginScreen_AdjustTimers_005F25B0(nGuiLoginScreen* scr, double delta);   // 0x005F25B0 [?]
extern void        nGuiHud_NotifyTeamResupply_0060EC50(nGuiWindow* hud, void* pSoldier, int iArg); // 0x0060EC50 [?]
extern void        nGuiHud_NotifyLocalResupply_0060EEA0(nGuiWindow* hud);       // 0x0060EEA0 [?]
extern bool        nGuiHud_IsOverlayOpenA_00608E20(nGuiWindow* hud);            // 0x00608E20 [?]
extern bool        nGuiHud_IsOverlayOpenB_0060B4D0(nGuiWindow* hud);            // 0x0060B4D0 [?]
extern void        nGuiServer_GrowEvents_007CAD10(nGuiServer* srv);             // 0x007CAD10 [?]
extern void        nGuiServer_CopyEvent_007C7F80(void* dst, const void* src);   // 0x007C7F80 [?]
extern void        nGuiServer_RunScript_0051E910(const char* path);             // 0x0051E910 [?]

nGuiServer* nGuiServer::Instance()
{
    if (!g_nGuiServer) {
        n_assert_fail("Singleton", NGUI_SERVER_H_FILE, 0x44A);
    }
    return (nGuiServer*)g_nGuiServer;
}

// 0x007CD200 - constructor
nGuiServer::nGuiServer()
{
    if (g_nGuiServer != 0) {
        n_assert_fail("0 == Singleton", NGUI_SERVER_MAIN_FILE, 0x26);
    }
    g_nGuiServer = this;
    memset(m_pad0050, 0, sizeof(m_pad0050));
    memset(m_mouseCursorMenu, 0, sizeof(m_mouseCursorMenu));
    refGui.targetObject = 0;
    refGui.targetName = "/res/gui";
    refRootWindow.targetObject = 0;
    refToolTip.targetObject = 0;
    refMenuSkin.targetObject = 0;
    refHudSkin.targetObject = 0;
    refSkins.targetObject = 0;
    refSkin.targetObject = 0;
    refDragBox.targetObject = 0;
    isOpen = false;
    globalColor[0] = 1.0f;
    globalColor[1] = 1.0f;
    globalColor[2] = 1.0f;
    globalColor[3] = 1.0f;
    tooltipEnabled = true;
    refSystemRootWindow.targetObject = 0;
    m_pActiveScreen = 0;
    m_pHudScreen = 0;
    m_pMainMenuScreen = 0;
    m_vDisplaySize[0] = 640.0f;
    m_vDisplaySize[1] = 480.0f;
    m_pCurrentRect = 0;
    m_vRefSize[0] = 1024.0f;
    m_vRefSize[1] = 768.0f;
    m_arrGameEvents.Init(16);
    m_iActiveCursorIdx = 0;
    m_arrLevelTips.Init(16);
    m_arrLevelNames.Init(16);
}

// 0x007D0A80 - destructor
nGuiServer::~nGuiServer()
{
    if (isOpen) {
        Close();
    }
    m_arrGameEvents.Free();
    m_arrLevelTips.Free();
    m_arrLevelNames.Free();
    if (g_nGuiServer == this) {
        g_nGuiServer = 0;
    }
}

// 0x007C4450 - AddSystemFont
void nGuiServer::AddSystemFont(const char* fontName, const char* typeFace,
                               int height, bool bold, bool italic, bool underline)
{
    if (!fontName || !typeFace) {
        n_assert_fail("fontName && typeFace", NGUI_SERVER_MAIN_FILE, 0x53E);
    }
    nGuiFontDesc desc;
    desc.height = height;
    desc.weight = bold ? 3 : 2;
    desc.italic = italic;
    desc.underline = underline;
    desc.antiAliased = true;
    desc.typeFace.Init();
    desc.filename.Init();
    desc.typeFace.Set(typeFace);
    if (!g_nGfxServer2) {
        n_assert_fail("Singleton", "../../code/nebula2/inc\\gfx2/ngfxserver2.h", 0x1D6);
    }
    nGfxServer2_NewFont_007C4450_Helper(g_nGfxServer2, fontName, &desc);
    desc.filename.Free();
    desc.typeFace.Free();
}

// 0x007C45A0 - AddCustomFont
void nGuiServer::AddCustomFont(const char* fontName, const char* fontFile,
                               const char* typeFace, int height,
                               bool bold, bool italic, bool underline)
{
    if (!fontName || !fontFile || !typeFace) {
        n_assert_fail("fontName && fontFile && typeFace", NGUI_SERVER_MAIN_FILE, 0x564);
    }
    nGuiFontDesc desc;
    desc.height = height;
    desc.weight = bold ? 3 : 2;
    desc.italic = italic;
    desc.underline = underline;
    desc.antiAliased = true;
    desc.typeFace.Init();
    desc.filename.Init();
    desc.filename.Set(fontFile);
    desc.typeFace.Set(typeFace);
    if (!g_nGfxServer2) {
        n_assert_fail("Singleton", "../../code/nebula2/inc\\gfx2/ngfxserver2.h", 0x1D6);
    }
    nGfxServer2_NewFont_007C4450_Helper(g_nGfxServer2, fontName, &desc);
    desc.filename.Free();
    desc.typeFace.Free();
}

// 0x007D2DF0 - Open
bool nGuiServer::Open()
{
    if (isOpen) {
        n_assert_fail("!this->isOpen", NGUI_SERVER_MAIN_FILE, 0x12D);
    }
    if (!g_nGfxServer2) {
        n_assert_fail("Singleton", "../../code/nebula2/inc\\gfx2/ngfxserver2.h", 0x1D6);
    }

    const char* guiPath = nFileServer2_GetAssign_00407470("guipath");
    nGuiServer_RunScript_0051E910(guiPath ? guiPath : "");

    m_vDisplaySize[0] = 640.0f;
    m_vDisplaySize[1] = 480.0f;

    if (!refGui.targetObject) {
        if (refGui.targetName) {
            refGui.targetObject = nKernelServer_Lookup_00404270(refGui.targetName);
        }
        if (!refGui.targetObject) {
            refGui.targetObject = nKernelServer_New_00404770("nroot", refGui.targetName ? refGui.targetName : "/res/gui");
        }
        if (!refGui.targetObject) {
            n_assert_fail("this->refGui.isvalid()", NGUI_SERVER_MAIN_FILE, 0x139);
        }
    }

    refSkins.targetObject = nKernelServer_New_00404770("nroot", "/sys/share/rsrc/skins");
    if (!refSkins.targetObject) {
        n_assert_fail("this->refSkins.isvalid()", NGUI_SERVER_MAIN_FILE, 0x13E);
    }

    nKernelServer_PushCwd_00404C30(refGui.targetObject);
    refSystemRootWindow.targetObject = (nGuiWindow*)nKernelServer_New_00404770("nguiwindow", "rootwindow");
    nKernelServer_PopCwd_00405130();

    nGuiWindow* rootWin = refSystemRootWindow.targetObject;
    if (!rootWin) {
        n_error_004038D0("nGuiServer: window '%s' not found!", "rootwindow");
    }
    nGuiServer_SetRootWindowObj_007CB2A0(this, rootWin);
    isOpen = true;

    if (refRootWindow.targetObject) {
        refRootWindow.targetObject->OnHide();
        refRootWindow.targetObject->isShown = false;
    }
    nGuiServer_SetRootWindowObj_007CB2A0(this, 0);

    nGui_InitCursor_00539640(m_mouseCursorMenu, "common:cursor_menu.dds");
    nGui_LoadCursor_00539470(m_mouseCursorMenu);
    nGui_InitCursor_00539640(m_mouseCursorMenu, "common:PL_cursor.dds");
    nGui_LoadCursor_00539470(m_mouseCursorMenu);
    nGui_InitCursor_00539640(m_mouseCursorMenu, "common:cursor_waiting.dds");
    nGui_LoadCursor_00539470(m_mouseCursorMenu);

    nGuiServer_SetupDefaultFonts_007D2320(this);
    nGfxServer2_SetCursor_007D2DF0_Helper(g_nGfxServer2, m_mouseCursorMenu);
    m_iActiveCursorIdx = 0;
    return true;
}

// 0x007CE9E0 - Close
void nGuiServer::Close()
{
    if (!isOpen) {
        n_assert_fail("this->isOpen", NGUI_SERVER_MAIN_FILE, 0x170);
    }
    nGuiServer_SetRootWindowObj_007CB2A0(this, 0);

    if (refSystemRootWindow.targetObject) {
        delete refSystemRootWindow.targetObject;
        refSystemRootWindow.targetObject = 0;
    }
    nGuiServer_UnloadResources_007C7780(this);
    m_pCurrentRect = 0;

    refMenuSkin.targetObject = 0;
    refHudSkin.targetObject = 0;
    refSkins.targetObject = 0;
    isOpen = false;
}

// 0x007CB300 - Trigger
void nGuiServer::Trigger()
{
    if (!isOpen) return;
    if (m_pActiveScreen && m_pActiveScreen->isShown) {
        m_pActiveScreen->OnFrame();
    }
}

// 0x007C5E40 - NewSkin
nRoot* nGuiServer::NewSkin(const char* skinName)
{
    if (!isOpen) {
        n_assert_fail("this->isOpen", NGUI_SERVER_MAIN_FILE, 0x200);
    }
    if (!skinName) {
        n_assert_fail("skinName", NGUI_SERVER_MAIN_FILE, 0x201);
    }
    nKernelServer_PushCwd_00404C30(refSkins.targetObject);
    nRoot* skin = nKernelServer_New_00404770("nguiskin", skinName);
    nKernelServer_PopCwd_00405130();
    return skin;
}

// 0x007C84B0 - NewWindow
nGuiWindow* nGuiServer::NewWindow(const char* className, bool visible)
{
    if (!isOpen) {
        n_assert_fail("this->isOpen", NGUI_SERVER_MAIN_FILE, 0x220);
    }
    static int s_winCounter = 0;
    char nameBuf[32];
    sprintf(nameBuf, "window%d", s_winCounter++);
    nKernelServer_PushCwd_00404C30(refRootWindow.targetObject);
    nGuiWindow* win = (nGuiWindow*)nKernelServer_New_00404770(className, nameBuf);
    nKernelServer_PopCwd_00405130();
    if (win) {
        if (visible) win->Show();
        else         win->Hide();
    }
    return win;
}

// 0x007CB260 - SetRootPath
void nGuiServer::SetRootPath(const char* pathName)
{
    if (!pathName) {
        n_assert_fail("pathName", NGUI_SERVER_MAIN_FILE, 0x1B0);
    }
    refGui.targetName = pathName;
}

// 0x007CBF30 - SetDragBox
void nGuiServer::SetDragBox(nGuiWidget* dragBox)
{
    if (dragBox) {
        void* cls = nKernelServer_FindClass_00404700("nguidragbox");
        if (!nRoot_IsA_0040F3F0(dragBox, cls)) {
            n_assert_fail("dragBox->IsA(kernelServer->FindClass(\"nguidragbox\"))", NGUI_SERVER_MAIN_FILE, 0x3A0);
        }
    }
    refDragBox.targetObject = dragBox;
}

// 0x007CB860 / 0x007CBA80 - ToolTip helpers [UNVERIFIED full styling]
void nGuiServer::ShowToolTip(const char* text, const float color[4])
{
    (void)text; (void)color;
    if (!tooltipEnabled || !refToolTip.targetObject) return;
    refToolTip.targetObject->Show();
}

void nGuiServer::HideToolTip()
{
    if (!refToolTip.targetObject) return;
    refToolTip.targetObject->Hide();
}

void nGuiServer::RegisterEventListener(nGuiWidget* widget) { (void)widget; }
void nGuiServer::UnregisterEventListener(nGuiWidget* widget) { (void)widget; }
void nGuiServer::PutEvent(const nGuiEvent& ev) { (void)ev; }

// 0x007CDEC0 - PushGameEvent (verified against decomp_007cdec0.c)
void nGuiServer::PushGameEvent(const void* pEv)
{
    if (m_arrGameEvents.numElements == m_arrGameEvents.allocSize) {
        nGuiServer_GrowEvents_007CAD10(this);
    }
    if (!m_arrGameEvents.elements) {
        n_assert_fail("this->elements", "../../code/nebula2/inc\\util/narray.h", 0x1F5);
    }
    int idx = m_arrGameEvents.numElements;
    m_arrGameEvents.numElements = idx + 1;
    nGuiServer_CopyEvent_007C7F80(&m_arrGameEvents.elements[idx], pEv);
}

// 0x007C4920 - GetNickname (verified against decomp_007c4920.c)
const char* nGuiServer::GetNickname()
{
    if (m_pMainMenuScreen != 0) {
        return nGuiLoginScreen_GetNickname_005F29B0(m_pMainMenuScreen);
    }
    return "";
}

// 0x007C5140 - GetSelectedServerIndex
int nGuiServer::GetSelectedServerIndex()
{
    if (m_pMainMenuScreen != 0) {
        return nGuiLoginScreen_GetSelServer_005F8010(m_pMainMenuScreen);
    }
    return -1;
}

// 0x007C51C0 - NotifyConnectionError
void nGuiServer::NotifyConnectionError()
{
    if (m_pMainMenuScreen != 0) {
        nGuiLoginScreen_OnConnError_005F3C00(m_pMainMenuScreen);
    }
}

// 0x007C53B0 - GetNetNickname
const char* nGuiServer::GetNetNickname()
{
    if (m_pMainMenuScreen != 0) {
        return nGuiLoginScreen_GetNetNick_005F24F0(m_pMainMenuScreen);
    }
    return 0;
}

// 0x007C5530 - GetClanTag
const char* nGuiServer::GetClanTag()
{
    if (m_pMainMenuScreen != 0) {
        return nGuiLoginScreen_GetClanTag_005F59F0(m_pMainMenuScreen);
    }
    return "";
}

// 0x007C5550 - OnEndSession
void nGuiServer::OnEndSession(int winnerTeam)
{
    if (m_pMainMenuScreen != 0) {
        nGuiLoginScreen_OnEndSession_005F38D0(m_pMainMenuScreen, winnerTeam);
    }
}

// 0x007C5600 - NotifyTeamResupply
void nGuiServer::NotifyTeamResupply(void* pSoldier, int iArg)
{
    if (m_pHudScreen != 0) {
        nGuiHud_NotifyTeamResupply_0060EC50(m_pHudScreen, pSoldier, iArg);
    }
}

// 0x007C5620 - NotifyLocalResupply
void nGuiServer::NotifyLocalResupply()
{
    if (m_pHudScreen != 0) {
        nGuiHud_NotifyLocalResupply_0060EEA0(m_pHudScreen);
    }
}

// 0x007C57B0 - AdjustTimers
void nGuiServer::AdjustTimers(double delta)
{
    if (m_pMainMenuScreen != 0) {
        nGuiLoginScreen_AdjustTimers_005F25B0(m_pMainMenuScreen, delta);
    }
}

// 0x007C5850 - IsInGameplay (verified against decomp_007c5850.c)
bool nGuiServer::IsInGameplay()
{
    if (m_pHudScreen != 0 && m_pActiveScreen == m_pHudScreen &&
        !nGuiHud_IsOverlayOpenA_00608E20(m_pHudScreen)) {
        if (m_pHudScreen != 0 && nGuiHud_IsOverlayOpenB_0060B4D0(m_pHudScreen)) {
            return false;
        }
        return true;
    }
    return false;
}

// 0x007CDF10 - LookupLevelTipByPath (verified against decomp_007cdf10.c)
const char* nGuiServer::LookupLevelTipByPath(const char* path)
{
    if (!path) return "";
    for (int i = 0; i < m_arrLevelNames.numElements; ++i) {
        const char* cur = m_arrLevelNames[i].Get();
        if (_stricmp(cur, path) == 0) {
            if (i < m_arrLevelTips.numElements) {
                return m_arrLevelTips[i].Get();
            }
            return "";
        }
    }
    return "";
}

// 0x007CE020 - LookupLevelTipByName (verified against decomp_007ce020.c)
const char* nGuiServer::LookupLevelTipByName(const char* name)
{
    if (!name) return "";
    for (int i = 0; i < m_arrLevelTips.numElements; ++i) {
        const char* cur = m_arrLevelTips[i].Get();
        if (_stricmp(cur, name) == 0) {
            if (i < m_arrLevelNames.numElements) {
                return m_arrLevelNames[i].Get();
            }
            return "";
        }
    }
    return "";
}

void nGuiServer::DrawBrush(const nGuiRect& rect, nGuiBrush& brush) { (void)rect; (void)brush; }
void nGuiServer::DrawBrushColor(const nGuiRect& rect, nGuiBrush& brush, const float color[4]) { (void)rect; (void)brush; (void)color; }
void nGuiServer::DrawBrushEx(const nGuiRect& rect, nGuiBrush& brush, int skinTag) { (void)rect; (void)brush; (void)skinTag; }
void nGuiServer::ValidateResources() {}

void nGuiServer::SetSkin(nRoot* skin)       { refSkin.targetObject = skin; }
void nGuiServer::SetSystemSkin(nRoot* skin) { refSkin.targetObject = skin; }
void nGuiServer::SetMenuSkin(nRoot* skin)   { refMenuSkin.targetObject = skin; }
void nGuiServer::SetHudSkin(nRoot* skin)    { refHudSkin.targetObject = skin; }

// ============================================================================
// Cross-TU bridge definitions matching frontline/, crowd/, and network/ callers
// ============================================================================
const char* nGuiServer_GetLocalPlayerName_007C4920()
{
    return nGuiServer::Instance()->GetNickname();
}

const char* n_GetNickname()
{
    return nGuiServer::Instance()->GetNetNickname();
}

const char* nGuiServer_GetLocalClanTag_007C5530()
{
    return nGuiServer::Instance()->GetClanTag();
}

void nGuiServer_OnEndSession_007C5550(int winnerTeam)
{
    nGuiServer::Instance()->OnEndSession(winnerTeam);
}

void nGui_NotifyTeamResupply(void* pSoldier, int iArg)
{
    nGuiServer::Instance()->NotifyTeamResupply(pSoldier, iArg);
}

void nGui_NotifyLocalResupply()
{
    nGuiServer::Instance()->NotifyLocalResupply();
}

void nGuiServer_AdjustTimers_007C57B0(double delta)
{
    nGuiServer::Instance()->AdjustTimers(delta);
}

bool nGuiServer_IsInGameplay_007C5850()
{
    return nGuiServer::Instance()->IsInGameplay();
}

void nGuiServer_PostEvent_007CDEC0(void* pGuiEvent)
{
    nGuiServer::Instance()->PushGameEvent(pGuiEvent);
}

void nGui_PushGameEvent(void* pEv)
{
    nGuiServer::Instance()->PushGameEvent(pEv);
}

void nGuiServer_SetLoadScreenLevel_007CDF10(const char* path)
{
    (void)nGuiServer::Instance()->LookupLevelTipByPath(path);
}

const char* nGuiServer_GetLoadScreenTip_007CE020(const char* name)
{
    return nGuiServer::Instance()->LookupLevelTipByName(name);
}
