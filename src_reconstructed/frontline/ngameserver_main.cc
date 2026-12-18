// ngameserver_main.cc - core simulation, session lifecycle, scoring, rank, and combat/ballistics
// Reconstructed from RisingEagle.exe (\Rising Eagle\code\nebula2\src\frontline\ngameserver_main.cc)
#include "ngameserver.h"
#include "nsettings.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define NGAMESERVER_FILE "\\Rising Eagle\\code\\nebula2\\src\\frontline\\ngameserver_main.cc"
#define TICK_SECONDS     0.0166666666

// Additional UNVERIFIED local/subsystem externs used by ngameserver_main.cc
extern void         nSceneServer_BeginEndFlag_0051B5E0(int flag);                               // [?] 0x0051B5E0
extern void         nSceneServer_SetSessionResult_0051B620(const sSessionResult* res);          // [?] 0x0051B620
extern void         nSceneServer_TriggerExplosionFx_004D4B80(int kind, float scale);            // [?] 0x004D4B80
extern void         nSceneNode_Attach_0051E6E0(nRoot* node);                                    // [?] 0x0051E6E0
extern void         nSceneNode_Detach_0051DB80(nRoot* node);                                    // [?] 0x0051DB80
extern void         nDeferred4A0_Process_004F8220(nRoot* node);                                 // [?] 0x004F8220
extern double       mblSoldier_GetExpireTime_0048E030(nRoot* soldier);                          // [?] 0x0048E030
extern void         mblSoldier_CleanupA_00497E50(nRoot* soldier);                               // [?] 0x00497E50
extern void         mblSoldier_ResetStateA_0048F4E0(nRoot* soldier);                            // [?] 0x0048F4E0
extern void         mblSoldier_ResetStateB_0048F890(nRoot* soldier);                            // [?] 0x0048F890
extern void         mblSoldier_ResetStateC_00491E00(nRoot* soldier);                            // [?] 0x00491E00
extern void         mblSoldier_ActivateA_00490720(nRoot* soldier);                              // [?] 0x00490720
extern void         mblSoldier_ActivateB_00490800(nRoot* soldier);                              // [?] 0x00490800
extern void         mblSoldier_SetDead_004916F0(nRoot* soldier, int dead);                      // [?] 0x004916F0
extern bool         mblSoldier_IsDeadOrInvuln_0048DE90(nRoot* soldier);                         // [?] 0x0048DE90
extern void         mblProp_ApplyDamage_004B34D0(nRoot* prop, float dmg, const float dir[3]);   // [?] 0x004B34D0
extern void         nLevelRules_CheckWin_007FBE40(nRoot* rules, signed char* outWinner, unsigned int* outReason); // [?] 0x007FBE40
extern int          nLevel_GetTeamFaction_007F1EF0(int teamIdx);                                // [?] 0x007F1EF0
extern void         nAdServer_Trigger_0042B820();                                               // [?] 0x0042B820
extern void         nHud_Update_00480400(nRoot* hud, int flag);                                 // [?] 0x00480400
extern void         nGameServer_PrepareSession_00816AD0(nGameServer* pThis);                    // [?] 0x00816AD0
extern void         nGameServer_AutoAssignSlot_008176A0(nGameServer* pThis, int playerIdx);     // [?] 0x008176A0
extern void         nGameServer_StartSessionClients_0082A790(nGameServer* pThis, NArray<sPlayerInfo>* players); // [?] 0x0082A790
extern const char*  nFaction_GetName_006AF3D0(int factionId);                                   // [?] 0x006AF3D0
extern void         nGameServer_ApplyRotationSettings_0080D660(nGameServer* pThis, const void* blob); // [?] 0x0080D660
extern void         nDedicated_NotifyMapChange_00954030(const void* buf);                       // [?] 0x00954030
extern void         nGameSpy_SendSessionResult_004425D0(const sSessionResult* res);             // [?] 0x004425D0
extern void         nGameServer_UpdatePlayerScore_00809C50(sPlayerInfo* p, int cat, int delta); // [?] 0x00809C50
extern void         nGameServer_RecordPlayerPlayTime_0081FE10(nGameServer* pThis, const char* name); // [?] 0x0081FE10
extern void         nGameServer_SetPlayerLastSeen_008206D0(nGameServer* pThis, const char* name, unsigned int ts); // [?] 0x008206D0
extern unsigned int nGameServer_GetScoreField_00820C20(nGameServer* pThis, const char* name);   // [?] 0x00820C20
extern unsigned int nGameServer_GetScoreField_00820980(nGameServer* pThis, const char* name);   // [?] 0x00820980
extern unsigned int nGameServer_GetScoreField_008201B0(nGameServer* pThis, const char* name);   // [?] 0x008201B0
extern signed char  nGameServer_GetScoreRank_00820AD0(nGameServer* pThis, const char* name);    // [?] 0x00820AD0
extern signed char  nGameServer_GetScoreBadge_00820EC0(nGameServer* pThis, const char* name);   // [?] 0x00820EC0
extern void         nGameServer_LogKillEvent_00823370(nGameServer* pThis, nRoot* attacker, unsigned int weaponMask, nRoot* victim, int flag); // [?] 0x00823370
extern const char*  nGameServer_GetWeaponDisplayName_0080D110(float unusedOrParam, int role, int flag); // [?] 0x0080D110
extern bool         nGameMode_HasTickets_0050F9C0();                                            // [?] 0x0050F9C0
extern void         nTickets_Modify_007FB300(int team, int delta);                              // [?] 0x007FB300
extern void         nTickets_OnDeath_007FB340(int team);                                        // [?] 0x007FB340
extern int          nTeam_MapToTicketIndex_0058D880(int team);                                  // [?] 0x0058D880
extern nRoot*       nLocalPlayer_GetSoldier_00468680();                                         // [?] 0x00468680
extern void         nVec3_Normalize_004717B0(float v[3]);                                       // [?] 0x004717B0
extern float        nVec3_Distance_00478C40(const float a[3], const float b[3]);                // [?] 0x00478C40
extern int          nWeapon_GetExplosionFxType_007FEA20(int weaponMask);                        // [?] 0x007FEA20
extern void         nFx_SpawnExplosion_0052C170(const float pos[3], const float norm[3], int fxType, float scale); // [?] 0x0052C170
extern int          nWeapon_GetSoundId_00476790(int weaponMask, int a, const float pos[3], const float norm[3]); // [?] 0x00476790
extern void         nAudio_Play3D_00803D90(void* surface, int soundId, int a, const float pos[3], const float norm[3]); // [?] 0x00803D90
extern void         nDecal_SpawnExplosion_007FEA80(int weaponMask, const float pos[3], int a, int b); // [?] 0x007FEA80
extern void         nGameServer_AdjustHitscanAim_0080DE50(nGameServer* pThis, int weaponMask, nRoot* damager, float dir[3]); // [?] 0x0080DE50
extern void         nGameServer_TraceHitscan_008365E0(nGameServer* pThis, int weaponMask, const float origin[3],
                                                      const float dir[3], nRoot* damager, void* proj, void* extra); // [?] 0x008365E0
extern void         nMatrix_RotateY_00468C20(float mat[16], float yaw);                         // [?] 0x00468C20
extern void         nSoldier_ApplyLagPose_007F2FF0(nRoot* soldier, int lagTick);                // [?] 0x007F2FF0
extern nRoot*       nSoldier_GetHitboxNode_0048F3C0(nRoot* soldier);                            // [?] 0x0048F3C0
extern void         nPostThreadMessage_00000000(unsigned int threadId, unsigned int msg, const void* wParam, int lParam); // [?] Win32 PostThreadMessageA

// Static helper at 0x00838A50
int nGameServer_RegisterEntityHelper_00838A50(nRoot* pEntity)
{
    if (pEntity && g_nGameServerInstance) {
        nGameServer_RegisterEntityInLists_00813CE0(g_nGameServerInstance, pEntity, 1);
    }
    return -1;
}

