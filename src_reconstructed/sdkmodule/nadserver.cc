// nadserver.cc - Offline compile-ready stub for decommissioned Massive Inc. AdClient SDK (0x0042AE40, 0x0042B6E0).

#include "sdkmodule_stubs.h"
#include <string.h>

void* g_nAdServer = 0; // 0x00A224A8

nAdServer::nAdServer()
{
    memset(m_pad50, 0, sizeof(m_pad50));
    g_nAdServer = this;
}

// 0x0042B6E0 (offline stub)
bool nAdServer::Open()
{
    return true;
}

// 0x0042B820 (offline stub)
void nAdServer::Trigger()
{
}

// 0x0042AA40 (offline stub)
void nAdServer::UnregisterQuery(AdEntityNode* pNode, void* pQuery)
{
    (void)pNode;
    (void)pQuery;
}

void nAdServer_Trigger_0042B820()
{
    if (g_nAdServer) {
        ((nAdServer*)g_nAdServer)->Trigger();
    }
}

void nAdServer_UnregisterQuery_0042AA40(AdEntityNode* pNode, void* pQuery)
{
    if (g_nAdServer) {
        ((nAdServer*)g_nAdServer)->UnregisterQuery(pNode, pQuery);
    }
}
