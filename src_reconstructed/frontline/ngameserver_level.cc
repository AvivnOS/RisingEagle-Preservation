// ngameserver_level.cc - level loading/unloading, FSM/weapon/part preloading, entity registration & soldier spawning
// Reconstructed from RisingEagle.exe (\Rising Eagle\code\nebula2\src\frontline\ngameserver_main.cc)
#include "ngameserver.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>

#define NGAMESERVER_FILE "\\Rising Eagle\\code\\nebula2\\src\\frontline\\ngameserver_main.cc"

// UNVERIFIED subsystem externs referenced by level/preload routines
extern void         nSceneNode_Attach_0051E6E0(nRoot* node);                                    // [?] 0x0051E6E0
extern void         nSceneNode_Detach_0051DB80(nRoot* node);                                    // [?] 0x0051DB80
extern void         nSceneServer_BeginLoading_0051BF00();                                       // [?] 0x0051BF00
extern void         nSceneServer_EndLoading_0051D850();                                         // [?] 0x0051D850
extern void         nSceneServer_PreloadShaders_0051C210();                                     // [?] 0x0051C210
extern void         nSceneServer_SetLevelName_0051D670(const char* name);                       // [?] 0x0051D670
extern void         nSceneServer_PostLevelLoad_0051C250();                                      // [?] 0x0051C250
extern int          nSceneServer_FindLevelIndex_0051E650(const NStr* name);                     // [?] 0x0051E650
extern void         nAnimServer_SetPreload_00532B80(int flag);                                  // [?] 0x00532B80
extern void         nIntersectServer_SetSuspended_00528950(int flag);                           // [?] 0x00528950
extern void         nWeapon_PostLoadInit_00485140(nRoot* loadedWeapon);                         // [?] 0x00485140
extern void         nPhysics_SetLoading_0053B090(int flag);                                     // [?] 0x0053B090
extern void*        nPhysics_GetServer_0052edc0();                                              // [?] 0x0052EDC0
extern void         nPhysics_ResetWorld_0052F830();                                             // [?] 0x0052F830
extern void         nPhysics_PostLoad_0052EDD0();                                               // [?] 0x0052EDD0
extern void         nGuiServer_SetLoadScreenLevel_007CDF10(const char* path);                   // [?] 0x007CDF10
extern const char*  nGuiServer_GetLoadScreenTip_007CE020(const char* name);                     // [?] 0x007CE020
extern void         nMusic_PlayLevelTheme_0083B710(const char* levelName);                      // [?] 0x0083B710
extern const char*  nLevel_GetMissionScript_007F2220(const char* levelPath);                    // [?] 0x007F2220
extern void         nGameServer_InitMissionEntities_0080E880(nGameServer* pThis, const char* script); // [?] 0x0080E880
extern void         nGameServer_PreloadLevelSoldiers_00814AE0(nGameServer* pThis);              // [?] 0x00814AE0
extern void         nLevel_InitSpawnRules_007F0E40(nRoot* level);                               // [?] 0x007F0E40
extern void         nHud_Reset_004802F0();                                                      // [?] 0x004802F0
extern bool         nGameMode_HasTickets_0050F9C0();                                            // [?] 0x0050F9C0
extern void         nGameMode_PostLevelAttach_004A6160();                                       // [?] 0x004A6160
extern void         nTickets_Modify_007FB300(int team, int delta);                              // [?] 0x007FB300
extern void         nDedicated_OnLevelLoaded_00953F80();                                        // [?] 0x00953F80
extern void         nGameServer_ClearLevelPools_0081F7E0(nGameServer* pThis);                   // [?] 0x0081F7E0
extern void         mblSoldier_CleanupPhysics_0048F940(nRoot* soldier);                         // [?] 0x0048F940
extern void         mblSoldier_SetIdentity_00809AF0(nRoot* soldier, const char* name, const char* clan, int rank); // [?] 0x00809AF0
extern void         mblSoldier_SetWeaponSlot_0048DB00(nRoot* soldier, int slot, int weaponMask); // [?] 0x0048DB00
extern int          nGameServer_ResolveLoadoutWeapon_00815C00(nGameServer* pThis, int role, int team, int slot, int choice); // [?] 0x00815C00
extern void         mblSoldier_SetCrouchOrProne_00492E20(nRoot* soldier, int state);            // [?] 0x00492E20
extern void         mblSoldier_SetOwnerClientId_0048E050(nRoot* soldier, unsigned int clientId); // [?] 0x0048E050
extern void         mblSoldier_SetSpawnPos_0048DD40(nRoot* soldier, const float pos[3], const float rot[3]); // [?] 0x0048DD40
extern void         mblSoldier_SetPlayerIndex_0048E010(nRoot* soldier, int idx);                // [?] 0x0048E010
extern void         nPlayerCtrl_BindLocalSoldier_004842D0(nRoot* soldier);                      // [?] 0x004842D0
extern void*        nLevel_GetFactionTable_007F2200();                                          // [?] 0x007F2200
extern void         nLevel_GetSpawnTransform_007F2460(int team, int spawnPoint, int slot, float outPos[3], float outRot[3]); // [?] 0x007F2460
extern void         nCamera_AttachTarget_004D6410(nRoot* soldier);                              // [?] 0x004D6410

