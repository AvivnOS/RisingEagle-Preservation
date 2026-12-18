// gcdkey.cc - Offline compile-ready stub for GameSpy CD-Key SDK (0x00953520) & nickname setter (0x00953610).

#include "sdkmodule_stubs.h"
#include <string.h>

// 0x00953610: Store local player nickname on nGameSpyServer.
void nGameSpyServer::SetNick(const char* nick)
{
    if (!nick || !*nick) {
        nick = "RisingEagle";
    }
    strncpy(m_szNickname, nick, sizeof(m_szNickname) - 1);
    m_szNickname[sizeof(m_szNickname) - 1] = '\0';
}

// 0x00953520 (offline stub — unconditionally accepts local/LAN clients)
bool nGameSpyServer::CheckCDKey(const char* cdKey)
{
    (void)cdKey;
    return true;
}

void nGameSpy_SetNick_00953610(const char* nick)
{
    if (g_nGameSpyServer) {
        ((nGameSpyServer*)g_nGameSpyServer)->SetNick(nick);
    }
}
