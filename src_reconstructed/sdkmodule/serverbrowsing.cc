// serverbrowsing.cc - Offline compile-ready stub for GameSpy ServerBrowsing SDK (0x004379C0..0x00439E20).
// Exposes GetLocalIP, GetPublicIP, ResetProfile, GetAccountId, and player-list sync hooks.

#include "sdkmodule_stubs.h"

// 0x00438260 (offline loopback stub)
const char* nGameSpyServer::GetLocalIP()
{
    m_uLocalIPv4 = 0x7F000001U;
    return "127.0.0.1";
}

// 0x004380E0 (offline loopback stub)
const char* nGameSpyServer::GetPublicIP()
{
    return GetLocalIP();
}

// 0x00438390
int nGameSpyServer::GetAccountId() const
{
    return (int)m_uProfileId;
}

// 0x00438300
void nGameSpyServer::ResetProfile()
{
    m_uProfileId = 0;
}

const char* nGameSpy_GetLocalIP()
{
    if (g_nGameSpyServer) {
        return ((nGameSpyServer*)g_nGameSpyServer)->GetLocalIP();
    }
    return "127.0.0.1";
}

const char* nGameSpy_GetPublicIP()
{
    if (g_nGameSpyServer) {
        return ((nGameSpyServer*)g_nGameSpyServer)->GetPublicIP();
    }
    return "127.0.0.1";
}

int nGameSpy_GetAccountId_00438390()
{
    if (g_nGameSpyServer) {
        return ((nGameSpyServer*)g_nGameSpyServer)->GetAccountId();
    }
    return 0;
}

void nGameSpy_ResetProfile_00438300()
{
    if (g_nGameSpyServer) {
        ((nGameSpyServer*)g_nGameSpyServer)->ResetProfile();
    }
}

// 0x0043A080 (offline no-op stub)
void nPlayerList_SyncToGameSpy_0043A080(NArray<sPlayerInfo>* list, int idx)
{
    (void)list;
    (void)idx;
}