// 0x0080F010 - Preload all *.n2 finite state machines from "fsm" assign into "fsmspath" nRoot
void nGameServer::PreloadFsms()
{
    const char* szFsmDir = nFileServer2_GetAssign_00407470("fsm");
    NStr strDir;
    strDir.Init();
    strDir.Set(szFsmDir ? szFsmDir : "");

    char szPattern[512];
    sprintf(szPattern, "%s*.n2", strDir.Get());

    const char* szFsmPath = nFileServer2_GetAssign_00407470("fsmspath");
    WIN32_FIND_DATAA fd;
    HANDLE hFind = FindFirstFileA(szPattern, &fd);
    if (hFind != INVALID_HANDLE_VALUE) {
        nRoot* pFsmRoot = nKernelServer_New_00404770("nroot", szFsmPath ? szFsmPath : "");
        m_refFsms.Unlink();
        m_refFsms.targetObject = pFsmRoot;
        if (pFsmRoot) {
            nRef_AddRef_00403CD0(&m_refFsms, (char*)pFsmRoot + 0x28);
        }
        nKernelServer_PushCwd_00404C30(m_refFsms.Get());
        do {
            char szFile[512];
            sprintf(szFile, "%s%s", strDir.Get(), fd.cFileName);
            nRoot* ptNode = nKernelServer_Load_004048B0(szFile);
            if (!ptNode) {
                n_assert_fail("ptNode", NGAMESERVER_FILE, 0x5BD);
            }
        } while (FindNextFileA(hFind, &fd) != 0);
        nKernelServer_PopCwd_00405130();
        FindClose(hFind);
    }
    strDir.Free();
}

// 0x0080F2A0 - Preload all *.n2 weapon blueprints from "weapons" assign into "weaponspath" nRoot
void nGameServer::PreloadWeapons()
{
    const char* szWepDir = nFileServer2_GetAssign_00407470("weapons");
    NStr strDir;
    strDir.Init();
    strDir.Set(szWepDir ? szWepDir : "");

    char szPattern[512];
    sprintf(szPattern, "%s*.n2", strDir.Get());

    const char* szWepPath = nFileServer2_GetAssign_00407470("weaponspath");
    WIN32_FIND_DATAA fd;
    HANDLE hFind = FindFirstFileA(szPattern, &fd);
    if (hFind != INVALID_HANDLE_VALUE) {
        nRoot* pWepRoot = nKernelServer_New_00404770("nroot", szWepPath ? szWepPath : "");
        m_refWeapons.Unlink();
        m_refWeapons.targetObject = pWepRoot;
        if (pWepRoot) {
            nRef_AddRef_00403CD0(&m_refWeapons, (char*)pWepRoot + 0x28);
        }
        nKernelServer_PushCwd_00404C30(m_refWeapons.Get());
        do {
            char szFile[512];
            sprintf(szFile, "%s%s", strDir.Get(), fd.cFileName);
            nRoot* loadedWeapon = nKernelServer_Load_004048B0(szFile);
            if (!loadedWeapon) {
                n_assert_fail("loadedWeapon", NGAMESERVER_FILE, 0x5FD);
            }
            nWeapon_PostLoadInit_00485140(loadedWeapon);
        } while (FindNextFileA(hFind, &fd) != 0);
        nKernelServer_PopCwd_00405130();
        FindClose(hFind);
    }
    strDir.Free();
}

// 0x0080D840 - Preload entity parts ("entities" + "parts/*.n2") into m_refWeapons root
void nGameServer::PreloadParts()
{
    const char* szEntDir = nFileServer2_GetAssign_00407470("entities");
    NStr strDir;
    strDir.Init();
    strDir.Set(szEntDir ? szEntDir : "");
    strDir.Append("parts/");

    char szPattern[512];
    sprintf(szPattern, "%s*.n2", strDir.Get());

    WIN32_FIND_DATAA fd;
    HANDLE hFind = FindFirstFileA(szPattern, &fd);
    if (hFind != INVALID_HANDLE_VALUE) {
        nKernelServer_PushCwd_00404C30(m_refWeapons.Get());
        do {
            char szFile[512];
            sprintf(szFile, "%s%s", strDir.Get(), fd.cFileName);
            nRoot* ptNode = nKernelServer_Load_004048B0(szFile);
            if (!ptNode) {
                n_assert_fail("ptNode", NGAMESERVER_FILE, 0x5DB);
            }
        } while (FindNextFileA(hFind, &fd) != 0);
        nKernelServer_PopCwd_00405130();
        FindClose(hFind);
    }
    strDir.Free();
}

