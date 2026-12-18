// ngameserver_packets.cc - network packet queue drain, 60+ opcode switch, CRC verification, join & session sync
// Reconstructed from RisingEagle.exe (\Rising Eagle\code\nebula2\src\frontline\ngameserver_main.cc)
#include "ngameserver.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define NGAMESERVER_FILE "\\Rising Eagle\\code\\nebula2\\src\\frontline\\ngameserver_main.cc"
#define TICK_SECONDS     0.0166666666

// UNVERIFIED packet-handler externs dispatched by DispatchPacketBuffer (0x00836EA0)
extern int  nGameServer_Pkt02_00818540(nGameServer* pThis, const unsigned char* p, unsigned int sender); // [?] 0x00818540
extern int  nGameServer_Pkt03_00818800(nGameServer* pThis, const unsigned char* p, unsigned int sender); // [?] 0x00818800
extern int  nGameServer_Pkt04_00826670(nGameServer* pThis, const unsigned char* p);                      // [?] 0x00826670
extern int  nGameServer_Pkt05_0082BCB0(nGameServer* pThis, const unsigned char* p, unsigned int sender); // [?] 0x0082BCB0
extern int  nGameServer_Pkt06_00818A90(nGameServer* pThis, const unsigned char* p);                      // [?] 0x00818A90
extern int  nGameServer_Pkt08_0080B1F0(nGameServer* pThis, const unsigned char* p, unsigned int sender); // [?] 0x0080B1F0
extern void nGameServer_Pkt09_StartSession_0082C0F0(nGameServer* pThis);                                 // [?] 0x0082C0F0
extern int  nGameServer_Pkt0B_0082CD80(nGameServer* pThis, const unsigned char* p, unsigned int sender); // [?] 0x0082CD80
extern int  nGameServer_Pkt0C_0082D0D0(nGameServer* pThis, const unsigned char* p, unsigned int sender); // [?] 0x0082D0D0
extern int  nGameServer_Pkt0D_0082D770(nGameServer* pThis, const unsigned char* p);                      // [?] 0x0082D770
extern int  nGameServer_Pkt10_00819510(nGameServer* pThis, const unsigned char* p, unsigned int sender); // [?] 0x00819510
extern int  nGameServer_Pkt12_0080B2B0(nGameServer* pThis, const unsigned char* p);                      // [?] 0x0080B2B0
extern int  nGameServer_Pkt13_0080B310(nGameServer* pThis, const unsigned char* p);                      // [?] 0x0080B310
extern int  nGameServer_Pkt14_008244E0(nGameServer* pThis, const unsigned char* p, unsigned int sender); // [?] 0x008244E0
extern int  nGameServer_Pkt15_00819350(nGameServer* pThis, const unsigned char* p);                      // [?] 0x00819350
extern int  nGameServer_PktRelay_00810500(nGameServer* pThis, unsigned char op, const unsigned char* p,
                                          unsigned short totalLen, unsigned int sender);                 // [?] 0x00810500
extern int  nGameServer_Pkt1A_KickReason_0080B0A0(nGameServer* pThis, const unsigned char* p);           // [?] 0x0080B0A0
extern int  nGameServer_Pkt20_00824230(nGameServer* pThis, const unsigned char* p, unsigned int sender); // [?] 0x00824230
extern int  nGameServer_Pkt25_004330D0(const unsigned char* p, unsigned short len);                      // [?] 0x004330D0
extern int  nGameServer_Pkt26_Score_0080E3B0(nGameServer* pThis, const unsigned char* p);                // [?] 0x0080E3B0
extern int  nGameServer_Pkt27_0081EF70(nGameServer* pThis, const unsigned char* p, unsigned int sender); // [?] 0x0081EF70
extern int  nGameServer_Pkt28_0080C980(nGameServer* pThis, const unsigned char* p);                      // [?] 0x0080C980
extern int  nGameServer_Pkt29_00813140(nGameServer* pThis, const unsigned char* p);                      // [?] 0x00813140
extern int  nGameServer_Pkt2A_AdminLogin_0081DC50(nGameServer* pThis, const unsigned char* p, unsigned int sender); // [?]
extern int  nGameServer_Pkt2B_AdminPass_0081DE40(nGameServer* pThis, const unsigned char* p, unsigned int sender);  // [?]
extern int  nGameServer_Pkt2C_AdminMap_0081E220(nGameServer* pThis, const unsigned char* p, unsigned int sender);   // [?]
extern int  nGameServer_Pkt2D_AdminEnd_0081E3C0(nGameServer* pThis, const unsigned char* p, unsigned int sender);   // [?]
extern int  nGameServer_Pkt2E_AdminFF_0081E4D0(nGameServer* pThis, const unsigned char* p, unsigned int sender);    // [?]
extern int  nGameServer_Pkt2F_AdminTime_0081E6C0(nGameServer* pThis, const unsigned char* p, unsigned int sender);  // [?]
extern int  nGameServer_Pkt30_AdminMsg_008274D0(nGameServer* pThis, const unsigned char* p, unsigned int sender);   // [?]
extern int  nGameServer_Pkt31_AdminBal_0081E9F0(nGameServer* pThis, const unsigned char* p, unsigned int sender);   // [?]
extern int  nGameServer_Pkt32_AdminKick_0081EBE0(nGameServer* pThis, const unsigned char* p, unsigned int sender);  // [?]
extern int  nGameServer_Pkt33_AdminTK_0081ED00(nGameServer* pThis, const unsigned char* p, unsigned int sender);    // [?]
extern int  nGameServer_Pkt35_0080BEC0(nGameServer* pThis, const unsigned char* p);                      // [?] 0x0080BEC0
extern int  nGameServer_Pkt36_0081D560(nGameServer* pThis, const unsigned char* p, unsigned int sender); // [?] 0x0081D560
extern int  nGameServer_Pkt37_0080B650(nGameServer* pThis, const unsigned char* p);                      // [?] 0x0080B650
extern int  nGameServer_Pkt38_AdminHost_0081DA10(nGameServer* pThis, const unsigned char* p, unsigned int sender);  // [?]
extern int  nGameServer_Pkt39_AdminPause_0081D7C0(nGameServer* pThis, const unsigned char* p, unsigned int sender); // [?]
extern void nGameServer_Pkt3A_PauseState_0080E4B0(nGameServer* pThis, signed char paused);               // [?] 0x0080E4B0
extern int  nGameServer_Pkt3B_AdminWarn_00836CE0(nGameServer* pThis, const unsigned char* p, unsigned int sender);  // [?]
extern int  nGameServer_Pkt3C_0080B970(nGameServer* pThis, const unsigned char* p);                      // [?] 0x0080B970
extern int  nGameServer_Pkt3F_008271D0(nGameServer* pThis, const unsigned char* p, unsigned int sender); // [?] 0x008271D0
extern int  nGameServer_Pkt40_0080B4D0(nGameServer* pThis, const unsigned char* p);                      // [?] 0x0080B4D0
extern void nGameServer_Pkt41_0080C700(nGameServer* pThis);                                              // [?] 0x0080C700
extern int  nGameServer_Pkt44_00812930(nGameServer* pThis, const unsigned char* p);                      // [?] 0x00812930
extern int  nGameServer_Pkt47_00812800(nGameServer* pThis, const unsigned char* p, unsigned int sender); // [?] 0x00812800
extern int  nGameServer_Pkt4E_008121E0(nGameServer* pThis, const unsigned char* p);                      // [?] 0x008121E0
extern int  nGameServer_Pkt5C_0081C8E0(nGameServer* pThis, const unsigned char* p, unsigned int sender); // [?] 0x0081C8E0
extern int  nGameServer_Pkt5D_EntitySync_00812B70(nGameServer* pThis, const unsigned char* p);           // [?] 0x00812B70
extern int  nGameServer_Pkt5E_0081A820(nGameServer* pThis, const unsigned char* p, unsigned int sender); // [?] 0x0081A820
extern int  nGameServer_Pkt5F_0082AF00(nGameServer* pThis, const unsigned char* p, unsigned int sender); // [?] 0x0082AF00
extern int  nGameServer_Pkt60_00822CE0(nGameServer* pThis, const unsigned char* p);                      // [?] 0x00822CE0
extern int  nGameServer_Pkt61_00810BC0(nGameServer* pThis, const unsigned char* p);                      // [?] 0x00810BC0
extern int  nGameServer_Pkt66_0081CB00(nGameServer* pThis, const unsigned char* p, unsigned int sender); // [?] 0x0081CB00
extern int  nGameServer_Pkt67_00811D70(nGameServer* pThis, const unsigned char* p);                      // [?] 0x00811D70
extern int  nGameServer_Pkt69_0081BBF0(nGameServer* pThis, const unsigned char* p);                      // [?] 0x0081BBF0
extern int  nGameServer_Pkt6A_008340F0(nGameServer* pThis, const unsigned char* p, unsigned int sender); // [?] 0x008340F0
extern int  nGameServer_Pkt6B_AdminUnban_00827390(nGameServer* pThis, const unsigned char* p, unsigned int sender); // [?]
extern int  nGameServer_Pkt6C_0081CE30(nGameServer* pThis, const unsigned char* p);                      // [?] 0x0081CE30
extern int  nGameServer_Pkt6D_0081D180(nGameServer* pThis, const unsigned char* p);                      // [?] 0x0081D180
extern int  nGameServer_Pkt6F_0080B710(nGameServer* pThis, const unsigned char* p);                      // [?] 0x0080B710
extern int  nGameServer_Pkt71_0080B800(nGameServer* pThis, const unsigned char* p);                      // [?] 0x0080B800
extern int  nGameServer_Pkt72_AdminMaxWarn_0081D8E0(nGameServer* pThis, const unsigned char* p, unsigned int sender); // [?]

