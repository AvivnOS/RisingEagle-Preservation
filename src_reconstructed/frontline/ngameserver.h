// ngameserver.h - reconstructed from RisingEagle.exe (\Rising Eagle\code\nebula2\src\frontline\ngameserver_main.cc)
// Verified against 34 decompiled functions (0x0080A190..0x00838C90). Unverified gaps/callees marked UNVERIFIED / [?].
#ifndef FRONTLINE_NGAMESERVER_H
#define FRONTLINE_NGAMESERVER_H

#include <stddef.h>
#include <stdint.h>
#include "frontline_externs.h"

// Minimal stand-in for Nebula2 nRef<T> (sizeof == 0x10).
// Verified layout: +0x00 succ, +0x04 pred, +0x08 ptr (nNode), +0x0C targetObject (0x008348C0, 0x0080F010).
template <typename T>
struct NRef
{
    void* succ;         // +0x00
    void* pred;         // +0x04
    void* ptr;          // +0x08
    T*    targetObject; // +0x0C

    void Init()
    {
        succ = 0;
        pred = 0;
        ptr = 0;
        targetObject = 0;
    }

    bool IsValid() const { return targetObject != 0; }

    T* Get() const
    {
        if (!targetObject) {
            n_assert_fail("this->targetObject", "../../code/nebula2/inc\\kernel/nref.h", 0xAA);
        }
        return targetObject;
    }

    void Unlink()
    {
        if (targetObject && succ) {
            void** pSucc = (void**)succ;
            void** pPred = (void**)pred;
            pSucc[1] = pPred;
            *pPred = pSucc;
            succ = 0;
            pred = 0;
        }
        targetObject = 0;
    }
};
typedef char NRef_size_is_0x10[(sizeof(NRef<nRoot>) == 0x10) ? 1 : -1];

// Minimal stand-in for Nebula2 nAutoRef<T> (sizeof == 0x14).
// Verified layout: NRef<T> (+0x00..+0x0F) + const char* targetName (+0x10) (0x0082E160, 0x0082E890, 0x008348C0).
template <typename T>
struct NAutoRef : public NRef<T>
{
    const char* targetName; // +0x10

    void Init(const char* name = 0)
    {
        NRef<T>::Init();
        targetName = name;
    }
};
typedef char NAutoRef_size_is_0x14[(sizeof(NAutoRef<nRoot>) == 0x14) ? 1 : -1];

// Net packet queue element (stride == 0x2EE8). Verified in 0x00837E60.
struct sQueuedNetPacket
{
    unsigned int   uiSenderId;      // +0x0000
    unsigned char  ucData[0x2EE0];  // +0x0004..+0x2EE3
    unsigned short usLength;        // +0x2EE4
    unsigned short usPad2EE6;       // +0x2EE6
};
typedef char sQueuedNetPacket_size_is_0x2EE8[(sizeof(sQueuedNetPacket) == 0x2EE8) ? 1 : -1];

// Soldier slot map entry (stride == 0x08, 2 teams x 16 slots at +0x358). Verified in 0x0082E160, 0x00822370, 0x00823830.
struct sSoldierSlot
{
    unsigned char  ucState;         // +0x00
    unsigned char  ucPad01[3];      // +0x01..+0x03
    unsigned short usEntityId;      // +0x04 (0xFFFF = unassigned)
    unsigned short usPad06;         // +0x06
};
typedef char sSoldierSlot_size_is_0x08[(sizeof(sSoldierSlot) == 0x08) ? 1 : -1];