// 0x0080A190 - Clone pooled projectile/casing/grenade parts under preloadedparts/<szPartGroup>
void nGameServer::PreloadWeaponPart(const char* szPartGroup,
                                    int iWeaponMask,
                                    int iCount,
                                    int iFactionId)
{
    if (iCount < 1) {
        return;
    }
    if (!g_nFileServer2) {
        n_assert_fail("Singleton", "../../code/nebula2/inc\\kernel/nfileserver2.h", 0x73);
    }

    NStr strTemplatePath;
    strTemplatePath.Init();
    strTemplatePath.Set(nFileServer2_GetAssign_00407470("weaponspath"));

    const char* szPartName = 0;
    if (iWeaponMask == 0x00008000) {
        szPartName = "grenade_green";
    } else if (iWeaponMask == 0x00010000) {
        szPartName = "grenade_gray";
    } else if (iWeaponMask == 0x00100000) {
        szPartName = "grenade_blue";
    } else if (iWeaponMask == 0x00002000) {
        if (iFactionId == 1 || iFactionId == 8)      szPartName = "slg";
        else if (iFactionId == 2)                    szPartName = "lawm";
        else                                         szPartName = "pf125m";
    } else if (iWeaponMask == 0x00001000) {
        szPartName = "srgr";
    } else if (iWeaponMask == 0x00080000) {
        szPartName = "spider_charge";
    } else if (iWeaponMask == 0x00200000) {
        szPartName = "it_charge";
    } else if (iWeaponMask == 0x00004000) {
        if (iFactionId == 1 || iFactionId == 8)      szPartName = "javelin";
        else if (iFactionId == 2)                    szPartName = "bill";
        else                                         szPartName = "kornet";
    } else if (iWeaponMask == 0x00000200) {
        szPartName = "airburst20";
    } else if (iWeaponMask == 0x00000800) {
        szPartName = "airburst40";
    } else if (iWeaponMask == 0x00800000) {
        szPartName = "lmg_griffin";
    } else {
        int iAppMode = g_nApp ? *(int*)((char*)g_nApp + 0x54) : 0;
        if (iAppMode == 4) {
            strTemplatePath.Free();
            return;
        }
        switch (iWeaponMask) {
        case 0x01: case 0x04: case 0x40:
            szPartName = "rifle_casing";
            break;
        case 0x02:
            szPartName = "handgun_casing";
            break;
        case 0x08: case 0x10: case 0x20: case 0x80: case 0x100:
            szPartName = "ac_casing";
            break;
        case 0x400:
            szPartName = "grenade_casing";
            break;
        default:
            strTemplatePath.Free();
            return;
        }
    }

    strTemplatePath.Append(szPartName);
    nRoot* pTemplate = nKernelServer_Lookup_00404270(strTemplatePath.Get());
    if (pTemplate) {
        NStr strPreloadPath;
        strPreloadPath.Init();
        strPreloadPath.Set(nFileServer2_GetAssign_00407470("preloadedparts"));
        strPreloadPath.Append(szPartGroup ? szPartGroup : "");

        nRoot* ptPreloaded = nKernelServer_Lookup_00404270(strPreloadPath.Get());
        if (!ptPreloaded) {
            n_assert_fail("ptPreloaded", NGAMESERVER_FILE, 0xB13);
        }
        nKernelServer_PushCwd_00404C30(ptPreloaded);

        NStr* pTplName = (NStr*)((char*)pTemplate + 0x10);
        for (int i = 0; i < iCount; ++i) {
            unsigned int uiIdx = m_uiPartSpawnCounter++;
            char szCloneName[64];
            sprintf(szCloneName, "%s_%u", pTplName->Get(), uiIdx);
            nRoot* pClone = nRoot_Clone_004093D0(pTemplate, szCloneName);
            nSceneNode_Attach_0051E6E0(pClone);
            void** vtbl = *(void***)pClone;
            ((void (*)(nRoot*, int))vtbl[0x16C / 4])(pClone, iFactionId);
            *(int*)((char*)pClone + 0x54C) = iWeaponMask; // piVar6[0x153] = +0x54C
            ((void (*)(nRoot*))vtbl[0xDC / 4])(pClone);
            ((void (*)(nRoot*))vtbl[0xCC / 4])(pClone);
        }
        nKernelServer_PopCwd_00405130();
        strPreloadPath.Free();
    }
    strTemplatePath.Free();
}

// 0x0080DB70 - Clone a preloaded soldier template into /usr/preloaded/<name>_<id>
nRoot* nGameServer::ClonePreloadedSoldier(const char* szSoldierName)
{
    if (!szSoldierName) {
        return 0;
    }

    NStr strPath;
    strPath.Init();
    strPath.Set(nFileServer2_GetAssign_00407470("soldierspath"));
    strPath.Append(szSoldierName);

    nRoot* pTemplate = nKernelServer_Lookup_00404270(strPath.Get());
    if (!pTemplate) {
        strPath.Free();
        return 0;
    }

    char szSuffix[32];
    sprintf(szSuffix, "_%d", m_arrEntities.numElements);
    NStr* pTplName = (NStr*)((char*)pTemplate + 0x10);
    strPath.Set(pTplName->Get());
    strPath.Append(szSuffix);

    if (!g_nFileServer2) {
        n_assert_fail("Singleton", "../../code/nebula2/inc\\kernel/nfileserver2.h", 0x73);
    }
    NStr strPreloadDir;
    strPreloadDir.Init();
    strPreloadDir.Set(nFileServer2_GetAssign_00407470("user"));
    strPreloadDir.Append("preloaded/");

    nRoot* ptPreloaded = nKernelServer_Lookup_00404270(strPreloadDir.Get());
    if (!ptPreloaded) {
        n_assert_fail("ptPreloaded", NGAMESERVER_FILE, 0x924);
    }

    NStr strTarget;
    strTarget.Init();
    nRoot_GetFullName_004096C0(ptPreloaded, &strTarget);
    strTarget.Append("/");
    strTarget.Append(strPath.Get());

    nRoot* ptEntity = nRoot_Clone_004093D0(pTemplate, strTarget.Get());
    if (!ptEntity) {
        n_assert_fail("ptEntity", NGAMESERVER_FILE, 0x92B);
    }

    strTarget.Free();
    strPreloadDir.Free();
    strPath.Free();
    return ptEntity;
}

