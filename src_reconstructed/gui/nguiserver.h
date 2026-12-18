// nguiserver.h - Reconstructed Rising Eagle (2008) GUI server header.
// Binary class size: sizeof(nGuiServer) == 0x1760 (verified from n_init @ 0x007C4410).
// Singleton global: g_nGuiServer @ 0x00A6F3E0 (declared extern void* across frontline/ and crowd/).
// Verified offsets:
//   +0x0EEC: NAutoRef<nRoot>       refGui                 (targetObject @ +0x0EF8)
//   +0x0F28: NRef<nGuiWindow>      refRootWindow          (targetObject @ +0x0F34)
//   +0x0F38: NRef<nGuiWidget>      refToolTip             (targetObject @ +0x0F44)
//   +0x0F48: NRef<nRoot>           refMenuSkin            (targetObject @ +0x0F54)
//   +0x0F58: NRef<nRoot>           refHudSkin             (targetObject @ +0x0F64)
//   +0x0F68: NRef<nRoot>           refSkins               (targetObject @ +0x0F74)
//   +0x0F78: NRef<nRoot>           refSkin                (targetObject @ +0x0F84)
//   +0x0F88: NRef<nGuiWidget>      refDragBox             (targetObject @ +0x0F94)
//   +0x0FA0: bool                  isOpen
//   +0x0FB8: float                 globalColor[4]
//   +0x0FCA: bool                  tooltipEnabled
//   +0x0FF4: NRef<nGuiWindow>      refSystemRootWindow    (targetObject @ +0x1000)
//   +0x1038: nGuiWindow*           m_pActiveScreen
//   +0x105C: nGuiWindow*           m_pHudScreen
//   +0x1060: nGuiLoginScreen*      m_pMainMenuScreen
//   +0x1064: float                 m_vDisplaySize[2]
//   +0x10F8: float*                m_pCurrentRect
//   +0x10FC: float                 m_vRefSize[2]
//   +0x1374: NArray<sGuiGameEvent> m_arrGameEvents        (alloc +0x1378, num +0x137C, elems +0x1384)
//   +0x13BC: int                   m_iActiveCursorIdx
//   +0x16E8: NArray<NStr>          m_arrLevelTips
//   +0x1710: NArray<NStr>          m_arrLevelNames
#ifndef GUI_NGUISERVER_H
#define GUI_NGUISERVER_H

#include <stddef.h>
#include <stdint.h>
#include "../frontline/frontline_externs.h"
#include "../frontline/ngameserver.h"

#define NGUI_SERVER_MAIN_FILE "\\Rising Eagle\\code\\nebula2\\src\\gui\\nguiserver_main.cc"
#define NGUI_SERVER_CMDS_FILE "\\Rising Eagle\\code\\nebula2\\src\\gui\\nguiserver_cmds.cc"
#define NGUI_SERVER_H_FILE    "../../code/nebula2/inc\\gui/nguiserver.h"

class nGuiWidget;
class nGuiWindow;
class nGuiLoginScreen;
class nGuiSkin;
class nGuiResource;
typedef nGuiLoginScreen nGuiMainMenuScreen;

struct nGuiRect
{
    float x0;
    float y0;
    float x1;
    float y1;
};
typedef char nGuiRect_size_is_0x10[(sizeof(nGuiRect) == 0x10) ? 1 : -1];

struct nGuiVec2
{
    float x;
    float y;
};
typedef char nGuiVec2_size_is_0x08[(sizeof(nGuiVec2) == 0x08) ? 1 : -1];

// Nebula2 nGuiEvent (sizeof == 0x14; widget nRef @ +0x00..+0x0F, eventType @ +0x10)
struct nGuiEvent
{
    NRef<nGuiWidget> refWidget;     // +0x00..+0x0F (targetObject @ +0x0C)
    int              type;          // +0x10 (2=ButtonUp, 11=Show, 15=SliderChanged, 16=SliderReleased, 0x29/0x2A=Lock/Unlock)
};
typedef char nGuiEvent_size_is_0x14[(sizeof(nGuiEvent) == 0x14) ? 1 : -1];
typedef char nGuiEvent_type_is_0x10[(offsetof(nGuiEvent, type) == 0x10) ? 1 : -1];