// Additional UNVERIFIED helper externs used in packet handlers
extern void  nLocalSoldier_PostNetTick_0049DCF0(nRoot* soldier);                                // [?] 0x0049DCF0
extern int   nGameSpy_GetAccountId_00438390();                                                  // [?] 0x00438390
extern void  nGameSpy_ResetProfile_00438300();                                                  // [?] 0x00438300
extern void  nPlayerList_SyncToGameSpy_0043A080(NArray<sPlayerInfo>* list, int idx);            // [?] 0x0043A080
extern void  nPlayerList_RegisterProfile_00432060(unsigned int profileId, int idx);             // [?] 0x00432060
extern void  nGameServer_SendServerSettings_0080E680(nGameServer* pThis, unsigned int clientId); // [?] 0x0080E680
extern void  nGameServer_SendVictoryPointState_0080E770(nGameServer* pThis, nRoot* vp, unsigned int clientId); // [?] 0x0080E770
extern void  nGameServer_SendWorldState_0081A910(nGameServer* pThis, unsigned int clientId, int flag); // [?] 0x0081A910
extern void  mblTurret_SendSync_00479DA0(nRoot* turret, unsigned int clientId);                 // [?] 0x00479DA0
extern bool  nProp_NeedsNetworkSync_004B32D0(nRoot* ent);                                       // [?] 0x004B32D0
extern void  nTime_Pack64_007F5A50(void* pState);                                               // [?] 0x007F5A50
extern void  nGameServer_RefreshTeamHud_008102E0(nGameServer* pThis);                           // [?] 0x008102E0
extern void  nGameServer_UpdateRadarBlip_008133A0(nGameServer* pThis, const float pos[3], nRoot* soldier); // [?] 0x008133A0
extern void  nHud_Reset_004802F0();                                                             // [?] 0x004802F0
extern void  nLevel_BindInput_007F2550(nRoot* soldier, const float pos[3]);                     // [?] 0x007F2550
extern void* nLevel_GetFactionTable_007F2200();                                                 // [?] 0x007F2200
extern void  mblSoldier_CleanupPhysics_0048F940(nRoot* soldier);                                // [?] 0x0048F940
extern nRoot* nLocalPlayer_GetSoldier_00468680();                                               // [?] 0x00468680
extern void  nSceneNode_Attach_0051E6E0(nRoot* node);                                           // [?] 0x0051E6E0
extern void  nParticle_InitLayed_00473570(nRoot* part);                                         // [?] 0x00473570
extern void  nParticle_ActivateLayed_00471CE0(nRoot* part);                                     // [?] 0x00471CE0
extern void  nParticle_SetTimer_004735E0(nRoot* part, double t);                                // [?] 0x004735E0
extern int   nProp_GetAttachParent_004B4610(nRoot* prop);                                       // [?] 0x004B4610
extern void  nScene_UpdateVariable_004230D0(int varHandle, float val);                          // [?] 0x004230D0
extern void  nScene_ApplyVariables_00422DA0();                                                  // [?] 0x00422DA0
extern void  nRender_ResetFrameClock_00471A50();                                                // [?] 0x00471A50

// 0x00837E60 - Drain queued network packets and advance local soldier net state
void nGameServer::ProcessQueuedNetPackets()
{
    nEventHandler_Trigger_00521430(this);
    if (!m_pNetPacketQueue) {
        return;
    }

    g_iCurrentNetPacketIndex = 0;
    while (g_iCurrentNetPacketIndex < m_pNetPacketQueue->numElements) {
        sQueuedNetPacket& pkt = (*m_pNetPacketQueue)[g_iCurrentNetPacketIndex];
        DispatchPacketBuffer(pkt.ucData, pkt.usLength, pkt.uiSenderId);
        ++g_iCurrentNetPacketIndex;
    }
    m_pNetPacketQueue->numElements = 0;

    if (g_nInputOrPlayerCtrl) {
        nRoot* pLocalSoldier = *(nRoot**)((char*)g_nInputOrPlayerCtrl + 0x6E4);
        if (pLocalSoldier) {
            nLocalSoldier_PostNetTick_0049DCF0(pLocalSoldier);
        }
    }
}