// 0x00810CD0 - Register or unregister an entity in m_arrEntities (+0x5A0)
void nGameServer::RegisterEntity(nRoot* ptNewEntity, bool bRegister, unsigned short usAtId)
{
    if (!ptNewEntity) {
        n_assert_fail("ptNewEntity", NGAMESERVER_FILE, 0x13F5);
    }

    unsigned short* pEntityIdField = (unsigned short*)((char*)ptNewEntity + 0x2BE);
    int isServer = g_nNetServer ? *(int*)((char*)g_nNetServer + 0x84) : 0;

    if (bRegister) {
        if (*pEntityIdField == 0xFFFF) {
            if (usAtId == 0xFFFF || isServer != 0) {
                *pEntityIdField = (unsigned short)m_arrEntities.numElements;
                m_arrEntities.Append(ptNewEntity);
                return;
            }
            *pEntityIdField = usAtId;
            if (m_arrEntities.numElements <= (int)usAtId) {
                for (int i = m_arrEntities.numElements; i < (int)usAtId; ++i) {
                    m_arrEntities.Append(0);
                }
                m_arrEntities.Append(ptNewEntity);
                return;
            }
            if (m_arrEntities[(int)usAtId] != 0) {
                n_assert_fail("m_arrEntities.At(usAtId) == NULL", NGAMESERVER_FILE, 0x1400);
            }
            m_arrEntities[(int)usAtId] = ptNewEntity;
        }
    } else {
        unsigned short usId = *pEntityIdField;
        if ((int)usId < m_arrEntities.numElements && m_arrEntities[(int)usId] == ptNewEntity) {
            m_arrEntities[(int)usId] = 0;
        }
    }
}