// 0x0082E160
nGameServer::nGameServer()
{
    nEventHandler_Ctor_00521320(this);

    m_arrEventQueue.Init(16);
    m_arrEventListeners.Init(16);
    for (int i = 0; i < 3; ++i) {
        m_arrEventAux[i].Init(16);
    }
    for (int i = 0; i < 20; ++i) {
        m_arrPoolC8[i].Init(16);
    }

    m_dField258 = 0.0;
    m_iField260 = 0;
    m_refFsms.Init();
    m_refWeapons.Init();
    m_refActiveCameraOrHud.Init();
    m_refScriptServer.Init("/sys/servers/script");
    m_refTerrain.Init("/usr/level/terrain");
    m_pad2BC = 0;
    m_dField2C0 = 0.0;
    m_pNetPacketQueue = 0;
    m_refLevelRules.Init(0);

    m_bInSession = false;
    m_bField2E1 = true;
    m_pad2E2[0] = m_pad2E2[1] = 0;

    m_arrLevels.Init(16);
    m_arrCrcFiles.Init(16);
    m_pCurrentLevel = 0;
    m_iCurrentLevelIndex = -1;
    m_iCurrentMissionIndex = -1;
    m_bServerFlag318 = true;

    m_stServerPlayers.Init(16);
    m_stClientPlayers.Init(16);
    m_dBriefingEndTime = -1.0;
    m_dBeginSessionTime = 0.0;

    for (int t = 0; t < 2; ++t) {
        for (int s = 0; s < 16; ++s) {
            m_aSoldierSlots[t][s].ucState = 0;
            m_aSoldierSlots[t][s].ucPad01[0] = 0;
            m_aSoldierSlots[t][s].ucPad01[1] = 0;
            m_aSoldierSlots[t][s].ucPad01[2] = 0;
            m_aSoldierSlots[t][s].usEntityId = 0xFFFF;
            m_aSoldierSlots[t][s].usPad06 = 0;
        }
    }

    m_iSessionDurationSec = 0;
    m_iRespawnCount = 0;
    m_iField460 = 0;

    m_arrDeferredDisable.Init(16);
    m_arrDeferredActivate.Init(16);
    m_arrDeferredRelease.Init(16);
    m_arrDeferred4A0.Init(16);
    m_arrDeferredRemove.Init(16);

    m_strPendingScriptCmd.Init();
    m_strField4DC.Init();
    m_uiSessionCounter = 0;
    m_iField4F4 = 3;
    m_bServerFlag4F8 = true;
    m_bLoadFailed = false;
    m_bFlag4FA = false;
    m_iField4FC = 0;

    m_arrEntities500.Init(16);
    m_arrEntities514.Init(16);
    m_arrEntities528.Init(16);
    m_arrSoldiers.Init(16);
    m_arrWorldEntities.Init(16);
    m_arrDynamicEntities.Init(16);
    m_arrEntities578.Init(16);
    m_arrEntities58C.Init(16);
    m_arrEntities.Init(16);
    m_arrField5B4.Init(16);

    for (int t = 0; t < 2; ++t) {
        for (int j = 0; j < 5; ++j) {
            m_aSpawnPoints[t][j] = 0;
        }
    }

    m_arrField5F0.Init(16);
    m_iServerTick = 0;
    m_arrField608.Init(16);
    m_iField61C = 0;
    m_iField620 = 0;
    m_iField624 = 0;

    m_iClientLoadingLevelIndex = -1;
    m_iClientLoadingMissionIndex = -1;
    m_iField3514 = -1;
    m_iField3518 = -1;
    m_dField3520 = 0.0;
    m_bField3528 = false;
    m_iRotationRoundsPlayed = 0;
    m_iRotationIndex = -1;
    m_arrMapRotation.Init(16);

    memcpy(m_matHitTransform, g_matIdentity4x4, sizeof(m_matHitTransform));
    m_fWeaponRange = 0.0f;
    m_fWeaponDamage = 0.0f;
    m_fWeaponSplashRadius = 0.0f;
    for (int i = 0; i < 7; ++i) {
        m_aField35A4[i] = 0;
    }
    m_fWeaponSpreadScale = 1.0f;
    m_pEntitiesRoot = 0;
    m_uiPartSpawnCounter = 0;
    m_bFriendlyFire = true;
    m_bAutoBalance = false;
    m_iField35D0 = 4;

    m_arrField35D8.Init(16);
    m_bField35EC = false;
    m_arrField35F0.Init(16);
    m_arrField3604.Init(16);
    m_iField3618 = -1;
    m_iPendingLoadedSoldiers = 0;
    m_iField3620 = 0;
    m_bField3624 = false;
    m_refPreloaded.Init("/usr/preloaded");
    m_bSessionEnding = false;
    m_dLastSyncTime = 0.0;
    m_dSessionElapsedTime = 0.0;
    m_iLevelStaticEntityMaxId = -1;
    m_dRemoteServerTime = 0.0;
    m_stSessionResult.cWinnerTeam = -1;
    m_stSessionResult.iWinnerFaction = -1;
    m_stSessionResult.iWinReason = 0;
    m_bSendGameSpyStats = false;

    m_arrScores.Init(16);
    nGameServer_ResetScores_0081FC40(this);

    m_uiMaxPlayers = 32;
    m_bWaitSyncScene = false;
    m_bField3691 = false;
    m_iField369C = 0;
    m_iMaxTeamKills = 4;
    m_uiRoundsPerReset = 3;
    m_arrField36A8.Init(16);
    m_iField36BC = 0x33;
    for (int i = 0; i < 5; ++i) {
        m_aField36C0[i] = 0;
    }
    m_bField36D4 = true;
    m_dLevelLoadTime = -1.0;
    m_dField36E0 = 0.0;
    m_dPendingTimeSync = -1.0;
    m_iField36F4 = 0;
    m_uiTimeFixTicks = 0;
    m_arrBanList.Init(16);
    m_strField3710.Init();

    g_nGameServerInstance = this;
    g_nGameServer = this;

    if (!g_nVariableServer) {
        n_assert_fail("Singleton", "../../code/nebula2/inc\\variable/nvariableserver.h", 0x6F);
    }
    m_hTimeVar = nVariableServer_GetHandle_00519E20("time");       // [?] DAT_00973d30
    m_hTickTimeVar = nVariableServer_GetHandle_00519E20("ticktime");

    m_pSoldierClass = nKernelServer_FindClass_00404700("mblsoldier");
    m_pTurretClass = nKernelServer_FindClass_00404700("mblturret");
    m_pSpiderChargeClass = nKernelServer_FindClass_00404700("mblspidercharge");
    m_pVictoryPointClass = nKernelServer_FindClass_00404700("mblvictorypoint");

    srand((unsigned int)nTimeServer_GetTime());
}

// 0x00838C90
void nGameServer::FlushQueuedEvents()
{
    if (m_arrEventQueue.numElements < 1) {
        m_arrEventQueue.numElements = 0;
        return;
    }
    for (int i = 0; i < m_arrEventQueue.numElements; ++i) {
        sGameEvent ev = m_arrEventQueue[i];
        for (int j = 0; j < m_arrEventListeners.numElements; ++j) {
            if (m_arrEventListeners[j]) {
                nEventHandler_PostEvent_00521420(m_arrEventListeners[j], ev);
            }
        }
    }
    m_arrEventQueue.numElements = 0;
}

// 0x0080CAE0 - Player rank progression table (ranks 0..8)
signed char nGameServer::CalculatePlayerRank(signed char cCurrentRank,
                                             unsigned char ucBadges,
                                             int iTotalPoints,
                                             int iSquadLeaderPts,
                                             int iCommanderPts)
{
    if (cCurrentRank < 0 || cCurrentRank > 8) {
        return cCurrentRank;
    }

    // Badge overrides for early ranks
    if ((ucBadges & 0x20) && iTotalPoints < 1000) return 3;
    if ((ucBadges & 0x10) && iTotalPoints < 600)  return 2;

    if (cCurrentRank == 0) {
        if (iTotalPoints < 300)  return 0;
        if (iTotalPoints < 600)  return 1;
        if (iTotalPoints < 1000) return 2;
        if (iTotalPoints < 2000) return 3;
        if (iTotalPoints < 3000) return 4;
        if (iTotalPoints < 4000 || (iSquadLeaderPts < 500 && iCommanderPts < 500)) return 5;
        if (iTotalPoints < 6000 || (iSquadLeaderPts < 1000 && iCommanderPts < 1000)) return 6;
        if (iTotalPoints < 10000) return 7;
        return (iCommanderPts > 1999) ? 8 : 7;
    }
    if (cCurrentRank == 1) {
        if (iTotalPoints < 100)  return 0;
        if (iTotalPoints < 600)  return 1;
        if (iTotalPoints < 1000) return 2;
        if (iTotalPoints < 2000) return 3;
        if (iTotalPoints < 3000) return 4;
        if (iTotalPoints < 4000 || (iSquadLeaderPts < 500 && iCommanderPts < 500)) return 5;
        if (iTotalPoints < 6000 || (iSquadLeaderPts < 1000 && iCommanderPts < 1000)) return 6;
        if (iTotalPoints < 10000) return 7;
        return (iCommanderPts > 1999) ? 8 : 7;
    }
    if (cCurrentRank == 2) {
        if (iTotalPoints < 100)  return 0;
        if (iTotalPoints < 350)  return 1;
        if (iTotalPoints < 1000) return 2;
        if (iTotalPoints < 2000) return 3;
        if (iTotalPoints < 3000) return 4;
        if (iTotalPoints < 4000 || (iSquadLeaderPts < 500 && iCommanderPts < 500)) return 5;
        if (iTotalPoints < 6000 || (iSquadLeaderPts < 1000 && iCommanderPts < 1000)) return 6;
        if (iTotalPoints < 10000) return 7;
        return (iCommanderPts > 1999) ? 8 : 7;
    }
    if (cCurrentRank == 3) {
        if (iTotalPoints < 100)  return 0;
        if (iTotalPoints < 350)  return 1;
        if (iTotalPoints < 650)  return 2;
        if (iTotalPoints < 2000) return 3;
        if (iTotalPoints < 3000) return 4;
        if (iTotalPoints < 4000 || (iSquadLeaderPts < 500 && iCommanderPts < 500)) return 5;
        if (iTotalPoints < 6000 || (iSquadLeaderPts < 1000 && iCommanderPts < 1000)) return 6;
        if (iTotalPoints < 10000) return 7;
        return (iCommanderPts > 1999) ? 8 : 7;
    }
    if (cCurrentRank == 4) {
        if (iTotalPoints < 100)  return 0;
        if (iTotalPoints < 350)  return 1;
        if (iTotalPoints < 650)  return 2;
        if (iTotalPoints < 1100) return 3;
        if (iTotalPoints < 3000) return 4;
        if (iTotalPoints < 4000 || (iSquadLeaderPts < 500 && iCommanderPts < 500)) return 5;
        if (iTotalPoints < 6000 || (iSquadLeaderPts < 1000 && iCommanderPts < 1000)) return 6;
        if (iTotalPoints < 10000) return 7;
        return (iCommanderPts > 1999) ? 8 : 7;
    }
    if (cCurrentRank == 5) {
        if (iTotalPoints < 100)  return 0;
        if (iTotalPoints < 350)  return 1;
        if (iTotalPoints < 650)  return 2;
        if (iTotalPoints < 1100) return 3;
        if (iTotalPoints < 2100) return 4;
        if (iTotalPoints < 4000 || (iSquadLeaderPts < 500 && iCommanderPts < 500)) return 5;
        if (iTotalPoints < 6000 || (iSquadLeaderPts < 1000 && iCommanderPts < 1000)) return 6;
        if (iTotalPoints < 10000) return 7;
        return (iCommanderPts > 1999) ? 8 : 7;
    }
    if (cCurrentRank == 6) {
        if (iTotalPoints < 100)  return 0;
        if (iTotalPoints < 350)  return 1;
        if (iTotalPoints < 650)  return 2;
        if (iTotalPoints < 1100) return 3;
        if (iTotalPoints < 2100) return 4;
        if (iTotalPoints < 3200) return 5;
        if (iTotalPoints < 6000 || (iSquadLeaderPts < 1000 && iCommanderPts < 1000)) return 6;
        if (iTotalPoints < 10000) return 7;
        return (iCommanderPts > 1999) ? 8 : 7;
    }
    if (cCurrentRank == 7) {
        if (iTotalPoints < 100)  return 0;
        if (iTotalPoints < 350)  return 1;
        if (iTotalPoints < 650)  return 2;
        if (iTotalPoints < 1100) return 3;
        if (iTotalPoints < 2100) return 4;
        if (iTotalPoints < 3200) return 5;
        if (iTotalPoints < 4200) return 6;
        if (iTotalPoints < 10000) return 7;
        return (iCommanderPts > 1999) ? 8 : 7;
    }
    // cCurrentRank == 8
    if (iTotalPoints < 100)  return 0;
    if (iTotalPoints < 350)  return 1;
    if (iTotalPoints < 650)  return 2;
    if (iTotalPoints < 1100) return 3;
    if (iTotalPoints < 2100) return 4;
    if (iTotalPoints < 3200) return 5;
    if (iTotalPoints < 4200) return 6;
    return (iTotalPoints > 6199) ? 8 : 7;
}