// Server/client player record (stride == 0x118).
// Verified against 0x00819BB0, 0x00822370, 0x00823830, 0x00825220, 0x00825890, 0x00827670, 0x0082C680, 0x00832720.
struct sPlayerInfo
{
    unsigned char  bIsHost;                 // +0x00
    unsigned char  pad01[3];                // +0x01..+0x03
    int            iFactionId;              // +0x04
    int            iTeamIndex;              // +0x08 (-1 = unassigned, 0/1 = team)
    signed char    cSlotIndex;              // +0x0C (-1 = unassigned)
    unsigned char  pad0D[3];                // +0x0D..+0x0F
    int            iField10;                // +0x10 UNVERIFIED
    unsigned int   uiClientId;              // +0x14
    NStr           strPlayerName;           // +0x18..+0x2B
    NStr           strClanTag;              // +0x2C..+0x3F
    unsigned char  bReady;                  // +0x40
    unsigned char  pad41[3];                // +0x41..+0x43
    int            iField44;                // +0x44 UNVERIFIED
    double         dConnectTime;            // +0x48
    nRoot*         pSoldier;                // +0x50
    signed char    cSquadIndex;             // +0x54 (-1 = unassigned)
    unsigned char  ucLoadout[4];            // +0x55..+0x58
    unsigned char  pad59[3];                // +0x59..+0x5B
    int            iClientIpOrPing;         // +0x5C UNVERIFIED
    unsigned char  bLevelLoaded;            // +0x60
    unsigned char  pad61[3];                // +0x61..+0x63
    unsigned char  ucRank;                  // +0x64
    unsigned char  pad65[3];                // +0x65..+0x67
    int            aScoreByCat[6];          // +0x68..+0x7F
    int            iTotalScore;             // +0x80
    unsigned char  ucBadgesMask;            // +0x84
    unsigned char  pad85[3];                // +0x85..+0x87
    int            iKillRatioAwardCount;    // +0x88
    int            iKillRatioAward15;       // +0x8C
    int            iKillRatioAward30;       // +0x90
    unsigned char  pad94[8];                // +0x94..+0x9B UNVERIFIED
    int            iCommanderWins;          // +0x9C
    int            iSquadLeaderWins;        // +0xA0
    unsigned char  padA4[0x5E];             // +0xA4..+0x101 UNVERIFIED
    unsigned short usSelectedSoldierID;     // +0x102 (0xFFFF = unassigned)
    unsigned char  bSpawnedInSession;       // +0x104
    unsigned char  pad105[3];               // +0x105..+0x107
    int            iSessionStat108;         // +0x108 UNVERIFIED
    int            iSessionStat10C;         // +0x10C UNVERIFIED
    int            iSessionStat110;         // +0x110 UNVERIFIED
    unsigned short usSessionStat114;        // +0x114 UNVERIFIED
    unsigned char  ucSessionStat116;        // +0x116 UNVERIFIED
    unsigned char  pad117;                  // +0x117
};
typedef char sPlayerInfo_size_is_0x118[(sizeof(sPlayerInfo) == 0x118) ? 1 : -1];
typedef char sPlayerInfo_soldier_is_0x50[(offsetof(sPlayerInfo, pSoldier) == 0x50) ? 1 : -1];
typedef char sPlayerInfo_selid_is_0x102[(offsetof(sPlayerInfo, usSelectedSoldierID) == 0x102) ? 1 : -1];

// Ban list entry (stride == 0x20). Verified in 0x00823830.
struct sBanEntry
{
    NStr strPlayerName;     // +0x00..+0x13
    int  iIsTempBan;        // +0x14 (<=0 permanent, >0 temporary)
    int  iMinutesRemaining; // +0x18
    int  iPad1C;            // +0x1C UNVERIFIED
};
typedef char sBanEntry_size_is_0x20[(sizeof(sBanEntry) == 0x20) ? 1 : -1];

// Map rotation entry (stride == 0x2A24). Verified in 0x00832720.
struct sRotationEntry
{
    int           iLevelIndex;              // +0x00
    int           iMissionType;             // +0x04 (0..5: S&D, Assault, Sabotage, Conquest, Advance, Training)
    int           iMaxRounds;               // +0x08
    unsigned char ucSettingsBlob[0x78];     // +0x0C..+0x83 UNVERIFIED
    char          szMapDisplayName[0x29A0]; // +0x84..+0x2A23 UNVERIFIED tail
};
typedef char sRotationEntry_size_is_0x2A24[(sizeof(sRotationEntry) == 0x2A24) ? 1 : -1];

// Per-player scoreboard entry (stride == 0x194). Verified in 0x00827670, 0x00832720.
struct sScoreEntry
{
    NStr          strPlayerName;        // +0x00..+0x13
    unsigned char ucPayload[0x180];     // +0x14..+0x193 UNVERIFIED
};
typedef char sScoreEntry_size_is_0x194[(sizeof(sScoreEntry) == 0x194) ? 1 : -1];

// Session winner summary at +0x3660. Verified in 0x008348C0, 0x00832720, 0x00827670.
struct sSessionResult
{
    signed char   cWinnerTeam;      // +0x00 (+0x3660)
    unsigned char pad01[3];         // +0x01..+0x03
    int           iWinnerFaction;   // +0x04 (+0x3664)
    int           iWinReason;       // +0x08 (+0x3668) (1=all dead, 2=more kills, 3=more flags, 4=all flags)
};
typedef char sSessionResult_size_is_0x0C[(sizeof(sSessionResult) == 0x0C) ? 1 : -1];

// Event payload block (0x30 bytes). Verified in 0x00838C90, 0x00836EA0, 0x00810730.
struct sGameEvent
{
    unsigned int words[12]; // 0x30 bytes
};
typedef char sGameEvent_size_is_0x30[(sizeof(sGameEvent) == 0x30) ? 1 : -1];

// nGameServer - primary game state, level, combat, and network dispatch server.
// Singleton at 0x00A72068 (g_nGameServer). sizeof == 0x3728.
class nGameServer : public nRoot
{
public:
    nGameServer();                                                              // 0x0082E160
    virtual ~nGameServer() {}                                                   // UNVERIFIED dtor stub

    // Core simulation & session lifecycle (ngameserver_main.cc)
    void         Trigger(double dTime);                                         // 0x008348C0
    void         ServerBeginSession();                                          // 0x0082C680
    void         EndSession(double dTime);                                      // 0x00832720
    void         FinalizeSessionScores();                                       // 0x00827670
    void         FlushQueuedEvents();                                           // 0x00838C90
    static signed char CalculatePlayerRank(signed char cCurrentRank,
                                           unsigned char ucBadges,
                                           int iTotalPoints,
                                           int iSquadLeaderPts,
                                           int iCommanderPts);                  // 0x0080CAE0