// 0x00836EA0 - Main 60+ opcode packet stream dispatcher
void nGameServer::DispatchPacketBuffer(unsigned char* pBuf, unsigned short usLen, unsigned int uiSenderId)
{
    unsigned char* pCur = pBuf;
    unsigned char* pEnd = pBuf + usLen;

    while (pCur < pEnd) {
        unsigned char ucOp = *pCur++;
        int iConsumed = 0;

        switch (ucOp) {
        case 0x01: iConsumed = HandleClientCrcAndJoin(pCur, uiSenderId); break;
        case 0x02: iConsumed = nGameServer_Pkt02_00818540(this, pCur, 0); break;
        case 0x03: iConsumed = nGameServer_Pkt03_00818800(this, pCur, uiSenderId); break;
        case 0x04: iConsumed = nGameServer_Pkt04_00826670(this, pCur); break;
        case 0x05: iConsumed = nGameServer_Pkt05_0082BCB0(this, pCur, uiSenderId); break;
        case 0x06: iConsumed = nGameServer_Pkt06_00818A90(this, pCur); break;
        case 0x07: iConsumed = HandlePlayerInfoUpdate(pCur); break;
        case 0x08: iConsumed = nGameServer_Pkt08_0080B1F0(this, pCur, uiSenderId); break;
        case 0x09: nGameServer_Pkt09_StartSession_0082C0F0(this); break;
        case 0x0A: {
            signed char cWinnerTeam = *(signed char*)pCur;
            pCur += 1;
            nGuiServer_OnEndSession_007C5550((int)cWinnerTeam);
            sGameEvent ev;
            memset(&ev, 0, sizeof(ev));
            ev.words[0] = 4;
            ev.words[1] = 0x80000;
            ev.words[2] = 0xFFFFFFFF;
            nEventHandler_PostEvent_00521420(g_nGuiServer, ev);
            m_bInSession = false;
            continue;
        }
        case 0x0B: iConsumed = nGameServer_Pkt0B_0082CD80(this, pCur, uiSenderId); break;
        case 0x0C: iConsumed = nGameServer_Pkt0C_0082D0D0(this, pCur, uiSenderId); break;
        case 0x0D: iConsumed = nGameServer_Pkt0D_0082D770(this, pCur); break;
        case 0x0E: {
            unsigned int guiEv[19] = {0};
            guiEv[0] = 0x14;
            ((unsigned char*)guiEv)[0x48] = 1;
            nGuiServer_PostEvent_007CDEC0(guiEv);
            continue;
        }
        case 0x0F: nGameServer_DisconnectPlayer_0082EE70(this, uiSenderId, 0); continue;
        case 0x10: iConsumed = nGameServer_Pkt10_00819510(this, pCur, uiSenderId); break;
        case 0x12: iConsumed = nGameServer_Pkt12_0080B2B0(this, pCur); break;
        case 0x13: iConsumed = nGameServer_Pkt13_0080B310(this, pCur); break;
        case 0x14: iConsumed = nGameServer_Pkt14_008244E0(this, pCur, uiSenderId); break;
        case 0x15: iConsumed = nGameServer_Pkt15_00819350(this, pCur); break;

        // Relayed gameplay / combat / voice / commander opcodes -> 0x00810500
        case 0x16: case 0x17: case 0x18: case 0x1B: case 0x1C:
        case 'C': case 'E': case 'F': case 'H': case 'I': case 'J': case 'K':
        case 'L': case 'M': case 'O': case 'P': case 'Q': case 'R': case 'S':
        case 'T': case 'U': case 'V': case 'W': case 'X': case 'Y': case 'Z':
        case '[': case 'b': case 'c': case 'e': case 'n':
            iConsumed = nGameServer_PktRelay_00810500(this, ucOp, pCur, usLen, uiSenderId);
            break;

        case 0x19: {
            unsigned int guiEv[25] = {0};
            guiEv[0] = 0x4E;
            guiEv[15] = *(unsigned int*)(pCur + 1);
            ((unsigned char*)guiEv)[0x60] = pCur[0];
            pCur += 5;
            nGuiServer_PostEvent_007CDEC0(guiEv);
            continue;
        }
        case 0x1A: iConsumed = nGameServer_Pkt1A_KickReason_0080B0A0(this, pCur); break;
        case 0x1D: iConsumed = LoadInSessionSoldiers(pCur); break;
        case 0x1E: iConsumed = ProceedClientSoldiersLoaded(pCur, uiSenderId); break;
        case 0x1F: {
            short sExpectedCrc = *(short*)(pCur + 0);
            int   iLevelIdx    = *(int*)(pCur + 2);
            memcpy(&m_dPendingTimeSync, pCur + 6, sizeof(double));
            pCur += 14;
            int isServer = g_nNetServer ? *(int*)((char*)g_nNetServer + 0x84) : 0;
            if (!isServer) {
                m_dPendingTimeSync += 60.0;
            } else {
                m_dPendingTimeSync = -1.0;
            }
            SendCrcList(sExpectedCrc, iLevelIdx);
            continue;
        }
        case 0x20: iConsumed = nGameServer_Pkt20_00824230(this, pCur, uiSenderId); break;
        case '%': {
            unsigned short usSubLen = *(unsigned short*)pCur;
            pCur += 2;
            iConsumed = nGameServer_Pkt25_004330D0(pCur, usSubLen);
            break;
        }
        case '&': iConsumed = nGameServer_Pkt26_Score_0080E3B0(this, pCur); break;
        case '\'': iConsumed = nGameServer_Pkt27_0081EF70(this, pCur, uiSenderId); break;
        case '(': iConsumed = nGameServer_Pkt28_0080C980(this, pCur); break;
        case ')': iConsumed = nGameServer_Pkt29_00813140(this, pCur); break;
        case '*': iConsumed = nGameServer_Pkt2A_AdminLogin_0081DC50(this, pCur, uiSenderId); break;
        case '+': iConsumed = nGameServer_Pkt2B_AdminPass_0081DE40(this, pCur, uiSenderId); break;
        case ',': iConsumed = nGameServer_Pkt2C_AdminMap_0081E220(this, pCur, uiSenderId); break;
        case '-': iConsumed = nGameServer_Pkt2D_AdminEnd_0081E3C0(this, pCur, uiSenderId); break;
        case '.': iConsumed = nGameServer_Pkt2E_AdminFF_0081E4D0(this, pCur, uiSenderId); break;
        case '/': iConsumed = nGameServer_Pkt2F_AdminTime_0081E6C0(this, pCur, uiSenderId); break;
        case '0': iConsumed = nGameServer_Pkt30_AdminMsg_008274D0(this, pCur, uiSenderId); break;
        case '1': iConsumed = nGameServer_Pkt31_AdminBal_0081E9F0(this, pCur, uiSenderId); break;
        case '2': iConsumed = nGameServer_Pkt32_AdminKick_0081EBE0(this, pCur, uiSenderId); break;
        case '3': iConsumed = nGameServer_Pkt33_AdminTK_0081ED00(this, pCur, uiSenderId); break;
        case '4': iConsumed = HandleAdminCommandReply(pCur); break;
        case '5': iConsumed = nGameServer_Pkt35_0080BEC0(this, pCur); break;
        case '6': iConsumed = nGameServer_Pkt36_0081D560(this, pCur, uiSenderId); break;
        case '7': iConsumed = nGameServer_Pkt37_0080B650(this, pCur); break;
        case '8': iConsumed = nGameServer_Pkt38_AdminHost_0081DA10(this, pCur, uiSenderId); break;
        case '9': iConsumed = nGameServer_Pkt39_AdminPause_0081D7C0(this, pCur, uiSenderId); break;
        case ':': nGameServer_Pkt3A_PauseState_0080E4B0(this, *(signed char*)pCur); pCur += 1; continue;
        case ';': iConsumed = nGameServer_Pkt3B_AdminWarn_00836CE0(this, pCur, uiSenderId); break;
        case '<': iConsumed = nGameServer_Pkt3C_0080B970(this, pCur); break;
        case '=': m_bFlag4FA = (*pCur != 0); pCur += 1; continue;
        case '?': iConsumed = nGameServer_Pkt3F_008271D0(this, pCur, uiSenderId); break;
        case '@': iConsumed = nGameServer_Pkt40_0080B4D0(this, pCur); break;
        case 'A': nGameServer_Pkt41_0080C700(this); continue;
        case 'B': {
            memcpy(&m_dRemoteServerTime, pCur, sizeof(double));
            pCur += 8;
            double dDiff = fabs(m_dRemoteServerTime - nTimeServer_GetTime());
            if (dDiff > 0.0001) {
                m_dLastSyncTime = m_dRemoteServerTime - TICK_SECONDS;
                int bSmall = (m_dRemoteServerTime < 0.5) ? 1 : 0;
                nNetServer_AdjustTimers_005A4BB0(m_dRemoteServerTime - nTimeServer_GetTime(), bSmall);
                nTimeServer_SetTime_004058B0(m_dRemoteServerTime);
                nRender_ResetFrameClock_00471A50();
                nScene_UpdateVariable_004230D0(m_hTickTimeVar, (float)m_dRemoteServerTime);
                nScene_ApplyVariables_00422DA0();
            }
            continue;
        }
        case 'D': iConsumed = nGameServer_Pkt44_00812930(this, pCur); break;
        case 'G': iConsumed = nGameServer_Pkt47_00812800(this, pCur, uiSenderId); break;
        case 'N': iConsumed = nGameServer_Pkt4E_008121E0(this, pCur); break;
        case '\\': iConsumed = nGameServer_Pkt5C_0081C8E0(this, pCur, uiSenderId); break;
        case ']': iConsumed = nGameServer_Pkt5D_EntitySync_00812B70(this, pCur); break;
        case '^': iConsumed = nGameServer_Pkt5E_0081A820(this, pCur, uiSenderId); break;
        case '_': iConsumed = nGameServer_Pkt5F_0082AF00(this, pCur, uiSenderId); break;
        case '`': iConsumed = nGameServer_Pkt60_00822CE0(this, pCur); break;
        case 'a': iConsumed = nGameServer_Pkt61_00810BC0(this, pCur); break;
        case 'd': iConsumed = HandleSpawnLayedPart(pCur); break;
        case 'f': iConsumed = nGameServer_Pkt66_0081CB00(this, pCur, uiSenderId); break;
        case 'g': iConsumed = nGameServer_Pkt67_00811D70(this, pCur); break;
        case 'h': {
            sGameEvent ev;
            memset(&ev, 0, sizeof(ev));
            ev.words[0] = 4;
            ev.words[1] = 2;
            ev.words[2] = 0xFFFFFFFF;
            nEventHandler_PostEvent_00521420(g_nGuiServer, ev);
            continue;
        }
        case 'i': iConsumed = nGameServer_Pkt69_0081BBF0(this, pCur); break;
        case 'j': iConsumed = nGameServer_Pkt6A_008340F0(this, pCur, uiSenderId); break;
        case 'k': iConsumed = nGameServer_Pkt6B_AdminUnban_00827390(this, pCur, uiSenderId); break;
        case 'l': iConsumed = nGameServer_Pkt6C_0081CE30(this, pCur); break;
        case 'm': iConsumed = nGameServer_Pkt6D_0081D180(this, pCur); break;
        case 'o': iConsumed = nGameServer_Pkt6F_0080B710(this, pCur); break;
        case 'p': iConsumed = HandleServerSettingsSync(pCur); break;
        case 'q': iConsumed = nGameServer_Pkt71_0080B800(this, pCur); break;
        case 'r': iConsumed = nGameServer_Pkt72_AdminMaxWarn_0081D8E0(this, pCur, uiSenderId); break;
        case 's': continue; // no-op keepalive
        case 't': {
            unsigned int guiEv[16] = {0};
            guiEv[0] = 1;
            guiEv[15] = *(unsigned int*)pCur;
            pCur += 4;
            nGuiServer_PostEvent_007CDEC0(guiEv);
            continue;
        }
        case 'u': {
            unsigned int guiEv[29] = {0};
            guiEv[0] = 0;
            nGuiServer_PostEvent_007CDEC0(guiEv);
            nGameSpy_ResetProfile_00438300();
            continue;
        }
        default:
            return;
        }

        pCur += iConsumed;
    }
}