// 0x00821B50 - Load level file, initialize mission entities, preloaded soldiers, octree, and scene
nRoot* nGameServer::LoadLevelByName(const char* szLevelPath, const char* szMissionName)
{
    if (m_pNetPacketQueue) {
        m_pNetPacketQueue->numElements = 0;
    }
    if (!szLevelPath) {
        return 0;
    }

    nPhysics_SetLoading_0053B090(1);
    nPhysics_ResetWorld_0052F830();

    NStr strLevel;
    strLevel.Init();
    strLevel.Set(szLevelPath);
    int iLevelIdx = nSceneServer_FindLevelIndex_0051E650(&strLevel);
    strLevel.Free();

    if (iLevelIdx == -1) {
        return 0;
    }

    m_iCurrentLevelIndex = iLevelIdx;
    m_iCurrentMissionIndex = nGameServer_MissionNameToIndex_00809CA0(szMissionName);
    int iAppMode = g_nApp ? *(int*)((char*)g_nApp + 0x54) : 0;

    if (iAppMode != 4) {
        const char* szLvlName = m_arrLevels[iLevelIdx].Get();
        nGuiServer_SetLoadScreenLevel_007CDF10(szLvlName);
        nGuiServer_GetLoadScreenTip_007CE020(szLvlName);
    }

    bool bLocked = nNetServer_LockCritSec_005A4DD0(1, "nGameServer::LoadLevel");
    if (!g_nGfxServer2) {
        n_assert_fail("Singleton", "../../code/nebula2/inc\\gfx2/ngfxserver2.h", 0x1D6);
    }
    ((void (*)(void*))(*(void***)g_nGfxServer2)[0x14C / 4])(g_nGfxServer2);

    void* pPhys = nPhysics_GetServer_0052edc0();
    if (pPhys && *((unsigned char*)pPhys + 0x191) == 0 && iAppMode != 4) {
        nSceneServer_PreloadShaders_0051C210();
        nSceneServer_SetLevelName_0051D670(szLevelPath);
    }

    if (!g_nFileServer2) {
        n_assert_fail("Singleton", "../../code/nebula2/inc\\kernel/nfileserver2.h", 0x73);
    }
    nRoot* pUser = nKernelServer_Lookup_00404270(nFileServer2_GetAssign_00407470("user"));
    nKernelServer_PushCwd_00404C30(pUser);
    m_pCurrentLevel = nKernelServer_LoadAs_00404930(szLevelPath, "level");
    nKernelServer_PopCwd_00405130();

    nSceneServer_BeginLoading_0051BF00();
    if (m_pCurrentLevel) {
        ((void (*)(nRoot*))(*(void***)m_pCurrentLevel)[0x18 / 4])(m_pCurrentLevel); // LoadResources() [?]
    }
    nSceneServer_EndLoading_0051D850();

    if (iAppMode != 4) {
        nMusic_PlayLevelTheme_0083B710(szLevelPath);
    }

    nKernelServer_PushCwd_00404C30(m_pCurrentLevel);
    m_pEntitiesRoot = nKernelServer_Lookup_00404270("entities");
    nKernelServer_PopCwd_00405130();

    m_arrEntities.numElements = 0;
    const char* szMissionScript = nLevel_GetMissionScript_007F2220(szLevelPath);
    nGameServer_InitMissionEntities_0080E880(this, szMissionScript);

    if (!g_nAnimationServer) {
        n_assert_fail("Singleton", "../../code/nebula2/inc\\anim2/nanimationserver.h", 0x96);
    }
    nAnimServer_SetPreload_00532B80(1);

    nSceneServer_BeginLoading_0051BF00();
    nGameServer_PreloadLevelSoldiers_00814AE0(this);
    nSceneServer_EndLoading_0051D850();

    nSceneServer_BeginLoading_0051BF00();
    m_bLoadFailed = false;
    nSceneNode_Attach_0051E6E0(m_pCurrentLevel);
    if (m_bLoadFailed) {
        n_assert_fail("m_bLoadFailed == false", NGAMESERVER_FILE, 0x998);
    }
    nSceneServer_EndLoading_0051D850();
    nAnimServer_SetPreload_00532B80(0);

    if (m_pEntitiesRoot) {
        void** entVtbl = *(void***)m_pEntitiesRoot;
        ((void (*)(nRoot*, int))entVtbl[0x78 / 4])(m_pEntitiesRoot, 1);
        ((void (*)(nRoot*, const float*))entVtbl[0x38 / 4])(m_pEntitiesRoot, g_matIdentity4x4);
    }

    if (nGameMode_HasTickets_0050F9C0()) {
        nSceneServer_BeginLoading_0051BF00();
        nSceneServer_EndLoading_0051D850();
        nGameMode_PostLevelAttach_004A6160();
    }

    nRoot* ptOctree = nKernelServer_Lookup_00404270("/sys/servers/octree");
    if (!ptOctree) {
        n_assert_fail("ptOctree", NGAMESERVER_FILE, 0x9AD);
    }
    nSceneServer_BeginLoading_0051BF00();
    ((void (*)(nRoot*))(*(void***)ptOctree)[0x34 / 4])(ptOctree); // Rebuild() [?]
    nSceneServer_EndLoading_0051D850();

    m_arrField35F0.numElements = 0;
    m_arrField3604.numElements = 0;
    m_iField3618 = -1;
    nLevel_InitSpawnRules_007F0E40(m_pCurrentLevel);

    if (iAppMode != 4) {
        nHud_Reset_004802F0();
    }
    if (g_nInputOrPlayerCtrl) {
        ((void (*)(void*))(*(void***)g_nInputOrPlayerCtrl)[0x1A0 / 4])(g_nInputOrPlayerCtrl);
    }
    if (m_pEntitiesRoot) {
        void** entVtbl = *(void***)m_pEntitiesRoot;
        ((void (*)(nRoot*))entVtbl[0xDC / 4])(m_pEntitiesRoot);
        ((void (*)(nRoot*))entVtbl[0xCC / 4])(m_pEntitiesRoot);
    }

    nPhysics_SetLoading_0053B090(0);
    m_iLevelStaticEntityMaxId = m_arrEntities.numElements - 1;

    if (iAppMode != 4 && g_nSceneServer) {
        void** scVtbl = *(void***)g_nSceneServer;
        ((void (*)(void*, int))scVtbl[0xA8 / 4])(g_nSceneServer, 1);
        ((void (*)(void*, int))scVtbl[0xB0 / 4])(g_nSceneServer, 1);
    }

    nDedicated_OnLevelLoaded_00953F80();
    if (bLocked) {
        nNetServer_UnlockCritSec_005A4000();
    }
    nPhysics_PostLoad_0052EDD0();
    nSceneServer_PostLevelLoad_0051C250();

    m_dBeginSessionTime = 0.0;
    m_uiSessionCounter = 0;
    if (!g_nTimeServer) {
        n_assert_fail("0 != Singleton", "../../code/nebula2/inc\\kernel/ntimeserver.h", 0x5D);
    }
    m_dLevelLoadTime = nTimeServer_GetTime();
    return m_pCurrentLevel;
}

// 0x00832530 - Load level by index + mission name, attaching sky node
nRoot* nGameServer::LoadLevel(int iLevelIndex, const char* szMissionName)
{
    if (iLevelIndex < 0 || iLevelIndex >= m_arrLevels.numElements) {
        iLevelIndex = m_iCurrentLevelIndex;
    }
    if (m_iCurrentLevelIndex == iLevelIndex &&
        m_iCurrentMissionIndex == nGameServer_MissionNameToIndex_00809CA0(szMissionName)) {
        return m_pCurrentLevel;
    }

    UnloadLevel();

    if (!g_nResourceServer) {
        n_assert_fail("0 != Singleton", "../../code/nebula2/inc\\resource/nresourceserver.h", 0x61);
    }
    ((void (*)(void*, int))(*(void***)g_nResourceServer)[0x28 / 4])(g_nResourceServer, 8);

    const char* szLevelPath = m_arrLevels[iLevelIndex].Get();
    nRoot* level = LoadLevelByName(szLevelPath, szMissionName);
    if (!level) {
        n_assert_fail("level", NGAMESERVER_FILE, 0x93C);
    }

    nRoot* sky = nKernelServer_Lookup_00404270("/usr/level/sky");
    if (!sky) {
        n_assert_fail("Sky", NGAMESERVER_FILE, 0x93E);
    }
    nSceneNode_Attach_0051E6E0(sky);

    if (!g_nGfxServer2) {
        n_assert_fail("Singleton", "../../code/nebula2/inc\\gfx2/ngfxserver2.h", 0x1D6);
    }
    ((void (*)(void*))(*(void***)g_nGfxServer2)[0x14C / 4])(g_nGfxServer2);
    return level;
}