// Game-to-GUI queued event payload (sizeof == 0x70, pushed via 0x007CDEC0)
struct sGuiGameEvent
{
    unsigned char raw[0x70];
};
typedef char sGuiGameEvent_size_is_0x70[(sizeof(sGuiGameEvent) == 0x70) ? 1 : -1];

// Stand-in for nFontDesc (verified in nGuiServer::AddSystemFont / AddCustomFont 0x007C4450 / 0x007C45A0)
struct nGuiFontDesc
{
    int   height;
    int   weight;
    bool  italic;
    bool  underline;
    bool  antiAliased;
    char  padB;
    NStr  typeFace;
    NStr  filename;
};

// Reconstructed Nebula2 nGuiBrush (sizeof == 0x28; verified from nguibrush.cc 0x007E6120 / 0x007E6280)
struct nGuiBrush
{
    NStr           name;            // +0x00..+0x13
    NRef<nGuiSkin> refSkin;         // +0x14..+0x23 (targetObject @ +0x20 = param_1[8])
    nGuiResource*  guiResource;     // +0x24..+0x27 (param_1[9])

    nGuiBrush() : guiResource(0) { refSkin.targetObject = 0; }
    nGuiResource* GetGuiResource(int skinTag);          // 0x007E6120
    nGuiResource* GetGuiResourceNoLoad(int skinTag);    // 0x007E6280
};
typedef char nGuiBrush_size_is_0x28[(sizeof(nGuiBrush) == 0x28) ? 1 : -1];
typedef char nGuiBrush_skin_is_0x20[(offsetof(nGuiBrush, refSkin) + offsetof(NRef<nGuiSkin>, targetObject) == 0x20) ? 1 : -1];
typedef char nGuiBrush_res_is_0x24[(offsetof(nGuiBrush, guiResource) == 0x24) ? 1 : -1];

// Stand-in for Nebula2 nCmd used in nguiserver_cmds.cc (0x007E5D00..0x007E5F80)
struct nCmdProtoDesc
{
    char          pad00[0x38];
    unsigned char numInArgs;        // +0x38
    unsigned char numOutArgs;       // +0x39
};

struct nCmdArgSlot
{
    int   type;                     // +0x00 (5 == Object)
    void* objVal;                   // +0x04
    int   pad08[4];                 // +0x08..+0x17 (stride == 0x18 = 6 dwords)
};
typedef char nCmdArgSlot_size_is_0x18[(sizeof(nCmdArgSlot) == 0x18) ? 1 : -1];

struct nGuiCmd
{
    nCmdProtoDesc* cmdProto;        // +0x00
    int            outArgIndex;     // +0x04
    int            inArgIndex;      // +0x08
    nCmdArgSlot    args[8];         // +0x0C..
};

// Reconstructed nGuiServer (superclass: nRegServer -> nRoot, sizeof == 0x1760)
class nGuiServer : public nRoot
{
public:
    nGuiServer();                                                               // 0x007CD200
    virtual ~nGuiServer();                                                      // 0x007D0A80

    static nGuiServer* Instance();

    bool        Open();                                                         // 0x007D2DF0
    void        Close();                                                        // 0x007CE9E0
    void        Trigger();                                                      // 0x007CB300

    void        AddSystemFont(const char* fontName, const char* typeFace,
                              int height, bool bold, bool italic, bool underline); // 0x007C4450
    void        AddCustomFont(const char* fontName, const char* fontFile,
                              const char* typeFace, int height,
                              bool bold, bool italic, bool underline);          // 0x007C45A0

    nRoot*      NewSkin(const char* skinName);                                  // 0x007C5E40
    nGuiWindow* NewWindow(const char* className, bool visible);                 // 0x007C84B0
    void        SetRootPath(const char* pathName);                              // 0x007CB260
    void        SetDragBox(nGuiWidget* dragBox);                                // 0x007CBF30
    void        ShowToolTip(const char* text, const float color[4]);            // 0x007CB860
    void        HideToolTip();                                                  // 0x007CBA80
    void        RegisterEventListener(nGuiWidget* widget);                      // 0x007CBCC0 [?]
    void        UnregisterEventListener(nGuiWidget* widget);                    // 0x007C87C0 [?]
    void        PutEvent(const nGuiEvent& ev);                                  // 0x007CEC30 [?]
    void        PushGameEvent(const void* pEv);                                 // 0x007CDEC0