// 0x0080C030 - Log server reply to admin commands (opcode '4')
int nGameServer::HandleAdminCommandReply(const unsigned char* pPayload)
{
    char cCmd = (char)pPayload[0];
    bool bOk  = (pPayload[1] == 1);

    switch (cCmd) {
    case '*': n_printf_00403970(bOk ? "\nAdmin Login Success." : "\nAdmin Login Failed."); break;
    case '+': n_printf_00403970(bOk ? "\nServer Password Change Success." : "\nServer Password Change Failed."); break;
    case ',': n_printf_00403970(bOk ? "\nChanging Level Success." : "\nChanging Level Failed."); break;
    case '-': n_printf_00403970(bOk ? "\nEnd Session Command Success." : "\nEnd Session Command Failed."); break;
    case '.': n_printf_00403970(bOk ? "\nSetting Friendly Fire Success." : "\nSetting Friendly Fire Failed."); break;
    case '/': n_printf_00403970(bOk ? "\nSetting Session Time Success." : "\nSetting Session Time Failed."); break;
    case '0': n_printf_00403970(bOk ? "\nSending Admin Message Success." : "\nSending Admin Message Failed."); break;
    case '1': n_printf_00403970(bOk ? "\nSetting Autobalance Success." : "\nSetting Autobalance Failed."); break;
    case '2': n_printf_00403970(bOk ? "\nSetting Kick Ratio Success." : "\nSetting Kick Ratio Failed."); break;
    case '3': n_printf_00403970(bOk ? "\nSetting TeamKill Level Success." : "\nSetting TeamKill Level Failed."); break;
    case 'k': n_printf_00403970(bOk ? "\nRemoving Player From Ban List Success." : "\nRemoving Player From Ban List Failed."); break;
    case '8': n_printf_00403970(bOk ? "\nChanging Host Name Success." : "\nChanging Host Name Failed."); break;
    case '9': n_printf_00403970(bOk ? "\nPause Game Success." : "\nPause Game Failed."); break;
    case ';': n_printf_00403970(bOk ? "\nWarning Success." : "\nWarning Failed."); break;
    case 'r': n_printf_00403970(bOk ? "\nChanging Max Warning Success." : "\nChanging Max Warning Failed."); break;
    default: break;
    }
    return 2;
}

// 0x0080C360 - Receive live server settings broadcast (opcode 'p')
int nGameServer::HandleServerSettingsSync(const unsigned char* pPayload)
{
    unsigned int uiHostLen = *(const unsigned int*)pPayload;
    const unsigned char* pCursor = pPayload + 4 + uiHostLen;

    // [?] Post GUI event 0x61 (subType 2: hostname)
    unsigned int guiEv[30] = {0};
    guiEv[0] = 0x61;
    guiEv[27] = 2;
    nGuiServer_PostEvent_007CDEC0(guiEv);

    bool bFF = (pCursor[0] != 0);
    if (bFF != m_bFriendlyFire) {
        m_bFriendlyFire = bFF;
        guiEv[0] = 0x61;
        guiEv[27] = 0;
        nGuiServer_PostEvent_007CDEC0(guiEv);
    }

    int iDuration = *(const int*)(pCursor + 1);
    if (iDuration != m_iSessionDurationSec) {
        m_iSessionDurationSec = iDuration;
        double dRemaining = (double)m_iSessionDurationSec - (double)(unsigned int)m_iServerTick * TICK_SECONDS;
        m_dBriefingEndTime = nTimeServer_GetTime() + dRemaining;
        guiEv[0] = 0x0D;
        nGuiServer_PostEvent_007CDEC0(guiEv);
        guiEv[0] = 0x61;
        guiEv[27] = 3;
        nGuiServer_PostEvent_007CDEC0(guiEv);
    }

    bool bAutoBal = (pCursor[5] != 0);
    if (bAutoBal != m_bAutoBalance) {
        m_bAutoBalance = bAutoBal;
        guiEv[0] = 0x61;
        guiEv[27] = 1;
        nGuiServer_PostEvent_007CDEC0(guiEv);
    }

    int iMaxTk = *(const int*)(pCursor + 6);
    if (iMaxTk != m_iMaxTeamKills) {
        m_iMaxTeamKills = iMaxTk;
    }

    bool bFlag318 = (pCursor[10] != 0);
    if (bFlag318 != m_bServerFlag318) {
        m_bServerFlag318 = bFlag318;
    }

    int iRespawns = *(const int*)(pCursor + 11);
    if (iRespawns != m_iRespawnCount) {
        m_iRespawnCount = iRespawns;
        guiEv[0] = 0x1C;
        nGuiServer_PostEvent_007CDEC0(guiEv);
    }

    int iField460 = *(const int*)(pCursor + 15);
    if (iField460 != m_iField460) {
        m_iField460 = iField460;
        guiEv[0] = 0x1D;
        nGuiServer_PostEvent_007CDEC0(guiEv);
    }

    bool bFlag4F8 = (pCursor[19] != 0);
    if (bFlag4F8 != m_bServerFlag4F8) {
        m_bServerFlag4F8 = bFlag4F8;
    }

    return (int)((pCursor + 20) - pPayload);
}

// 0x008153B0 - Client-side CRC check of gameserver.tcl + build & send opcode 0x01 CRC/join payload
int nGameServer::SendCrcList(short sExpectedGameServerCrc, int iLevelIndex)
{
    short sLocalCrc = (short)nCrc16_File_0083BD90("home:bin/gameserver.tcl", true);
    if (sExpectedGameServerCrc != sLocalCrc) {
        // [?] Post GUI event 0x0F: "CRC Error: \"gameserver.tcl\" mismatch."
        unsigned int guiEv[16] = {0};
        guiEv[0] = 0x0F;
        nGuiServer_PostEvent_007CDEC0(guiEv);
        return 0;
    }

    m_arrField608.numElements = 0;
    n_printf_00403970("\nSendCrcList -> sending crc data.\n");

    unsigned char pkt[0x2EE0];
    pkt[0] = 0x01;
    int iAccountId = nGameSpy_GetAccountId_00438390();
    int isServer = g_nNetServer ? *(int*)((char*)g_nNetServer + 0x84) : 0;
    if (isServer && iAccountId == -1) {
        iAccountId = 0;
    }
    *(int*)(pkt + 1) = iAccountId;
    *(unsigned short*)(pkt + 5) = (unsigned short)m_arrCrcFiles.numElements;

    int iOff = 7;
    for (int i = 0; i < m_arrCrcFiles.numElements; ++i) {
        *(unsigned short*)(pkt + iOff) = nCrc16_File_0083BD90(m_arrCrcFiles[i].Get(), true);
        iOff += 2;
    }

    NArray<unsigned short> arrCrcs;
    NArray<NStr>           arrFiles;
    arrCrcs.Init(16);
    arrFiles.Init(16);
    nGameServer_BuildLevelCrcList_00815090(this, m_arrLevels[iLevelIndex].Get(), &arrCrcs, &arrFiles);
    if (arrCrcs.numElements != arrFiles.numElements) {
        n_assert_fail("arr.Size() == arrFiles.Size()", NGAMESERVER_FILE, 0xD6D);
    }

    *(unsigned short*)(pkt + iOff) = (unsigned short)arrCrcs.numElements;
    iOff += 2;
    for (int i = 0; i < arrCrcs.numElements; ++i) {
        *(unsigned short*)(pkt + iOff) = arrCrcs[i];
        iOff += 2;
    }

    const char* szName = nGuiServer_GetLocalPlayerName_007C4920();
    unsigned short usNameLen = (unsigned short)strlen(szName);
    *(unsigned short*)(pkt + iOff) = usNameLen;
    memcpy(pkt + iOff + 2, szName, usNameLen + 1);
    iOff += 2 + usNameLen;

    const char* szClan = nGuiServer_GetLocalClanTag_007C5530();
    unsigned short usClanLen = (unsigned short)strlen(szClan);
    *(unsigned short*)(pkt + iOff) = usClanLen;
    memcpy(pkt + iOff + 2, szClan, usClanLen + 1);
    iOff += 2 + usClanLen;

    unsigned int uiGameSpyProfile = g_nGameSpyServer ? *(unsigned int*)((char*)g_nGameSpyServer + 0x6408) : 0;
    *(unsigned int*)(pkt + iOff) = uiGameSpyProfile;
    *(int*)(pkt + iOff + 4) = iLevelIndex;
    iOff += 8;

    nNetServer_SendPacket_005A4550(pkt, (unsigned int)iOff, 1, 0, 0);

    m_iClientLoadingMissionIndex = -1;
    m_iClientLoadingLevelIndex = -1;

    arrCrcs.Free();
    for (int i = 0; i < arrFiles.numElements; ++i) {
        arrFiles[i].Free();
    }
    arrFiles.Free();
    return 1;
}