// 0x0080A860 - Weapon damage/range/splash parameter table
// Returns: 0 = invalid, 1 = hitscan/direct, 2 = explosive/splash
int nGameServer::LookupWeaponDamageParams(int iWeaponMask,
                                          float* pfOutRange,
                                          float* pfOutDamage,
                                          float* /*pfOutUnused*/,
                                          int iMultiplier)
{
    m_fWeaponSpreadScale = 1.0f;
    m_fWeaponSplashRadius = 0.0f;

    switch (iWeaponMask) {
    case 0x00000001: *pfOutRange = 200.0f; *pfOutDamage = (float)iMultiplier * 11.5f; return 1;
    case 0x00000002: *pfOutRange = 50.0f;  *pfOutDamage = (float)iMultiplier * 16.0f; return 1;
    case 0x00000004:
        *pfOutRange = 200.0f;
        *pfOutDamage = (float)iMultiplier * 26.0f;
        m_fWeaponSpreadScale *= 0.5f;
        return 1;
    case 0x00000008:
        *pfOutRange = 200.0f;
        *pfOutDamage = (float)iMultiplier * 33.5f;
        m_fWeaponSpreadScale *= 0.5f;
        return 1;
    case 0x00000010:
        *pfOutRange = 100.0f;
        *pfOutDamage = (float)iMultiplier * 17.0f;
        m_fWeaponSpreadScale *= 1.2f;
        return 1;
    case 0x00000020:
        *pfOutRange = 100.0f;
        *pfOutDamage = (float)iMultiplier * 15.0f;
        m_fWeaponSpreadScale *= 1.2f;
        return 1;
    case 0x00000040:
        *pfOutRange = 100.0f;
        *pfOutDamage = (float)iMultiplier * 15.0f;
        m_fWeaponSpreadScale *= 1.4f;
        return 1;
    case 0x00000080:
        *pfOutRange = 100.0f;
        *pfOutDamage = (float)iMultiplier * 17.0f;
        m_fWeaponSpreadScale *= 1.4f;
        return 1;
    case 0x00000100:
        *pfOutRange = 200.0f;
        *pfOutDamage = (float)iMultiplier * 17.0f;
        m_fWeaponSpreadScale *= 1.4f;
        return 1;
    case 0x00000200:
        *pfOutRange = 200.0f;
        *pfOutDamage = (float)iMultiplier * 100.0f;
        m_fWeaponSplashRadius = 2.5f;
        return 2;
    case 0x00000400:
        *pfOutRange = 200.0f;
        *pfOutDamage = (float)iMultiplier * 100.0f;
        m_fWeaponSplashRadius = 1.9f;
        m_fWeaponSpreadScale *= 5.0f;
        return 2;
    case 0x00000800:
        *pfOutRange = 200.0f;
        *pfOutDamage = 100.0f;
        m_fWeaponSplashRadius = 5.0f;
        return 2;
    case 0x00001000:
        *pfOutRange = 0.0f; *pfOutDamage = 0.0f; m_fWeaponSplashRadius = 3.0f; return 2;
    case 0x00002000:
    case 0x00004000:
    case 0x00008000:
        *pfOutRange = 0.0f; *pfOutDamage = 0.0f; m_fWeaponSplashRadius = 5.0f; return 2;
    case 0x00020000:
        *pfOutRange = 1.5f; *pfOutDamage = (float)iMultiplier * 300.0f; return 1;
    case 0x00040000:
        *pfOutRange = 1.5f; *pfOutDamage = (float)iMultiplier * 35.0f; return 1;
    case 0x00080000:
        *pfOutRange = 0.0f; *pfOutDamage = 0.0f; m_fWeaponSplashRadius = 4.0f; return 2;
    case 0x00100000:
    case 0x00200000:
    case 0x00800000:
        *pfOutRange = 0.0f; *pfOutDamage = 0.0f; m_fWeaponSplashRadius = 10.0f; return 2;
    case 0x04000000:
        *pfOutRange = 50.0f; *pfOutDamage = 20.0f; return 1;
    case 0x08000000:
        *pfOutRange = 1.5f; *pfOutDamage = 300.0f; return 1;
    case 0x10000000:
        *pfOutRange = 1.5f; *pfOutDamage = 200.0f; return 1;
    case 0x20000000:
        *pfOutRange = 1.3f; *pfOutDamage = 60.0f; return 1;
    case 0x40000000:
        *pfOutRange = 0.0f; *pfOutDamage = 0.0f; m_fWeaponSplashRadius = 20.0f; return 2;
    default:
        return 0;
    }
}

// 0x008378C0 - Server lag-compensation rewind + hitscan/explosive routing
void nGameServer::ApplyDamageOrHit(nRoot* ptDamagerEntity,
                                   void* pProjectile,
                                   unsigned int uiWeaponMask,
                                   void* pExtraArg5,
                                   const float* pfHitPos,
                                   const float* pfHitNormal,
                                   int iLagTick,
                                   void* pSurfaceArg)
{
    if (!ptDamagerEntity) {
        n_assert_fail("ptDamagerEntity", NGAMESERVER_FILE, 0x12BC);
    }

    int isServer = g_nNetServer ? *(int*)((char*)g_nNetServer + 0x84) : 0;
    if (isServer) {
        int iAdjustedTick = iLagTick - 6;
        double dLagTime = (double)(unsigned int)iAdjustedTick * TICK_SECONDS;
        if (dLagTime < 0.0) {
            dLagTime = 0.0;
        }

        for (int i = 0; i < m_arrSoldiers.numElements; ++i) {
            if (!m_arrSoldiers[i].IsValid()) continue;
            nRoot* pSoldier = m_arrSoldiers[i].Get();
            if (pSoldier == ptDamagerEntity) continue;

            float pos[3] = {0.0f, 0.0f, 0.0f};
            float rot[4] = {0.0f, 0.0f, 0.0f, 1.0f};
            // [?] vtable +0x1FC: GetHistoricalTransform(double time, float outPos[3], float outRot[4])
            typedef bool (*GetHistFn)(nRoot*, double, float*, float*);
            void** vtbl = *(void***)pSoldier;
            if (((GetHistFn)vtbl[0x1FC / 4])(pSoldier, dLagTime, pos, rot)) {
                float mat[16];
                memcpy(mat, g_matIdentity4x4, sizeof(mat));
                nMatrix_RotateY_00468C20(mat, rot[1]);
                mat[12] += pos[0];
                mat[13] += pos[1];
                mat[14] += pos[2];

                nRoot* pHitbox = nSoldier_GetHitboxNode_0048F3C0(pSoldier);
                if (pHitbox) {
                    typedef void (*SetTransformFn)(nRoot*, const float*);
                    void** hbVtbl = *(void***)pHitbox;
                    ((SetTransformFn)hbVtbl[0x38 / 4])(pHitbox, mat); // [?] SetTransform
                    nSoldier_ApplyLagPose_007F2FF0(pSoldier, iAdjustedTick);
                }
            }
        }
    }

    if ((uiWeaponMask & 0x40B8FA00u) == 0) {
        FireHitscanWeapon((int)uiWeaponMask, ptDamagerEntity, pProjectile, pExtraArg5);
        return;
    }
    TriggerExplosion(ptDamagerEntity, (nRoot*)pProjectile, (int)uiWeaponMask, pfHitPos, pfHitNormal, pSurfaceArg);
}