    const char* GetNickname();                                                  // 0x007C4920
    int         GetSelectedServerIndex();                                       // 0x007C5140 [?]
    void        NotifyConnectionError();                                        // 0x007C51C0 [?]
    const char* GetNetNickname();                                               // 0x007C53B0
    const char* GetClanTag();                                                   // 0x007C5530
    void        OnEndSession(int winnerTeam);                                   // 0x007C5550
    void        NotifyTeamResupply(void* pSoldier, int iArg);                   // 0x007C5600
    void        NotifyLocalResupply();                                          // 0x007C5620
    void        AdjustTimers(double delta);                                     // 0x007C57B0
    bool        IsInGameplay();                                                 // 0x007C5850

    const char* LookupLevelTipByPath(const char* path);                         // 0x007CDF10
    const char* LookupLevelTipByName(const char* name);                         // 0x007CE020

    void        DrawBrush(const nGuiRect& rect, nGuiBrush& brush);              // 0x007D16B0
    void        DrawBrushColor(const nGuiRect& rect, nGuiBrush& brush,
                               const float color[4]);                           // 0x007D1820
    void        DrawBrushEx(const nGuiRect& rect, nGuiBrush& brush,
                            int skinTag);                                       // 0x007D19A0
    void        ValidateResources();                                            // 0x007C88A0

    // Script command helpers (nguiserver_cmds.cc)
    void        SetSkin(nRoot* skin);                                           // 0x007CB1F0
    void        SetSystemSkin(nRoot* skin);                                     // 0x007E5BB0
    void        SetMenuSkin(nRoot* skin);                                       // 0x007E5C20
    void        SetHudSkin(nRoot* skin);                                        // 0x007E5C90

public:
    char                  m_pad0050[0x0DF0 - sizeof(nRoot)];    // +0x0050..+0x0DEF (nRegServer + cursors) UNVERIFIED
    unsigned char         m_mouseCursorMenu[0xFC];              // +0x0DF0..+0x0EEB (nMouseCursor @ +0xDF0)
    NAutoRef<nRoot>       refGui;                               // +0x0EEC..+0x0EFF (target @ +0xEF8, name @ +0xEFC)
    char                  m_pad0F00[0x0F28 - 0x0F00];           // +0x0F00..+0x0F27 UNVERIFIED
    NRef<nGuiWindow>      refRootWindow;                        // +0x0F28..+0x0F37 (target @ +0xF34)
    NRef<nGuiWidget>      refToolTip;                           // +0x0F38..+0x0F47 (target @ +0xF44)
    NRef<nRoot>           refMenuSkin;                          // +0x0F48..+0x0F57 (target @ +0xF54)
    NRef<nRoot>           refHudSkin;                           // +0x0F58..+0x0F67 (target @ +0xF64)
    NRef<nRoot>           refSkins;                             // +0x0F68..+0x0F77 (target @ +0xF74)
    NRef<nRoot>           refSkin;                              // +0x0F78..+0x0F87 (target @ +0xF84)
    NRef<nGuiWidget>      refDragBox;                           // +0x0F88..+0x0F97 (target @ +0xF94)
    char                  m_pad0F98[0x0FA0 - 0x0F98];           // +0x0F98..+0x0F9F UNVERIFIED
    bool                  isOpen;                               // +0x0FA0 (4000)
    char                  m_pad0FA1[0x0FB8 - 0x0FA1];           // +0x0FA1..+0x0FB7 UNVERIFIED
    float                 globalColor[4];                       // +0x0FB8..+0x0FC7
    char                  m_pad0FC8[2];                         // +0x0FC8..+0x0FC9 UNVERIFIED
    bool                  tooltipEnabled;                       // +0x0FCA
    char                  m_pad0FCB[0x0FF4 - 0x0FCB];           // +0x0FCB..+0x0FF3 UNVERIFIED
    NRef<nGuiWindow>      refSystemRootWindow;                  // +0x0FF4..+0x1003 (target @ +0x1000)
    char                  m_pad1004[0x1038 - 0x1004];           // +0x1004..+0x1037 UNVERIFIED
    nGuiWindow*           m_pActiveScreen;                      // +0x1038
    char                  m_pad103C[0x105C - 0x103C];           // +0x103C..+0x105B UNVERIFIED
    nGuiWindow*           m_pHudScreen;                         // +0x105C
    nGuiLoginScreen*      m_pMainMenuScreen;                    // +0x1060
    float                 m_vDisplaySize[2];                    // +0x1064..+0x106B
    char                  m_pad106C[0x10F8 - 0x106C];           // +0x106C..+0x10F7 UNVERIFIED
    float*                m_pCurrentRect;                       // +0x10F8
    float                 m_vRefSize[2];                        // +0x10FC..+0x1103
    char                  m_pad1104[0x1374 - 0x1104];           // +0x1104..+0x1373 UNVERIFIED
    NArray<sGuiGameEvent> m_arrGameEvents;                      // +0x1374..+0x1387 (+0x1378 alloc, +0x137C num, +0x1384 elems)
    char                  m_pad1388[0x13BC - 0x1388];           // +0x1388..+0x13BB UNVERIFIED
    int                   m_iActiveCursorIdx;                   // +0x13BC
    char                  m_pad13C0[0x16E8 - 0x13C0];           // +0x13C0..+0x16E7 UNVERIFIED
    NArray<NStr>          m_arrLevelTips;                       // +0x16E8..+0x16FB
    char                  m_pad16FC[0x1710 - 0x16FC];           // +0x16FC..+0x170F UNVERIFIED
    NArray<NStr>          m_arrLevelNames;                      // +0x1710..+0x1723
    char                  m_pad1724[0x1760 - 0x1724];           // +0x1724..+0x175F UNVERIFIED
};