    // Combat, ballistics & splash damage (ngameserver_main.cc)
    int          LookupWeaponDamageParams(int iWeaponMask,
                                          float* pfOutRange,
                                          float* pfOutDamage,
                                          float* pfOutUnused,
                                          int iMultiplier);                     // 0x0080A860
    void         ApplyDamageOrHit(nRoot* ptDamagerEntity,
                                  void* pProjectile,
                                  unsigned int uiWeaponMask,
                                  void* pExtraArg5,
                                  const float* pfHitPos,
                                  const float* pfHitNormal,
                                  int iLagTick,
                                  void* pSurfaceArg);                           // 0x008378C0
    void         ApplySplashDamage(const float* pfOrigin,
                                   float fRadius,
                                   unsigned int uiWeaponMask,
                                   nRoot* ptDamagerEntity,
                                   nRoot* ptProjectile);                        // 0x0082F670
    int          TriggerExplosion(nRoot* ptDamagerEntity,
                                  nRoot* ptProjectile,
                                  int iWeaponMask,
                                  const float* pfPos,
                                  const float* pfNormal,
                                  void* pSurfaceArg);                           // 0x00833790
    int          FireHitscanWeapon(int iWeaponMask,
                                   nRoot* ptDamagerEntity,
                                   void* pProjectile,
                                   void* pExtraArg5);                           // 0x00836B40

    // Level & entity preloading / lifecycle (ngameserver_level.cc)
    void         PreloadFsms();                                                 // 0x0080F010
    void         PreloadWeapons();                                              // 0x0080F2A0
    void         PreloadParts();                                                // 0x0080D840
    void         PreloadWeaponPart(const char* szPartGroup,
                                   int iWeaponMask,
                                   int iCount,
                                   int iFactionId);                             // 0x0080A190
    nRoot*       ClonePreloadedSoldier(const char* szSoldierName);              // 0x0080DB70
    void         RegisterEntity(nRoot* ptNewEntity,
                                bool bRegister,
                                unsigned short usAtId);                         // 0x00810CD0
    nRoot*       LoadLevelByName(const char* szLevelPath,
                                 const char* szMissionName);                    // 0x00821B50
    nRoot*       LoadLevel(int iLevelIndex, const char* szMissionName);         // 0x00832530
    void         LoadClientPendingLevel();                                      // 0x00832660
    void         UnloadLevel();                                                 // 0x0082E890
    void         SpawnPlayerSoldiers(NArray<sPlayerInfo>* pPlayers);            // 0x00822370

    // Network packet dispatch & handlers (ngameserver_packets.cc)
    void         ProcessQueuedNetPackets();                                     // 0x00837E60
    void         DispatchPacketBuffer(unsigned char* pBuf,
                                      unsigned short usLen,
                                      unsigned int uiSenderId);                 // 0x00836EA0
    int          SendCrcList(short sExpectedGameServerCrc, int iLevelIndex);    // 0x008153B0
    int          HandleClientCrcAndJoin(const unsigned char* pPayload,
                                        unsigned int uiSenderId);               // 0x00823830 (opcode 0x01)
    int          HandlePlayerInfoUpdate(const unsigned char* pPayload);         // 0x00819BB0 (opcode 0x07)
    int          LoadInSessionSoldiers(const unsigned char* pPayload);          // 0x00825220 (opcode 0x1D)
    int          ProceedClientSoldiersLoaded(const unsigned char* pPayload,
                                             unsigned int uiSenderId);          // 0x00825890 (opcode 0x1E)
    static int   HandleAdminCommandReply(const unsigned char* pPayload);        // 0x0080C030 (opcode '4')
    int          HandleServerSettingsSync(const unsigned char* pPayload);       // 0x0080C360 (opcode 'p')
    int          HandleSpawnLayedPart(const unsigned char* pPayload);           // 0x00811230 (opcode 'd')
    int          HandleSoldierActionBatch(const unsigned char* pPayload,
                                          unsigned int uiSenderId);             // 0x00810730