// 0x00823830 - Server-side opcode 0x01: verify client CRCs, check ban/duplicate/capacity, admit player
int nGameServer::HandleClientCrcAndJoin(const unsigned char* pPayload, unsigned int uiSenderId)
{
    unsigned int uiAccountId = *(const unsigned int*)(pPayload + 0);
    unsigned short usBaseCrcCount = *(const unsigned short*)(pPayload + 4);
    const unsigned short* pCrcCursor = (const unsigned short*)(pPayload + 6);

    NStr strErr;
    strErr.Init();
    int iRejectCode = 0; // 0=ok, 1=level CRC, 2=base CRC, 3=duplicate name, 4=banned, 5=server full

    if ((int)usBaseCrcCount == m_arrCrcFiles.numElements) {
        for (int i = 0; i < m_arrCrcFiles.numElements; ++i) {
            unsigned short usClientCrc = *pCrcCursor++;
            if (iRejectCode == 0) {
                unsigned short usServerCrc = nCrc16_File_0083BD90(m_arrCrcFiles[i].Get(), true);
                if (usClientCrc != usServerCrc) {
                    strErr.Append(m_arrCrcFiles[i].Get());
                    strErr.Append("\n");
                    iRejectCode = 2;
                }
            }
        }
    } else {
        strErr.Append("Directory structure invalid.\n");
        iRejectCode = 2;
        pCrcCursor += usBaseCrcCount;
    }

    unsigned short usLvlCrcCount = *pCrcCursor++;
    NArray<unsigned short> arrSrvCrcs;
    NArray<NStr>           arrSrvFiles;
    arrSrvCrcs.Init(16);
    arrSrvFiles.Init(16);
    nGameServer_BuildLevelCrcList_00815090(this, m_arrLevels[m_iCurrentLevelIndex].Get(), &arrSrvCrcs, &arrSrvFiles);
    if (arrSrvCrcs.numElements != arrSrvFiles.numElements) {
        n_assert_fail("arr.Size() == arrFiles.Size()", NGAMESERVER_FILE, 0x1942);
    }

    if ((int)usLvlCrcCount == arrSrvCrcs.numElements) {
        for (int i = 0; i < arrSrvCrcs.numElements; ++i) {
            unsigned short usClientCrc = *pCrcCursor++;
            if (iRejectCode == 0 && usClientCrc != arrSrvCrcs[i]) {
                strErr.Append(arrSrvFiles[i].Get());
                strErr.Append("\n");
                iRejectCode = 1;
            }
        }
    } else {
        pCrcCursor += usLvlCrcCount;
        if (iRejectCode == 0) {
            strErr.Append("Level directory structure invalid.\n");
            iRejectCode = 1;
        }
    }

    const unsigned char* pCursor = (const unsigned char*)pCrcCursor;
    unsigned short usNameLen = *(const unsigned short*)pCursor;
    pCursor += 2;
    char szPlayerName[44];
    unsigned int uiCopyName = usNameLen < sizeof(szPlayerName) - 1 ? usNameLen : (unsigned int)sizeof(szPlayerName) - 1;
    memcpy(szPlayerName, pCursor, uiCopyName);
    szPlayerName[uiCopyName] = '\0';
    pCursor += usNameLen;

    unsigned short usClanLen = *(const unsigned short*)pCursor;
    pCursor += 2;
    char szClanTag[44];
    unsigned int uiCopyClan = usClanLen < sizeof(szClanTag) - 1 ? usClanLen : (unsigned int)sizeof(szClanTag) - 1;
    memcpy(szClanTag, pCursor, uiCopyClan);
    szClanTag[uiCopyClan] = '\0';
    pCursor += usClanLen;

    unsigned int uiProfileId  = *(const unsigned int*)(pCursor + 0);
    int          iClientLevel = *(const int*)(pCursor + 4);
    pCursor += 8;

    if (iClientLevel != m_iCurrentLevelIndex) {
        nGameServer_NotifyClientLevelLoad_008186B0(this, uiSenderId);
    } else {
        // Check ban list (+0x36FC)
        for (int i = 0; i < m_arrBanList.numElements; ++i) {
            if (_stricmp(m_arrBanList[i].strPlayerName.Get(), szPlayerName) == 0) {
                char szBanMsg[128];
                if (m_arrBanList[i].iIsTempBan < 1) {
                    sprintf(szBanMsg, "You can't play on this server anymore.");
                } else {
                    sprintf(szBanMsg, "You can't play on this server %d more minutes.",
                            m_arrBanList[i].iMinutesRemaining + 1);
                }
                strErr.Set(szBanMsg);
                iRejectCode = 4;
                break;
            }
        }

        // Check duplicate player name
        if (iRejectCode == 0) {
            for (int i = 0; i < m_stServerPlayers.numElements; ++i) {
                if (strcmp(m_stServerPlayers[i].strPlayerName.Get(), szPlayerName) == 0) {
                    strErr.Set(szPlayerName);
                    iRejectCode = 3;
                    break;
                }
            }
        }

        // Check server capacity
        if (iRejectCode == 0) {
            if ((unsigned int)m_stServerPlayers.numElements < m_uiMaxPlayers) {
                sPlayerInfo info;
                memset(&info, 0, sizeof(info));
                info.iTeamIndex = -1;
                info.cSlotIndex = -1;
                info.cSquadIndex = -1;
                info.usSelectedSoldierID = 0xFFFF;
                info.strPlayerName.Init();
                info.strPlayerName.Set(szPlayerName);
                info.strClanTag.Init();
                info.strClanTag.Set(szClanTag);
                info.uiClientId = uiSenderId;
                info.dConnectTime = nTimeServer_GetTime();
                info.iClientIpOrPing = (int)uiAccountId;

                int isClient = g_nNetServer ? *(int*)((char*)g_nNetServer + 0x94) : 0;
                if (isClient && strcmp(nGuiServer_GetLocalPlayerName_007C4920(), szPlayerName) == 0) {
                    info.bIsHost = 1;
                }

                m_stServerPlayers.Append(info);
                int iSaveIdx = m_stServerPlayers.numElements - 1;
                n_printf_00403970("%s%s connected to server (save index:%d).",
                                  szClanTag, szPlayerName, iSaveIdx);
                nPlayerList_SyncToGameSpy_0043A080(&m_stServerPlayers, iSaveIdx);
                nPlayerList_RegisterProfile_00432060(uiProfileId, iSaveIdx);
                nGameServer_SendServerSettings_0080E680(this, uiSenderId);

                // Send opcode 0x02 (welcome + current level/mission + 32 soldier slot state bytes)
                unsigned char pktAccept[48];
                pktAccept[0] = 0x02;
                *(int*)(pktAccept + 1) = m_iCurrentLevelIndex;
                *(int*)(pktAccept + 5) = m_iCurrentMissionIndex;
                unsigned int uiOut = 9;
                for (int t = 0; t < 2; ++t) {
                    for (int s = 0; s < 16; ++s) {
                        pktAccept[uiOut++] = m_aSoldierSlots[t][s].ucState;
                    }
                }
                nNetServer_SendPacket_005A4550(pktAccept, uiOut, 1, uiSenderId, 1);
            } else {
                iRejectCode = 5;
            }
        }

        if (iRejectCode != 0) {
            unsigned char pktReject[256];
            pktReject[0] = 0x1A;
            *(int*)(pktReject + 1) = iRejectCode;
            unsigned short usErrLen = strErr.len;
            *(unsigned short*)(pktReject + 5) = usErrLen;
            unsigned int uiSendLen = 7;
            if (usErrLen > 0 && usErrLen + 7 <= sizeof(pktReject)) {
                memcpy(pktReject + 7, strErr.Get(), usErrLen);
                uiSendLen = 7 + usErrLen;
            }
            nNetServer_SendPacket_005A4550(pktReject, uiSendLen, 0, uiSenderId, 1);
            nNetServer_KickClient_005A4600(uiSenderId, 1);
        }
    }

    arrSrvCrcs.Free();
    for (int i = 0; i < arrSrvFiles.numElements; ++i) {
        arrSrvFiles[i].Free();
    }
    arrSrvFiles.Free();
    strErr.Free();
    return (int)(pCursor - pPayload);
}