// 0x00832660 - Load pending client level/mission and send packet 0x03 (level loaded ack)
void nGameServer::LoadClientPendingLevel()
{
    if (m_iClientLoadingLevelIndex < 0) {
        n_assert_fail("m_iClientLoadingLevelIndex > NOT_SET", NGAMESERVER_FILE, 0x9F0);
    }
    if (m_iClientLoadingMissionIndex < 0) {
        n_assert_fail("m_iClientLoadingMissionIndex > NOT_SET", NGAMESERVER_FILE, 0x9F1);
    }

    UnloadLevel();
    const char* szMission = nGameServer_MissionIndexToName_00809D50(m_iClientLoadingMissionIndex);
    m_pCurrentLevel = LoadLevel(m_iClientLoadingLevelIndex, szMission);

    unsigned char pkt[9];
    pkt[0] = 0x03;
    *(int*)(pkt + 1) = m_iClientLoadingLevelIndex;
    *(int*)(pkt + 5) = m_iClientLoadingMissionIndex;
    nNetServer_SendPacket_005A4550(pkt, 9, 1, 0, 0);

    m_iClientLoadingMissionIndex = -1;
    m_iClientLoadingLevelIndex = -1;
}

// 0x0082E890 - Unload active level, release all soldiers, user scene nodes, preloaded parts, and reset state
void nGameServer::UnloadLevel()
{
    if (!m_pCurrentLevel) {
        return;
    }
    if (!g_nIntersectServer) {
        n_assert_fail("Singleton", "../../code/nebula2/inc\\intersect/nintersectserver.h", 0xE3);
    }
    nIntersectServer_SetSuspended_00528950(1);

    bool bLocked = nNetServer_LockCritSec_005A4DD0(0, "nGameServer::UnloadLevel");
    if (g_nSceneServer) {
        ((void (*)(void*, int))(*(void***)g_nSceneServer)[0x94 / 4])(g_nSceneServer, 0);
    }
    if (g_nAudioServer3) {
        ((void (*)(void*))(*(void***)g_nAudioServer3)[0xBC / 4])(g_nAudioServer3);
    }

    nGameServer_ClearRoundEntities_0082C990(this);

    for (int i = 0; i < m_stServerPlayers.numElements; ++i) {
        if (m_stServerPlayers[i].pSoldier) {
            mblSoldier_CleanupPhysics_0048F940(m_stServerPlayers[i].pSoldier);
            ((void (*)(nRoot*))(*(void***)m_stServerPlayers[i].pSoldier)[1])(m_stServerPlayers[i].pSoldier);
        }
    }
    for (int i = 0; i < m_stClientPlayers.numElements; ++i) {
        if (m_stClientPlayers[i].pSoldier) {
            mblSoldier_CleanupPhysics_0048F940(m_stClientPlayers[i].pSoldier);
            ((void (*)(nRoot*))(*(void***)m_stClientPlayers[i].pSoldier)[1])(m_stClientPlayers[i].pSoldier);
        }
    }

    if (m_pEntitiesRoot) {
        void** vtbl = *(void***)m_pEntitiesRoot;
        ((void (*)(nRoot*))vtbl[0xE0 / 4])(m_pEntitiesRoot);
        nSceneNode_Detach_0051DB80(m_pEntitiesRoot);
        ((void (*)(nRoot*, int))vtbl[0x78 / 4])(m_pEntitiesRoot, 0);
    }

    if (g_nSceneServer) {
        ((void (*)(void*))(*(void***)g_nSceneServer)[0xB4 / 4])(g_nSceneServer);
    }
    int iAppMode = g_nApp ? *(int*)((char*)g_nApp + 0x54) : 0;
    if (iAppMode != 4) {
        nMusic_PlayLevelTheme_0083B710("");
    }

    // Release all children of /usr except /usr/scene
    nRoot* ptUser = nKernelServer_Lookup_00404270(nFileServer2_GetAssign_00407470("user"));
    if (!ptUser) {
        n_assert_fail("ptUser", NGAMESERVER_FILE, 0xA34);
    }
    // [?] Nebula2 child list traversal via nRoot::childList (+0x38)
    void** pChildNode = *(void***)((char*)ptUser + 0x38);
    while (pChildNode && *pChildNode) {
        nRoot* pChild = (nRoot*)((char*)pChildNode - 4);
        void** pNext = (void**)((void**)pChild)[1];
        NStr fullName;
        fullName.Init();
        nRoot_GetFullName_004096C0(pChild, &fullName);
        if (strcmp(fullName.Get(), "/usr/scene") != 0) {
            ((void (*)(nRoot*))(*(void***)pChild)[1])(pChild);
        }
        fullName.Free();
        pChildNode = (pNext && *pNext) ? pNext : 0;
    }

    nRoot* pPreloadedParts = nKernelServer_Lookup_00404270(nFileServer2_GetAssign_00407470("preloadedparts"));
    if (pPreloadedParts) {
        ((void (*)(nRoot*))(*(void***)pPreloadedParts)[1])(pPreloadedParts);
    }

    m_pCurrentLevel = 0;
    m_pEntitiesRoot = 0;

    if (!m_refPreloaded.targetObject && m_refPreloaded.targetName) {
        m_refPreloaded.targetObject = nKernelServer_Lookup_00404270(m_refPreloaded.targetName);
    }
    if (m_refPreloaded.targetObject) {
        ((void (*)(nRoot*))(*(void***)m_refPreloaded.targetObject)[1])(m_refPreloaded.targetObject);
    }

    memset(m_aSpawnPoints, 0, sizeof(m_aSpawnPoints));
    m_arrField35F0.numElements = 0;
    m_arrField3604.numElements = 0;
    m_iField3618 = -1;
    m_dBriefingEndTime = -1.0;
    m_iCurrentLevelIndex = -1;
    m_iCurrentMissionIndex = -1;
    m_arrEntities.numElements = 0;
    m_stClientPlayers.numElements = 0;
    m_stServerPlayers.numElements = 0;
    m_arrDeferredRelease.numElements = 0;
    m_arrDeferredDisable.numElements = 0;
    m_arrDeferred4A0.numElements = 0;
    m_arrDeferredActivate.numElements = 0;
    m_arrDeferredRemove.numElements = 0;

    if (m_pNetPacketQueue) {
        m_pNetPacketQueue->numElements = 0;
    }
    nHud_Reset_004802F0();
    nGameServer_ClearLevelPools_0081F7E0(this);

    if (bLocked) {
        nNetServer_UnlockCritSec_005A4000();
    }
}