    // ---- Verified Data Layout (0x0000..0x3727) ----
    char                            m_eventBasePad[0x64 - sizeof(nRoot)];       // +0x0050..+0x0063 (base initialized by FUN_00521320)
    NArray<sGameEvent>              m_arrEventQueue;                            // +0x0064..+0x0077
    NArray<void*>                   m_arrEventListeners;                        // +0x0078..+0x008B
    NArray<void*>                   m_arrEventAux[3];                           // +0x008C..+0x00C7 UNVERIFIED
    NArray<void*>                   m_arrPoolC8[20];                            // +0x00C8..+0x0257 UNVERIFIED
    double                          m_dField258;                                // +0x0258..+0x025F UNVERIFIED
    int                             m_iField260;                                // +0x0260..+0x0263 UNVERIFIED
    NRef<nRoot>                     m_refFsms;                                  // +0x0264..+0x0273 (targetObject @ +0x270)
    NRef<nRoot>                     m_refWeapons;                               // +0x0274..+0x0283 (targetObject @ +0x280)
    NRef<nRoot>                     m_refActiveCameraOrHud;                     // +0x0284..+0x0293 (targetObject @ +0x290)
    NAutoRef<nRoot>                 m_refScriptServer;                          // +0x0294..+0x02A7 ("/sys/servers/script")
    NAutoRef<nRoot>                 m_refTerrain;                               // +0x02A8..+0x02BB ("/usr/level/terrain")
    int                             m_pad2BC;                                   // +0x02BC..+0x02BF
    double                          m_dField2C0;                                // +0x02C0..+0x02C7 UNVERIFIED
    NArray<sQueuedNetPacket>*       m_pNetPacketQueue;                          // +0x02C8..+0x02CB
    NAutoRef<nRoot>                 m_refLevelRules;                            // +0x02CC..+0x02DF (targetObject @ +0x2D8)
    bool                            m_bInSession;                               // +0x02E0
    bool                            m_bField2E1;                                // +0x02E1 UNVERIFIED
    char                            m_pad2E2[2];                                // +0x02E2..+0x02E3
    NArray<NStr>                    m_arrLevels;                                // +0x02E4..+0x02F7 (+0x2EC size)
    NArray<NStr>                    m_arrCrcFiles;                              // +0x02F8..+0x030B (+0x300 size)
    nRoot*                          m_pCurrentLevel;                            // +0x030C
    int                             m_iCurrentLevelIndex;                       // +0x0310
    int                             m_iCurrentMissionIndex;                     // +0x0314
    bool                            m_bServerFlag318;                           // +0x0318
    char                            m_pad319[3];                                // +0x0319..+0x031B
    NArray<sPlayerInfo>             m_stServerPlayers;                          // +0x031C..+0x032F (+0x324 size, +0x32C elements)
    NArray<sPlayerInfo>             m_stClientPlayers;                          // +0x0330..+0x0343 (+0x338 size, +0x340 elements)
    int                             m_pad344;                                   // +0x0344..+0x0347
    double                          m_dBriefingEndTime;                         // +0x0348..+0x034F
    double                          m_dBeginSessionTime;                        // +0x0350..+0x0357
    sSoldierSlot                    m_aSoldierSlots[2][16];                     // +0x0358..+0x0457 (32 x 8B)
    int                             m_iSessionDurationSec;                      // +0x0458
    int                             m_iRespawnCount;                            // +0x045C
    int                             m_iField460;                                // +0x0460 UNVERIFIED
    NArray<NRef<nRoot> >            m_arrDeferredDisable;                       // +0x0464..+0x0477 (+0x46C size)
    NArray<NRef<nRoot> >            m_arrDeferredActivate;                      // +0x0478..+0x048B (+0x480 size)
    NArray<NRef<nRoot> >            m_arrDeferredRelease;                       // +0x048C..+0x049F (+0x494 size)
    NArray<NRef<nRoot> >            m_arrDeferred4A0;                           // +0x04A0..+0x04B3 (+0x4A8 size)
    NArray<nRoot*>                  m_arrDeferredRemove;                        // +0x04B4..+0x04C7 (+0x4BC size)
    NStr                            m_strPendingScriptCmd;                      // +0x04C8..+0x04DB
    NStr                            m_strField4DC;                              // +0x04DC..+0x04EF UNVERIFIED
    unsigned int                    m_uiSessionCounter;                         // +0x04F0
    int                             m_iField4F4;                                // +0x04F4 (init 3) UNVERIFIED
    bool                            m_bServerFlag4F8;                           // +0x04F8 (init 1)
    bool                            m_bLoadFailed;                              // +0x04F9
    bool                            m_bFlag4FA;                                 // +0x04FA
    char                            m_pad4FB;                                   // +0x04FB
    int                             m_iField4FC;                                // +0x04FC UNVERIFIED
    NArray<NRef<nRoot> >            m_arrEntities500;                           // +0x0500..+0x0513 UNVERIFIED
    NArray<NRef<nRoot> >            m_arrEntities514;                           // +0x0514..+0x0527 (+0x51C size)
    NArray<NRef<nRoot> >            m_arrEntities528;                           // +0x0528..+0x053B UNVERIFIED
    NArray<NRef<nRoot> >            m_arrSoldiers;                              // +0x053C..+0x054F (+0x544 size)
    NArray<NRef<nRoot> >            m_arrWorldEntities;                         // +0x0550..+0x0563 (+0x558 size)
    NArray<NRef<nRoot> >            m_arrDynamicEntities;                       // +0x0564..+0x0577 (+0x56C size)
    NArray<NRef<nRoot> >            m_arrEntities578;                           // +0x0578..+0x058B UNVERIFIED
    NArray<NRef<nRoot> >            m_arrEntities58C;                           // +0x058C..+0x059F UNVERIFIED
    NArray<nRoot*>                  m_arrEntities;                              // +0x05A0..+0x05B3 (+0x5A8 size, +0x5B0 elements)
    NArray<void*>                   m_arrField5B4;                              // +0x05B4..+0x05C7 UNVERIFIED
    int                             m_aSpawnPoints[2][5];                       // +0x05C8..+0x05EF
    NArray<void*>                   m_arrField5F0;                              // +0x05F0..+0x0603 UNVERIFIED
    int                             m_iServerTick;                              // +0x0604
    NArray<void*>                   m_arrField608;                              // +0x0608..+0x061B (+0x610 size) UNVERIFIED
    int                             m_iField61C;                                // +0x061C UNVERIFIED
    int                             m_iField620;                                // +0x0620 UNVERIFIED
    int                             m_iField624;                                // +0x0624 UNVERIFIED
    unsigned char                   m_pad628[0x350C - 0x628];                   // +0x0628..+0x350B UNVERIFIED embedded buffers
    int                             m_iClientLoadingLevelIndex;                 // +0x350C
    int                             m_iClientLoadingMissionIndex;               // +0x3510
    int                             m_iField3514;                               // +0x3514 UNVERIFIED
    int                             m_iField3518;                               // +0x3518 UNVERIFIED
    int                             m_pad351C;                                  // +0x351C..+0x351F
    double                          m_dField3520;                               // +0x3520..+0x3527 UNVERIFIED
    bool                            m_bField3528;                               // +0x3528 UNVERIFIED
    char                            m_pad3529[3];                               // +0x3529..+0x352B
    int                             m_iRotationRoundsPlayed;                    // +0x352C
    int                             m_iRotationIndex;                           // +0x3530
    NArray<sRotationEntry>          m_arrMapRotation;                           // +0x3534..+0x3547 (+0x353C size)
    void*                           m_pSoldierClass;                            // +0x3548 ("mblsoldier")
    void*                           m_pTurretClass;                             // +0x354C ("mblturret")
    void*                           m_pSpiderChargeClass;                       // +0x3550 ("mblspidercharge")
    void*                           m_pVictoryPointClass;                       // +0x3554 ("mblvictorypoint")
    float                           m_matHitTransform[16];                      // +0x3558..+0x3597 (4x4 matrix)
    float                           m_fWeaponRange;                             // +0x3598
    float                           m_fWeaponDamage;                            // +0x359C
    float                           m_fWeaponSplashRadius;                      // +0x35A0
    int                             m_aField35A4[7];                            // +0x35A4..+0x35BF UNVERIFIED
    float                           m_fWeaponSpreadScale;                       // +0x35C0 (init 1.0f)
    nRoot*                          m_pEntitiesRoot;                            // +0x35C4
    unsigned int                    m_uiPartSpawnCounter;                       // +0x35C8
    bool                            m_bFriendlyFire;                            // +0x35CC
    bool                            m_bAutoBalance;                             // +0x35CD
    char                            m_pad35CE[2];                               // +0x35CE..+0x35CF
    int                             m_iField35D0;                               // +0x35D0 (init 4) UNVERIFIED
    int                             m_pad35D4;                                  // +0x35D4..+0x35D7
    NArray<void*>                   m_arrField35D8;                             // +0x35D8..+0x35EB UNVERIFIED
    bool                            m_bField35EC;                               // +0x35EC UNVERIFIED
    char                            m_pad35ED[3];                               // +0x35ED..+0x35EF
    NArray<void*>                   m_arrField35F0;                             // +0x35F0..+0x3603 (+0x35F8 size) UNVERIFIED
    NArray<void*>                   m_arrField3604;                             // +0x3604..+0x3617 (+0x360C size) UNVERIFIED
    int                             m_iField3618;                               // +0x3618 (init -1) UNVERIFIED
    int                             m_iPendingLoadedSoldiers;                   // +0x361C
    int                             m_iField3620;                               // +0x3620 UNVERIFIED
    bool                            m_bField3624;                               // +0x3624 UNVERIFIED
    char                            m_pad3625[3];                               // +0x3625..+0x3627
    NAutoRef<nRoot>                 m_refPreloaded;                             // +0x3628..+0x363B ("/usr/preloaded")
    bool                            m_bSessionEnding;                           // +0x363C
    char                            m_pad363D[3];                               // +0x363D..+0x363F
    double                          m_dLastSyncTime;                            // +0x3640..+0x3647
    double                          m_dSessionElapsedTime;                      // +0x3648..+0x364F
    int                             m_iLevelStaticEntityMaxId;                  // +0x3650
    int                             m_pad3654;                                  // +0x3654..+0x3657
    double                          m_dRemoteServerTime;                        // +0x3658..+0x365F
    sSessionResult                  m_stSessionResult;                          // +0x3660..+0x366B
    bool                            m_bSendGameSpyStats;                        // +0x366C
    char                            m_pad366D[3];                               // +0x366D..+0x366F
    NArray<sScoreEntry>             m_arrScores;                                // +0x3670..+0x3683 (+0x3678 size, +0x3680 elements)
    unsigned int                    m_uiMaxPlayers;                             // +0x3684 (init 32)
    int                             m_pad3688[2];                               // +0x3688..+0x368F UNVERIFIED
    bool                            m_bWaitSyncScene;                           // +0x3690
    bool                            m_bField3691;                               // +0x3691 UNVERIFIED
    char                            m_pad3692[2];                               // +0x3692..+0x3693
    int                             m_hTimeVar;                                 // +0x3694
    int                             m_hTickTimeVar;                             // +0x3698
    int                             m_iField369C;                               // +0x369C UNVERIFIED
    int                             m_iMaxTeamKills;                            // +0x36A0 (init 4)
    unsigned int                    m_uiRoundsPerReset;                         // +0x36A4 (init 3)
    NArray<void*>                   m_arrField36A8;                             // +0x36A8..+0x36BB UNVERIFIED
    int                             m_iField36BC;                               // +0x36BC (init 0x33) UNVERIFIED
    int                             m_aField36C0[5];                            // +0x36C0..+0x36D3 UNVERIFIED
    bool                            m_bField36D4;                               // +0x36D4 (init 1) UNVERIFIED
    char                            m_pad36D5[3];                               // +0x36D5..+0x36D7
    double                          m_dLevelLoadTime;                           // +0x36D8..+0x36DF
    double                          m_dField36E0;                               // +0x36E0..+0x36E7 UNVERIFIED
    double                          m_dPendingTimeSync;                         // +0x36E8..+0x36EF
    int                             m_pad36F0;                                  // +0x36F0..+0x36F3 UNVERIFIED
    int                             m_iField36F4;                               // +0x36F4 UNVERIFIED
    unsigned int                    m_uiTimeFixTicks;                           // +0x36F8
    NArray<sBanEntry>               m_arrBanList;                               // +0x36FC..+0x370F (+0x3704 size, +0x370C elements)
    NStr                            m_strField3710;                             // +0x3710..+0x3723 UNVERIFIED
    int                             m_pad3724;                                  // +0x3724..+0x3727 (align 8)
};