// 0x00819BB0 - Client-side opcode 0x07: player join/update roster sync + GUI notifications
int nGameServer::HandlePlayerInfoUpdate(const unsigned char* pPayload)
{
    unsigned char ucFlag0 = pPayload[0];
    unsigned short usNameLen = *(const unsigned short*)(pPayload + 1);
    const unsigned char* pCur = pPayload + 3;

    char szName[24];
    unsigned int uiCopyName = usNameLen < sizeof(szName) - 1 ? usNameLen : (unsigned int)sizeof(szName) - 1;
    memcpy(szName, pCur, uiCopyName);
    szName[uiCopyName] = '\0';
    pCur += usNameLen;

    unsigned short usClanLen = *(const unsigned short*)pCur;
    pCur += 2;
    char szClan[24];
    unsigned int uiCopyClan = usClanLen < sizeof(szClan) - 1 ? usClanLen : (unsigned int)sizeof(szClan) - 1;
    memcpy(szClan, pCur, uiCopyClan);
    szClan[uiCopyClan] = '\0';
    pCur += usClanLen;

    int            iFactionId  = *(const int*)(pCur + 0);
    unsigned short usSelSoldId = *(const unsigned short*)(pCur + 4);
    signed char    cShowBanner = *(const signed char*)(pCur + 6);
    signed char    cSilentJoin = *(const signed char*)(pCur + 7);
    signed char    cSlotIdx    = *(const signed char*)(pCur + 8);
    signed char    cSquadIdx   = *(const signed char*)(pCur + 9);
    unsigned char  ucRank      = pCur[10];
    pCur += 11;

    int iTeamIdx = -1;
    if (m_pCurrentLevel) {
        void* pFacTbl = nLevel_GetFactionTable_007F2200();
        if (pFacTbl) {
            if (*(int*)((char*)pFacTbl + 0x248) == iFactionId)      iTeamIdx = 0;
            else if (*(int*)((char*)pFacTbl + 0x24C) == iFactionId) iTeamIdx = 1;
            else if (*(int*)((char*)pFacTbl + 0x250) == iFactionId) iTeamIdx = 2;
        }
    }

    unsigned int guiEv[32] = {0};
    bool bFound = false;

    for (int i = 0; i < m_stClientPlayers.numElements; ++i) {
        if (strcmp(m_stClientPlayers[i].strPlayerName.Get(), szName) == 0) {
            bFound = true;
            sPlayerInfo& pl = m_stClientPlayers[i];

            guiEv[0] = 0x10; // remove old slot entry in UI [?]
            nGuiServer_PostEvent_007CDEC0(guiEv);

            pl.cSlotIndex = cSlotIdx;
            pl.iFactionId = iFactionId;
            pl.cSquadIndex = cSquadIdx;
            pl.iTeamIndex = iTeamIdx;
            pl.usSelectedSoldierID = usSelSoldId;
            pl.ucRank = ucRank;
            if (cSlotIdx == -1) {
                memset(pl.ucLoadout, 0, 4);
            }

            // Local player team/HUD refresh
            if (strcmp(nGuiServer_GetLocalPlayerName_007C4920(), pl.strPlayerName.Get()) == 0) {
                guiEv[0] = 0x16;
                ((unsigned char*)guiEv)[0x48] = ucFlag0;
                nGuiServer_PostEvent_007CDEC0(guiEv);

                if (m_bInSession) {
                    nGameServer_RefreshTeamHud_008102E0(this);
                    float zeroPos[3] = {0.0f, 0.0f, 0.0f};
                    for (int j = 0; j < m_stClientPlayers.numElements; ++j) {
                        if (m_stClientPlayers[j].iFactionId == pl.iFactionId) {
                            nGameServer_UpdateRadarBlip_008133A0(this, zeroPos, m_stClientPlayers[j].pSoldier);
                        }
                    }
                    guiEv[0] = 0x11;
                    nGuiServer_PostEvent_007CDEC0(guiEv);
                    nHud_Reset_004802F0();
                    nRoot* pLocal = g_nInputOrPlayerCtrl ? *(nRoot**)((char*)g_nInputOrPlayerCtrl + 0x6E4) : 0;
                    nLevel_BindInput_007F2550(pLocal, zeroPos); // loads "home:bin/userinput.n2" [?]
                }
            }

            guiEv[0] = 0x12; nGuiServer_PostEvent_007CDEC0(guiEv);
            guiEv[0] = 0x10; nGuiServer_PostEvent_007CDEC0(guiEv);
            guiEv[0] = 0x13; nGuiServer_PostEvent_007CDEC0(guiEv);
            if (cShowBanner == 1) {
                guiEv[0] = 0x0A; nGuiServer_PostEvent_007CDEC0(guiEv);
            }
            break;
        }
    }

    if (!bFound) {
        sPlayerInfo info;
        memset(&info, 0, sizeof(info));
        info.strPlayerName.Init();
        info.strPlayerName.Set(szName);
        info.strClanTag.Init();
        info.strClanTag.Set(szClan);
        info.iFactionId = iFactionId;
        info.iTeamIndex = iTeamIdx;
        info.cSlotIndex = cSlotIdx;
        info.cSquadIndex = cSquadIdx;
        info.usSelectedSoldierID = usSelSoldId;
        info.ucRank = ucRank;
        m_stClientPlayers.Append(info);

        guiEv[0] = 0x12;
        nGuiServer_PostEvent_007CDEC0(guiEv);

        if (cSilentJoin == 0) {
            char szJoinMsg[172];
            sprintf(szJoinMsg, "%s%s has joined the server.", szClan, szName);
            guiEv[0] = 0x2A;
            nGuiServer_PostEvent_007CDEC0(guiEv);
        }
        if (cShowBanner == 1) {
            guiEv[0] = 0x0A;
            nGuiServer_PostEvent_007CDEC0(guiEv);
        }
    }

    return (int)(pCur - pPayload);
}

