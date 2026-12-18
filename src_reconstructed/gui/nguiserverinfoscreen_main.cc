// nguiserverinfoscreen_main.cc - Reconstructed from RisingEagle.exe (\Rising Eagle\code\nebula2\src\gui\nguiserverinfoscreen_main.cc)
// Verified functions (vtable 0x00998900, sizeof 0x680):
//   0x00692DF0 nGuiServerInfoScreen
//   0x0068BB40 OnFrame
//   0x0068D050 OnEvent
//   0x0068D650 OnShow
#include "gui_screens.h"
#include <string.h>

#define NGUI_SERVERINFO_FILE "\\Rising Eagle\\code\\nebula2\\src\\gui\\nguiserverinfoscreen_main.cc"

extern bool nGuiServerInfo_CheckSkillReq_0068B9B0(nGuiServerInfoScreen* scr);   // 0x0068B9B0 [?]
extern void nGuiServerInfo_BeginConnect_0068CF60(nGuiServerInfoScreen* scr);    // 0x0068CF60 [?]

// 0x00692DF0 - nGuiServerInfoScreen constructor
nGuiServerInfoScreen::nGuiServerInfoScreen()
{
    memset(m_pad2C8, 0, sizeof(m_pad2C8));
    refJoinServerButton.targetObject = 0;
    memset(m_pad3F8, 0, sizeof(m_pad3F8));
    m_iServerType = 0;
    memset(m_pad4D4, 0, sizeof(m_pad4D4));
    m_bConnecting = false;
    memset(m_pad4E9, 0, sizeof(m_pad4E9));
    m_iConnectState = 0;
    m_iSelectedServerIdx = -1;
    memset(m_pad538, 0, sizeof(m_pad538));
    m_dConnectStartTime = 0.0;
    memset(m_pad670, 0, sizeof(m_pad670));
}

nGuiServerInfoScreen::~nGuiServerInfoScreen()
{
    refJoinServerButton.targetObject = 0;
}

// 0x0068BB40 - OnFrame (verified server type log & [ConnectionFailureMessage] timeout path against decomp_0068bb40.c)
void nGuiServerInfoScreen::OnFrame()
{
    if (!isShown) return;
    if (m_bConnecting) {
        if (m_iServerType < 0) {
            nGuiScreen_LogDebug_00403970("\nnGuiServerInfoScreen::OnFrame - no valid server type found\n");
            m_bConnecting = false;
            nGuiServer_ShowPopupMsg_00707680_Helper("[ConnectionFailureMessage]");
        } else {
            double now = nTimeServer_GetTime_004059B0();
            if (now - m_dConnectStartTime > 15.0) {
                m_bConnecting = false;
                nGuiServer_ShowPopupMsg_00707680_Helper("[ConnectionFailureMessage]");
            }
        }
    }
    // UNVERIFIED: full server info polling & player roster refresh omitted
    nGuiWidget::OnFrame();
}

// 0x0068D050 - OnEvent (verified [SkillRequiermentsFailure] & [ConnectionMessage] against decomp_0068d050.c)
void nGuiServerInfoScreen::OnEvent(const nGuiEvent& ev)
{
    if (ev.type != 2) return;
    nGuiWidget* src = ev.refWidget.targetObject;
    if (refJoinServerButton.targetObject && src == refJoinServerButton.targetObject) {
        if (!nGuiServerInfo_CheckSkillReq_0068B9B0(this)) {
            nGuiServer_ShowPopupMsg_00707680_Helper("[SkillRequiermentsFailure]");
            return;
        }
        m_bConnecting = true;
        m_dConnectStartTime = nTimeServer_GetTime_004059B0();
        nGuiServer_ShowPopupMsg_00707680_Helper("[ConnectionMessage]");
        nGuiServerInfo_BeginConnect_0068CF60(this);
    }
    // UNVERIFIED: secondary server info buttons & filter callbacks omitted
}

// 0x0068D650 - OnShow
void nGuiServerInfoScreen::OnShow()
{
    nGuiServer* srv = nGuiServer::Instance();
    nGuiServer_SetRootWindowPath_007CDA60(srv, this);
    m_vRefSize[0] = srv->m_vRefSize[0];
    m_vRefSize[1] = srv->m_vRefSize[1];

    nKernelServer_PushCwd_00404C30(this);
    refJoinServerButton.targetObject = (nGuiButton*)nKernelServer_New_00404770("nguibutton", "ServerInfoJoinButton");
    // UNVERIFIED: full 20KB server metadata/roster child widgets & rects omitted
    nKernelServer_PopCwd_00405130();

    nGuiWidget::OnShow();
}