// Compile-time layout assertions (verified against 0x0082E160..0x008378C0)
typedef char nGameServer_off_260[(offsetof(nGameServer, m_iField260) == 0x260) ? 1 : -1];
typedef char nGameServer_off_270[(offsetof(nGameServer, m_refFsms) + offsetof(NRef<nRoot>, targetObject) == 0x270) ? 1 : -1];
typedef char nGameServer_off_280[(offsetof(nGameServer, m_refWeapons) + offsetof(NRef<nRoot>, targetObject) == 0x280) ? 1 : -1];
typedef char nGameServer_off_2C8[(offsetof(nGameServer, m_pNetPacketQueue) == 0x2C8) ? 1 : -1];
typedef char nGameServer_off_2E0[(offsetof(nGameServer, m_bInSession) == 0x2E0) ? 1 : -1];
typedef char nGameServer_off_30C[(offsetof(nGameServer, m_pCurrentLevel) == 0x30C) ? 1 : -1];
typedef char nGameServer_off_310[(offsetof(nGameServer, m_iCurrentLevelIndex) == 0x310) ? 1 : -1];
typedef char nGameServer_off_314[(offsetof(nGameServer, m_iCurrentMissionIndex) == 0x314) ? 1 : -1];
typedef char nGameServer_off_318[(offsetof(nGameServer, m_bServerFlag318) == 0x318) ? 1 : -1];
typedef char nGameServer_off_31C[(offsetof(nGameServer, m_stServerPlayers) == 0x31C) ? 1 : -1];
typedef char nGameServer_off_330[(offsetof(nGameServer, m_stClientPlayers) == 0x330) ? 1 : -1];
typedef char nGameServer_off_348[(offsetof(nGameServer, m_dBriefingEndTime) == 0x348) ? 1 : -1];
typedef char nGameServer_off_350[(offsetof(nGameServer, m_dBeginSessionTime) == 0x350) ? 1 : -1];
typedef char nGameServer_off_358[(offsetof(nGameServer, m_aSoldierSlots) == 0x358) ? 1 : -1];
typedef char nGameServer_off_464[(offsetof(nGameServer, m_arrDeferredDisable) == 0x464) ? 1 : -1];
typedef char nGameServer_off_4C8[(offsetof(nGameServer, m_strPendingScriptCmd) == 0x4C8) ? 1 : -1];
typedef char nGameServer_off_4F0[(offsetof(nGameServer, m_uiSessionCounter) == 0x4F0) ? 1 : -1];
typedef char nGameServer_off_53C[(offsetof(nGameServer, m_arrSoldiers) == 0x53C) ? 1 : -1];
typedef char nGameServer_off_5A8[(offsetof(nGameServer, m_arrEntities) + offsetof(NArray<nRoot*>, numElements) == 0x5A8) ? 1 : -1];
typedef char nGameServer_off_5C8[(offsetof(nGameServer, m_aSpawnPoints) == 0x5C8) ? 1 : -1];
typedef char nGameServer_off_604[(offsetof(nGameServer, m_iServerTick) == 0x604) ? 1 : -1];
typedef char nGameServer_off_350C[(offsetof(nGameServer, m_iClientLoadingLevelIndex) == 0x350C) ? 1 : -1];
typedef char nGameServer_off_3510[(offsetof(nGameServer, m_iClientLoadingMissionIndex) == 0x3510) ? 1 : -1];
typedef char nGameServer_off_3548[(offsetof(nGameServer, m_pSoldierClass) == 0x3548) ? 1 : -1];
typedef char nGameServer_off_35C4[(offsetof(nGameServer, m_pEntitiesRoot) == 0x35C4) ? 1 : -1];
typedef char nGameServer_off_35CC[(offsetof(nGameServer, m_bFriendlyFire) == 0x35CC) ? 1 : -1];
typedef char nGameServer_off_3640[(offsetof(nGameServer, m_dLastSyncTime) == 0x3640) ? 1 : -1];
typedef char nGameServer_off_3660[(offsetof(nGameServer, m_stSessionResult) == 0x3660) ? 1 : -1];
typedef char nGameServer_off_3684[(offsetof(nGameServer, m_uiMaxPlayers) == 0x3684) ? 1 : -1];
typedef char nGameServer_off_36E8[(offsetof(nGameServer, m_dPendingTimeSync) == 0x36E8) ? 1 : -1];
typedef char nGameServer_off_36F8[(offsetof(nGameServer, m_uiTimeFixTicks) == 0x36F8) ? 1 : -1];
typedef char nGameServer_off_36FC[(offsetof(nGameServer, m_arrBanList) == 0x36FC) ? 1 : -1];
typedef char nGameServer_size_is_0x3728[(sizeof(nGameServer) == 0x3728) ? 1 : -1];

