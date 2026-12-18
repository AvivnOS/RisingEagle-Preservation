// ngamespyserver.cc - Offline compile-ready stub for decommissioned GameSpy SDK server (0x00429BE0).
// Replaces dead *.reagspy.com / gamespy.net availability & session loops with local no-op state.

#include "sdkmodule_stubs.h"
#include <string.h>

void* g_nGameSpyServer = 0; // 0x00A224A0

nGameSpyServer::nGameSpyServer()
    : m_uLocalIPv4(0x7F000001U)
    , m_uProfileId(0)
    , m_bGameSpyFlag(true)
    , m_bLoggedIn(true)
{
    memset(m_pad50, 0, sizeof(m_pad50));
    memset(m_pad612C, 0, sizeof(m_pad612C));
    memset(m_pad640C, 0, sizeof(m_pad640C));
    memset(m_pad6A14, 0, sizeof(m_pad6A14));
    strncpy(m_szNickname, "RisingEagle", sizeof(m_szNickname) - 1);
    m_szNickname[sizeof(m_szNickname) - 1] = '\0';
    g_nGameSpyServer = this;
}

// 0x00429BE0 (offline stub)
bool nGameSpyServer::Open()
{
    m_bLoggedIn = true;
    return true;
}

void nGameSpyServer::Close()
{
    m_bLoggedIn = false;
}

// 0x0042A120 (offline stub — avoids blocking on dead GameSpy backend)
void nGameSpyServer::Trigger()
{
    ThinkNATNegotiation();
    ThinkSake();
}
