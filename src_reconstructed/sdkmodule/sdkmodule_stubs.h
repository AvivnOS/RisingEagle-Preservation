// sdkmodule_stubs.h - Clean compile-ready offline stubs for decommissioned GameSpy & Massive AdClient SDKs.
// Binary class sizes verified from RisingEagle.exe n_init:
//   nGameSpyServer: sizeof == 0x6E58 (0x00428EC7)
//   nAdServer:      sizeof == 0x06C8 (0x0042A447)
// Verified member offsets referenced by network/ and frontline/:
//   nGameSpyServer +0x6128: uint32_t m_uLocalIPv4 (0x00438286)
//   nGameSpyServer +0x6408: uint32_t m_uProfileId (frontline/ngameserver_packets.cc:476)
//   nGameSpyServer +0x6A13: bool     m_bGameSpyFlag (frontline/nsettings_main.cc:156)
//   nGameSpyServer +0x6E3D: bool     m_bLoggedIn (intel/GAMESPY_AND_PATCHES.md 0x005FFEDF)
#ifndef SDKMODULE_STUBS_H
#define SDKMODULE_STUBS_H

#include <stddef.h>
#include <stdint.h>
#include "../frontline/frontline_externs.h"
#include "../frontline/ngameserver.h"
#include "../crowd/crowd_entities.h"

class nGameSpyServer : public nRoot
{
public:
    nGameSpyServer();
    virtual ~nGameSpyServer() {}

    virtual bool Open();                                                        // 0x00429BE0 stub
    virtual void Close();
    virtual void Trigger();                                                     // 0x0042A120 stub

    const char* GetLocalIP();                                                   // 0x00438260
    const char* GetPublicIP();                                                  // 0x004380E0
    void        SetNick(const char* nick);                                      // 0x00953610
    int         GetAccountId() const;                                           // 0x00438390
    void        ResetProfile();                                                 // 0x00438300
    bool        InitQR2();                                                      // 0x009541A0 stub
    void        ThinkNATNegotiation();                                          // 0x004467D0 stub
    void        ThinkSake();                                                    // 0x00432900 stub
    void        SendSessionResult(const sSessionResult* res);                   // 0x004425D0 stub
    bool        CheckCDKey(const char* cdKey);                                  // 0x00953520 stub

public:
    char         m_pad50[0x6128 - 0x50];     // +0x0050..+0x6127 [STUB]
    uint32_t     m_uLocalIPv4;               // +0x6128 (0x7F000001 loopback in offline mode)
    char         m_pad612C[0x6408 - 0x612C]; // +0x612C..+0x6407 [STUB]
    uint32_t     m_uProfileId;               // +0x6408 (referenced by ngameserver_packets.cc)
    char         m_pad640C[0x6A13 - 0x640C]; // +0x640C..+0x6A12 [STUB]
    bool         m_bGameSpyFlag;             // +0x6A13 (referenced by nsettings_main.cc)
    char         m_pad6A14[0x6E3D - 0x6A14]; // +0x6A14..+0x6E3C [STUB]
    bool         m_bLoggedIn;                // +0x6E3D (checked by nGuiMainMenuScreen::OnFrame)
    char         m_szNickname[0x1A];         // +0x6E3E..+0x6E57 [STUB]
};

typedef char nGameSpyServer_size_is_0x6E58[(sizeof(nGameSpyServer) == 0x6E58) ? 1 : -1];
typedef char nGameSpyServer_ip_is_0x6128[(offsetof(nGameSpyServer, m_uLocalIPv4) == 0x6128) ? 1 : -1];
typedef char nGameSpyServer_prof_is_0x6408[(offsetof(nGameSpyServer, m_uProfileId) == 0x6408) ? 1 : -1];
typedef char nGameSpyServer_flg_is_0x6A13[(offsetof(nGameSpyServer, m_bGameSpyFlag) == 0x6A13) ? 1 : -1];
typedef char nGameSpyServer_lgn_is_0x6E3D[(offsetof(nGameSpyServer, m_bLoggedIn) == 0x6E3D) ? 1 : -1];

class nAdServer : public nRoot
{
public:
    nAdServer();
    virtual ~nAdServer() {}

    virtual bool Open();                                                        // 0x0042B6E0 stub
    virtual void Trigger();                                                     // 0x0042B820 stub
    void         UnregisterQuery(AdEntityNode* pNode, void* pQuery);            // 0x0042AA40 stub

public:
    char m_pad50[0x6C8 - 0x50];              // +0x0050..+0x06C7 [STUB]
};

typedef char nAdServer_size_is_0x6C8[(sizeof(nAdServer) == 0x6C8) ? 1 : -1];

// Exact free-function externs matching network/, frontline/, and crowd/ callers
const char* nGameSpy_GetLocalIP();                                              // 0x00438260
const char* nGameSpy_GetPublicIP();                                             // 0x004380E0
void        nGameSpy_SetNick_00953610(const char* nick);                        // 0x00953610
int         nGameSpy_GetAccountId_00438390();                                   // 0x00438390
void        nGameSpy_ResetProfile_00438300();                                   // 0x00438300
void        nPlayerList_SyncToGameSpy_0043A080(NArray<sPlayerInfo>* list, int idx); // 0x0043A080
void        nGameSpy_SendSessionResult_004425D0(const sSessionResult* res);     // 0x004425D0
void        nAdServer_Trigger_0042B820();                                       // 0x0042B820
void        nAdServer_UnregisterQuery_0042AA40(AdEntityNode* pNode, void* pQuery); // 0x0042AA40

#endif // SDKMODULE_STUBS_H