// External singletons & UNVERIFIED Nebula2 / game-subsystem helper externs referenced by ngameserver_*.cc
extern void* g_nFileServer2;                                                    // 0x00A21F98
extern void* g_nTimeServer;                                                     // 0x00A21F90
extern void* g_nKernelScriptServer;                                             // 0x00A21F94 [?]
extern void* g_nGuiServer;                                                      // 0x00A6F3E0
extern void* g_nNetServer;                                                      // 0x00A6D368 (+0x84 isServer, +0x94 isClient)
extern void* g_nInputOrPlayerCtrl;                                              // 0x00A26858 (+0x6E4 local soldier nRef) [?]
extern void* g_nAdServer;                                                       // 0x00A224A8
extern void* g_nAnimationServer;                                                // 0x00A30B78
extern void* g_nIntersectServer;                                                // 0x00A309EC
extern void* g_nVariableServer;                                                 // 0x00A30948
extern void* g_nAudioOrSceneClass30964;                                         // 0x00A30964 [?]
extern int   g_iCurrentNetPacketIndex;                                          // 0x00A8758C
extern float g_matIdentity4x4[16];                                              // 0x009FC210

// Kernel / File / Time / Net / GUI / Game helper externs (UNVERIFIED signatures marked [?])
extern void        nEventHandler_Ctor_00521320(void* pThis);                                    // [?] 0x00521320
extern void        nEventHandler_Trigger_00521430(void* pThis);                                 // [?] 0x00521430
extern void        nEventHandler_PostEvent_00521420(void* pTarget, const sGameEvent& ev);       // [?] 0x00521420
extern void        nTimeServer_SetTime_004058B0(double t);                                      // [?] 0x004058B0
extern void        n_printf_00403970(const char* fmt, ...);                                     // [?] 0x00403970
extern void        n_error_004038D0(const char* fmt, ...);                                      // [?] 0x004038D0
extern const char* nFileServer2_GetAssign_00407470(const char* assign);                         // [?] 0x00407470
extern nRoot*      nKernelServer_Lookup_00404270(const char* path);                             // [?] 0x00404270
extern nRoot*      nKernelServer_New_00404770(const char* cls, const char* path);               // [?] 0x00404770
extern nRoot*      nKernelServer_Load_004048B0(const char* filename);                           // [?] 0x004048B0
extern nRoot*      nKernelServer_LoadAs_00404930(const char* filename, const char* name);       // [?] 0x00404930
extern void        nKernelServer_PushCwd_00404C30(nRoot* obj);                                  // [?] 0x00404C30
extern void        nKernelServer_PopCwd_00405130();                                             // [?] 0x00405130
extern void*       nKernelServer_FindClass_00404700(const char* className);                     // [?] 0x00404700
extern nRoot*      nRoot_Clone_004093D0(nRoot* pSrc, const char* newName);                      // [?] 0x004093D0
extern const char* nRoot_GetFullName_004096C0(nRoot* pNode, NStr* outStr);                      // [?] 0x004096C0
extern bool        nRoot_IsA_0040F3F0(nRoot* pNode, void* pClass);                              // [?] 0x0040F3F0
extern void        nRef_AddRef_00403CD0(void* pNode, void* pList);                              // [?] 0x00403CD0
extern int         nVariableServer_GetHandle_00519E20(const char* name);                        // [?] 0x00519E20
extern const char* nGuiServer_GetLocalPlayerName_007C4920();                                    // [?] 0x007C4920
extern const char* nGuiServer_GetLocalClanTag_007C5530();                                       // [?] 0x007C5530
extern void        nGuiServer_OnEndSession_007C5550(int winnerTeam);                            // [?] 0x007C5550
extern void        nGuiServer_AdjustTimers_007C57B0(double delta);                              // [?] 0x007C57B0
extern void        nGuiServer_PostEvent_007CDEC0(void* pGuiEvent);                              // [?] 0x007CDEC0
extern void        nNetServer_AdjustTimers_005A4BB0(double delta, int flag);                    // [?] 0x005A4BB0
extern bool        nNetServer_LockCritSec_005A4DD0(int mode, const char* tag);                  // [?] 0x005A4DD0
extern void        nNetServer_UnlockCritSec_005A4000();                                         // [?] 0x005A4000
extern void        nNetServer_SendPacket_005A4550(const void* data, unsigned int len,
                                                  int reliable, unsigned int targetId, int flag); // [?] 0x005A4550
