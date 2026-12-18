// competition.cc - Offline compile-ready stub for GameSpy Competition / Stats SDK (0x00442550, 0x004425D0).

#include "sdkmodule_stubs.h"

// 0x004425D0 (offline no-op stub — replaces dead SOAP competition/CreateSession upload)
void nGameSpyServer::SendSessionResult(const sSessionResult* res)
{
    (void)res;
}

void nGameSpy_SendSessionResult_004425D0(const sSessionResult* res)
{
    if (g_nGameSpyServer) {
        ((nGameSpyServer*)g_nGameSpyServer)->SendSessionResult(res);
    }
}