// 0x00825220 - Client-side opcode 0x1D: receive active soldiers list when joining mid-session
int nGameServer::LoadInSessionSoldiers(const unsigned char* pPayload)
{
    int iCount = *(const int*)pPayload;
    const unsigned char* pCur = pPayload + 4;

    if (iCount == 0) {
        const char* szName = nGuiServer_GetLocalPlayerName_007C4920();
        unsigned short usNameLen = (unsigned short)strlen(szName);
        unsigned char pkt[64];
        pkt[0] = 0x1E;
        *(unsigned short*)(pkt + 1) = usNameLen;
        memcpy(pkt + 3, szName, usNameLen);
        *(int*)(pkt + 3 + usNameLen) = 0;
        nNetServer_SendPacket_005A4550(pkt, (unsigned int)usNameLen + 7, 1, 0, 0);
        return (int)(pCur - pPayload);
    }

    bool bLocked = nNetServer_LockCritSec_005A4DD0(0, "nGameServer::LoadInSessionSoldiers");
    m_bInSession = true;
    if (m_pEntitiesRoot) {
        ((void (*)(nRoot*))(*(void***)m_pEntitiesRoot)[0xD0 / 4])(m_pEntitiesRoot);
    }

    for (int i = 0; i < m_stClientPlayers.numElements; ++i) {
        if (m_stClientPlayers[i].pSoldier) {
            mblSoldier_CleanupPhysics_0048F940(m_stClientPlayers[i].pSoldier);
            m_stClientPlayers[i].pSoldier = 0;
        }
    }

    NArray<sPlayerInfo> arrToSpawn;
    arrToSpawn.Init(16);

    for (int i = 0; i < iCount; ++i) {
        int            iArrayIndex = *(const int*)(pCur + 0);
        unsigned short usEntityId  = *(const unsigned short*)(pCur + 4);
        int            iFactionId  = *(const int*)(pCur + 6);
        int            iTeamIdx    = *(const int*)(pCur + 10);
        signed char    cSlotIdx    = *(const signed char*)(pCur + 14);
        pCur += 15;

        if (iArrayIndex >= m_stClientPlayers.numElements) {
            n_assert_fail("iArrayIndex < m_stClientPlayers.Size()", NGAMESERVER_FILE, 0x1E13);
        }
        sPlayerInfo& pl = m_stClientPlayers[iArrayIndex];
        pl.cSlotIndex = cSlotIdx;
        pl.iFactionId = iFactionId;
        pl.iTeamIndex = iTeamIdx;
        pl.usSelectedSoldierID = usEntityId;
        arrToSpawn.Append(pl);
    }

    SpawnPlayerSoldiers(&arrToSpawn);
    nGameServer_RefreshTeamHud_008102E0(this);
    nHud_Reset_004802F0();

    // Refresh friendly radar blips relative to local soldier's team
    nRoot* pLocal = g_nInputOrPlayerCtrl ? *(nRoot**)((char*)g_nInputOrPlayerCtrl + 0x6E4) : 0;
    if (pLocal) {
        int iLocalTeam = ((int (*)(nRoot*))(*(void***)pLocal)[0x170 / 4])(pLocal);
        float zeroPos[3] = {0.0f, 0.0f, 0.0f};
        for (int i = 0; i < m_stClientPlayers.numElements; ++i) {
            if (m_stClientPlayers[i].iFactionId == iLocalTeam) {
                nGameServer_UpdateRadarBlip_008133A0(this, zeroPos, m_stClientPlayers[i].pSoldier);
            }
        }
    }

    m_iPendingLoadedSoldiers = arrToSpawn.numElements;
    m_bWaitSyncScene = true;
    if (bLocked) {
        nNetServer_UnlockCritSec_005A4000();
    }
    arrToSpawn.Free();
    return (int)(pCur - pPayload);
}

// 0x00825890 - Server-side opcode 0x1E: verify client loaded soldiers match server, send full world snapshot
int nGameServer::ProceedClientSoldiersLoaded(const unsigned char* pPayload, unsigned int uiSenderId)
{
    unsigned short usNameLen = *(const unsigned short*)pPayload;
    const unsigned char* pCur = pPayload + 2;
    char szName[24];
    unsigned int uiCopy = usNameLen < sizeof(szName) - 1 ? usNameLen : (unsigned int)sizeof(szName) - 1;
    memcpy(szName, pCur, uiCopy);
    szName[uiCopy] = '\0';
    pCur += usNameLen;

    int iClientSoldCount = *(const int*)pCur;
    pCur += 4;

    NArray<unsigned short> arrClientIds;
    arrClientIds.Init(16);
    for (int i = 0; i < iClientSoldCount; ++i) {
        arrClientIds.Append(*(const unsigned short*)pCur);
        pCur += 2;
    }

    // Reconcile client-reported soldier IDs with active server soldiers
    int iServerActive = 0;
    for (int i = 0; i < m_stServerPlayers.numElements; ++i) {
        if (!m_stServerPlayers[i].pSoldier) continue;
        ++iServerActive;
        unsigned short usSrvId = *(unsigned short*)((char*)m_stServerPlayers[i].pSoldier + 0x2BE);
        for (int j = 0; j < arrClientIds.numElements; ++j) {
            if (arrClientIds[j] == usSrvId) {
                arrClientIds.Erase(j);
                break;
            }
        }
    }

    if ((iServerActive == iClientSoldCount && arrClientIds.numElements == 0) ||
        (!m_bInSession && !m_bSessionEnding)) {
        for (int i = 0; i < m_stServerPlayers.numElements; ++i) {
            if (strcmp(m_stServerPlayers[i].strPlayerName.Get(), szName) == 0) {
                m_stServerPlayers[i].dConnectTime = 0.0;
                m_stServerPlayers[i].bLevelLoaded = 1;
                n_printf_00403970("\n%s loaded level.", szName);
                nGameServer_SyncPlayerInfo_00809E60(&m_stServerPlayers[i], 0, 0);
            }
        }

        nGameServer_SendPlayerRosterToClient_00817DD0(this, uiSenderId);
        nNetServer_SetClientReady_005A4740(uiSenderId, 1);

        if (m_bInSession) {
            unsigned char pktTick[5];
            pktTick[0] = 0x0D;
            *(int*)(pktTick + 1) = m_iServerTick;
            nNetServer_SendPacket_005A4550(pktTick, 5, 1, uiSenderId, 1);

            bool bLocked = nNetServer_LockCritSec_005A4DD0(1, "nGameServer::ProceedClientSoldiersLoaded");
            unsigned char pktSnap[0x2EE0];

            // 1. Send soldier snapshots (opcode 0x5D, flags 0x021D)
            for (int i = 0; i < m_stServerPlayers.numElements; ++i) {
                nRoot* pSold = m_stServerPlayers[i].pSoldier;
                if (!pSold) continue;
                void** vtbl = *(void***)pSold;
                pktSnap[0] = 0x5D;
                *(unsigned short*)(pktSnap + 1) = 0x021D;
                *(unsigned short*)(pktSnap + 3) = *(unsigned short*)((char*)pSold + 0x2BE);
                pktSnap[5] = (unsigned char)((int (*)(nRoot*))vtbl[0x170 / 4])(pSold);
                unsigned char tsBuf[8] = {0};
                ((void (*)(nRoot*, void*))vtbl[0x204 / 4])(pSold, tsBuf);
                nTime_Pack64_007F5A50(tsBuf);
                memcpy(pktSnap + 6, tsBuf, 8);
                unsigned short usBodyLen = ((unsigned short (*)(nRoot*, void*, int, int))vtbl[0x1EC / 4])(
                    pSold, pktSnap + 16, 0x021D, -1);
                *(unsigned short*)(pktSnap + 14) = usBodyLen;
                nNetServer_SendPacket_005A4550(pktSnap, (unsigned int)usBodyLen + 16, 1, uiSenderId, 1);
            }

            // 2. Send non-soldier synced entities (opcode 0x5D, flags 0x8000, skipping spider charges)
            for (int i = 0; i < m_arrEntities.numElements; ++i) {
                nRoot* pEnt = m_arrEntities[i];
                if (!pEnt) continue;
                if (nRoot_IsA_0040F3F0(pEnt, m_pSoldierClass)) continue;
                if (!nProp_NeedsNetworkSync_004B32D0(pEnt)) continue;
                if (nRoot_IsA_0040F3F0(pEnt, m_pSpiderChargeClass)) continue;

                void** vtbl = *(void***)pEnt;
                pktSnap[0] = 0x5D;
                *(unsigned short*)(pktSnap + 1) = 0x8000;
                *(unsigned short*)(pktSnap + 3) = *(unsigned short*)((char*)pEnt + 0x2BE);
                pktSnap[5] = (unsigned char)((int (*)(nRoot*))vtbl[0x170 / 4])(pEnt);
                unsigned short usBodyLen = ((unsigned short (*)(nRoot*, void*, int, int))vtbl[0x1EC / 4])(
                    pEnt, pktSnap + 16, 0x8000, -1);
                *(unsigned short*)(pktSnap + 14) = usBodyLen;
                nNetServer_SendPacket_005A4550(pktSnap, (unsigned int)usBodyLen + 16, 1, uiSenderId, 1);
            }

            // 3. Send victory points
            for (int i = 0; i < m_arrWorldEntities.numElements; ++i) {
                if (!m_arrWorldEntities[i].IsValid()) continue;
                nRoot* pEnt = m_arrWorldEntities[i].Get();
                if (nRoot_IsA_0040F3F0(pEnt, m_pVictoryPointClass)) {
                    nGameServer_SendVictoryPointState_0080E770(this, pEnt, uiSenderId);
                }
            }

            nGameServer_SendWorldState_0081A910(this, uiSenderId, 0);

            // 4. Send turrets
            for (int i = 0; i < m_arrDynamicEntities.numElements; ++i) {
                if (!m_arrDynamicEntities[i].IsValid()) continue;
                nRoot* pEnt = m_arrDynamicEntities[i].Get();
                if (nRoot_IsA_0040F3F0(pEnt, m_pTurretClass)) {
                    mblTurret_SendSync_00479DA0(pEnt, uiSenderId);
                }
            }

            if (bLocked) {
                nNetServer_UnlockCritSec_005A4000();
            }
        }

        unsigned char pktSyncDone = 0x68;
        nNetServer_SendPacket_005A4550(&pktSyncDone, 1, 1, uiSenderId, 1);
    } else {
        // Mismatch: resend spawn points (opcode 0x13) and re-trigger soldier list sync (0x00818800)
        for (int t = 0; t < 2; ++t) {
            for (int s = 0; s < 5; ++s) {
                if (m_aSpawnPoints[t][s] != 0) {
                    unsigned char pktSpawn[13];
                    pktSpawn[0] = 0x13;
                    *(int*)(pktSpawn + 1) = t;
                    *(int*)(pktSpawn + 5) = s;
                    *(int*)(pktSpawn + 9) = m_aSpawnPoints[t][s];
                    nNetServer_SendPacket_005A4550(pktSpawn, 13, 1, uiSenderId, 1);
                }
            }
        }
        n_printf_00403970("\n%s loaded with incorrect soldiers: %d instead of %d.\n",
                          szName, iClientSoldCount, iServerActive);
        nGameServer_Pkt03_00818800(this, 0, uiSenderId);
    }

    arrClientIds.Free();
    return (int)(pCur - pPayload);
}