// 0x00836B40 - Hitscan shot spread + trace dispatch
int nGameServer::FireHitscanWeapon(int iWeaponMask,
                                   nRoot* ptDamagerEntity,
                                   void* pProjectile,
                                   void* pExtraArg5)
{
    if (!ptDamagerEntity) {
        return 0;
    }
    if (LookupWeaponDamageParams(iWeaponMask, &m_fWeaponRange, &m_fWeaponDamage, &m_fWeaponSplashRadius, 1) == 0) {
        return 0;
    }

    // Spread jitter vector in [-0.5, 0.5] scaled by 0.01f (or turret spread [?] DAT_0098992c)
    float dir[3];
    dir[0] = (float)rand() * (1.0f / 32767.0f) - 0.5f;
    dir[1] = (float)rand() * (1.0f / 32767.0f) - 0.5f;
    dir[2] = (float)rand() * (1.0f / 32767.0f) - 0.5f;
    nVec3_Normalize_004717B0(dir);

    void* pEntityClass = *(void**)((char*)ptDamagerEntity + 0x30); // [?] nRoot::instanceClass
    float fSpread = (pEntityClass == m_pTurretClass) ? 0.03f : 0.01f; // [?] turret spread DAT_0098992c
    dir[0] *= fSpread;
    dir[1] *= fSpread;
    dir[2] *= fSpread;

    typedef const float* (*GetMuzzleMatFn)(nRoot*);
    void** vtbl = *(void***)ptDamagerEntity;
    const float* pMat = ((GetMuzzleMatFn)vtbl[0x11C / 4])(ptDamagerEntity); // [?]
    memcpy(m_matHitTransform, pMat, sizeof(m_matHitTransform));

    if (iWeaponMask != 0x10000000 && iWeaponMask != 0x08000000 && iWeaponMask != 0x20000000) {
        nGameServer_AdjustHitscanAim_0080DE50(this, iWeaponMask, ptDamagerEntity, dir);
    }

    // Subtract forward axis (row 2 at +0x3578..+0x3580)
    dir[0] -= m_matHitTransform[8];
    dir[1] -= m_matHitTransform[9];
    dir[2] -= m_matHitTransform[10];
    nVec3_Normalize_004717B0(dir);

    // Ray origin is row 3 (+0x3588..+0x3590)
    nGameServer_TraceHitscan_008365E0(this, iWeaponMask, &m_matHitTransform[12], dir,
                                      ptDamagerEntity, pProjectile, pExtraArg5);
    return 1;
}

// 0x00833790 - Explosive detonation FX, splash damage, sound, and camera shake
int nGameServer::TriggerExplosion(nRoot* ptDamagerEntity,
                                  nRoot* ptProjectile,
                                  int iWeaponMask,
                                  const float* pfPos,
                                  const float* pfNormal,
                                  void* pSurfaceArg)
{
    int iShakeKind = (iWeaponMask == 0x00100000 || iWeaponMask == 0x00200000 || iWeaponMask == 0x40000000) ? 1 : 0;
    int iAppMode = g_nApp ? *(int*)((char*)g_nApp + 0x54) : 0;

    if (iWeaponMask != 0x00100000 && iWeaponMask != 0x00200000 && iAppMode != 4) {
        int fxType = nWeapon_GetExplosionFxType_007FEA20(iWeaponMask);
        nFx_SpawnExplosion_0052C170(pfPos, pfNormal, fxType, 1.0f);
    }

    LookupWeaponDamageParams(iWeaponMask, &m_fWeaponRange, &m_fWeaponDamage, &m_fWeaponSplashRadius, 1);
    ApplySplashDamage(pfPos, m_fWeaponSplashRadius, (unsigned int)iWeaponMask, ptDamagerEntity, ptProjectile);

    if (iAppMode != 4) {
        int soundId = nWeapon_GetSoundId_00476790(iWeaponMask, 0, pfPos, pfNormal);
        nAudio_Play3D_00803D90(pSurfaceArg, soundId, 0, pfPos, pfNormal);
        nDecal_SpawnExplosion_007FEA80(iWeaponMask, pfPos, 1, 0);
    }

    if (g_nInputOrPlayerCtrl) {
        nRoot* pLocalSoldier = *(nRoot**)((char*)g_nInputOrPlayerCtrl + 0x6E4);
        if (pLocalSoldier) {
            const float* pSoldierPos = (const float*)((char*)pLocalSoldier + 0x268);
            if (nVec3_Distance_00478C40(pfPos, pSoldierPos) < m_fWeaponSplashRadius) {
                if (!g_nSceneServer) {
                    n_assert_fail("Singleton", "../../code/nebula2/inc\\scene/nsceneserver.h", 0x1D1);
                }
                nSceneServer_TriggerExplosionFx_004D4B80(iShakeKind, 1.0f);
            }
        }
    }
    return 1;
}