extern void        nNetServer_KickClient_005A4600(unsigned int clientId, int reason);           // [?] 0x005A4600
extern unsigned int nNetServer_GetClientIp_005A4650(int mode, unsigned int clientId);           // [?] 0x005A4650
extern unsigned int nNetServer_GetLocalId_005A4700();                                           // [?] 0x005A4700
extern void        nNetServer_SetClientReady_005A4740(unsigned int clientId, int ready);        // [?] 0x005A4740
extern unsigned short nCrc16_File_0083BD90(const char* path, bool resolveHome);                 // 0x0083BD90 (verified in crc.cc)

// Unverified frontline/crowd/engine helper callees (marked [?])
extern int         nGameServer_MissionNameToIndex_00809CA0(const char* szMission);              // [?] 0x00809CA0
extern const char* nGameServer_MissionIndexToName_00809D50(int iMission);                       // [?] 0x00809D50
extern unsigned short nGameServer_GetPartStateSize_00809DF0(unsigned short usPartType);         // [?] 0x00809DF0
extern void        nGameServer_BroadcastChatOrSysMsg_0080AE10(int mode, const char* msg,
                                                              int len, unsigned int clientId);  // [?] 0x0080AE10
extern void        nGameServer_UnregisterSoldier_00810A20(nGameServer* pThis, nRoot* pSoldier); // [?] 0x00810A20
extern void        nGameServer_RegisterEntityInLists_00813CE0(nGameServer* pThis, nRoot* pEnt, int mode); // [?] 0x00813CE0
extern void        nGameServer_QueryEntitiesInRadius_00814E40(nGameServer* pThis, const float* origin,
                                                              float radius, int teamFilter,
                                                              NArray<nRoot*>* outList, int flags); // [?] 0x00814E40