// 0x00811230 - Client-side opcode 'd': spawn/update layed world part (mines, spider charges, satchels)
int nGameServer::HandleSpawnLayedPart(const unsigned char* pPayload)
{
    unsigned short usPartType   = *(const unsigned short*)(pPayload + 0);
    unsigned short usEntityId   = *(const unsigned short*)(pPayload + 2);
    unsigned short usOwnerId    = *(const unsigned short*)(pPayload + 9);
    unsigned short usAttachId   = *(const unsigned short*)(pPayload + 13);

    if (m_bInSession) {
        if ((int)usEntityId >= m_arrEntities.numElements || !m_arrEntities[(int)usEntityId]) {
            nRoot* ptPreloaded = nKernelServer_Lookup_00404270(nFileServer2_GetAssign_00407470("preloadedparts"));
            if (!ptPreloaded) {
                n_assert_fail("ptPreloaded", NGAMESERVER_FILE, 0x0); // [?] line omitted in decomp
            }
            NStr strPartPath;
            strPartPath.Init();
            strPartPath.Set(nFileServer2_GetAssign_00407470("weaponspath"));
            // [?] part template name appended based on usPartType
            nRoot* ptPart = nKernelServer_Lookup_00404270(strPartPath.Get());
            if (!ptPart) {
                n_assert_fail("ptPart", NGAMESERVER_FILE, 0x0);
            }
            unsigned int uiIdx = m_uiPartSpawnCounter++;
            NStr* pPartName = (NStr*)((char*)ptPart + 0x10);
            char szCloneName[64];
            sprintf(szCloneName, "%s_%u", pPartName->Get(), uiIdx);

            nKernelServer_PushCwd_00404C30(ptPreloaded);
            nRoot* pLayedRoot = nKernelServer_New_00404770("nscenenode", "layed");
            nKernelServer_PushCwd_00404C30(pLayedRoot);
            nRoot* pClone = nRoot_Clone_004093D0(ptPart, szCloneName);
            nKernelServer_PopCwd_00405130();
            nKernelServer_PopCwd_00405130();

            nSceneNode_Attach_0051E6E0(pClone);
            void** vtbl = *(void***)pClone;
            ((void (*)(nRoot*, int))vtbl[0x16C / 4])(pClone, 0); // [?] faction byte from payload
            ((void (*)(nRoot*))vtbl[0xCC / 4])(pClone);
            RegisterEntity(pClone, true, usEntityId);
            strPartPath.Free();
        }

        if ((int)usEntityId < m_arrEntities.numElements &&
            m_arrEntities[(int)usEntityId] &&
            *(unsigned short*)((char*)m_arrEntities[(int)usEntityId] + 0x2BE) == usEntityId) {
            nRoot* pPart = m_arrEntities[(int)usEntityId];
            if ((int)usAttachId < m_arrEntities.numElements &&
                m_arrEntities[(int)usAttachId] &&
                *(unsigned short*)((char*)m_arrEntities[(int)usAttachId] + 0x2BE) == usAttachId) {
                nProp_GetAttachParent_004B4610(m_arrEntities[(int)usAttachId]);
            }
            nParticle_InitLayed_00473570(pPart);
            void** vtbl = *(void***)pPart;
            ((void (*)(nRoot*, const void*, unsigned short*, float, int))vtbl[0x1F0 / 4])(
                pPart, pPayload + 15, &usPartType, (float)m_dSessionElapsedTime, m_iServerTick);

            if (usOwnerId != usEntityId && (int)usOwnerId < m_arrEntities.numElements && m_arrEntities[(int)usOwnerId]) {
                nRoot_IsA_0040F3F0(m_arrEntities[(int)usOwnerId], m_pSoldierClass);
            }
            nParticle_ActivateLayed_00471CE0(pPart);
            nParticle_SetTimer_004735E0(pPart, 0.0);
        }
    }

    return 15 + (int)nGameServer_GetPartStateSize_00809DF0(usPartType);
}

// 0x00810730 - Decode batched soldier action/event stream (20-byte records)
int nGameServer::HandleSoldierActionBatch(const unsigned char* pPayload, unsigned int uiSenderId)
{
    unsigned short usID = *(const unsigned short*)(pPayload + 1);
    if ((int)usID >= m_arrEntities.numElements) {
        n_assert_fail("usID < m_arrEntities.Size()", NGAMESERVER_FILE, 0x3ED);
    }

    nRoot* node = m_arrEntities[(int)usID];
    if (!nRoot_IsA_0040F3F0(node, m_pSoldierClass)) {
        n_assert_fail("node->IsA(m_pSoldierClass)", NGAMESERVER_FILE, 0x3F1);
    }

    unsigned char ucCount = pPayload[3];
    unsigned short usSeq  = *(const unsigned short*)(pPayload + 4);
    unsigned int uiTick   = *(const unsigned int*)(pPayload + 6);
    const unsigned char* pRec = pPayload + 10;

    if ((signed char)ucCount > 0) {
        for (int i = 0; i < (int)ucCount; ++i) {
            sGameEvent ev;
            memset(&ev, 0, sizeof(ev));
            ev.words[0] = (unsigned int)pRec[0];
            ev.words[1] = 1u << (pRec[1] & 0x1F);
            ev.words[2] = 0xFFFFFFFF;
            ev.words[6] = *(const unsigned int*)(pRec + 2);
            ev.words[7] = *(const unsigned int*)(pRec + 6);
            *(unsigned short*)&ev.words[9] = *(const unsigned short*)(pRec + 10);
            unsigned int uiArgA = *(const unsigned int*)(pRec + 12);
            ev.words[10] = *(const unsigned int*)(pRec + 16);
            pRec += 20;

            float fHealth = *(float*)((char*)node + 0x380);
            if (m_bInSession && fHealth > 0.0f) {
                bool bSkipLocal = false;
                if (g_nInputOrPlayerCtrl && *(nRoot**)((char*)g_nInputOrPlayerCtrl + 0x6E4)) {
                    nRoot* pLocal = nLocalPlayer_GetSoldier_00468680();
                    if (pLocal && *(unsigned short*)((char*)pLocal + 0x2BE) == usID && ev.words[0] != 2) {
                        bSkipLocal = true;
                    }
                }
                if (!bSkipLocal) {
                    // [?] vtable +0x20C: mblSoldier::ApplyNetAction(...)
                    typedef void (*ApplyActionFn)(nRoot*, sGameEvent, unsigned short, unsigned int,
                                                  unsigned int, unsigned int, int);
                    void** vtbl = *(void***)node;
                    ((ApplyActionFn)vtbl[0x20C / 4])(node, ev, usSeq, uiTick, uiArgA, uiSenderId, (int)ucCount);
                }
            }
        }
    }

    return (int)(pRec - pPayload);
}