// 0x0082F670 - Area-of-effect splash damage, kill feed, TK tracking & auto-kick
void nGameServer::ApplySplashDamage(const float* pfOrigin,
                                    float fRadius,
                                    unsigned int uiWeaponMask,
                                    nRoot* ptDamagerEntity,
                                    nRoot* ptProjectile)
{
    int isServer = g_nNetServer ? *(int*)((char*)g_nNetServer + 0x84) : 0;
    int isClient = g_nNetServer ? *(int*)((char*)g_nNetServer + 0x94) : 0;
    if ((!isServer && isClient) || !pfOrigin || fRadius <= 0.0f || !ptDamagerEntity) {
        return;
    }

    NArray<nRoot*> arrTargets;
    arrTargets.Init(16);

    typedef int         (*GetTeamFn)(nRoot*);
    typedef const char* (*GetNameFn)(nRoot*);
    typedef int         (*GetRoleFn)(nRoot*, int);
    typedef nRoot*      (*GetOwnerFn)(nRoot*);

    void** dmgVtbl = *(void***)ptDamagerEntity;
    int teamFilter = m_bFriendlyFire ? -1 : ((GetTeamFn)dmgVtbl[0x170 / 4])(ptDamagerEntity);

    nGameServer_QueryEntitiesInRadius_00814E40(this, pfOrigin, fRadius, teamFilter, &arrTargets, 5);
    nRoot* pProjOwner = 0;
    if (ptProjectile) {
        void** projVtbl = *(void***)ptProjectile;
        pProjOwner = ((GetOwnerFn)projVtbl[0xC0 / 4])(ptProjectile); // [?]
        for (int i = 0; i < arrTargets.numElements; ++i) {
            if (arrTargets[i] == pProjOwner) {
                arrTargets.Erase(i);
                break;
            }
        }
    }
    nGameServer_QueryEntitiesInRadius_00814E40(this, pfOrigin, fRadius, teamFilter, &arrTargets, 3);

    // Build packet 0x57 (splash damage broadcast)
    unsigned char pkt[0x400];
    pkt[0] = 0x57;
    *(int*)(pkt + 1) = m_iServerTick;
    *(unsigned int*)(pkt + 7) = uiWeaponMask;

    unsigned short usDamagerId = nRoot_IsA_0040F3F0(ptDamagerEntity, m_pSoldierClass)
        ? *(unsigned short*)((char*)ptDamagerEntity + 0x2BE)
        : ((unsigned short (*)(nRoot*))dmgVtbl[0x224 / 4])(ptDamagerEntity);
    *(unsigned short*)(pkt + 11) = usDamagerId;
    *(unsigned short*)(pkt + 13) = pProjOwner ? *(unsigned short*)((char*)pProjOwner + 0x2BE) : 0xFFFF;

    unsigned int uiWritePos = 15;
    int iHitCount = 0;
    bool bTeamKill = false;
    int iAppMode = g_nApp ? *(int*)((char*)g_nApp + 0x54) : 0;

    for (int i = 0; i < arrTargets.numElements; ++i) {
        nRoot* pTarget = arrTargets[i];
        if (!pTarget) continue;
        void** tgtVtbl = *(void***)pTarget;

        float fDamage = 0.0f;
        float hitPos[3] = {0.0f, 0.0f, 0.0f};
        bool bIsSpecialEffect = (uiWeaponMask == 0x00100000 || uiWeaponMask == 0x00200000 || uiWeaponMask == 0x40000000);

        if (!bIsSpecialEffect) {
            // [?] vtable +0x1CC: Line-of-sight / occlusion check
            typedef bool (*CheckLosFn)(nRoot*, nRoot*, const float*, float*, int);
            nRoot* pIgnore = (uiWeaponMask == 0x400) ? 0 : ptProjectile;
            if (!((CheckLosFn)tgtVtbl[0x1CC / 4])(pTarget, pIgnore, pfOrigin, hitPos, 0)) {
                continue;
            }
        }

        if (bIsSpecialEffect) {
            if (nRoot_IsA_0040F3F0(pTarget, m_pSoldierClass)) {
                if (mblSoldier_IsDeadOrInvuln_0048DE90(pTarget)) continue;
                if (((GetRoleFn)tgtVtbl[0x1B4 / 4])(pTarget, 1) == 8) {
                    const char* a = ((GetNameFn)dmgVtbl[0x21C / 4])(ptDamagerEntity);
                    const char* b = ((GetNameFn)tgtVtbl[0x21C / 4])(pTarget);
                    if (a && b && strcmp(a, b) == 0) continue;
                }
            }
            // [?] vtable +0x1D4: ApplyStatusEffect (flash/EMP/smoke)
            ((void (*)(nRoot*, unsigned int))tgtVtbl[0x1D4 / 4])(pTarget, uiWeaponMask);
        } else {
            bool bTargetIsSoldier = nRoot_IsA_0040F3F0(pTarget, m_pSoldierClass);
            if (bTargetIsSoldier) {
                if (mblSoldier_IsDeadOrInvuln_0048DE90(pTarget)) continue;
                if (uiWeaponMask == 0x00080000) {
                    int role = ((GetRoleFn)tgtVtbl[0x1B4 / 4])(pTarget, 0);
                    fDamage = (role == 7) ? -200.0f : -100.0f;
                } else if ((uiWeaponMask & 0x00000E00) != 0) {
                    fDamage = -55.0f;
                } else if (uiWeaponMask == 0x00800000) {
                    fDamage = -5000.0f;
                } else {
                    fDamage = -(float)(*(int*)((char*)pTarget + 0x37C));
                }
            } else {
                fDamage = (uiWeaponMask == 0x00800000) ? -5000.0f : -200.0f;
            }

            float impulse[3] = {
                hitPos[0] - pfOrigin[0],
                hitPos[1] - pfOrigin[1],
                hitPos[2] - pfOrigin[2]
            };
            nVec3_Normalize_004717B0(impulse);
            impulse[0] *= 5.0f;
            impulse[1] *= 5.0f;
            impulse[2] *= 5.0f;

            if (bTargetIsSoldier) {
                ((void (*)(nRoot*, float, int, int))tgtVtbl[0x148 / 4])(pTarget, fDamage, 0, 0); // [?] AddHealth
            } else {
                mblProp_ApplyDamage_004B34D0(pTarget, fDamage, impulse);
            }

            float fHealthAfter = *(float*)((char*)pTarget + 0x380);
            if (fHealthAfter == 0.0f && bTargetIsSoldier) {
                if (isServer) {
                    const char* szVictimName = ((GetNameFn)tgtVtbl[0x21C / 4])(pTarget);
                    nGameServer_AddPlayerStat_0081FCF0(this, szVictimName, 8, 1); // deaths
                    if (nRoot_IsA_0040F3F0(ptDamagerEntity, m_pSoldierClass)) {
                        nGameServer_LogKillEvent_00823370(this, ptDamagerEntity, uiWeaponMask, pTarget, 0);
                        if (pTarget != ptDamagerEntity) {
                            const char* szAttackerName = ((GetNameFn)dmgVtbl[0x21C / 4])(ptDamagerEntity);
                            nGameServer_AddPlayerStat_0081FCF0(this, szAttackerName, 7, 1); // kills
                            if (((GetTeamFn)dmgVtbl[0x170 / 4])(ptDamagerEntity) == ((GetTeamFn)tgtVtbl[0x170 / 4])(pTarget)) {
                                nGameServer_AddPlayerStat_0081FCF0(this, szAttackerName, 11, 1); // teamkills
                                bTeamKill = true;
                            }
                            int iScoreDelta = bTeamKill ? -10 : 2;
                            int iRole = ((GetRoleFn)dmgVtbl[0x1B4 / 4])(ptDamagerEntity, 1);
                            int iCat = nGameServer_RoleToScoreCat_0080CA80(iRole);
                            nGameServer_AddPlayerStat_0081FCF0(this, szAttackerName, iCat, iScoreDelta);
                            for (int p = 0; p < m_stServerPlayers.numElements; ++p) {
                                if (m_stServerPlayers[p].pSoldier == ptDamagerEntity) {
                                    nGameServer_UpdatePlayerScore_00809C50(&m_stServerPlayers[p], iCat, iScoreDelta);
                                    break;
                                }
                            }
                        }
                    }
                }

                if (*((unsigned char*)pTarget + 700) == 1) {
                    ((void (*)(nRoot*, float, float, float))tgtVtbl[0x14C / 4])(pTarget, impulse[0], impulse[1], impulse[2]);
                }
                mblSoldier_SetDead_004916F0(pTarget, 1);

                if (nGameMode_HasTickets_0050F9C0()) {
                    int tgtTeam = ((GetTeamFn)tgtVtbl[0x170 / 4])(pTarget);
                    nTickets_Modify_007FB300(nTeam_MapToTicketIndex_0058D880(tgtTeam), -1);
                    nTickets_OnDeath_007FB340(tgtTeam);
                }

                // Kill-feed string formatting
                char szKillMsg[128];
                const char* szAttackerName = ((GetNameFn)dmgVtbl[0x21C / 4])(ptDamagerEntity);
                const char* szAttackerClan = ((GetNameFn)dmgVtbl[0x220 / 4])(ptDamagerEntity);
                const char* szVictimName   = ((GetNameFn)tgtVtbl[0x21C / 4])(pTarget);
                const char* szVictimClan   = ((GetNameFn)tgtVtbl[0x220 / 4])(pTarget);
                if (szAttackerName && szVictimName && strcmp(szAttackerName, szVictimName) == 0) {
                    sprintf(szKillMsg, "%s%s committed suicide.", szVictimClan ? szVictimClan : "", szVictimName);
                    ((void (*)(nRoot*))tgtVtbl[0x1C4 / 4])(pTarget);
                } else {
                    if (nRoot_IsA_0040F3F0(ptDamagerEntity, m_pTurretClass) &&
                        szAttackerName && strcmp(szAttackerName, "turret") == 0) {
                        sprintf(szKillMsg, "%s%s was killed by turret explosion.",
                                szVictimClan ? szVictimClan : "", szVictimName ? szVictimName : "");
                    } else {
                        int role = ((GetRoleFn)dmgVtbl[0x1B4 / 4])(ptDamagerEntity, 1);
                        const char* szWep = nGameServer_GetWeaponDisplayName_0080D110(fRadius, role, 1);
                        sprintf(szKillMsg, "%s%s was killed by %s%s (%s).",
                                szVictimClan ? szVictimClan : "", szVictimName ? szVictimName : "",
                                szAttackerClan ? szAttackerClan : "", szAttackerName ? szAttackerName : "",
                                szWep ? szWep : "");
                    }
                    ((void (*)(nRoot*))tgtVtbl[0x1C4 / 4])(pTarget);
                    ((void (*)(nRoot*))dmgVtbl[0x1C0 / 4])(ptDamagerEntity);
                }

                if (iAppMode != 4) {
                    // [?] Post GUI event 0x2A (kill feed message)
                    unsigned int guiEv[16] = {0};
                    guiEv[0] = 0x2A;
                    nGuiServer_PostEvent_007CDEC0(guiEv);
                }
            }
        }

        if (uiWritePos + 22 <= sizeof(pkt)) {
            *(unsigned short*)(pkt + uiWritePos)     = *(unsigned short*)((char*)pTarget + 0x2BE);
            *(float*)(pkt + uiWritePos + 2)          = *(float*)((char*)pTarget + 0x380);
            *(float*)(pkt + uiWritePos + 6)          = fDamage;
            *(float*)(pkt + uiWritePos + 10)         = hitPos[0];
            *(float*)(pkt + uiWritePos + 14)         = hitPos[1];
            *(float*)(pkt + uiWritePos + 18)         = hitPos[2];
            uiWritePos += 22;
            ++iHitCount;
        }
    }

    if (isServer) {
        *(unsigned short*)(pkt + 5) = (unsigned short)iHitCount;
        nNetServer_SendPacket_005A4550(pkt, uiWritePos & 0xFFFF, 1, 0, 1);
    }

    // Excessive team-kill kick enforcement (m_iMaxTeamKills at +0x36A0)
    if (bTeamKill && m_iMaxTeamKills > 0) {
        nRoot* pLocal = (g_nInputOrPlayerCtrl && *(nRoot**)((char*)g_nInputOrPlayerCtrl + 0x6E4))
            ? nLocalPlayer_GetSoldier_00468680() : 0;
        if (pLocal != ptDamagerEntity) {
            const char* szName = ((GetNameFn)dmgVtbl[0x21C / 4])(ptDamagerEntity);
            int iTks = nGameServer_GetPlayerStat_00820300(this, szName, 11);
            if (iTks > m_iMaxTeamKills) {
                for (int i = 0; i < m_stServerPlayers.numElements; ++i) {
                    if (m_stServerPlayers[i].pSoldier == ptDamagerEntity) {
                        const char* szKickMsg = "You are disconnected from the server for excessive team kill.";
                        nGameServer_BroadcastChatOrSysMsg_0080AE10(0, szKickMsg, (int)strlen(szKickMsg),
                                                                   m_stServerPlayers[i].uiClientId);
                        nGameServer_DisconnectPlayer_0082EE70(this, m_stServerPlayers[i].uiClientId,
                                                              "was kicked from the server for excessive team kill");
                        break;
                    }
                }
            }
        }
    }

    arrTargets.Free();
}

// 0x0082C680 - Transition from briefing into active gameplay session
void nGameServer::ServerBeginSession()
{
    if (m_bInSession) {
        n_printf_00403970("Server is slready is session %d", m_uiSessionCounter);
    }
    nGameServer_PrepareSession_00816AD0(this);

    for (int i = 0; i < m_stServerPlayers.numElements; ++i) {
        if (m_stServerPlayers[i].bLevelLoaded) {
            if (m_stServerPlayers[i].cSlotIndex == -1) {
                nGameServer_AutoAssignSlot_008176A0(this, i);
            }
            m_stServerPlayers[i].bReady = 1;
        }
    }

    unsigned char pktStart = 0x09; // HEADER_STARTSESSION
    for (int i = 0; i < m_stServerPlayers.numElements; ++i) {
        if (m_stServerPlayers[i].cSlotIndex != -1) {
            if (!m_stServerPlayers[i].bLevelLoaded) {
                n_printf_00403970("\nHEADER_STARTSESSION sent to %s level not loaded !",
                                  m_stServerPlayers[i].strPlayerName.Get());
            }
            nNetServer_SendPacket_005A4550(&pktStart, 1, 1, m_stServerPlayers[i].uiClientId, 1);
        }
    }

    m_dBriefingEndTime = -1.0;

    int isServer = g_nNetServer ? *(int*)((char*)g_nNetServer + 0x84) : 0;
    int isClient = g_nNetServer ? *(int*)((char*)g_nNetServer + 0x94) : 0;
    int iAppMode = g_nApp ? *(int*)((char*)g_nApp + 0x54) : 0;
    if ((!isServer && !isClient) || iAppMode == 4) {
        nGameServer_StartSessionClients_0082A790(this, &m_stServerPlayers);
    }
}