// Verified binary layout assertions for nGuiServer
typedef char nGuiServer_size_is_0x1760[(sizeof(nGuiServer) == 0x1760) ? 1 : -1];
typedef char nGuiServer_refGui_is_0x0EF8[(offsetof(nGuiServer, refGui) + offsetof(NRef<nRoot>, targetObject) == 0x0EF8) ? 1 : -1];
typedef char nGuiServer_refRoot_is_0x0F34[(offsetof(nGuiServer, refRootWindow) + offsetof(NRef<nGuiWindow>, targetObject) == 0x0F34) ? 1 : -1];
typedef char nGuiServer_refSkin_is_0x0F84[(offsetof(nGuiServer, refSkin) + offsetof(NRef<nRoot>, targetObject) == 0x0F84) ? 1 : -1];
typedef char nGuiServer_isOpen_is_0x0FA0[(offsetof(nGuiServer, isOpen) == 0x0FA0) ? 1 : -1];
typedef char nGuiServer_color_is_0x0FB8[(offsetof(nGuiServer, globalColor) == 0x0FB8) ? 1 : -1];
typedef char nGuiServer_sysRoot_is_0x1000[(offsetof(nGuiServer, refSystemRootWindow) + offsetof(NRef<nGuiWindow>, targetObject) == 0x1000) ? 1 : -1];
typedef char nGuiServer_active_is_0x1038[(offsetof(nGuiServer, m_pActiveScreen) == 0x1038) ? 1 : -1];
typedef char nGuiServer_hud_is_0x105C[(offsetof(nGuiServer, m_pHudScreen) == 0x105C) ? 1 : -1];
typedef char nGuiServer_mainMenu_is_0x1060[(offsetof(nGuiServer, m_pMainMenuScreen) == 0x1060) ? 1 : -1];
typedef char nGuiServer_curRect_is_0x10F8[(offsetof(nGuiServer, m_pCurrentRect) == 0x10F8) ? 1 : -1];
typedef char nGuiServer_events_is_0x1374[(offsetof(nGuiServer, m_arrGameEvents) == 0x1374) ? 1 : -1];
typedef char nGuiServer_tips_is_0x16E8[(offsetof(nGuiServer, m_arrLevelTips) == 0x16E8) ? 1 : -1];
typedef char nGuiServer_names_is_0x1710[(offsetof(nGuiServer, m_arrLevelNames) == 0x1710) ? 1 : -1];