extern void        nGameServer_BuildLevelCrcList_00815090(nGameServer* pThis, const char* levelDir,
                                                          NArray<unsigned short>* outCrcs,
                                                          NArray<NStr>* outFiles);              // [?] 0x00815090
extern void        nGameServer_RemoveEntityDeferred_00815E20(nGameServer* pThis, nRoot* pEnt);  // [?] 0x00815E20
extern void        nGameServer_ResetScores_0081FC40(nGameServer* pThis);                        // [?] 0x0081FC40
extern void        nGameServer_AddPlayerStat_0081FCF0(nGameServer* pThis, const char* name,
                                                      int statId, int delta);                   // [?] 0x0081FCF0
extern int         nGameServer_GetPlayerStat_00820300(nGameServer* pThis, const char* name, int statId); // [?] 0x00820300
extern int         nGameServer_GetPlayerRole_00820430(nGameServer* pThis, const char* name);    // [?] 0x00820430
extern int         nGameServer_GetPlayerTeam_00820580(nGameServer* pThis, const char* name);    // [?] 0x00820580
extern unsigned char nGameServer_GetPlayerBadges_00820D70(nGameServer* pThis, const char* name); // [?] 0x00820D70
extern void        nGameServer_SetPlayerBadges_00820850(nGameServer* pThis, const char* name, unsigned char mask); // [?] 0x00820850
extern int         nGameServer_RoleToScoreCat_0080CA80(int iRole);                              // [?] 0x0080CA80
extern void        nGameServer_ClearRoundEntities_0082C990(nGameServer* pThis);                 // [?] 0x0082C990
extern void        nGameServer_DisconnectPlayer_0082EE70(nGameServer* pThis, unsigned int clientId, const char* reason); // [?] 0x0082EE70
extern void        nGameServer_NotifyClientLevelLoad_008186B0(nGameServer* pThis, unsigned int clientId); // [?] 0x008186B0
extern void        nGameServer_SendPlayerRosterToClient_00817DD0(nGameServer* pThis, unsigned int clientId); // [?] 0x00817DD0
extern void        nGameServer_SyncPlayerInfo_00809E60(sPlayerInfo* pPlayer, int a, int b);     // [?] 0x00809E60

// Global singleton pointer (0x00A72068)
extern nGameServer* g_nGameServerInstance;

#endif