// 0x00827670 - Finalize end-of-round player stats, badges, awards, and broadcast opcode 0x26
void nGameServer::FinalizeSessionScores()
{
    int isServer = g_nNetServer ? *(int*)((char*)g_nNetServer + 0x84) : 0;
    if (isServer) {
        if (!g_nTimeServer) {
            n_assert_fail("0 != Singleton", "../../code/nebula2/inc\\kernel/ntimeserver.h", 0x5D);
        }
        unsigned int uiNow = (unsigned int)nTimeServer_GetTime();
        int teamCounts[2] = {0, 0};

        // Pass 1: badges, win/loss score adjustments, and team counts
        for (int i = 0; i < m_arrScores.numElements; ++i) {
            const char* szName = m_arrScores[i].strPlayerName.Get();
            int iRole = nGameServer_GetPlayerRole_00820430(this, szName);
            int iCat  = nGameServer_RoleToScoreCat_0080CA80(iRole);

            int iServerIdx = -1;
            for (int p = 0; p < m_stServerPlayers.numElements; ++p) {
                if (m_stServerPlayers[p].pSoldier && _stricmp(m_stServerPlayers[p].strPlayerName.Get(), szName) == 0) {
                    iServerIdx = p;
                    unsigned char ucBadges = nGameServer_GetPlayerBadges_00820D70(this, szName);
                    if (((signed char)ucBadges >= 0 &&
                         (nGameServer_GetPlayerStat_00820300(this, szName, 7) > 0 ||
                          nGameServer_GetPlayerStat_00820300(this, szName, 6) > 0)) &&
                        nGameServer_GetPlayerStat_00820300(this, szName, 11) == 0) {
                        switch (iRole) {
                        case 1: case 2: case 3: case 4: case 5: case 12: ucBadges |= 0x01; break;
                        case 6:  ucBadges |= 0x02; break;
                        case 7:  ucBadges |= 0x04; break;
                        case 8:  ucBadges |= 0x08; break;
                        case 10: ucBadges |= 0x10; break;
                        case 11: ucBadges |= 0x20; break;
                        default: break;
                        }
                        nGameServer_SetPlayerBadges_00820850(this, szName, ucBadges);
                        m_stServerPlayers[p].ucBadgesMask = ucBadges;
                    }
                    nGameServer_RecordPlayerPlayTime_0081FE10(this, szName);
                    nGameServer_SetPlayerLastSeen_008206D0(this, szName, uiNow);
                    break;
                }
            }

            int iTeam = nGameServer_GetPlayerTeam_00820580(this, szName);
            if (iTeam == (int)m_stSessionResult.cWinnerTeam) {
                nGameServer_AddPlayerStat_0081FCF0(this, szName, iCat, 1);
                if (iServerIdx != -1 && iCat >= 0 && iCat < 6) {
                    m_stServerPlayers[iServerIdx].aScoreByCat[iCat] += 1;
                    m_stServerPlayers[iServerIdx].iTotalScore += 1;
                }
                if (iRole == 10) { // squad leader bonus
                    nGameServer_AddPlayerStat_0081FCF0(this, szName, 13, 1);
                    nGameServer_AddPlayerStat_0081FCF0(this, szName, iCat, 1);
                    if (iServerIdx != -1 && iCat >= 0 && iCat < 6) {
                        m_stServerPlayers[iServerIdx].aScoreByCat[iCat] += 1;
                        m_stServerPlayers[iServerIdx].iTotalScore += 1;
                    }
                } else if (iRole == 11) { // commander bonus
                    nGameServer_AddPlayerStat_0081FCF0(this, szName, 12, 1);
                    nGameServer_AddPlayerStat_0081FCF0(this, szName, iCat, 1);
                    if (iServerIdx != -1) {
                        nGameServer_UpdatePlayerScore_00809C50(&m_stServerPlayers[iServerIdx], iCat, 1);
                    }
                }
            } else if (m_stSessionResult.iWinnerFaction != -1) {
                nGameServer_AddPlayerStat_0081FCF0(this, szName, iCat, -1);
                if (iServerIdx != -1 && iCat >= 0 && iCat < 6) {
                    if (--m_stServerPlayers[iServerIdx].aScoreByCat[iCat] < 0)
                        m_stServerPlayers[iServerIdx].aScoreByCat[iCat] = 0;
                    if (--m_stServerPlayers[iServerIdx].iTotalScore < 0)
                        m_stServerPlayers[iServerIdx].iTotalScore = 0;
                }
            }

            if (iTeam == 0 || iTeam == 1) {
                teamCounts[iTeam]++;
            }
        }

        // Pass 2: MVP detection, kill-ratio awards, commander/SL win counters, broadcast 0x26
        int iTopScore = 0;
        int iTopIdx = -1;
        bool bUniqueMvp = true;

        for (int i = 0; i < m_arrScores.numElements; ++i) {
            const char* szName = m_arrScores[i].strPlayerName.Get();
            unsigned int uiNameLen = (unsigned int)strlen(szName);

            int iTotalPts = 0;
            for (int c = 0; c < 6; ++c) {
                iTotalPts += nGameServer_GetPlayerStat_00820300(this, szName, c);
            }
            if (iTotalPts == iTopScore) {
                bUniqueMvp = false;
            } else if (iTotalPts > iTopScore) {
                iTopScore = iTotalPts;
                iTopIdx = i;
            }

            int iKills = nGameServer_GetPlayerStat_00820300(this, szName, 6) +
                         nGameServer_GetPlayerStat_00820300(this, szName, 7);
            int iTeam  = nGameServer_GetPlayerTeam_00820580(this, szName);

            // Kill-ratio medal (> 34.9% of enemy team per life when enemy >= 8 and 0 TKs)
            if (nGameServer_GetPlayerStat_00820300(this, szName, 11) == 0 &&
                (iTeam == 0 || iTeam == 1) && teamCounts[iTeam ^ 1] > 7) {
                float fKillsPerLife = (float)((unsigned int)iKills / (unsigned int)(m_iRespawnCount + 1));
                if ((fKillsPerLife * 100.0f) / (float)teamCounts[iTeam ^ 1] > 34.9f) {
                    nGameServer_AddPlayerStat_0081FCF0(this, szName, 17, 1);
                    for (int p = 0; p < m_stServerPlayers.numElements; ++p) {
                        if (strcmp(m_stServerPlayers[p].strPlayerName.Get(), szName) == 0) {
                            m_stServerPlayers[p].iKillRatioAwardCount++;
                            if (m_stServerPlayers[p].iKillRatioAwardCount % 15 == 0) {
                                nGameServer_AddPlayerStat_0081FCF0(this, szName, 18, 1);
                                m_stServerPlayers[p].iKillRatioAward15++;
                            }
                            if (m_stServerPlayers[p].iKillRatioAwardCount % 30 == 0) {
                                nGameServer_AddPlayerStat_0081FCF0(this, szName, 19, 1);
                                m_stServerPlayers[p].iKillRatioAward30++;
                            }
                            break;
                        }
                    }
                }
            }

            if (iTeam == (int)m_stSessionResult.cWinnerTeam) {
                int iRole = nGameServer_GetPlayerRole_00820430(this, szName);
                for (int p = 0; p < m_stServerPlayers.numElements; ++p) {
                    if (strcmp(m_stServerPlayers[p].strPlayerName.Get(), szName) == 0) {
                        if (iRole == 11) {
                            m_stServerPlayers[p].iCommanderWins++;
                            nGameServer_AddPlayerStat_0081FCF0(this, szName, 22, 1);
                        } else if (iRole == 10) {
                            m_stServerPlayers[p].iSquadLeaderWins++;
                            nGameServer_AddPlayerStat_0081FCF0(this, szName, 23, 1);
                        }
                    }
                }
            }

            // Broadcast per-player scoreboard packet (opcode 0x26)
            unsigned char pkt[260];
            pkt[0] = 0x26;
            *(unsigned int*)(pkt + 1) = uiNameLen;
            memcpy(pkt + 5, szName, uiNameLen);
            unsigned char* pTail = pkt + 5 + uiNameLen;
            *(unsigned int*)(pTail + 0)  = nGameServer_GetScoreField_00820C20(this, szName);
            *(int*)(pTail + 4)           = iTotalPts;
            *(int*)(pTail + 8)           = iKills;
            *(int*)(pTail + 12)          = nGameServer_GetPlayerStat_00820300(this, szName, 8);
            *(int*)(pTail + 16)          = (int)nGameServer_GetScoreRank_00820AD0(this, szName);
            *(unsigned int*)(pTail + 20) = nGameServer_GetScoreField_00820980(this, szName);
            *(signed char*)(pTail + 24)  = nGameServer_GetScoreBadge_00820EC0(this, szName);
            *(unsigned int*)(pTail + 25) = nGameServer_GetScoreField_008201B0(this, szName);
            nNetServer_SendPacket_005A4550(pkt, uiNameLen + 0x22, 1, 0, 1);
        }

        if (bUniqueMvp && iTopScore > 0 && iTopIdx >= 0 && iTopIdx < m_arrScores.numElements) {
            nGameServer_AddPlayerStat_0081FCF0(this, m_arrScores[iTopIdx].strPlayerName.Get(), 16, 1);
        }
    }

    if (m_bSendGameSpyStats) {
        nGameSpy_SendSessionResult_004425D0(&m_stSessionResult);
    }
    nGameServer_ResetScores_0081FC40(this);
}