// Global singleton & cross-TU bridge declarations (match frontline/, crowd/, network/ verbatim)
extern void*         g_nGuiServer;                                              // 0x00A6F3E0
extern unsigned char g_aGlobalStanceGuiEv[0x70];                                // 0x00A26948 (crowd/soldier_main.cc)

const char* nGuiServer_GetLocalPlayerName_007C4920();                           // 0x007C4920
const char* n_GetNickname();                                                    // 0x007C53B0 (network/nnetnode.cc)
const char* nGuiServer_GetLocalClanTag_007C5530();                              // 0x007C5530
void        nGuiServer_OnEndSession_007C5550(int winnerTeam);                   // 0x007C5550
void        nGui_NotifyTeamResupply(void* pSoldier, int iArg);                  // 0x007C5600 (crowd/armory_main.cc)
void        nGui_NotifyLocalResupply();                                         // 0x007C5620 (crowd/armory_main.cc)
void        nGuiServer_AdjustTimers_007C57B0(double delta);                     // 0x007C57B0
bool        nGuiServer_IsInGameplay_007C5850();                                 // 0x007C5850 (crowd/adentitynode_main.cc)
void        nGuiServer_PostEvent_007CDEC0(void* pGuiEvent);                     // 0x007CDEC0 (frontline/ngameserver)
void        nGui_PushGameEvent(void* pEv);                                      // 0x007CDEC0 (crowd_externs.h)
void        nGuiServer_SetLoadScreenLevel_007CDF10(const char* path);           // 0x007CDF10 (frontline/ngameserver_level.cc)
const char* nGuiServer_GetLoadScreenTip_007CE020(const char* name);             // 0x007CE020 (frontline/ngameserver_level.cc)

// Script command registration entry (nguiserver_cmds.cc)
void n_initcmds_nguiserver(void* clazz);                                        // 0x007E5F80

// Shared GUI engine externs (UNVERIFIED signatures marked [?])
extern void  nClass_BeginCmds_0040A090(void* clazz);                            // 0x0040A090 [?]
extern void  nClass_AddCmd_00409D60(void* clazz, const char* proto,
                                    unsigned int fourcc, void* func);           // 0x00409D60 [?]
extern void  nClass_EndCmds_0040A1D0(void* clazz);                              // 0x0040A1D0 [?]
extern void  nGuiServer_RegisterCmds_007E5F80(void* clazz);                     // 0x007E5F80
extern void  nGuiServer_SetRootWindowObj_007CB2A0(nGuiServer* srv, nGuiWindow* win); // 0x007CB2A0 [?]
extern void  nGuiServer_UnloadResources_007C7780(nGuiServer* srv);              // 0x007C7780 [?]
extern void  nGuiServer_SetupDefaultFonts_007D2320(nGuiServer* srv);            // 0x007D2320 [?]
extern void  nGuiServer_GetRefDisplaySize_007C7280(nGuiServer* srv, float out[2]); // 0x007C7280 [?]
extern double nGuiServer_GetBlinkTime_007C4730(nGuiServer* srv);                // 0x007C4730 [?]
extern void  nGuiServer_SetRootWindowPath_007CDA60(nGuiServer* srv, nGuiWidget* w); // 0x007CDA60 [?]
extern void  nGui_InitCursor_00539640(void* cursor, const char* path);          // 0x00539640 [?]
extern void  nGui_LoadCursor_00539470(void* cursor);                            // 0x00539470 [?]
extern void* nGfxServer2_NewFont_007C4450_Helper(void* gfx, const char* name, const nGuiFontDesc* desc); // [?]
extern void  nGfxServer2_SetCursor_007D2DF0_Helper(void* gfx, void* cursor);    // [?]

#endif // GUI_NGUISERVER_H
