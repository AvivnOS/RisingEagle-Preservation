// weapon_cmds.cc - Nebula2 script command bindings for mblWeapon
// Verified against RisingEagle.exe decompiles:
//   0x004BC860 n_endammo, 0x004BD470 n_setweaponslot, 0x004BD4F0 SetModeFireParams.
// Unverified helper thunks marked [?] / UNVERIFIED.

#include "crowd_combat.h"
#include <string.h>

// Global ammo-block parse cursor shared by beginammo/endammo commands (0x009F31F8)
static int g_iCurrentAmmo = 3; // 0=primary, 1=secondary, 3=none

struct nCmdArgSlot
{
    int   type;     // 1=Int, 3=String
    void* value;
    int   pad[4];   // stride == 0x18 (6 dwords)
};
typedef char nCmdArgSlot_size_is_0x18[(sizeof(nCmdArgSlot) == 0x18) ? 1 : -1];

struct nCmdLayout
{
    unsigned char* cmdProto;    // +0x00 (+0x38 numInArgs, +0x39 numOutArgs)
    int            pad04;       // +0x04
    int            inArgIndex;  // +0x08
    nCmdArgSlot    args[1];     // +0x0C (index * 6 dwords)
};

// 0x004BC860 - n_endammo(void* slf, nCmd* cmd)
void n_weapon_endammo(void* /*pSelf*/, nCmdLayout* pCmd)
{
    int iTotalArgs = (int)pCmd->cmdProto[0x39] + (int)pCmd->cmdProto[0x38];
    if (iTotalArgs <= pCmd->inArgIndex) {
        n_assert_fail("this->inArgIndex < this->cmdProto->GetNumArgs()",
                      "../../code/nebula2/inc\\kernel/ncmd.h", 0x8A);
    }
    int idx = pCmd->inArgIndex++;
    if (pCmd->args[idx].type != 3) {
        n_assert_fail("String == this->type", "../../code/nebula2/inc\\kernel/narg.h", 0x21B);
    }

    NStr strArg;
    strArg.Init();
    strArg.Set((const char*)pCmd->args[idx].value);

    NStr strPrimary;
    strPrimary.Init();
    strPrimary.Set("primary");

    int iEndAmmo = 3;
    if (NStr_Equals(&strArg, &strPrimary)) {
        iEndAmmo = 0;
    } else {
        NStr strSecondary;
        strSecondary.Init();
        strSecondary.Set("secondary");
        if (NStr_Equals(&strArg, &strSecondary)) {
            iEndAmmo = 1;
        }
        strSecondary.Free();
    }
    strPrimary.Free();

    if (g_iCurrentAmmo != iEndAmmo) {
        n_assert_fail("iCurrentAmmo == iEndAmmo",
                      "\\Rising Eagle\\code\\nebula2\\src\\crowd\\weapon_cmds.cc", 0x46);
    }
    g_iCurrentAmmo = 3;
    strArg.Free();
}

// 0x004BD470 - n_setweaponslot(mblWeapon* pSelf, nCmd* pCmd)
void n_weapon_setslot(mblWeapon* pSelf, nCmdLayout* pCmd)
{
    int iTotalArgs = (int)pCmd->cmdProto[0x39] + (int)pCmd->cmdProto[0x38];
    if (iTotalArgs <= pCmd->inArgIndex) {
        n_assert_fail("this->inArgIndex < this->cmdProto->GetNumArgs()",
                      "../../code/nebula2/inc\\kernel/ncmd.h", 0x8A);
    }
    int idx = pCmd->inArgIndex++;
    if (pCmd->args[idx].type != 1) {
        n_assert_fail("Int == this->type", "../../code/nebula2/inc\\kernel/narg.h", 0x1EE);
    }
    int iSlot = (int)(intptr_t)pCmd->args[idx].value;
    if (iSlot >= 0 && iSlot < 0x20) {
        pSelf->m_iWeaponSlotIndex = iSlot;
    }
}

// 0x004BD4F0 - mblWeapon::SetModeFireParams(...)
void mblWeapon::SetModeFireParams(int iModeIdx, const NStr& strTag, const int aParams[7])
{
    sWeaponFireMode& mode = m_aModes[iModeIdx];
    if (&strTag != &mode.m_astrTags[7]) {
        mode.m_astrTags[7].Set(strTag.Get());
    }
    for (int i = 0; i < 7; ++i) {
        mode.m_aiParams[i] = aParams[i];
    }
}