// 0x00832720 - End current round, announce winner, reset players, rotate map on dedicated server
void nGameServer::EndSession(double dTime)
{
    int iWinnerFaction = m_stSessionResult.iWinnerFaction;
    int iWinReason     = m_stSessionResult.iWinReason;
    signed char cWinnerTeam = m_stSessionResult.cWinnerTeam;

    int teamCounts[2] = {0, 0};
    for (int i = 0; i < m_arrScores.numElements; ++i) {
        int t = nGameServer_GetPlayerTeam_00820580(this, m_arrScores[i].strPlayerName.Get());
        if (t == 0 || t == 1) teamCounts[t]++;
    }

    FinalizeSessionScores();
    nSceneServer_SetSessionResult_0051B620(&m_stSessionResult);

    // Briefing countdown duration from nSettings +0x12D4
    double dBriefingSec = g_nSettings ? (double)(*(int*)((char*)g_nSettings + 0x12D4)) : 0.0;
    if (m_stServerPlayers.numElements == 0) {
        m_dBriefingEndTime = -1.0;
    } else if (m_pCurrentLevel != 0) {
        m_dBriefingEndTime = dTime + dBriefingSec;
    }

    // Broadcast end-of-session packet (opcode 0x0A + winnerTeam + opcode 0x08 + briefingDuration double)
    unsigned char pktEnd[11];
    pktEnd[0] = 0x0A;
    pktEnd[1] = (unsigned char)cWinnerTeam;
    pktEnd[2] = 0x08;
    memcpy(pktEnd + 3, &dBriefingSec, sizeof(double));
    nNetServer_SendPacket_005A4550(pktEnd, 11, 1, 0, 1);

    nGameServer_ClearRoundEntities_0082C990(this);
    m_bSessionEnding = false;

    for (int i = 0; i < m_stServerPlayers.numElements; ++i) {
        sPlayerInfo& p = m_stServerPlayers[i];
        if (p.pSoldier) {
            void** vtbl = *(void***)p.pSoldier;
            ((void (*)(nRoot*, int))vtbl[0x78 / 4])(p.pSoldier, 0); // SetActive(false) [?]
            nGameServer_UnregisterSoldier_00810A20(this, p.pSoldier);
            p.pSoldier = 0;
            p.bSpawnedInSession = 0;
            p.iSessionStat108 = 0;
            p.iSessionStat10C = 0;
            p.iSessionStat110 = 0;
            p.usSessionStat114 = 0;
            p.ucSessionStat116 = 0;
            p.iClientIpOrPing = (int)nNetServer_GetClientIp_005A4650(1, p.uiClientId);
        }
        p.iField44 = 0;
        p.bReady = 0;
        if ((int)m_uiRoundsPerReset > 0 && (m_uiSessionCounter % m_uiRoundsPerReset) == 0) {
            p.cSquadIndex = -1;
            p.cSlotIndex = -1;
            p.usSelectedSoldierID = 0xFFFF;
            p.iField10 = 0;
            memset(p.ucLoadout, 0, 4);
            nGameServer_SyncPlayerInfo_00809E60(&p, 0, 0);
        }
    }

    // Broadcast human-readable win summary when both teams had players
    if (teamCounts[0] > 0 && teamCounts[1] > 0) {
        NStr msg;
        msg.Init();
        if (iWinnerFaction == -1) {
            msg.Set("Session ended in a draw.");
        } else {
            const char* szFaction = nFaction_GetName_006AF3D0(iWinnerFaction);
            msg.Set(szFaction ? szFaction : "");
            msg.Append(" won the session");
            switch (iWinReason) {
            case 1: msg.Append(" by eliminating all enemies."); break;
            case 2: msg.Append(" by eliminating more enemies."); break;
            case 3: msg.Append(" by controlling more flags."); break;
            case 4: msg.Append(" by controlling all flags."); break;
            default: msg.Append("."); break;
            }
        }
        nGameServer_BroadcastChatOrSysMsg_0080AE10(0, msg.Get(), (int)msg.len, 0);
        msg.Free();
    }

    // Deactivate any soldiers that still have active physics bodies (+0x4AC)
    for (int i = 0; i < m_arrSoldiers.numElements; ++i) {
        if (!m_arrSoldiers[i].IsValid()) continue;
        nRoot* pSold = m_arrSoldiers[i].Get();
        if (*(int*)((char*)pSold + 0x4AC) != 0) {
            NStr* pName = (NStr*)((char*)pSold + 0x10);
            n_printf_00403970("%s has his physics.", pName->Get());
            void** vtbl = *(void***)pSold;
            ((void (*)(nRoot*, int))vtbl[0x78 / 4])(pSold, 0);
        }
    }

    // Dedicated server map rotation (appState == 4)
    int iAppMode = g_nApp ? *(int*)((char*)g_nApp + 0x54) : 0;
    if (iAppMode != 4 || m_arrMapRotation.numElements == 1) {
        return;
    }
    if (m_arrMapRotation.numElements == 0) {
        m_iRotationRoundsPlayed = 0;
        m_iRotationIndex = -1;
        return;
    }

    m_iRotationRoundsPlayed++;
    if (m_iRotationRoundsPlayed < m_arrMapRotation[m_iRotationIndex].iMaxRounds) {
        return;
    }

    m_iRotationIndex = (m_iRotationIndex + 1) % m_arrMapRotation.numElements;
    m_iRotationRoundsPlayed = 0;

    int iNextLevel = (m_iRotationIndex == -1) ? -1 : m_arrMapRotation[m_iRotationIndex].iLevelIndex;
    unsigned char pktChange[5];
    pktChange[0] = 0x74;
    *(int*)(pktChange + 1) = iNextLevel;

    NArray<unsigned int> arrLoadedClients;
    arrLoadedClients.Init(16);
    for (int i = 0; i < m_stServerPlayers.numElements; ++i) {
        if (m_stServerPlayers[i].bLevelLoaded) {
            nNetServer_SendPacket_005A4550(pktChange, 5, 1, m_stServerPlayers[i].uiClientId, 1);
            arrLoadedClients.Append(m_stServerPlayers[i].uiClientId);
        }
    }
    m_stServerPlayers.numElements = 0;
    nNetServer_SetClientReady_005A4740(0, 0);

    if (m_iRotationIndex != -1) {
        nGameServer_ApplyRotationSettings_0080D660(this, m_arrMapRotation[m_iRotationIndex].ucSettingsBlob);
        nDedicated_NotifyMapChange_00954030(m_arrMapRotation[m_iRotationIndex].ucSettingsBlob);
    }

    const char* szMission = "";
    if (m_iRotationIndex != -1) {
        switch (m_arrMapRotation[m_iRotationIndex].iMissionType) {
        case 0: szMission = "Search & Destroy"; break;
        case 1: szMission = "Assault"; break;
        case 2: szMission = "Sabotage"; break;
        case 3: szMission = "Conquest"; break;
        case 4: szMission = "Advance"; break;
        case 5: szMission = "Training"; break;
        default: szMission = ""; break;
        }
    }

    LoadLevel(iNextLevel, szMission);

    unsigned char pktDone = 0x75;
    for (int i = 0; i < arrLoadedClients.numElements; ++i) {
        nGameServer_NotifyClientLevelLoad_008186B0(this, arrLoadedClients[i]);
        nNetServer_SendPacket_005A4550(&pktDone, 1, 1, arrLoadedClients[i], 1);
    }

    const char* szMapTitle = (m_iRotationIndex == -1) ? "" : m_arrMapRotation[m_iRotationIndex].szMapDisplayName;
    if (g_nApp) {
        unsigned int dwThreadId = *(unsigned int*)((char*)g_nApp + 0x60);
        nPostThreadMessage_00000000(dwThreadId, 0x42B, szMapTitle, 1);
    }

    arrLoadedClients.Free();
}

