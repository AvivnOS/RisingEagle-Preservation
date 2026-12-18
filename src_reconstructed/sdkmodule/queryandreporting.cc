// queryandreporting.cc - Offline compile-ready stub for decommissioned GameSpy QR2 SDK (0x009541A0).
// Eliminates blocking DNS queries to *.master.reagspy.com so local/LAN servers initialize immediately.

#include "sdkmodule_stubs.h"

// 0x009541A0 / 0x00954290 (offline stub — reports immediate QR2 success)
bool nGameSpyServer::InitQR2()
{
    return true;
}
