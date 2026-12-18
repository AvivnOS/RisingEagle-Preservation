// ndevsvr_dan.cc - Reconstructed from RisingEagle.exe
// Verified function:
//   0x0059A360  nDevSvr::SpawnDebugSoldier

#include "ndevsvr.h"

// 0x0059A360: One-shot developer helper to spawn a test "mblsoldier" ("sol") bound to "/sys/player".
void nDevSvr::SpawnDebugSoldier()
{
    if (m_bDanSpawned) {
        return;
    }

    nRoot* soldier = nKernel_New_00404770("mblsoldier", "sol");
    if (soldier) {
        nRoot* player = nKernel_Lookup_00404270("/sys/player");
        if (!player) {
            n_assert_fail("player", NDEVSVR_DAN_FILE, 0x14);
        }
        nSoldier_BindDebug_004842D0(soldier);
        nSoldier_InitDebug_00483EA0(0);
        m_bDanSpawned = true;
    }
}