// 0x008348C0 - Main per-frame simulation tick
void nGameServer::Trigger(double dTime)
{
    // 1. Apply deferred server clock sync
    if (m_dPendingTimeSync > 0.0) {
        if (!g_nTimeServer) {
            n_assert_fail("0 != Singleton", "../../code/nebula2/inc\\kernel/ntimeserver.h", 0x5D);
        }
        double dDelta = m_dPendingTimeSync - nTimeServer_GetTime();
        nNetServer_AdjustTimers_005A4BB0(dDelta, 0);
        if (!g_nGuiServer) {
            n_assert_fail("Singleton", "../../code/nebula2/inc\\gui/nguiserver.h", 0x44A);
        }
        nGuiServer_AdjustTimers_007C57B0(m_dPendingTimeSync - nTimeServer_GetTime());
        nTimeServer_SetTime_004058B0(m_dPendingTimeSync);
        m_iField369C = 0;
        m_dLastSyncTime = m_dPendingTimeSync;
        m_dPendingTimeSync = -1.0;
    }

    // 2. Apply tick-drift correction
    if (m_uiTimeFixTicks != 0) {
        double dFix = (double)(int)m_uiTimeFixTicks * TICK_SECONDS;
        m_dBeginSessionTime -= dFix;
        m_dLastSyncTime     -= dFix;
        if (!g_nTimeServer) {
            n_assert_fail("0 != Singleton", "../../code/nebula2/inc\\kernel/ntimeserver.h", 0x5D);
        }
        n_printf_00403970("\nUpdating m_dBeginSessionTime:%f, Time:%f, Fix:%d",
                          m_dBeginSessionTime, nTimeServer_GetTime(), (int)m_uiTimeFixTicks);
        m_uiTimeFixTicks = 0;
    }

    // 3. Optional scene sync critical section
    bool bLocked = false;
    if (m_bWaitSyncScene) {
        bLocked = nNetServer_LockCritSec_005A4DD0(1, "nGameServer::TriggerCriticalSection");
        if (m_pEntitiesRoot) {
            typedef bool (*SyncFn)(nRoot*);
            void** vtbl = *(void***)m_pEntitiesRoot;
            if (((SyncFn)vtbl[0xCC / 4])(m_pEntitiesRoot)) {
                m_iField3620 = 0;
            }
        }
    }

    // 4. Drain deferred disable queue (+0x464)
    for (int i = 0; i < m_arrDeferredDisable.numElements; ++i) {
        if (!m_arrDeferredDisable[i].IsValid()) continue;
        nRoot* pNode = m_arrDeferredDisable[i].Get();
        void** vtbl = *(void***)pNode;
        ((void (*)(nRoot*, int))vtbl[0x78 / 4])(pNode, 0);
        if (nRoot_IsA_0040F3F0(pNode, m_pSoldierClass)) {
            nGameServer_UnregisterSoldier_00810A20(this, pNode);
        } else {
            nSceneNode_Detach_0051DB80(pNode);
        }
        m_arrDeferredDisable[i].Unlink();
    }
    m_arrDeferredDisable.numElements = 0;

    // 5. Drain deferred activate queue (+0x478)
    for (int i = 0; i < m_arrDeferredActivate.numElements; ++i) {
        if (!m_arrDeferredActivate[i].IsValid()) continue;
        nRoot* pNode = m_arrDeferredActivate[i].Get();
        if (nRoot_IsA_0040F3F0(pNode, m_pSoldierClass)) {
            nRoot* pParent = *(nRoot**)((char*)pNode + 0x34);
            if (!pParent) continue;
            NStr* pParentName = (NStr*)((char*)pParent + 0x10);
            if (strcmp(pParentName->Get(), "@entities") != 0) continue;

            void** vtbl = *(void***)pNode;
            if (*((unsigned char*)pNode + 700) == 1) {
                ((void (*)(nRoot*))vtbl[0x128 / 4])(pNode); // [?]
                mblSoldier_CleanupA_00497E50(pNode);
                nSceneServer_BeginEndFlag_0051B5E0(1);
            }
            int role = ((int (*)(nRoot*, int))vtbl[0x1B4 / 4])(pNode, 0);
            if (role == 6 || role == 7) {
                if (*((unsigned char*)pNode + 700) == 0) {
                    ((void (*)(nRoot*))vtbl[0x128 / 4])(pNode);
                }
                mblSoldier_ResetStateA_0048F4E0(pNode);
                mblSoldier_ResetStateB_0048F890(pNode);
                mblSoldier_ResetStateC_00491E00(pNode);
            }
            ((void (*)(nRoot*, int))vtbl[0x78 / 4])(pNode, 0);
            ((void (*)(nRoot*, int))vtbl[0x78 / 4])(pNode, 1);
            mblSoldier_ActivateA_00490720(pNode);
            mblSoldier_ActivateB_00490800(pNode);
        } else {
            nSceneNode_Attach_0051E6E0(pNode);
        }
        m_arrDeferredActivate[i].Unlink();
    }
    m_arrDeferredActivate.numElements = 0;

    // 6. Drain deferred 0x4A0 queue
    for (int i = 0; i < m_arrDeferred4A0.numElements; ++i) {
        if (!m_arrDeferred4A0[i].IsValid()) continue;
        nDeferred4A0_Process_004F8220(m_arrDeferred4A0[i].Get());
        m_arrDeferred4A0[i].Unlink();
    }
    m_arrDeferred4A0.numElements = 0;

    // 7. Tick active entity lists during live session
    int isServer = g_nNetServer ? *(int*)((char*)g_nNetServer + 0x84) : 0;
    int isClient = g_nNetServer ? *(int*)((char*)g_nNetServer + 0x94) : 0;
    int iAppMode = g_nApp ? *(int*)((char*)g_nApp + 0x54) : 0;

    if (m_bInSession) {
        double dSessionDt = dTime - m_dBeginSessionTime;
        typedef void (*UpdateSessionFn)(nRoot*, double);
        typedef void (*TickFn)(nRoot*, double);

        for (int i = 0; i < m_arrSoldiers.numElements; ++i) {
            if (!m_arrSoldiers[i].IsValid()) continue;
            nRoot* pSold = m_arrSoldiers[i].Get();
            void** vtbl = *(void***)pSold;
            ((UpdateSessionFn)vtbl[0x200 / 4])(pSold, dSessionDt);
            ((TickFn)vtbl[0x138 / 4])(pSold, dTime);
            if (isServer && mblSoldier_GetExpireTime_0048E030(pSold) < dTime) {
                nGameServer_RemoveEntityDeferred_00815E20(this, pSold);
            }
        }
        for (int i = 0; i < m_arrEntities514.numElements; ++i) {
            if (!m_arrEntities514[i].IsValid()) continue;
            nRoot* pEnt = m_arrEntities514[i].Get();
            void** vtbl = *(void***)pEnt;
            ((UpdateSessionFn)vtbl[0x200 / 4])(pEnt, dSessionDt);
        }
        for (int i = 0; i < m_arrDynamicEntities.numElements; ++i) {
            if (!m_arrDynamicEntities[i].IsValid()) continue;
            nRoot* pEnt = m_arrDynamicEntities[i].Get();
            void** vtbl = *(void***)pEnt;
            ((UpdateSessionFn)vtbl[0x200 / 4])(pEnt, dSessionDt);
            ((TickFn)vtbl[0x138 / 4])(pEnt, dTime);
        }
        for (int i = 0; i < m_arrWorldEntities.numElements; ++i) {
            if (!m_arrWorldEntities[i].IsValid()) continue;
            nRoot* pEnt = m_arrWorldEntities[i].Get();
            void** vtbl = *(void***)pEnt;
            ((TickFn)vtbl[0x138 / 4])(pEnt, m_dSessionElapsedTime);
        }
    }

    // 8. Drain deferred remove (+0x4B4) & release (+0x48C) queues
    for (int i = 0; i < m_arrDeferredRemove.numElements; ++i) {
        nGameServer_RemoveEntityDeferred_00815E20(this, m_arrDeferredRemove[i]);
    }
    m_arrDeferredRemove.numElements = 0;

    for (int i = 0; i < m_arrDeferredRelease.numElements; ++i) {
        if (!m_arrDeferredRelease[i].IsValid()) continue;
        nRoot* pNode = m_arrDeferredRelease[i].Get();
        void** vtbl = *(void***)pNode;
        ((void (*)(nRoot*))vtbl[1])(pNode); // Release()
        m_arrDeferredRelease[i].Unlink();
    }
    m_arrDeferredRelease.numElements = 0;

    // 9. Notify server when client finishes loading soldiers (m_iPendingLoadedSoldiers at +0x361C)
    if (m_iPendingLoadedSoldiers != 0) {
        if (m_iPendingLoadedSoldiers > 0 && iAppMode != 4) {
            if (!g_nSceneServer) {
                n_assert_fail("Singleton", "../../code/nebula2/inc\\scene/nsceneserver.h", 0x1D1);
            }
            void** scVtbl = *(void***)g_nSceneServer;
            ((void (*)(void*, int))scVtbl[0xB0 / 4])(g_nSceneServer, 1);
        }
        if (m_bWaitSyncScene) {
            if (bLocked) nNetServer_UnlockCritSec_005A4000();
            m_bWaitSyncScene = false;
        }
        if (isClient) {
            nSceneServer_BeginEndFlag_0051B5E0(1);
            unsigned char pkt[512];
            unsigned int uiLen = 0;
            const char* szLocalName = nGuiServer_GetLocalPlayerName_007C4920();
            unsigned short usNameLen = (unsigned short)strlen(szLocalName);

            if (!m_bInSession) {
                pkt[0] = 0x0C;
                *(unsigned short*)(pkt + 1) = usNameLen;
                memcpy(pkt + 3, szLocalName, usNameLen + 1);
                uiLen = (unsigned int)usNameLen + 3;
            } else {
                pkt[0] = 0x1E;
                *(unsigned short*)(pkt + 1) = usNameLen;
                memcpy(pkt + 3, szLocalName, usNameLen + 1);
                uiLen = (unsigned int)usNameLen + 3;
                int iActiveCount = 0;
                for (int i = 0; i < m_stClientPlayers.numElements; ++i) {
                    if (m_stClientPlayers[i].pSoldier) ++iActiveCount;
                }
                *(int*)(pkt + uiLen) = iActiveCount;
                uiLen += 4;
                for (int i = 0; i < m_stClientPlayers.numElements; ++i) {
                    if (m_stClientPlayers[i].pSoldier) {
                        *(unsigned short*)(pkt + uiLen) =
                            *(unsigned short*)((char*)m_stClientPlayers[i].pSoldier + 0x2BE);
                        uiLen += 2;
                    }
                }
            }
            nNetServer_SendPacket_005A4550(pkt, uiLen, 1, 0, 0);
        }
        m_iPendingLoadedSoldiers = 0;
    }

    if (m_bWaitSyncScene) {
        if (bLocked) nNetServer_UnlockCritSec_005A4000();
        m_bWaitSyncScene = false;
    }

    // 10. Execute pending script command (+0x4C8)
    if (m_strPendingScriptCmd.Get()[0] != '\0') {
        if (g_nKernelScriptServer) {
            const char* szRes = 0;
            void** scVtbl = *(void***)g_nKernelScriptServer;
            ((void (*)(void*, const char*, const char**))scVtbl[0x1C / 4])(
                g_nKernelScriptServer, m_strPendingScriptCmd.Get(), &szRes);
        }
        m_strPendingScriptCmd.Free();
    }

    // 11. Briefing / session end timer check (m_dBriefingEndTime at +0x348)
    if (m_dBriefingEndTime != -1.0 && (m_dBriefingEndTime - dTime) < 0.0 && isServer) {
        if (!m_bInSession) {
            n_printf_00403970("\nBreifing time is up, ServerBeginSession called.");
            ServerBeginSession();
            m_dBriefingEndTime = -1.0;
        } else {
            if (!m_refLevelRules.targetObject && m_refLevelRules.targetName) {
                m_refLevelRules.targetObject = nKernelServer_Lookup_00404270(m_refLevelRules.targetName);
            }
            if (m_refLevelRules.targetObject) {
                signed char cWinner = -1;
                unsigned int uiReason = 0;
                nLevelRules_CheckWin_007FBE40(m_refLevelRules.targetObject, &cWinner, &uiReason);
                m_stSessionResult.cWinnerTeam = cWinner;
                m_stSessionResult.iWinReason = (int)uiReason;
                m_stSessionResult.iWinnerFaction = nLevel_GetTeamFaction_007F1EF0((int)cWinner);
            }
            EndSession(dTime);
            if (iAppMode == 1 && (m_uiSessionCounter & 3) == 0) {
                if (!g_nAdServer) {
                    n_assert_fail("Singleton", "../../code/nebula2/inc\\sdkmodule/nadserver.h", 0xAE);
                }
                nAdServer_Trigger_0042B820();
            }
        }
    }

    // 12. Update active HUD / camera ref (+0x290)
    if (m_refActiveCameraOrHud.IsValid() && m_bInSession) {
        nHud_Update_00480400(m_refActiveCameraOrHud.Get(), 0);
    }
}