// 0x00822370 - Bind preloaded soldier entities to players, assign loadouts, respawns & spawn transforms
void nGameServer::SpawnPlayerSoldiers(NArray<sPlayerInfo>* pPlayers)
{
    if (!pPlayers || !m_pCurrentLevel || pPlayers->numElements < 1) {
        return;
    }

    int isServer = g_nNetServer ? *(int*)((char*)g_nNetServer + 0x84) : 0;
    int isClient = g_nNetServer ? *(int*)((char*)g_nNetServer + 0x94) : 0;
    int iAppMode = g_nApp ? *(int*)((char*)g_nApp + 0x54) : 0;

    for (int i = 0; i < pPlayers->numElements; ++i) {
        sPlayerInfo& pl = (*pPlayers)[i];
        if (pl.cSlotIndex == -1 || pl.iTeamIndex == -1) {
            continue;
        }

        unsigned short usEntityId = m_aSoldierSlots[pl.iTeamIndex][pl.cSlotIndex].usEntityId;
        nRoot* ptNode = m_arrEntities[(int)usEntityId];
        if (!ptNode) {
            n_assert_fail("ptNode != NULL", NGAMESERVER_FILE, 0xEA2);
        }
        if (!nRoot_IsA_0040F3F0(ptNode, m_pSoldierClass)) {
            n_assert_fail("ptNode->IsA(m_pSoldierClass) == true", NGAMESERVER_FILE, 0xEA3);
        }

        // Reparent soldier under level/entities/
        mblSoldier_SetIdentity_00809AF0(ptNode, pl.strPlayerName.Get(), pl.strClanTag.Get(), (int)pl.ucRank);
        if (pl.cSquadIndex >= 0) {
            *(int*)((char*)ptNode + 0x648) = (int)pl.cSquadIndex;
        }
        nGameServer_RegisterEntityInLists_00813CE0(this, ptNode, 1);

        // Configure weapon loadout slots for roles 6/7
        void** vtbl = *(void***)ptNode;
        typedef int (*GetRoleFn)(nRoot*, int);
        typedef int (*GetTeamFn)(nRoot*, int, int);
        int role = ((GetRoleFn)vtbl[0x1B4 / 4])(ptNode, 1);
        if (role == 6 || role == 7) {
            for (int s = 0; s < 4; ++s) {
                int iChoice = (int)(signed char)pl.ucLoadout[s];
                int iTeam = ((GetTeamFn)vtbl[0x170 / 4])(ptNode, s, iChoice);
                int iWep = nGameServer_ResolveLoadoutWeapon_00815C00(this, role, iTeam, s, iChoice);
                mblSoldier_SetWeaponSlot_0048DB00(ptNode, s, iWep);
            }
        }

        *(int*)((char*)ptNode + 0x20BC) = 0; // piVar7[0x82F]
        *(int*)((char*)ptNode + 0x20C0) = 0; // piVar7[0x830]
        mblSoldier_SetCrouchOrProne_00492E20(ptNode, 0);

        if (!isServer) {
            *(int*)((char*)ptNode + 0x650) = m_iRespawnCount;
            mblSoldier_SetOwnerClientId_0048E050(ptNode, nNetServer_GetLocalId_005A4700());
            pl.pSoldier = ptNode;

            for (int j = 0; j < m_stClientPlayers.numElements; ++j) {
                if (strcmp(m_stClientPlayers[j].strPlayerName.Get(), pl.strPlayerName.Get()) == 0) {
                    if (pl.usSelectedSoldierID != 0xFFFF &&
                        *(unsigned short*)((char*)ptNode + 0x2BE) != m_stClientPlayers[j].usSelectedSoldierID) {
                        n_assert_fail("soldier->GetEntityID() == m_stClientPlayers.At(j).usSelectedSoldierID",
                                      NGAMESERVER_FILE, 0xEE9);
                    }
                    if (pPlayers != &m_stClientPlayers) {
                        m_stClientPlayers[j].pSoldier = ptNode;
                    }
                    break;
                }
            }
        } else {
            // Pro-rate respawns for mid-session joiners
            unsigned int uiRespawns = (unsigned int)m_iRespawnCount;
            if (m_bInSession && m_iSessionDurationSec > 0 && uiRespawns != 0 && uiRespawns < 0xFFFF) {
                double dFraction = (100.0 - (m_dSessionElapsedTime * 100.0) / (double)m_iSessionDurationSec) * 0.01;
                int iProRated = (int)((double)uiRespawns * dFraction + 0.5);
                if (iProRated < (int)uiRespawns) {
                    uiRespawns = (unsigned int)(iProRated < 0 ? 0 : iProRated);
                }
            }
            *(unsigned int*)((char*)ptNode + 0x650) = uiRespawns;

            if (nGameMode_HasTickets_0050F9C0() && !pl.bSpawnedInSession) {
                nTickets_Modify_007FB300(pl.iTeamIndex, (int)uiRespawns + 1);
            }

            mblSoldier_SetOwnerClientId_0048E050(ptNode, pl.uiClientId);
            unsigned int uiIp = nNetServer_GetClientIp_005A4650(1, pl.uiClientId);
            ((void (*)(nRoot*, unsigned int))vtbl[0x1C8 / 4])(ptNode, uiIp);
            pl.pSoldier = ptNode;

            if (pPlayers != &m_stServerPlayers) {
                for (int j = 0; j < m_stServerPlayers.numElements; ++j) {
                    if (strcmp(m_stServerPlayers[j].strPlayerName.Get(), pl.strPlayerName.Get()) == 0) {
                        m_stServerPlayers[j].pSoldier = ptNode;
                        break;
                    }
                }
            }
            if (isClient) {
                for (int j = 0; j < m_stClientPlayers.numElements; ++j) {
                    if (strcmp(m_stClientPlayers[j].strPlayerName.Get(), pl.strPlayerName.Get()) == 0) {
                        m_stClientPlayers[j].pSoldier = ptNode;
                        break;
                    }
                }
            }
        }

        bool bIsRemote = true;
        if (iAppMode != 4) {
            const char* szLocal = nGuiServer_GetLocalPlayerName_007C4920();
            if (szLocal && strcmp(pl.strPlayerName.Get(), szLocal) == 0) {
                bIsRemote = false;
            }
        }

        if (!bIsRemote) {
            nPlayerCtrl_BindLocalSoldier_004842D0(pl.pSoldier);
        }
        if (nRoot_IsA_0040F3F0(ptNode, g_nAudioOrSceneClass30964)) {
            nCamera_AttachTarget_004D6410(ptNode);
        }

        // Resolve spawn position & rotation
        float spawnPos[3] = {0.0f, 0.0f, 0.0f};
        float spawnRot[3] = {0.0f, 0.0f, 0.0f};
        int iSpawnTeam = pl.iTeamIndex;
        if (bIsRemote) {
            void* pFacTbl = nLevel_GetFactionTable_007F2200();
            if (pFacTbl) {
                if (*(int*)((char*)pFacTbl + 0x248) == pl.iFactionId)      iSpawnTeam = 0;
                else if (*(int*)((char*)pFacTbl + 0x24C) == pl.iFactionId) iSpawnTeam = 1;
                else if (*(int*)((char*)pFacTbl + 0x250) == pl.iFactionId) iSpawnTeam = 2;
                else                                                        iSpawnTeam = -1;
            }
        }
        int iSpawnPoint = (iSpawnTeam >= 0 && iSpawnTeam < 2 && pl.cSquadIndex >= 0 && pl.cSquadIndex < 5)
            ? m_aSpawnPoints[iSpawnTeam][pl.cSquadIndex] : 0;

        nLevel_GetSpawnTransform_007F2460(iSpawnTeam, iSpawnPoint, (int)pl.cSlotIndex, spawnPos, spawnRot);
        mblSoldier_SetSpawnPos_0048DD40(ptNode, spawnPos, spawnRot);
        memcpy((char*)ptNode + 0x1E18, spawnPos, sizeof(spawnPos));
        memcpy((char*)ptNode + 0x1E24, spawnRot, sizeof(spawnRot));
        mblSoldier_SetPlayerIndex_0048E010(ptNode, i);

        if (m_bInSession) {
            ((void (*)(nRoot*))vtbl[0xCC / 4])(ptNode);
        }
    }
}
