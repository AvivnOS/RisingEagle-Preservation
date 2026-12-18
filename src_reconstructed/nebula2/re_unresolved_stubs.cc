// Phase 7 Transparent Boundary & Unverified-Thunk Stubs (src_reconstructed/nebula2/re_unresolved_stubs.cc)
// Strictly separated from re_nebula_bridge.cc (which forwards directly to compiled
// vendor/nebuladevice2 objects and boots genuine nKernelServer via nkernel()).
// Generated from exact ld.lld --no-demangle output across 216 object files
// (116 proprietary + 9 custom Nebula2 ext + 90 genuine Nebula2 core + 1 bridge).
// NOTE: Function stubs below are link-closure placeholders only (not safe to call
// across differing calling conventions until reconstructed).
//
// Category counts:
//   EXTERN_DATA_GLOBALS           : 59
//   EXT_D3D9_DSOUND               : 14
//   EXT_HAWKNL                    : 10
//   EXT_KARMA_OPCODE              : 41
//   EXT_OPENAL                    : 15
//   NEBULA2_UNCOMPILED_SUBSYSTEM  : 22
//   UNVERIFIED_PROPRIETARY_THUNK  : 569

#include <cstdint>

// ============================================================================
// Category: EXTERN_DATA_GLOBALS (59 symbols)
// ============================================================================
// (nPhys_GetServerSingleton() moved to EXT_KARMA_OPCODE as a function stub)
alignas(16) unsigned char g_re_stub_data_2[64] asm("__ZN11nGfxServer29SingletonE") = {}; // nGfxServer2::Singleton
alignas(16) unsigned char g_re_stub_data_3[64] asm("__ZN12nSceneServer9SingletonE") = {}; // nSceneServer::Singleton
alignas(16) unsigned char g_re_stub_data_4[64] asm("__ZN13nScriptServer19currentTargetObjectE") = {}; // nScriptServer::currentTargetObject
alignas(16) unsigned char g_re_stub_data_5[64] asm("_g_appState") = {}; // g_appState
alignas(16) unsigned char g_re_stub_data_6[64] asm("_g_bTerrainCompileBakeMode") = {}; // g_bTerrainCompileBakeMode
alignas(16) unsigned char g_re_stub_data_7[64] asm("_g_dResupplyInterval") = {}; // g_dResupplyInterval
alignas(16) unsigned char g_re_stub_data_8[64] asm("_g_dSpiderExpireDefault") = {}; // g_dSpiderExpireDefault
alignas(16) unsigned char g_re_stub_data_9[64] asm("_g_dSpiderFadeWindow") = {}; // g_dSpiderFadeWindow
alignas(16) unsigned char g_re_stub_data_10[64] asm("_g_dSpiderHackFadeDelay") = {}; // g_dSpiderHackFadeDelay
alignas(16) unsigned char g_re_stub_data_11[64] asm("_g_dStanceLerpFast") = {}; // g_dStanceLerpFast
alignas(16) unsigned char g_re_stub_data_12[64] asm("_g_dStanceLerpSlow") = {}; // g_dStanceLerpSlow
alignas(16) unsigned char g_re_stub_data_13[64] asm("_g_dWeaponShotExpireDefault") = {}; // g_dWeaponShotExpireDefault
alignas(16) unsigned char g_re_stub_data_14[64] asm("_g_fAirburstArmDist") = {}; // g_fAirburstArmDist
alignas(16) unsigned char g_re_stub_data_15[64] asm("_g_fGrenadeArmDist") = {}; // g_fGrenadeArmDist
alignas(16) unsigned char g_re_stub_data_16[64] asm("_g_fGrenadeBounceDamp") = {}; // g_fGrenadeBounceDamp
alignas(16) unsigned char g_re_stub_data_17[64] asm("_g_fSupportDropAltitude") = {}; // g_fSupportDropAltitude
alignas(16) unsigned char g_re_stub_data_18[64] asm("_g_fSupportGravityAccel") = {}; // g_fSupportGravityAccel
alignas(16) unsigned char g_re_stub_data_19[64] asm("_g_fSupportSoundScaleY") = {}; // g_fSupportSoundScaleY
alignas(16) unsigned char g_re_stub_data_20[64] asm("_g_iCurrentNetPacketIndex") = {}; // g_iCurrentNetPacketIndex
alignas(16) unsigned char g_re_stub_data_21[64] asm("_g_iTerrainCompileCounter") = {}; // g_iTerrainCompileCounter
alignas(16) unsigned char g_re_stub_data_22[64] asm("_g_iTerrainCompileVerts") = {}; // g_iTerrainCompileVerts
alignas(16) float g_re_stub_data_23[16] asm("_g_matEntityIdentity") = {1,0,0,0, 0,1,0,0, 0,0,1,0, 0,0,0,1}; // g_matEntityIdentity
alignas(16) float g_re_stub_data_24[16] asm("_g_matIdentity4x4") = {1,0,0,0, 0,1,0,0, 0,0,1,0, 0,0,0,1}; // g_matIdentity4x4
alignas(16) float g_re_stub_data_25[16] asm("_g_matIdentity_009F2148") = {1,0,0,0, 0,1,0,0, 0,0,1,0, 0,0,0,1}; // g_matIdentity_009F2148
alignas(16) float g_re_stub_data_26[16] asm("_g_matIdentity_009F21B0") = {1,0,0,0, 0,1,0,0, 0,0,1,0, 0,0,0,1}; // g_matIdentity_009F21B0
alignas(16) float g_re_stub_data_27[16] asm("_g_matIdentity_009F3890") = {1,0,0,0, 0,1,0,0, 0,0,1,0, 0,0,0,1}; // g_matIdentity_009F3890
alignas(16) float g_re_stub_data_28[16] asm("_g_matIdentity_009F3A80") = {1,0,0,0, 0,1,0,0, 0,0,1,0, 0,0,0,1}; // g_matIdentity_009F3A80
alignas(16) float g_re_stub_data_29[16] asm("_g_matTurretIdentity") = {1,0,0,0, 0,1,0,0, 0,0,1,0, 0,0,0,1}; // g_matTurretIdentity
alignas(16) unsigned char g_re_stub_data_30[64] asm("_g_nAnimationServer") = {}; // g_nAnimationServer
alignas(16) unsigned char g_re_stub_data_31[64] asm("_g_nApp") = {}; // g_nApp
alignas(16) unsigned char g_re_stub_data_32[64] asm("_g_nAudioOrSceneClass30964") = {}; // g_nAudioOrSceneClass30964
alignas(16) unsigned char g_re_stub_data_33[64] asm("_g_nAudioServer3") = {}; // g_nAudioServer3
alignas(16) unsigned char g_re_stub_data_34[64] asm("_g_nGameModeState") = {}; // g_nGameModeState
alignas(16) unsigned char g_re_stub_data_35[64] asm("_g_nGameServer") = {}; // g_nGameServer
alignas(16) unsigned char g_re_stub_data_36[64] asm("_g_nGameServerInstance") = {}; // g_nGameServerInstance
alignas(16) unsigned char g_re_stub_data_37[64] asm("_g_nGameServerPtr") = {}; // g_nGameServerPtr
alignas(16) unsigned char g_re_stub_data_38[64] asm("_g_nGfxServer2") = {}; // g_nGfxServer2
alignas(16) unsigned char g_re_stub_data_39[64] asm("_g_nInputOrPlayerCtrl") = {}; // g_nInputOrPlayerCtrl
alignas(16) unsigned char g_re_stub_data_40[64] asm("_g_nNetServer") = {}; // g_nNetServer
alignas(16) unsigned char g_re_stub_data_41[64] asm("_g_nNetServerInstance") = {}; // g_nNetServerInstance
alignas(16) unsigned char g_re_stub_data_42[64] asm("_g_nResourceServer") = {}; // g_nResourceServer
alignas(16) unsigned char g_re_stub_data_43[64] asm("_g_nSettings") = {}; // g_nSettings
alignas(16) unsigned char g_re_stub_data_44[64] asm("_g_nVariableServer") = {}; // g_nVariableServer
alignas(16) unsigned char g_re_stub_data_45[64] asm("_g_netMsgQueueIndex") = {}; // g_netMsgQueueIndex
alignas(16) unsigned char g_re_stub_data_46[64] asm("_g_pDroppedWeaponsRoot") = {}; // g_pDroppedWeaponsRoot
alignas(16) unsigned char g_re_stub_data_47[64] asm("_g_pLocalPlayerHolder") = {}; // g_pLocalPlayerHolder
alignas(16) unsigned char g_re_stub_data_48[64] asm("_g_pPartsClassVE") = {}; // g_pPartsClassVE
alignas(16) unsigned char g_re_stub_data_49[64] asm("_g_pSceneSoldierClass") = {}; // g_pSceneSoldierClass
alignas(16) unsigned char g_re_stub_data_50[64] asm("_g_pShapeNodeClassVE") = {}; // g_pShapeNodeClassVE
alignas(16) unsigned char g_re_stub_data_51[64] asm("_g_pSoldierClassVE") = {}; // g_pSoldierClassVE
alignas(16) unsigned char g_re_stub_data_52[64] asm("_g_pTerrainFallOffData") = {}; // g_pTerrainFallOffData
alignas(16) unsigned char g_re_stub_data_53[64] asm("_g_pTerrainSelectedData") = {}; // g_pTerrainSelectedData
alignas(16) unsigned char g_re_stub_data_54[64] asm("_g_pTransformNodeClass") = {}; // g_pTransformNodeClass
alignas(16) unsigned char g_re_stub_data_55[64] asm("_g_pTurretClassHack") = {}; // g_pTurretClassHack
alignas(16) unsigned char g_re_stub_data_56[64] asm("_g_pVarName_Alpha") = {}; // g_pVarName_Alpha
alignas(16) unsigned char g_re_stub_data_57[64] asm("_g_szPaintCanvasName") = {}; // g_szPaintCanvasName
alignas(16) unsigned char g_re_stub_data_58[64] asm("_g_szSecurityGridName") = {}; // g_szSecurityGridName
alignas(16) unsigned char g_re_stub_data_59[64] asm("_g_usvrSingletonProbe") = {}; // g_usvrSingletonProbe
alignas(16) unsigned char g_re_stub_data_60[64] asm("_g_worldCfg") = {}; // g_worldCfg

// ============================================================================
// Category: EXT_D3D9_DSOUND (14 symbols)
// ============================================================================
extern "C" uintptr_t __attribute__((stdcall)) re_stub_fn_61(uintptr_t) asm("_Direct3DCreate9@4"); // Direct3DCreate9@4
uintptr_t __attribute__((stdcall)) re_stub_fn_61(uintptr_t) { return 0; }
extern "C" uintptr_t __attribute__((stdcall)) re_stub_fn_62(uintptr_t, uintptr_t, uintptr_t) asm("_DirectSoundCreate8@12"); // DirectSoundCreate8@12
uintptr_t __attribute__((stdcall)) re_stub_fn_62(uintptr_t, uintptr_t, uintptr_t) { return 0; }
extern "C" uintptr_t __attribute__((stdcall)) re_stub_fn_63(uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t) asm("__Z20D3DXCreateTexture_REPvjjjjjjPS_@32"); // D3DXCreateTexture_RE(void*, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int, void**)@32
uintptr_t __attribute__((stdcall)) re_stub_fn_63(uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t) { return 0; }
extern "C" uintptr_t __attribute__((stdcall)) re_stub_fn_64(uintptr_t, uintptr_t, uintptr_t, uintptr_t) asm("__Z20D3DXFilterTexture_REPvS_jj@16"); // D3DXFilterTexture_RE(void*, void*, unsigned int, unsigned int)@16
uintptr_t __attribute__((stdcall)) re_stub_fn_64(uintptr_t, uintptr_t, uintptr_t, uintptr_t) { return 0; }
extern "C" uintptr_t re_stub_fn_65() asm("__Z26nGfxServer2_GetAA_0041AAB0v"); // nGfxServer2_GetAA_0041AAB0()
uintptr_t re_stub_fn_65() { return 0; }
extern "C" uintptr_t re_stub_fn_66() asm("__Z26nGfxServer2_SetAA_0041B110i"); // nGfxServer2_SetAA_0041B110(int)
uintptr_t re_stub_fn_66() { return 0; }
extern "C" uintptr_t re_stub_fn_67() asm("__Z28nGfxServer2_ApplyAA_0041B160i"); // nGfxServer2_ApplyAA_0041B160(int)
uintptr_t re_stub_fn_67() { return 0; }
extern "C" uintptr_t re_stub_fn_68() asm("__Z28nGfxServer2_ApplyDisplayModePvS_"); // nGfxServer2_ApplyDisplayMode(void*, void*)
uintptr_t re_stub_fn_68() { return 0; }
extern "C" uintptr_t __attribute__((stdcall)) re_stub_fn_69(uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t) asm("__Z29D3DXLoadSurfaceFromSurface_REPvS_S_S_S_S_jj@32"); // D3DXLoadSurfaceFromSurface_RE(void*, void*, void*, void*, void*, void*, unsigned int, unsigned int)@32
uintptr_t __attribute__((stdcall)) re_stub_fn_69(uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t) { return 0; }
extern "C" uintptr_t re_stub_fn_70() asm("__Z31nGfxServer2_SetRefresh_00517A00c"); // nGfxServer2_SetRefresh_00517A00(char)
uintptr_t re_stub_fn_70() { return 0; }
extern "C" uintptr_t re_stub_fn_71() asm("__Z35nGfxServer2_NewFont_007C4450_HelperPvPKcPK12nGuiFontDesc"); // nGfxServer2_NewFont_007C4450_Helper(void*, char const*, nGuiFontDesc const*)
uintptr_t re_stub_fn_71() { return 0; }
extern "C" uintptr_t re_stub_fn_72() asm("__Z37nGfxServer2_SetCursor_007D2DF0_HelperPvS_"); // nGfxServer2_SetCursor_007D2DF0_Helper(void*, void*)
uintptr_t re_stub_fn_72() { return 0; }
extern "C" uintptr_t re_stub_fn_73() asm("__Z38nGfxServer2_NewTexture_007E2C00_HelperPKc"); // nGfxServer2_NewTexture_007E2C00_Helper(char const*)
uintptr_t re_stub_fn_73() { return 0; }
extern "C" uintptr_t re_stub_fn_74() asm("__Z40nD3D9Server_GetMultiSampleCount_0041AAB0v"); // nD3D9Server_GetMultiSampleCount_0041AAB0()
uintptr_t re_stub_fn_74() { return 0; }

// ============================================================================
// Category: EXT_HAWKNL (10 symbols)
// ============================================================================
extern "C" uintptr_t re_stub_fn_75() asm("__Z10nl_SendRawiPKvi"); // nl_SendRaw(int, void const*, int)
uintptr_t re_stub_fn_75() { return 0; }
extern "C" uintptr_t re_stub_fn_76() asm("__Z11nl_AddrPorti"); // nl_AddrPort(int)
uintptr_t re_stub_fn_76() { return 0; }
extern "C" uintptr_t re_stub_fn_77() asm("__Z11nl_CopyAddriPv"); // nl_CopyAddr(int, void*)
uintptr_t re_stub_fn_77() { return 0; }
extern "C" uintptr_t re_stub_fn_78() asm("__Z12nl_ConnectExiPvPKcS1_tiS_i"); // nl_ConnectEx(int, void*, char const*, char const*, unsigned short, int, void*, int)
uintptr_t re_stub_fn_78() { return 0; }
extern "C" uintptr_t re_stub_fn_79() asm("__Z15nl_AddrToStringiii"); // nl_AddrToString(int, int, int)
uintptr_t re_stub_fn_79() { return 0; }
extern "C" uintptr_t re_stub_fn_80() asm("__Z7nl_OpenPiPKc"); // nl_Open(int*, char const*)
uintptr_t re_stub_fn_80() { return 0; }
extern "C" uintptr_t re_stub_fn_81() asm("__Z8nl_Closei"); // nl_Close(int)
uintptr_t re_stub_fn_81() { return 0; }
extern "C" uintptr_t re_stub_fn_82() asm("__Z8nl_Statei"); // nl_State(int)
uintptr_t re_stub_fn_82() { return 0; }
extern "C" uintptr_t re_stub_fn_83() asm("__Z8nl_Writeiiii"); // nl_Write(int, int, int, int)
uintptr_t re_stub_fn_83() { return 0; }
extern "C" uintptr_t re_stub_fn_84() asm("__Z9nl_AddrOfi"); // nl_AddrOf(int)
uintptr_t re_stub_fn_84() { return 0; }

// ============================================================================
// Category: EXT_KARMA_OPCODE (41 symbols)
// ============================================================================
extern "C" uintptr_t re_stub_fn_phys_singleton() asm("__Z24nPhys_GetServerSingletonv"); // nPhys_GetServerSingleton()
uintptr_t re_stub_fn_phys_singleton() { return 0; }
extern "C" uintptr_t re_stub_fn_85() asm("__Z16nPhys_AttachBodyPv"); // nPhys_AttachBody(void*)
uintptr_t re_stub_fn_85() { return 0; }
extern "C" uintptr_t re_stub_fn_86() asm("__Z18nPhys_GetGeomGroupi"); // nPhys_GetGeomGroup(int)
uintptr_t re_stub_fn_86() { return 0; }
extern "C" uintptr_t re_stub_fn_87() asm("__Z18nPhys_GetRigidBodyPv"); // nPhys_GetRigidBody(void*)
uintptr_t re_stub_fn_87() { return 0; }
extern "C" uintptr_t re_stub_fn_88() asm("__Z20nPhys_AddBodyToSpacePvS_i"); // nPhys_AddBodyToSpace(void*, void*, int)
uintptr_t re_stub_fn_88() { return 0; }
extern "C" uintptr_t re_stub_fn_89() asm("__Z21McdBoxCreate_00852C10Pvfff"); // McdBoxCreate_00852C10(void*, float, float, float)
uintptr_t re_stub_fn_89() { return 0; }
extern "C" uintptr_t re_stub_fn_90() asm("__Z21nPhys_GetGeomUserDatai"); // nPhys_GetGeomUserData(int)
uintptr_t re_stub_fn_90() { return 0; }
extern "C" uintptr_t re_stub_fn_91() asm("__Z21nPhys_GetMaterialPairPvii"); // nPhys_GetMaterialPair(void*, int, int)
uintptr_t re_stub_fn_91() { return 0; }
extern "C" uintptr_t re_stub_fn_92() asm("__Z22McdEvalImpact_00850960PvfS_"); // McdEvalImpact_00850960(void*, float, void*)
uintptr_t re_stub_fn_92() { return 0; }
extern "C" uintptr_t re_stub_fn_93() asm("__Z22nPhys_DisableRigidBodyPv"); // nPhys_DisableRigidBody(void*)
uintptr_t re_stub_fn_93() { return 0; }
extern "C" uintptr_t re_stub_fn_94() asm("__Z22nPhys_GetBodyTransformPv"); // nPhys_GetBodyTransform(void*)
uintptr_t re_stub_fn_94() { return 0; }
extern "C" uintptr_t re_stub_fn_95() asm("__Z23McdModelCreate_0084E0A0Pv"); // McdModelCreate_0084E0A0(void*)
uintptr_t re_stub_fn_95() { return 0; }
extern "C" uintptr_t re_stub_fn_96() asm("__Z23McdModelUpdate_0084E250Pv"); // McdModelUpdate_0084E250(void*)
uintptr_t re_stub_fn_96() { return 0; }
extern "C" uintptr_t re_stub_fn_97() asm("__Z23nPhys_GetLinearVelocityPvPf"); // nPhys_GetLinearVelocity(void*, float*)
uintptr_t re_stub_fn_97() { return 0; }
extern "C" uintptr_t re_stub_fn_98() asm("__Z23nPhys_GetModelTransformPv"); // nPhys_GetModelTransform(void*)
uintptr_t re_stub_fn_98() { return 0; }
extern "C" uintptr_t re_stub_fn_99() asm("__Z23nPhys_IgnoreContactPairii"); // nPhys_IgnoreContactPair(int, int)
uintptr_t re_stub_fn_99() { return 0; }
extern "C" uintptr_t re_stub_fn_100() asm("__Z23nPhys_SetCollisionGroupPvj"); // nPhys_SetCollisionGroup(void*, unsigned int)
uintptr_t re_stub_fn_100() { return 0; }
extern "C" uintptr_t re_stub_fn_101() asm("__Z23nPhys_SetLinearVelocityPvfff"); // nPhys_SetLinearVelocity(void*, float, float, float)
uintptr_t re_stub_fn_101() { return 0; }
extern "C" uintptr_t re_stub_fn_102() asm("__Z24McdModelGetGeom_0084E3D0PvPfS0_"); // McdModelGetGeom_0084E3D0(void*, float*, float*)
uintptr_t re_stub_fn_102() { return 0; }
extern "C" uintptr_t re_stub_fn_103() asm("__Z24McdModelSetBody_0088F420PvS_"); // McdModelSetBody_0088F420(void*, void*)
uintptr_t re_stub_fn_103() { return 0; }
extern "C" uintptr_t re_stub_fn_104() asm("__Z24nPhys_FindBodyInInstancePvPKc"); // nPhys_FindBodyInInstance(void*, char const*)
uintptr_t re_stub_fn_104() { return 0; }
extern "C" uintptr_t re_stub_fn_105() asm("__Z24nPhys_SetBodyOrientationPvS_"); // nPhys_SetBodyOrientation(void*, void*)
uintptr_t re_stub_fn_105() { return 0; }
extern "C" uintptr_t re_stub_fn_106() asm("__Z25McdSpaceGetPairs_0084C6C0PvS_S_"); // McdSpaceGetPairs_0084C6C0(void*, void*, void*)
uintptr_t re_stub_fn_106() { return 0; }
extern "C" uintptr_t re_stub_fn_107() asm("__Z25McdTriListCreate_00852240PvPKfS1_S_S_"); // McdTriListCreate_00852240(void*, float const*, float const*, void*, void*)
uintptr_t re_stub_fn_107() { return 0; }
extern "C" uintptr_t re_stub_fn_108() asm("__Z25McdTriListUpdate_008522E0PvS_Pf"); // McdTriListUpdate_008522E0(void*, void*, float*)
uintptr_t re_stub_fn_108() { return 0; }
extern "C" uintptr_t re_stub_fn_109() asm("__Z25nPhys_RemoveBodyFromSpacePv"); // nPhys_RemoveBodyFromSpace(void*)
uintptr_t re_stub_fn_109() { return 0; }
extern "C" uintptr_t re_stub_fn_110() asm("__Z26McdModelPairReset_00850B20Pv"); // McdModelPairReset_00850B20(void*)
uintptr_t re_stub_fn_110() { return 0; }
extern "C" uintptr_t re_stub_fn_111() asm("__Z26McdSpaceUpdateAll_0084C670Pvf"); // McdSpaceUpdateAll_0084C670(void*, float)
uintptr_t re_stub_fn_111() { return 0; }
extern "C" uintptr_t re_stub_fn_112() asm("__Z26nPhys_SetBounceRestitutionPvf"); // nPhys_SetBounceRestitution(void*, float)
uintptr_t re_stub_fn_112() { return 0; }
extern "C" uintptr_t re_stub_fn_113() asm("__Z27McdAggregateCreate_0084E840Pvi"); // McdAggregateCreate_0084E840(void*, int)
uintptr_t re_stub_fn_113() { return 0; }
extern "C" uintptr_t re_stub_fn_114() asm("__Z28McdModelGetUserData_0084E3C0Pv"); // McdModelGetUserData_0084E3C0(void*)
uintptr_t re_stub_fn_114() { return 0; }
extern "C" uintptr_t re_stub_fn_115() asm("__Z28McdModelSetUserData_0084E3B0PvS_"); // McdModelSetUserData_0084E3B0(void*, void*)
uintptr_t re_stub_fn_115() { return 0; }
extern "C" uintptr_t re_stub_fn_116() asm("__Z28McdSpaceCommitModel_0084C610Pv"); // McdSpaceCommitModel_0084C610(void*)
uintptr_t re_stub_fn_116() { return 0; }
extern "C" uintptr_t re_stub_fn_117() asm("__Z28McdSpaceDisablePair_0084C760PvS_"); // McdSpaceDisablePair_0084C760(void*, void*)
uintptr_t re_stub_fn_117() { return 0; }
extern "C" uintptr_t re_stub_fn_118() asm("__Z28McdSpaceFreezeModel_0084C630Pv"); // McdSpaceFreezeModel_0084C630(void*)
uintptr_t re_stub_fn_118() { return 0; }
extern "C" uintptr_t re_stub_fn_119() asm("__Z28McdSpaceInsertModel_0084C510PvS_i"); // McdSpaceInsertModel_0084C510(void*, void*, int)
uintptr_t re_stub_fn_119() { return 0; }
extern "C" uintptr_t re_stub_fn_120() asm("__Z28McdSpaceUpdateModel_0084C5E0Pv"); // McdSpaceUpdateModel_0084C5E0(void*)
uintptr_t re_stub_fn_120() { return 0; }
extern "C" uintptr_t re_stub_fn_121() asm("__Z29McdSpacePairIterInit_00851100Pv"); // McdSpacePairIterInit_00851100(void*)
uintptr_t re_stub_fn_121() { return 0; }
extern "C" uintptr_t re_stub_fn_122() asm("__Z31McdAggregateAddElement_0084E950PvS_PKf"); // McdAggregateAddElement_0084E950(void*, void*, float const*)
uintptr_t re_stub_fn_122() { return 0; }
extern "C" uintptr_t re_stub_fn_123() asm("__Z32McdModelSetTransformPtr_0084E360PvPKv"); // McdModelSetTransformPtr_0084E360(void*, void const*)
uintptr_t re_stub_fn_123() { return 0; }
extern "C" uintptr_t re_stub_fn_124() asm("__Z33McdFrameworkDestroyGeoms_00851450Pv"); // McdFrameworkDestroyGeoms_00851450(void*)
uintptr_t re_stub_fn_124() { return 0; }

// ============================================================================
// Category: EXT_OPENAL (15 symbols)
// ============================================================================
extern "C" uintptr_t re_stub_fn_125() asm("_alDistanceModel"); // alDistanceModel
uintptr_t re_stub_fn_125() { return 0; }
extern "C" uintptr_t re_stub_fn_126() asm("_alGetError"); // alGetError
uintptr_t re_stub_fn_126() { return 0; }
extern "C" uintptr_t re_stub_fn_127() asm("_alGetSourcef"); // alGetSourcef
uintptr_t re_stub_fn_127() { return 0; }
extern "C" uintptr_t re_stub_fn_128() asm("_alGetSourcefv"); // alGetSourcefv
uintptr_t re_stub_fn_128() { return 0; }
extern "C" uintptr_t re_stub_fn_129() asm("_alGetSourcei"); // alGetSourcei
uintptr_t re_stub_fn_129() { return 0; }
extern "C" uintptr_t re_stub_fn_130() asm("_alcCloseDevice"); // alcCloseDevice
uintptr_t re_stub_fn_130() { return 0; }
extern "C" uintptr_t re_stub_fn_131() asm("_alcCreateContext"); // alcCreateContext
uintptr_t re_stub_fn_131() { return 0; }
extern "C" uintptr_t re_stub_fn_132() asm("_alcDestroyContext"); // alcDestroyContext
uintptr_t re_stub_fn_132() { return 0; }
extern "C" uintptr_t re_stub_fn_133() asm("_alcGetContextsDevice"); // alcGetContextsDevice
uintptr_t re_stub_fn_133() { return 0; }
extern "C" uintptr_t re_stub_fn_134() asm("_alcGetCurrentContext"); // alcGetCurrentContext
uintptr_t re_stub_fn_134() { return 0; }
extern "C" uintptr_t re_stub_fn_135() asm("_alcGetError"); // alcGetError
uintptr_t re_stub_fn_135() { return 0; }
extern "C" uintptr_t re_stub_fn_136() asm("_alcGetString"); // alcGetString
uintptr_t re_stub_fn_136() { return 0; }
extern "C" uintptr_t re_stub_fn_137() asm("_alcIsExtensionPresent"); // alcIsExtensionPresent
uintptr_t re_stub_fn_137() { return 0; }
extern "C" uintptr_t re_stub_fn_138() asm("_alcMakeContextCurrent"); // alcMakeContextCurrent
uintptr_t re_stub_fn_138() { return 0; }
extern "C" uintptr_t re_stub_fn_139() asm("_alcOpenDevice"); // alcOpenDevice
uintptr_t re_stub_fn_139() { return 0; }

// ============================================================================
// Category: NEBULA2_UNCOMPILED_SUBSYSTEM (22 symbols)
// ============================================================================
extern "C" uintptr_t re_stub_fn_140() asm("__Z19nAudio_StopInstancePv"); // nAudio_StopInstance(void*)
uintptr_t re_stub_fn_140() { return 0; }
extern "C" uintptr_t re_stub_fn_141() asm("__Z21nAudio_GetSourceStatePv"); // nAudio_GetSourceState(void*)
uintptr_t re_stub_fn_141() { return 0; }
extern "C" uintptr_t re_stub_fn_142() asm("__Z22nAudio_Play3D_00803D90PviiPKfS1_"); // nAudio_Play3D_00803D90(void*, int, int, float const*, float const*)
uintptr_t re_stub_fn_142() { return 0; }
extern "C" uintptr_t re_stub_fn_143() asm("__Z23nAudio_RegisterInstancePv"); // nAudio_RegisterInstance(void*)
uintptr_t re_stub_fn_143() { return 0; }
extern "C" uintptr_t re_stub_fn_144() asm("__Z24nScene_GetAttachShapeRefP15mblSpiderChargei"); // nScene_GetAttachShapeRef(mblSpiderCharge*, int)
uintptr_t re_stub_fn_144() { return 0; }
extern "C" uintptr_t re_stub_fn_145() asm("__Z24nScene_GetBreakableClassv"); // nScene_GetBreakableClass()
uintptr_t re_stub_fn_145() { return 0; }
extern "C" uintptr_t re_stub_fn_146() asm("__Z26nSceneNode_Attach_0051DCA0P8re_nRootPvS1_"); // nSceneNode_Attach_0051DCA0(re_nRoot*, void*, void*)
uintptr_t re_stub_fn_146() { return 0; }
extern "C" uintptr_t re_stub_fn_147() asm("__Z26nSceneNode_Attach_0051E6E0P8re_nRoot"); // nSceneNode_Attach_0051E6E0(re_nRoot*)
uintptr_t re_stub_fn_147() { return 0; }
extern "C" uintptr_t re_stub_fn_148() asm("__Z26nSceneNode_Detach_0051DB80P8re_nRoot"); // nSceneNode_Detach_0051DB80(re_nRoot*)
uintptr_t re_stub_fn_148() { return 0; }
extern "C" uintptr_t re_stub_fn_149() asm("__Z27nAudioServer3_Open_00532650P13nAudioServer3"); // nAudioServer3_Open_00532650(nAudioServer3*)
uintptr_t re_stub_fn_149() { return 0; }
extern "C" uintptr_t re_stub_fn_150() asm("__Z27nParticle_SetTimer_004735E0P8re_nRootd"); // nParticle_SetTimer_004735E0(re_nRoot*, double)
uintptr_t re_stub_fn_150() { return 0; }
extern "C" uintptr_t re_stub_fn_151() asm("__Z28nAudioServer3_Close_00532680P13nAudioServer3"); // nAudioServer3_Close_00532680(nAudioServer3*)
uintptr_t re_stub_fn_151() { return 0; }
extern "C" uintptr_t re_stub_fn_152() asm("__Z28nParticle_InitLayed_00473570P8re_nRoot"); // nParticle_InitLayed_00473570(re_nRoot*)
uintptr_t re_stub_fn_152() { return 0; }
extern "C" uintptr_t re_stub_fn_153() asm("__Z30nScene_ApplyVariables_00422DA0v"); // nScene_ApplyVariables_00422DA0()
uintptr_t re_stub_fn_153() { return 0; }
extern "C" uintptr_t re_stub_fn_154() asm("__Z30nScene_UpdateVariable_004230D0if"); // nScene_UpdateVariable_004230D0(int, float)
uintptr_t re_stub_fn_154() { return 0; }
extern "C" uintptr_t re_stub_fn_155() asm("__Z31nInputServer_GetButton_005416E0PKc"); // nInputServer_GetButton_005416E0(char const*)
uintptr_t re_stub_fn_155() { return 0; }
extern "C" uintptr_t re_stub_fn_156() asm("__Z32nMaterialNode_ReloadTex_00500280v"); // nMaterialNode_ReloadTex_00500280()
uintptr_t re_stub_fn_156() { return 0; }
extern "C" uintptr_t re_stub_fn_157() asm("__Z32nParticle_ActivateLayed_00471CE0P8re_nRoot"); // nParticle_ActivateLayed_00471CE0(re_nRoot*)
uintptr_t re_stub_fn_157() { return 0; }
extern "C" uintptr_t re_stub_fn_158() asm("__Z33nMaterialNode_SetTexture_005007B0iPKc"); // nMaterialNode_SetTexture_005007B0(int, char const*)
uintptr_t re_stub_fn_158() { return 0; }
extern "C" uintptr_t re_stub_fn_159() asm("__Z33nSceneNode_LoadResources_0051DAA0P8re_nRoot"); // nSceneNode_LoadResources_0051DAA0(re_nRoot*)
uintptr_t re_stub_fn_159() { return 0; }
extern "C" uintptr_t re_stub_fn_160() asm("__ZN12nInputServer10FirstEventEv"); // nInputServer::FirstEvent()
uintptr_t re_stub_fn_160() { return 0; }
extern "C" uintptr_t re_stub_fn_161() asm("__ZN12nInputServer9NextEventEP11nInputEvent"); // nInputServer::NextEvent(nInputEvent*)
uintptr_t re_stub_fn_161() { return 0; }

// ============================================================================
// Category: UNVERIFIED_PROPRIETARY_THUNK (569 symbols)
// ============================================================================
extern "C" uintptr_t re_stub_fn_162() asm("__Z10AuthReauthPKvii"); // AuthReauth(void const*, int, int)
uintptr_t re_stub_fn_162() { return 0; }
extern "C" uintptr_t re_stub_fn_163() asm("__Z10AuthVerifyPcPKvii"); // AuthVerify(char*, void const*, int, int)
uintptr_t re_stub_fn_163() { return 0; }
extern "C" uintptr_t re_stub_fn_164() asm("__Z10GenAuthKeyi"); // GenAuthKey(int)
uintptr_t re_stub_fn_164() { return 0; }
extern "C" uintptr_t re_stub_fn_165() asm("__Z10PeerRemoveP8nNetNodei"); // PeerRemove(nNetNode*, int)
uintptr_t re_stub_fn_165() { return 0; }
extern "C" uintptr_t re_stub_fn_166() asm("__Z10SendPacketPKviiii"); // SendPacket(void const*, int, int, int, int)
uintptr_t re_stub_fn_166() { return 0; }
extern "C" uintptr_t re_stub_fn_167() asm("__Z13ConnArrayGrowP8nNetNodei"); // ConnArrayGrow(nNetNode*, int)
uintptr_t re_stub_fn_167() { return 0; }
extern "C" uintptr_t re_stub_fn_168() asm("__Z14nNetEvent_FreePv"); // nNetEvent_Free(void*)
uintptr_t re_stub_fn_168() { return 0; }
extern "C" uintptr_t re_stub_fn_169() asm("__Z14nNetEvent_InitPv"); // nNetEvent_Init(void*)
uintptr_t re_stub_fn_169() { return 0; }
extern "C" uintptr_t re_stub_fn_170() asm("__Z14nNetEvent_PackPv"); // nNetEvent_Pack(void*)
uintptr_t re_stub_fn_170() { return 0; }
extern "C" uintptr_t re_stub_fn_171() asm("__Z14nNvx2_SaveFilePvPKc"); // nNvx2_SaveFile(void*, char const*)
uintptr_t re_stub_fn_171() { return 0; }
extern "C" uintptr_t re_stub_fn_172() asm("__Z15NetMsgArrayGrowPvi"); // NetMsgArrayGrow(void*, int)
uintptr_t re_stub_fn_172() { return 0; }
extern "C" uintptr_t re_stub_fn_173() asm("__Z15nNet_SendPacketPviiii"); // nNet_SendPacket(void*, int, int, int, int)
uintptr_t re_stub_fn_173() { return 0; }
extern "C" uintptr_t re_stub_fn_174() asm("__Z15nNvx2_EndExportv"); // nNvx2_EndExport()
uintptr_t re_stub_fn_174() { return 0; }
extern "C" uintptr_t re_stub_fn_175() asm("__Z16nWeaponMode_CopyP15sWeaponFireModePKS_"); // nWeaponMode_Copy(sWeaponFireMode*, sWeaponFireMode const*)
uintptr_t re_stub_fn_175() { return 0; }
extern "C" uintptr_t re_stub_fn_176() asm("__Z16nWeaponMode_InitP15sWeaponFireMode"); // nWeaponMode_Init(sWeaponFireMode*)
uintptr_t re_stub_fn_176() { return 0; }
extern "C" uintptr_t re_stub_fn_177() asm("__Z16n_error_004038D0PKcz"); // n_error_004038D0(char const*, ...)
uintptr_t re_stub_fn_177() { return 0; }
extern "C" uintptr_t re_stub_fn_178() asm("__Z17nEntity_IsOfClassPvS_"); // nEntity_IsOfClass(void*, void*)
uintptr_t re_stub_fn_178() { return 0; }
extern "C" uintptr_t re_stub_fn_179() asm("__Z17nNvx2_BeginExporti"); // nNvx2_BeginExport(int)
uintptr_t re_stub_fn_179() { return 0; }
extern "C" uintptr_t re_stub_fn_180() asm("__Z17nOctree_ConfigurePv"); // nOctree_Configure(void*)
uintptr_t re_stub_fn_180() { return 0; }
extern "C" uintptr_t re_stub_fn_181() asm("__Z17nParts_UnloadBaseP8mblParts"); // nParts_UnloadBase(mblParts*)
uintptr_t re_stub_fn_181() { return 0; }
extern "C" uintptr_t re_stub_fn_182() asm("__Z17nTerrain_InitSubAP11TerrainNode"); // nTerrain_InitSubA(TerrainNode*)
uintptr_t re_stub_fn_182() { return 0; }
extern "C" uintptr_t re_stub_fn_183() asm("__Z17nTerrain_InitSubBP11TerrainNode"); // nTerrain_InitSubB(TerrainNode*)
uintptr_t re_stub_fn_183() { return 0; }
extern "C" uintptr_t re_stub_fn_184() asm("__Z17nTerrain_InitSubCP11TerrainNode"); // nTerrain_InitSubC(TerrainNode*)
uintptr_t re_stub_fn_184() { return 0; }
extern "C" uintptr_t re_stub_fn_185() asm("__Z17nTurret_GoOfflineP9mblTurret"); // nTurret_GoOffline(mblTurret*)
uintptr_t re_stub_fn_185() { return 0; }
extern "C" uintptr_t re_stub_fn_186() asm("__Z17nTurret_SetFiringP9mblTurretb"); // nTurret_SetFiring(mblTurret*, bool)
uintptr_t re_stub_fn_186() { return 0; }
extern "C" uintptr_t re_stub_fn_187() asm("__Z18nParts_DestroyBaseP8mblParts"); // nParts_DestroyBase(mblParts*)
uintptr_t re_stub_fn_187() { return 0; }
extern "C" uintptr_t re_stub_fn_188() asm("__Z18nRoot_IsA_0040F3F0P8re_nRootPv"); // nRoot_IsA_0040F3F0(re_nRoot*, void*)
uintptr_t re_stub_fn_188() { return 0; }
extern "C" uintptr_t re_stub_fn_189() asm("__Z18nSoldier_GetCamKeyP10mblSoldieri"); // nSoldier_GetCamKey(mblSoldier*, int)
uintptr_t re_stub_fn_189() { return 0; }
extern "C" uintptr_t re_stub_fn_190() asm("__Z18nWeapon_IsSemiAutoP9mblWeaponi"); // nWeapon_IsSemiAuto(mblWeapon*, int)
uintptr_t re_stub_fn_190() { return 0; }
extern "C" uintptr_t re_stub_fn_191() asm("__Z19CallSendLoadRequestiPKc"); // CallSendLoadRequest(int, char const*)
uintptr_t re_stub_fn_191() { return 0; }
extern "C" uintptr_t re_stub_fn_192() asm("__Z19nHud_Reset_004802F0v"); // nHud_Reset_004802F0()
uintptr_t re_stub_fn_192() { return 0; }
extern "C" uintptr_t re_stub_fn_193() asm("__Z19nTurret_StartPatrolP9mblTurretd"); // nTurret_StartPatrol(mblTurret*, double)
uintptr_t re_stub_fn_193() { return 0; }
extern "C" uintptr_t re_stub_fn_194() asm("__Z19nWeaponMode_DestroyP15sWeaponFireMode"); // nWeaponMode_Destroy(sWeaponFireMode*)
uintptr_t re_stub_fn_194() { return 0; }
extern "C" uintptr_t re_stub_fn_195() asm("__Z19nWeapon_GetFullPathPvP4NStr"); // nWeapon_GetFullPath(void*, NStr*)
uintptr_t re_stub_fn_195() { return 0; }
extern "C" uintptr_t re_stub_fn_196() asm("__Z19n_ResolveHomeAssignPKcPci"); // n_ResolveHomeAssign(char const*, char*, int)
uintptr_t re_stub_fn_196() { return 0; }
extern "C" uintptr_t re_stub_fn_197() asm("__Z20nArmory_SupportsZoomP9mblArmory"); // nArmory_SupportsZoom(mblArmory*)
uintptr_t re_stub_fn_197() { return 0; }
extern "C" uintptr_t re_stub_fn_198() asm("__Z20nCrowd_GetSelfHandlePv"); // nCrowd_GetSelfHandle(void*)
uintptr_t re_stub_fn_198() { return 0; }
extern "C" uintptr_t re_stub_fn_199() asm("__Z20nDynamic_DestroyBaseP12nDynamicNode"); // nDynamic_DestroyBase(nDynamicNode*)
uintptr_t re_stub_fn_199() { return 0; }
extern "C" uintptr_t re_stub_fn_200() asm("__Z20nHud_Update_00480400P8re_nRooti"); // nHud_Update_00480400(re_nRoot*, int)
uintptr_t re_stub_fn_200() { return 0; }
extern "C" uintptr_t re_stub_fn_201() asm("__Z20nNode_GetNextSiblingPv"); // nNode_GetNextSibling(void*)
uintptr_t re_stub_fn_201() { return 0; }
extern "C" uintptr_t re_stub_fn_202() asm("__Z20nQuat_Slerp_0048C8A0PfPKfS1_f"); // nQuat_Slerp_0048C8A0(float*, float const*, float const*, float)
uintptr_t re_stub_fn_202() { return 0; }
extern "C" uintptr_t re_stub_fn_203() asm("__Z20nRoot_Clone_004093D0P8re_nRootPKc"); // nRoot_Clone_004093D0(re_nRoot*, char const*)
uintptr_t re_stub_fn_203() { return 0; }
extern "C" uintptr_t re_stub_fn_204() asm("__Z20nSpider_GetAnimClockv"); // nSpider_GetAnimClock()
uintptr_t re_stub_fn_204() { return 0; }
extern "C" uintptr_t re_stub_fn_205() asm("__Z20nSpider_StartLegFoldPv"); // nSpider_StartLegFold(void*)
uintptr_t re_stub_fn_205() { return 0; }
extern "C" uintptr_t re_stub_fn_206() asm("__Z20nWeapon_GetAnimClockv"); // nWeapon_GetAnimClock()
uintptr_t re_stub_fn_206() { return 0; }
extern "C" uintptr_t re_stub_fn_207() asm("__Z20nWeapon_GetModeFlagsP9mblWeaponi"); // nWeapon_GetModeFlags(mblWeapon*, int)
uintptr_t re_stub_fn_207() { return 0; }
extern "C" uintptr_t re_stub_fn_208() asm("__Z21MdtWorldStep_0086BF60Pvf"); // MdtWorldStep_0086BF60(void*, float)
uintptr_t re_stub_fn_208() { return 0; }
extern "C" uintptr_t re_stub_fn_209() asm("__Z21nGame_IsClientOrLocalv"); // nGame_IsClientOrLocal()
uintptr_t re_stub_fn_209() { return 0; }
extern "C" uintptr_t re_stub_fn_210() asm("__Z21nParts_CleanupExpiredP8mblParts"); // nParts_CleanupExpired(mblParts*)
uintptr_t re_stub_fn_210() { return 0; }
extern "C" uintptr_t re_stub_fn_211() asm("__Z21nResource_WaitAndLoadPvPKci"); // nResource_WaitAndLoad(void*, char const*, int)
uintptr_t re_stub_fn_211() { return 0; }
extern "C" uintptr_t re_stub_fn_212() asm("__Z21nShape_GetTextureNamePv"); // nShape_GetTextureName(void*)
uintptr_t re_stub_fn_212() { return 0; }
extern "C" uintptr_t re_stub_fn_213() asm("__Z21nSoldier_CopyBodyPosePvS_"); // nSoldier_CopyBodyPose(void*, void*)
uintptr_t re_stub_fn_213() { return 0; }
extern "C" uintptr_t re_stub_fn_214() asm("__Z21nSoldier_InitProfilerPKci"); // nSoldier_InitProfiler(char const*, int)
uintptr_t re_stub_fn_214() { return 0; }
extern "C" uintptr_t re_stub_fn_215() asm("__Z21nSound_CreateOrPlay3DPvPKciS_iii"); // nSound_CreateOrPlay3D(void*, char const*, int, void*, int, int, int)
uintptr_t re_stub_fn_215() { return 0; }
extern "C" uintptr_t re_stub_fn_216() asm("__Z21nTransform_ResetEulerPvPKf"); // nTransform_ResetEuler(void*, float const*)
uintptr_t re_stub_fn_216() { return 0; }
extern "C" uintptr_t re_stub_fn_217() asm("__Z21nVP_SetFlagVisualTeamP15mblVictoryPointi"); // nVP_SetFlagVisualTeam(mblVictoryPoint*, int)
uintptr_t re_stub_fn_217() { return 0; }
extern "C" uintptr_t re_stub_fn_218() asm("__Z21nWeapon_BindAnimModelP9mblWeaponPvi"); // nWeapon_BindAnimModel(mblWeapon*, void*, int)
uintptr_t re_stub_fn_218() { return 0; }
extern "C" uintptr_t re_stub_fn_219() asm("__Z21nWeapon_GetAnimPrefixP9mblWeaponi"); // nWeapon_GetAnimPrefix(mblWeapon*, int)
uintptr_t re_stub_fn_219() { return 0; }
extern "C" uintptr_t re_stub_fn_220() asm("__Z21nWeapon_NeedsResupplyP9mblWeaponi"); // nWeapon_NeedsResupply(mblWeapon*, int)
uintptr_t re_stub_fn_220() { return 0; }
extern "C" uintptr_t re_stub_fn_221() asm("__Z21nWeapon_SetSubPartVisP4NStri"); // nWeapon_SetSubPartVis(NStr*, int)
uintptr_t re_stub_fn_221() { return 0; }
extern "C" uintptr_t re_stub_fn_222() asm("__Z21nWeapon_SyncMagCachesP9mblWeapon"); // nWeapon_SyncMagCaches(mblWeapon*)
uintptr_t re_stub_fn_222() { return 0; }
extern "C" uintptr_t re_stub_fn_223() asm("__Z22nAnimNode_TriggerStartPv"); // nAnimNode_TriggerStart(void*)
uintptr_t re_stub_fn_223() { return 0; }
extern "C" uintptr_t re_stub_fn_224() asm("__Z22nBBox3_Center_004D20E0PvPf"); // nBBox3_Center_004D20E0(void*, float*)
uintptr_t re_stub_fn_224() { return 0; }
extern "C" uintptr_t re_stub_fn_225() asm("__Z22nClass_AddCmd_00409D60PvPKcjS_"); // nClass_AddCmd_00409D60(void*, char const*, unsigned int, void*)
uintptr_t re_stub_fn_225() { return 0; }
extern "C" uintptr_t re_stub_fn_226() asm("__Z22nCrowd_GetLocalSoldierv"); // nCrowd_GetLocalSoldier()
uintptr_t re_stub_fn_226() { return 0; }
extern "C" uintptr_t re_stub_fn_227() asm("__Z22nRoot_GetName_00405A20PK8re_nRoot"); // nRoot_GetName_00405A20(re_nRoot const*)
uintptr_t re_stub_fn_227() { return 0; }
extern "C" uintptr_t re_stub_fn_228() asm("__Z22nSoldier_ConstructBasePv"); // nSoldier_ConstructBase(void*)
uintptr_t re_stub_fn_228() { return 0; }
extern "C" uintptr_t re_stub_fn_229() asm("__Z22nSoldier_GetActiveSlotPv"); // nSoldier_GetActiveSlot(void*)
uintptr_t re_stub_fn_229() { return 0; }
extern "C" uintptr_t re_stub_fn_230() asm("__Z22nSoldier_GetAttachBonePvii"); // nSoldier_GetAttachBone(void*, int, int)
uintptr_t re_stub_fn_230() { return 0; }
extern "C" uintptr_t re_stub_fn_231() asm("__Z22nSoldier_InitSubStructPv"); // nSoldier_InitSubStruct(void*)
uintptr_t re_stub_fn_231() { return 0; }
extern "C" uintptr_t re_stub_fn_232() asm("__Z22nSoldier_ResetDefaultsP10mblSoldier"); // nSoldier_ResetDefaults(mblSoldier*)
uintptr_t re_stub_fn_232() { return 0; }
extern "C" uintptr_t re_stub_fn_233() asm("__Z22nSpider_PreStickAudioAv"); // nSpider_PreStickAudioA()
uintptr_t re_stub_fn_233() { return 0; }
extern "C" uintptr_t re_stub_fn_234() asm("__Z22nSpider_PreStickAudioBv"); // nSpider_PreStickAudioB()
uintptr_t re_stub_fn_234() { return 0; }
extern "C" uintptr_t re_stub_fn_235() asm("__Z22nSpider_SetAttachShapeP15mblSpiderChargePv"); // nSpider_SetAttachShape(mblSpiderCharge*, void*)
uintptr_t re_stub_fn_235() { return 0; }
extern "C" uintptr_t re_stub_fn_236() asm("__Z22nTerrain_SetRenderModeiiiii"); // nTerrain_SetRenderMode(int, int, int, int, int)
uintptr_t re_stub_fn_236() { return 0; }
extern "C" uintptr_t re_stub_fn_237() asm("__Z22nTurret_SetOnlineStateP9mblTurreti"); // nTurret_SetOnlineState(mblTurret*, int)
uintptr_t re_stub_fn_237() { return 0; }
extern "C" uintptr_t re_stub_fn_238() asm("__Z22nWeapon_AttachFireNodeP9mblWeaponPvi"); // nWeapon_AttachFireNode(mblWeapon*, void*, int)
uintptr_t re_stub_fn_238() { return 0; }
extern "C" uintptr_t re_stub_fn_239() asm("__Z23nArmory_ApplyActivePoseP9mblArmoryPKc"); // nArmory_ApplyActivePose(mblArmory*, char const*)
uintptr_t re_stub_fn_239() { return 0; }
extern "C" uintptr_t re_stub_fn_240() asm("__Z23nArmory_BeginSwitchAnimP9mblArmory"); // nArmory_BeginSwitchAnim(mblArmory*)
uintptr_t re_stub_fn_240() { return 0; }
extern "C" uintptr_t re_stub_fn_241() asm("__Z23nClass_EndCmds_0040A1D0Pv"); // nClass_EndCmds_0040A1D0(void*)
uintptr_t re_stub_fn_241() { return 0; }
extern "C" uintptr_t re_stub_fn_242() asm("__Z23nCrowd_GetEntityManagerv"); // nCrowd_GetEntityManager()
uintptr_t re_stub_fn_242() { return 0; }
extern "C" uintptr_t re_stub_fn_243() asm("__Z23nCrowd_GetSoundOrFxNodePv"); // nCrowd_GetSoundOrFxNode(void*)
uintptr_t re_stub_fn_243() { return 0; }
extern "C" uintptr_t re_stub_fn_244() asm("__Z23nDynamic_SetPhysicsBaseP12nDynamicNodeb"); // nDynamic_SetPhysicsBase(nDynamicNode*, bool)
uintptr_t re_stub_fn_244() { return 0; }
extern "C" uintptr_t re_stub_fn_245() asm("__Z23nGame_GetFriendlyTeamIdi"); // nGame_GetFriendlyTeamId(int)
uintptr_t re_stub_fn_245() { return 0; }
extern "C" uintptr_t re_stub_fn_246() asm("__Z23nNode_GetFirstChild_GuiP8re_nRoot"); // nNode_GetFirstChild_Gui(re_nRoot*)
uintptr_t re_stub_fn_246() { return 0; }
extern "C" uintptr_t re_stub_fn_247() asm("__Z23nPhysIter_Init_0088BB60PvS_"); // nPhysIter_Init_0088BB60(void*, void*)
uintptr_t re_stub_fn_247() { return 0; }
extern "C" uintptr_t re_stub_fn_248() asm("__Z23nPhysIter_Next_0088BB80Pv"); // nPhysIter_Next_0088BB80(void*)
uintptr_t re_stub_fn_248() { return 0; }
extern "C" uintptr_t re_stub_fn_249() asm("__Z23nResource_GetD3DTexturePv"); // nResource_GetD3DTexture(void*)
uintptr_t re_stub_fn_249() { return 0; }
extern "C" uintptr_t re_stub_fn_250() asm("__Z23nSoldier_CanStartActionPviii"); // nSoldier_CanStartAction(void*, int, int, int)
uintptr_t re_stub_fn_250() { return 0; }
extern "C" uintptr_t re_stub_fn_251() asm("__Z23nSoldier_CheckNeedsAmmoPv"); // nSoldier_CheckNeedsAmmo(void*)
uintptr_t re_stub_fn_251() { return 0; }
extern "C" uintptr_t re_stub_fn_252() asm("__Z23nSpider_GetAttachParentP15mblSpiderCharge"); // nSpider_GetAttachParent(mblSpiderCharge*)
uintptr_t re_stub_fn_252() { return 0; }
extern "C" uintptr_t re_stub_fn_253() asm("__Z23nSpider_SetLegAnimStartPvd"); // nSpider_SetLegAnimStart(void*, double)
uintptr_t re_stub_fn_253() { return 0; }
extern "C" uintptr_t re_stub_fn_254() asm("__Z23nStaticNode_DestroyBaseP11nStaticNode"); // nStaticNode_DestroyBase(nStaticNode*)
uintptr_t re_stub_fn_254() { return 0; }
extern "C" uintptr_t re_stub_fn_255() asm("__Z23nTerrain_InitPainterSubP11TerrainNode"); // nTerrain_InitPainterSub(TerrainNode*)
uintptr_t re_stub_fn_255() { return 0; }
extern "C" uintptr_t re_stub_fn_256() asm("__Z23nTurret_ApplyBaseDamagePvfPKf"); // nTurret_ApplyBaseDamage(void*, float, float const*)
uintptr_t re_stub_fn_256() { return 0; }
extern "C" uintptr_t re_stub_fn_257() asm("__Z23nTurret_ClearBreakablesP9mblTurret"); // nTurret_ClearBreakables(mblTurret*)
uintptr_t re_stub_fn_257() { return 0; }
extern "C" uintptr_t re_stub_fn_258() asm("__Z23nTurret_PlayDestroyedFxP9mblTurret"); // nTurret_PlayDestroyedFx(mblTurret*)
uintptr_t re_stub_fn_258() { return 0; }
extern "C" uintptr_t re_stub_fn_259() asm("__Z23nVP_IsContestedOrLockedP15mblVictoryPoint"); // nVP_IsContestedOrLocked(mblVictoryPoint*)
uintptr_t re_stub_fn_259() { return 0; }
extern "C" uintptr_t re_stub_fn_260() asm("__Z23nWeapon_ExecuteFireTickP9mblWeapons"); // nWeapon_ExecuteFireTick(mblWeapon*, short)
uintptr_t re_stub_fn_260() { return 0; }
extern "C" uintptr_t re_stub_fn_261() asm("__Z23nWeapon_RecordShotEventP9mblWeapond"); // nWeapon_RecordShotEvent(mblWeapon*, double)
uintptr_t re_stub_fn_261() { return 0; }
extern "C" uintptr_t re_stub_fn_262() asm("__Z24MdtContactCheck_0086B7C0Pv"); // MdtContactCheck_0086B7C0(void*)
uintptr_t re_stub_fn_262() { return 0; }
extern "C" uintptr_t re_stub_fn_263() asm("__Z24MeAssetDBCreate_00884BC0v"); // MeAssetDBCreate_00884BC0()
uintptr_t re_stub_fn_263() { return 0; }
extern "C" uintptr_t re_stub_fn_264() asm("__Z24MeAssetDBLookup_00884C80PvPKc"); // MeAssetDBLookup_00884C80(void*, char const*)
uintptr_t re_stub_fn_264() { return 0; }
extern "C" uintptr_t re_stub_fn_265() asm("__Z24nAnimNode_ResetStartTimePvd"); // nAnimNode_ResetStartTime(void*, double)
uintptr_t re_stub_fn_265() { return 0; }
extern "C" uintptr_t re_stub_fn_266() asm("__Z24nArmory_InsertWeaponSlotP9mblArmoryP9mblWeaponi"); // nArmory_InsertWeaponSlot(mblArmory*, mblWeapon*, int)
uintptr_t re_stub_fn_266() { return 0; }
extern "C" uintptr_t re_stub_fn_267() asm("__Z24nBattleHacker_InitBoundsfff"); // nBattleHacker_InitBounds(float, float, float)
uintptr_t re_stub_fn_267() { return 0; }
extern "C" uintptr_t re_stub_fn_268() asm("__Z24nGui_InitCursor_00539640PvPKc"); // nGui_InitCursor_00539640(void*, char const*)
uintptr_t re_stub_fn_268() { return 0; }
extern "C" uintptr_t re_stub_fn_269() asm("__Z24nGui_LoadCursor_00539470Pv"); // nGui_LoadCursor_00539470(void*)
uintptr_t re_stub_fn_269() { return 0; }
extern "C" uintptr_t re_stub_fn_270() asm("__Z24nNode_GetNextSibling_GuiP8re_nRoot"); // nNode_GetNextSibling_Gui(re_nRoot*)
uintptr_t re_stub_fn_270() { return 0; }
extern "C" uintptr_t re_stub_fn_271() asm("__Z24nShapeNode_Dtor_004F77E0P10nShapeNode"); // nShapeNode_Dtor_004F77E0(nShapeNode*)
uintptr_t re_stub_fn_271() { return 0; }
extern "C" uintptr_t re_stub_fn_272() asm("__Z24nShape_UpdateRenderAlphaPv"); // nShape_UpdateRenderAlpha(void*)
uintptr_t re_stub_fn_272() { return 0; }
extern "C" uintptr_t re_stub_fn_273() asm("__Z24nSoundNode_Stop_007EF5A0P8re_nRoot"); // nSoundNode_Stop_007EF5A0(re_nRoot*)
uintptr_t re_stub_fn_273() { return 0; }
extern "C" uintptr_t re_stub_fn_274() asm("__Z24nSoundNode_Stop_007EF5A0Pv"); // nSoundNode_Stop_007EF5A0(void*)
uintptr_t re_stub_fn_274() { return 0; }
extern "C" uintptr_t re_stub_fn_275() asm("__Z24nSpider_CommitAttachPoseP15mblSpiderCharge"); // nSpider_CommitAttachPose(mblSpiderCharge*)
uintptr_t re_stub_fn_275() { return 0; }
extern "C" uintptr_t re_stub_fn_276() asm("__Z24nSpider_SyncVisualMatrixP15mblSpiderCharge"); // nSpider_SyncVisualMatrix(mblSpiderCharge*)
uintptr_t re_stub_fn_276() { return 0; }
extern "C" uintptr_t re_stub_fn_277() asm("__Z24nTerrain_DestroyListItemPv"); // nTerrain_DestroyListItem(void*)
uintptr_t re_stub_fn_277() { return 0; }
extern "C" uintptr_t re_stub_fn_278() asm("__Z24nTickets_Modify_007FB300ii"); // nTickets_Modify_007FB300(int, int)
uintptr_t re_stub_fn_278() { return 0; }
extern "C" uintptr_t re_stub_fn_279() asm("__Z24nVirtualEntity_ResetBaseP18nVirtualEntityNode"); // nVirtualEntity_ResetBase(nVirtualEntityNode*)
uintptr_t re_stub_fn_279() { return 0; }
extern "C" uintptr_t re_stub_fn_280() asm("__Z24nWeapon_AttachMuzzleNodeP9mblWeaponPvi"); // nWeapon_AttachMuzzleNode(mblWeapon*, void*, int)
uintptr_t re_stub_fn_280() { return 0; }
extern "C" uintptr_t re_stub_fn_281() asm("__Z25MeAssetDBDestroy_00884BF0Pv"); // MeAssetDBDestroy_00884BF0(void*)
uintptr_t re_stub_fn_281() { return 0; }
extern "C" uintptr_t re_stub_fn_282() asm("__Z25nAnimServer_LoadWeaponRigPvii"); // nAnimServer_LoadWeaponRig(void*, int, int)
uintptr_t re_stub_fn_282() { return 0; }
extern "C" uintptr_t re_stub_fn_283() asm("__Z25nApp_InitDisplay_00401370PKchiiiic"); // nApp_InitDisplay_00401370(char const*, unsigned char, int, int, int, int, char)
uintptr_t re_stub_fn_283() { return 0; }
extern "C" uintptr_t re_stub_fn_284() asm("__Z25nBattleHacker_NotifyStateii"); // nBattleHacker_NotifyState(int, int)
uintptr_t re_stub_fn_284() { return 0; }
extern "C" uintptr_t re_stub_fn_285() asm("__Z25nClass_BeginCmds_0040A090Pv"); // nClass_BeginCmds_0040A090(void*)
uintptr_t re_stub_fn_285() { return 0; }
extern "C" uintptr_t re_stub_fn_286() asm("__Z25nDevSvr_Instance_0052EDC0v"); // nDevSvr_Instance_0052EDC0()
uintptr_t re_stub_fn_286() { return 0; }
extern "C" uintptr_t re_stub_fn_287() asm("__Z25nFaction_GetName_006AF3D0i"); // nFaction_GetName_006AF3D0(int)
uintptr_t re_stub_fn_287() { return 0; }
extern "C" uintptr_t re_stub_fn_288() asm("__Z25nLevel_BindInput_007F2550P8re_nRootPKf"); // nLevel_BindInput_007F2550(re_nRoot*, float const*)
uintptr_t re_stub_fn_288() { return 0; }
extern "C" uintptr_t re_stub_fn_289() asm("__Z25nPhysGeom_Create_00883F50PKc"); // nPhysGeom_Create_00883F50(char const*)
uintptr_t re_stub_fn_289() { return 0; }
extern "C" uintptr_t re_stub_fn_290() asm("__Z25nPhysModel_Reset_0084E250Pv"); // nPhysModel_Reset_0084E250(void*)
uintptr_t re_stub_fn_290() { return 0; }
extern "C" uintptr_t re_stub_fn_291() asm("__Z25nPhysPart_Create_00882E80PKcPv"); // nPhysPart_Create_00882E80(char const*, void*)
uintptr_t re_stub_fn_291() { return 0; }
extern "C" uintptr_t re_stub_fn_292() asm("__Z25nPhysPrim_Create_008841D0PKci"); // nPhysPrim_Create_008841D0(char const*, int)
uintptr_t re_stub_fn_292() { return 0; }
extern "C" uintptr_t re_stub_fn_293() asm("__Z25nSoldier_SetMoveSpeedModeP10mblSoldieri"); // nSoldier_SetMoveSpeedMode(mblSoldier*, int)
uintptr_t re_stub_fn_293() { return 0; }
extern "C" uintptr_t re_stub_fn_294() asm("__Z25nSoundNode_Reset_007EF690Pv"); // nSoundNode_Reset_007EF690(void*)
uintptr_t re_stub_fn_294() { return 0; }
extern "C" uintptr_t re_stub_fn_295() asm("__Z25nSoundNode_Start_007EF280Pv"); // nSoundNode_Start_007EF280(void*)
uintptr_t re_stub_fn_295() { return 0; }
extern "C" uintptr_t re_stub_fn_296() asm("__Z25nSpider_DetonateAndRemoveP15mblSpiderCharge"); // nSpider_DetonateAndRemove(mblSpiderCharge*)
uintptr_t re_stub_fn_296() { return 0; }
extern "C" uintptr_t re_stub_fn_297() asm("__Z25nTerrain_BindPointTileTexP11TerrainNodePv"); // nTerrain_BindPointTileTex(TerrainNode*, void*)
uintptr_t re_stub_fn_297() { return 0; }
extern "C" uintptr_t re_stub_fn_298() asm("__Z25nTickets_OnDeath_007FB340i"); // nTickets_OnDeath_007FB340(int)
uintptr_t re_stub_fn_298() { return 0; }
extern "C" uintptr_t re_stub_fn_299() asm("__Z25nTurret_TakeRemoteControlP9mblTurretiPv"); // nTurret_TakeRemoteControl(mblTurret*, int, void*)
uintptr_t re_stub_fn_299() { return 0; }
extern "C" uintptr_t re_stub_fn_300() asm("__Z26MeChunkPoolCreate_0088B870i"); // MeChunkPoolCreate_0088B870(int)
uintptr_t re_stub_fn_300() { return 0; }
extern "C" uintptr_t re_stub_fn_301() asm("__Z26nCrowd_GetPhysFilterConfigv"); // nCrowd_GetPhysFilterConfig()
uintptr_t re_stub_fn_301() { return 0; }
extern "C" uintptr_t re_stub_fn_302() asm("__Z26nGameServer_Pkt02_00818540P11nGameServerPKhj"); // nGameServer_Pkt02_00818540(nGameServer*, unsigned char const*, unsigned int)
uintptr_t re_stub_fn_302() { return 0; }
extern "C" uintptr_t re_stub_fn_303() asm("__Z26nGameServer_Pkt03_00818800P11nGameServerPKhj"); // nGameServer_Pkt03_00818800(nGameServer*, unsigned char const*, unsigned int)
uintptr_t re_stub_fn_303() { return 0; }
extern "C" uintptr_t re_stub_fn_304() asm("__Z26nGameServer_Pkt04_00826670P11nGameServerPKh"); // nGameServer_Pkt04_00826670(nGameServer*, unsigned char const*)
uintptr_t re_stub_fn_304() { return 0; }
extern "C" uintptr_t re_stub_fn_305() asm("__Z26nGameServer_Pkt05_0082BCB0P11nGameServerPKhj"); // nGameServer_Pkt05_0082BCB0(nGameServer*, unsigned char const*, unsigned int)
uintptr_t re_stub_fn_305() { return 0; }
extern "C" uintptr_t re_stub_fn_306() asm("__Z26nGameServer_Pkt06_00818A90P11nGameServerPKh"); // nGameServer_Pkt06_00818A90(nGameServer*, unsigned char const*)
uintptr_t re_stub_fn_306() { return 0; }
extern "C" uintptr_t re_stub_fn_307() asm("__Z26nGameServer_Pkt08_0080B1F0P11nGameServerPKhj"); // nGameServer_Pkt08_0080B1F0(nGameServer*, unsigned char const*, unsigned int)
uintptr_t re_stub_fn_307() { return 0; }
extern "C" uintptr_t re_stub_fn_308() asm("__Z26nGameServer_Pkt0B_0082CD80P11nGameServerPKhj"); // nGameServer_Pkt0B_0082CD80(nGameServer*, unsigned char const*, unsigned int)
uintptr_t re_stub_fn_308() { return 0; }
extern "C" uintptr_t re_stub_fn_309() asm("__Z26nGameServer_Pkt0C_0082D0D0P11nGameServerPKhj"); // nGameServer_Pkt0C_0082D0D0(nGameServer*, unsigned char const*, unsigned int)
uintptr_t re_stub_fn_309() { return 0; }
extern "C" uintptr_t re_stub_fn_310() asm("__Z26nGameServer_Pkt0D_0082D770P11nGameServerPKh"); // nGameServer_Pkt0D_0082D770(nGameServer*, unsigned char const*)
uintptr_t re_stub_fn_310() { return 0; }
extern "C" uintptr_t re_stub_fn_311() asm("__Z26nGameServer_Pkt10_00819510P11nGameServerPKhj"); // nGameServer_Pkt10_00819510(nGameServer*, unsigned char const*, unsigned int)
uintptr_t re_stub_fn_311() { return 0; }
extern "C" uintptr_t re_stub_fn_312() asm("__Z26nGameServer_Pkt12_0080B2B0P11nGameServerPKh"); // nGameServer_Pkt12_0080B2B0(nGameServer*, unsigned char const*)
uintptr_t re_stub_fn_312() { return 0; }
extern "C" uintptr_t re_stub_fn_313() asm("__Z26nGameServer_Pkt13_0080B310P11nGameServerPKh"); // nGameServer_Pkt13_0080B310(nGameServer*, unsigned char const*)
uintptr_t re_stub_fn_313() { return 0; }
extern "C" uintptr_t re_stub_fn_314() asm("__Z26nGameServer_Pkt14_008244E0P11nGameServerPKhj"); // nGameServer_Pkt14_008244E0(nGameServer*, unsigned char const*, unsigned int)
uintptr_t re_stub_fn_314() { return 0; }
extern "C" uintptr_t re_stub_fn_315() asm("__Z26nGameServer_Pkt15_00819350P11nGameServerPKh"); // nGameServer_Pkt15_00819350(nGameServer*, unsigned char const*)
uintptr_t re_stub_fn_315() { return 0; }
extern "C" uintptr_t re_stub_fn_316() asm("__Z26nGameServer_Pkt20_00824230P11nGameServerPKhj"); // nGameServer_Pkt20_00824230(nGameServer*, unsigned char const*, unsigned int)
uintptr_t re_stub_fn_316() { return 0; }
extern "C" uintptr_t re_stub_fn_317() asm("__Z26nGameServer_Pkt25_004330D0PKht"); // nGameServer_Pkt25_004330D0(unsigned char const*, unsigned short)
uintptr_t re_stub_fn_317() { return 0; }
extern "C" uintptr_t re_stub_fn_318() asm("__Z26nGameServer_Pkt27_0081EF70P11nGameServerPKhj"); // nGameServer_Pkt27_0081EF70(nGameServer*, unsigned char const*, unsigned int)
uintptr_t re_stub_fn_318() { return 0; }
extern "C" uintptr_t re_stub_fn_319() asm("__Z26nGameServer_Pkt28_0080C980P11nGameServerPKh"); // nGameServer_Pkt28_0080C980(nGameServer*, unsigned char const*)
uintptr_t re_stub_fn_319() { return 0; }
extern "C" uintptr_t re_stub_fn_320() asm("__Z26nGameServer_Pkt29_00813140P11nGameServerPKh"); // nGameServer_Pkt29_00813140(nGameServer*, unsigned char const*)
uintptr_t re_stub_fn_320() { return 0; }
extern "C" uintptr_t re_stub_fn_321() asm("__Z26nGameServer_Pkt35_0080BEC0P11nGameServerPKh"); // nGameServer_Pkt35_0080BEC0(nGameServer*, unsigned char const*)
uintptr_t re_stub_fn_321() { return 0; }
extern "C" uintptr_t re_stub_fn_322() asm("__Z26nGameServer_Pkt36_0081D560P11nGameServerPKhj"); // nGameServer_Pkt36_0081D560(nGameServer*, unsigned char const*, unsigned int)
uintptr_t re_stub_fn_322() { return 0; }
extern "C" uintptr_t re_stub_fn_323() asm("__Z26nGameServer_Pkt37_0080B650P11nGameServerPKh"); // nGameServer_Pkt37_0080B650(nGameServer*, unsigned char const*)
uintptr_t re_stub_fn_323() { return 0; }
extern "C" uintptr_t re_stub_fn_324() asm("__Z26nGameServer_Pkt3C_0080B970P11nGameServerPKh"); // nGameServer_Pkt3C_0080B970(nGameServer*, unsigned char const*)
uintptr_t re_stub_fn_324() { return 0; }
extern "C" uintptr_t re_stub_fn_325() asm("__Z26nGameServer_Pkt3F_008271D0P11nGameServerPKhj"); // nGameServer_Pkt3F_008271D0(nGameServer*, unsigned char const*, unsigned int)
uintptr_t re_stub_fn_325() { return 0; }
extern "C" uintptr_t re_stub_fn_326() asm("__Z26nGameServer_Pkt40_0080B4D0P11nGameServerPKh"); // nGameServer_Pkt40_0080B4D0(nGameServer*, unsigned char const*)
uintptr_t re_stub_fn_326() { return 0; }
extern "C" uintptr_t re_stub_fn_327() asm("__Z26nGameServer_Pkt41_0080C700P11nGameServer"); // nGameServer_Pkt41_0080C700(nGameServer*)
uintptr_t re_stub_fn_327() { return 0; }
extern "C" uintptr_t re_stub_fn_328() asm("__Z26nGameServer_Pkt44_00812930P11nGameServerPKh"); // nGameServer_Pkt44_00812930(nGameServer*, unsigned char const*)
uintptr_t re_stub_fn_328() { return 0; }
extern "C" uintptr_t re_stub_fn_329() asm("__Z26nGameServer_Pkt47_00812800P11nGameServerPKhj"); // nGameServer_Pkt47_00812800(nGameServer*, unsigned char const*, unsigned int)
uintptr_t re_stub_fn_329() { return 0; }
extern "C" uintptr_t re_stub_fn_330() asm("__Z26nGameServer_Pkt4E_008121E0P11nGameServerPKh"); // nGameServer_Pkt4E_008121E0(nGameServer*, unsigned char const*)
uintptr_t re_stub_fn_330() { return 0; }
extern "C" uintptr_t re_stub_fn_331() asm("__Z26nGameServer_Pkt5C_0081C8E0P11nGameServerPKhj"); // nGameServer_Pkt5C_0081C8E0(nGameServer*, unsigned char const*, unsigned int)
uintptr_t re_stub_fn_331() { return 0; }
extern "C" uintptr_t re_stub_fn_332() asm("__Z26nGameServer_Pkt5E_0081A820P11nGameServerPKhj"); // nGameServer_Pkt5E_0081A820(nGameServer*, unsigned char const*, unsigned int)
uintptr_t re_stub_fn_332() { return 0; }
extern "C" uintptr_t re_stub_fn_333() asm("__Z26nGameServer_Pkt5F_0082AF00P11nGameServerPKhj"); // nGameServer_Pkt5F_0082AF00(nGameServer*, unsigned char const*, unsigned int)
uintptr_t re_stub_fn_333() { return 0; }
extern "C" uintptr_t re_stub_fn_334() asm("__Z26nGameServer_Pkt60_00822CE0P11nGameServerPKh"); // nGameServer_Pkt60_00822CE0(nGameServer*, unsigned char const*)
uintptr_t re_stub_fn_334() { return 0; }
extern "C" uintptr_t re_stub_fn_335() asm("__Z26nGameServer_Pkt61_00810BC0P11nGameServerPKh"); // nGameServer_Pkt61_00810BC0(nGameServer*, unsigned char const*)
uintptr_t re_stub_fn_335() { return 0; }
extern "C" uintptr_t re_stub_fn_336() asm("__Z26nGameServer_Pkt66_0081CB00P11nGameServerPKhj"); // nGameServer_Pkt66_0081CB00(nGameServer*, unsigned char const*, unsigned int)
uintptr_t re_stub_fn_336() { return 0; }
extern "C" uintptr_t re_stub_fn_337() asm("__Z26nGameServer_Pkt67_00811D70P11nGameServerPKh"); // nGameServer_Pkt67_00811D70(nGameServer*, unsigned char const*)
uintptr_t re_stub_fn_337() { return 0; }
extern "C" uintptr_t re_stub_fn_338() asm("__Z26nGameServer_Pkt69_0081BBF0P11nGameServerPKh"); // nGameServer_Pkt69_0081BBF0(nGameServer*, unsigned char const*)
uintptr_t re_stub_fn_338() { return 0; }
extern "C" uintptr_t re_stub_fn_339() asm("__Z26nGameServer_Pkt6A_008340F0P11nGameServerPKhj"); // nGameServer_Pkt6A_008340F0(nGameServer*, unsigned char const*, unsigned int)
uintptr_t re_stub_fn_339() { return 0; }
extern "C" uintptr_t re_stub_fn_340() asm("__Z26nGameServer_Pkt6C_0081CE30P11nGameServerPKh"); // nGameServer_Pkt6C_0081CE30(nGameServer*, unsigned char const*)
uintptr_t re_stub_fn_340() { return 0; }
extern "C" uintptr_t re_stub_fn_341() asm("__Z26nGameServer_Pkt6D_0081D180P11nGameServerPKh"); // nGameServer_Pkt6D_0081D180(nGameServer*, unsigned char const*)
uintptr_t re_stub_fn_341() { return 0; }
extern "C" uintptr_t re_stub_fn_342() asm("__Z26nGameServer_Pkt6F_0080B710P11nGameServerPKh"); // nGameServer_Pkt6F_0080B710(nGameServer*, unsigned char const*)
uintptr_t re_stub_fn_342() { return 0; }
extern "C" uintptr_t re_stub_fn_343() asm("__Z26nGameServer_Pkt71_0080B800P11nGameServerPKh"); // nGameServer_Pkt71_0080B800(nGameServer*, unsigned char const*)
uintptr_t re_stub_fn_343() { return 0; }
extern "C" uintptr_t re_stub_fn_344() asm("__Z26nGuiResource_Load_007E2C00Pv"); // nGuiResource_Load_007E2C00(void*)
uintptr_t re_stub_fn_344() { return 0; }
extern "C" uintptr_t re_stub_fn_345() asm("__Z26nNetServer_Notify_005A4DD0iPKc"); // nNetServer_Notify_005A4DD0(int, char const*)
uintptr_t re_stub_fn_345() { return 0; }
extern "C" uintptr_t re_stub_fn_346() asm("__Z26nPhysPart_GetName_0084E680Pv"); // nPhysPart_GetName_0084E680(void*)
uintptr_t re_stub_fn_346() { return 0; }
extern "C" uintptr_t re_stub_fn_347() asm("__Z26nPhysSpace_Attach_008699D0PvS_"); // nPhysSpace_Attach_008699D0(void*, void*)
uintptr_t re_stub_fn_347() { return 0; }
extern "C" uintptr_t re_stub_fn_348() asm("__Z26nPhysSpace_Detach_0086A110Pv"); // nPhysSpace_Detach_0086A110(void*)
uintptr_t re_stub_fn_348() { return 0; }
extern "C" uintptr_t re_stub_fn_349() asm("__Z26nPhysics_PostLoad_0052EDD0v"); // nPhysics_PostLoad_0052EDD0()
uintptr_t re_stub_fn_349() { return 0; }
extern "C" uintptr_t re_stub_fn_350() asm("__Z26nPhysique_LoadXML_004D2A00P15nPhysiqueServerPKc"); // nPhysique_LoadXML_004D2A00(nPhysiqueServer*, char const*)
uintptr_t re_stub_fn_350() { return 0; }
extern "C" uintptr_t re_stub_fn_351() asm("__Z26nSoldier_LoadResourcesBaseP15mblBattleHacker"); // nSoldier_LoadResourcesBase(mblBattleHacker*)
uintptr_t re_stub_fn_351() { return 0; }
extern "C" uintptr_t re_stub_fn_352() asm("__Z26nSoundNode_Update_007F02D0Pvf"); // nSoundNode_Update_007F02D0(void*, float)
uintptr_t re_stub_fn_352() { return 0; }
extern "C" uintptr_t re_stub_fn_353() asm("__Z26nSpider_ApplySurfaceMatrixP15mblSpiderChargePKf"); // nSpider_ApplySurfaceMatrix(mblSpiderCharge*, float const*)
uintptr_t re_stub_fn_353() { return 0; }
extern "C" uintptr_t re_stub_fn_354() asm("__Z26nSpider_SetSurfaceMaterialP15mblSpiderChargePKc"); // nSpider_SetSurfaceMaterial(mblSpiderCharge*, char const*)
uintptr_t re_stub_fn_354() { return 0; }
extern "C" uintptr_t re_stub_fn_355() asm("__Z26nTerrain_GetLayerTextureAtP11TerrainNodei"); // nTerrain_GetLayerTextureAt(TerrainNode*, int)
uintptr_t re_stub_fn_355() { return 0; }
extern "C" uintptr_t re_stub_fn_356() asm("__Z26nTerrain_IsRenderModeReadyv"); // nTerrain_IsRenderModeReady()
uintptr_t re_stub_fn_356() { return 0; }
extern "C" uintptr_t re_stub_fn_357() asm("__Z26nTerrain_SubmitCompileDrawi"); // nTerrain_SubmitCompileDraw(int)
uintptr_t re_stub_fn_357() { return 0; }
extern "C" uintptr_t re_stub_fn_358() asm("__Z26nVarServer_GetHandleByNamePKc"); // nVarServer_GetHandleByName(char const*)
uintptr_t re_stub_fn_358() { return 0; }
extern "C" uintptr_t re_stub_fn_359() asm("__Z26nVarServer_GetHandleByNamePv"); // nVarServer_GetHandleByName(void*)
uintptr_t re_stub_fn_359() { return 0; }
extern "C" uintptr_t re_stub_fn_360() asm("__Z26nVirtualEntity_SetCategoryP18nVirtualEntityNodei"); // nVirtualEntity_SetCategory(nVirtualEntityNode*, int)
uintptr_t re_stub_fn_360() { return 0; }
extern "C" uintptr_t re_stub_fn_361() asm("__Z26nWeapon_SetDualSpecialFlagPvb"); // nWeapon_SetDualSpecialFlag(void*, bool)
uintptr_t re_stub_fn_361() { return 0; }
extern "C" uintptr_t re_stub_fn_362() asm("__Z27MeChunkPoolDestroy_0088B920Pv"); // MeChunkPoolDestroy_0088B920(void*)
uintptr_t re_stub_fn_362() { return 0; }
extern "C" uintptr_t re_stub_fn_363() asm("__Z27MstUniverseDestroy_0088FFC0Pv"); // MstUniverseDestroy_0088FFC0(void*)
uintptr_t re_stub_fn_363() { return 0; }
extern "C" uintptr_t re_stub_fn_364() asm("__Z27mblSoldier_SetDead_004916F0P8re_nRooti"); // mblSoldier_SetDead_004916F0(re_nRoot*, int)
uintptr_t re_stub_fn_364() { return 0; }
extern "C" uintptr_t re_stub_fn_365() asm("__Z27mblTurret_SendSync_00479DA0P8re_nRootj"); // mblTurret_SendSync_00479DA0(re_nRoot*, unsigned int)
uintptr_t re_stub_fn_365() { return 0; }
extern "C" uintptr_t re_stub_fn_366() asm("__Z27nBattleHacker_ClearHackLinkPv"); // nBattleHacker_ClearHackLink(void*)
uintptr_t re_stub_fn_366() { return 0; }
extern "C" uintptr_t re_stub_fn_367() asm("__Z27nBattleHacker_InitAnimBlockP15mblBattleHacker"); // nBattleHacker_InitAnimBlock(mblBattleHacker*)
uintptr_t re_stub_fn_367() { return 0; }
extern "C" uintptr_t re_stub_fn_368() asm("__Z27nBattleHacker_OnSpiderStuckPvP15mblSpiderCharge"); // nBattleHacker_OnSpiderStuck(void*, mblSpiderCharge*)
uintptr_t re_stub_fn_368() { return 0; }
extern "C" uintptr_t re_stub_fn_369() asm("__Z27nEventHandler_Ctor_00521320Pv"); // nEventHandler_Ctor_00521320(void*)
uintptr_t re_stub_fn_369() { return 0; }
extern "C" uintptr_t re_stub_fn_370() asm("__Z27nFx_SpawnExplosion_0052C170PKfS0_if"); // nFx_SpawnExplosion_0052C170(float const*, float const*, int, float)
uintptr_t re_stub_fn_370() { return 0; }
extern "C" uintptr_t re_stub_fn_371() asm("__Z27nGameServer_RegisterSupportP10mblSupporti"); // nGameServer_RegisterSupport(mblSupport*, int)
uintptr_t re_stub_fn_371() { return 0; }
extern "C" uintptr_t re_stub_fn_372() asm("__Z27nGuiHud_ShowCursor_007C4750b"); // nGuiHud_ShowCursor_007C4750(bool)
uintptr_t re_stub_fn_372() { return 0; }
extern "C" uintptr_t re_stub_fn_373() asm("__Z27nGuiLabel_SetColor_005A9F30P9nGuiLabelffff"); // nGuiLabel_SetColor_005A9F30(nGuiLabel*, float, float, float, float)
uintptr_t re_stub_fn_373() { return 0; }
extern "C" uintptr_t re_stub_fn_374() asm("__Z27nGuiSkin_PushBrush_007E1180P8nGuiSkinP12nGuiResource"); // nGuiSkin_PushBrush_007E1180(nGuiSkin*, nGuiResource*)
uintptr_t re_stub_fn_374() { return 0; }
extern "C" uintptr_t re_stub_fn_375() asm("__Z27nPhysAsset_Destroy_00883790Pv"); // nPhysAsset_Destroy_00883790(void*)
uintptr_t re_stub_fn_375() { return 0; }
extern "C" uintptr_t re_stub_fn_376() asm("__Z27nPhysBody_Activate_0084C610Pv"); // nPhysBody_Activate_0084C610(void*)
uintptr_t re_stub_fn_376() { return 0; }
extern "C" uintptr_t re_stub_fn_377() asm("__Z27nPhysics_GetServer_0052edc0v"); // nPhysics_GetServer_0052edc0()
uintptr_t re_stub_fn_377() { return 0; }
extern "C" uintptr_t re_stub_fn_378() asm("__Z27nPostThreadMessage_00000000jjPKvi"); // nPostThreadMessage_00000000(unsigned int, unsigned int, void const*, int)
uintptr_t re_stub_fn_378() { return 0; }
extern "C" uintptr_t re_stub_fn_379() asm("__Z27nSoldier_BindDebug_004842D0P8re_nRoot"); // nSoldier_BindDebug_004842D0(re_nRoot*)
uintptr_t re_stub_fn_379() { return 0; }
extern "C" uintptr_t re_stub_fn_380() asm("__Z27nSoldier_InitDebug_00483EA0i"); // nSoldier_InitDebug_00483EA0(int)
uintptr_t re_stub_fn_380() { return 0; }
extern "C" uintptr_t re_stub_fn_381() asm("__Z27nSubPart_BindShape_004A5670PvP8re_nRoot"); // nSubPart_BindShape_004A5670(void*, re_nRoot*)
uintptr_t re_stub_fn_381() { return 0; }
extern "C" uintptr_t re_stub_fn_382() asm("__Z27nTerrain_EnablePaintOverlayi"); // nTerrain_EnablePaintOverlay(int)
uintptr_t re_stub_fn_382() { return 0; }
extern "C" uintptr_t re_stub_fn_383() asm("__Z27nTerrain_PrepareCompileBufsPvS_"); // nTerrain_PrepareCompileBufs(void*, void*)
uintptr_t re_stub_fn_383() { return 0; }
extern "C" uintptr_t re_stub_fn_384() asm("__Z27nTurret_PickNextPatrolAngleP9mblTurretd"); // nTurret_PickNextPatrolAngle(mblTurret*, double)
uintptr_t re_stub_fn_384() { return 0; }
extern "C" uintptr_t re_stub_fn_385() asm("__Z27nWeapon_GetSoundId_00476790iiPKfS0_"); // nWeapon_GetSoundId_00476790(int, int, float const*, float const*)
uintptr_t re_stub_fn_385() { return 0; }
extern "C" uintptr_t re_stub_fn_386() asm("__Z28MstHandleCollisions_0088FA30PvS_S_S_"); // MstHandleCollisions_0088FA30(void*, void*, void*, void*)
uintptr_t re_stub_fn_386() { return 0; }
extern "C" uintptr_t re_stub_fn_387() asm("__Z28mblProp_ApplyDamage_004B34D0P8re_nRootfPKf"); // mblProp_ApplyDamage_004B34D0(re_nRoot*, float, float const*)
uintptr_t re_stub_fn_387() { return 0; }
extern "C" uintptr_t re_stub_fn_388() asm("__Z28mblSoldier_CleanupA_00497E50P8re_nRoot"); // mblSoldier_CleanupA_00497E50(re_nRoot*)
uintptr_t re_stub_fn_388() { return 0; }
extern "C" uintptr_t re_stub_fn_389() asm("__Z28nAnimServer_CloneWeaponModelP9mblWeaponii"); // nAnimServer_CloneWeaponModel(mblWeapon*, int, int)
uintptr_t re_stub_fn_389() { return 0; }
extern "C" uintptr_t re_stub_fn_390() asm("__Z28nArmory_CanSelectEmptyWeaponP9mblWeapon"); // nArmory_CanSelectEmptyWeapon(mblWeapon*)
uintptr_t re_stub_fn_390() { return 0; }
extern "C" uintptr_t re_stub_fn_391() asm("__Z28nBattleHacker_GetRayHitEntryP15mblBattleHackeri"); // nBattleHacker_GetRayHitEntry(mblBattleHacker*, int)
uintptr_t re_stub_fn_391() { return 0; }
extern "C" uintptr_t re_stub_fn_392() asm("__Z28nGameServer_ApplyDamageOrHitPvS_iiPKfS1_iPKc"); // nGameServer_ApplyDamageOrHit(void*, void*, int, int, float const*, float const*, int, char const*)
uintptr_t re_stub_fn_392() { return 0; }
extern "C" uintptr_t re_stub_fn_393() asm("__Z28nGameServer_NotifyHackResultbPv"); // nGameServer_NotifyHackResult(bool, void*)
uintptr_t re_stub_fn_393() { return 0; }
extern "C" uintptr_t re_stub_fn_394() asm("__Z28nGameServer_RegisterFlagSyncP15mblVictoryPointi"); // nGameServer_RegisterFlagSync(mblVictoryPoint*, int)
uintptr_t re_stub_fn_394() { return 0; }
extern "C" uintptr_t re_stub_fn_395() asm("__Z28nGameServer_SetOptA_0080D0D0i"); // nGameServer_SetOptA_0080D0D0(int)
uintptr_t re_stub_fn_395() { return 0; }
extern "C" uintptr_t re_stub_fn_396() asm("__Z28nGameServer_SetOptB_0080D0F0i"); // nGameServer_SetOptB_0080D0F0(int)
uintptr_t re_stub_fn_396() { return 0; }
extern "C" uintptr_t re_stub_fn_397() asm("__Z28nGuiLoadWindow_Show_0071BBB0P10nGuiWidgetb"); // nGuiLoadWindow_Show_0071BBB0(nGuiWidget*, bool)
uintptr_t re_stub_fn_397() { return 0; }
extern "C" uintptr_t re_stub_fn_398() asm("__Z28nGuiResource_Unload_007E2B90Pv"); // nGuiResource_Unload_007E2B90(void*)
uintptr_t re_stub_fn_398() { return 0; }
extern "C" uintptr_t re_stub_fn_399() asm("__Z28nGuiScreen_LogDebug_00403970PKcz"); // nGuiScreen_LogDebug_00403970(char const*, ...)
uintptr_t re_stub_fn_399() { return 0; }
extern "C" uintptr_t re_stub_fn_400() asm("__Z28nGuiSlider2_MoveNeg_007D4640P11nGuiSlider2"); // nGuiSlider2_MoveNeg_007D4640(nGuiSlider2*)
uintptr_t re_stub_fn_400() { return 0; }
extern "C" uintptr_t re_stub_fn_401() asm("__Z28nGuiSlider2_MovePos_007D46A0P11nGuiSlider2"); // nGuiSlider2_MovePos_007D46A0(nGuiSlider2*)
uintptr_t re_stub_fn_401() { return 0; }
extern "C" uintptr_t re_stub_fn_402() asm("__Z28nGuiWidget_SetBlink_007DE360P10nGuiWidgetbd"); // nGuiWidget_SetBlink_007DE360(nGuiWidget*, bool, double)
uintptr_t re_stub_fn_402() { return 0; }
extern "C" uintptr_t re_stub_fn_403() asm("__Z28nNetServer_IsClient_005A4090v"); // nNetServer_IsClient_005A4090()
uintptr_t re_stub_fn_403() { return 0; }
extern "C" uintptr_t re_stub_fn_404() asm("__Z28nOggVorbis_Shutdown_0084C110v"); // nOggVorbis_Shutdown_0084C110()
uintptr_t re_stub_fn_404() { return 0; }
extern "C" uintptr_t re_stub_fn_405() asm("__Z28nPhysAsset_GetParts_00883A00PvPS_"); // nPhysAsset_GetParts_00883A00(void*, void**)
uintptr_t re_stub_fn_405() { return 0; }
extern "C" uintptr_t re_stub_fn_406() asm("__Z28nPhysBody_GetHandle_0088D6B0Pv"); // nPhysBody_GetHandle_0088D6B0(void*)
uintptr_t re_stub_fn_406() { return 0; }
extern "C" uintptr_t re_stub_fn_407() asm("__Z28nPhysModel_GetSpace_00890020Pv"); // nPhysModel_GetSpace_00890020(void*)
uintptr_t re_stub_fn_407() { return 0; }
extern "C" uintptr_t re_stub_fn_408() asm("__Z28nPhysPrim_SetRadius_00884340Pvf"); // nPhysPrim_SetRadius_00884340(void*, float)
uintptr_t re_stub_fn_408() { return 0; }
extern "C" uintptr_t re_stub_fn_409() asm("__Z28nPhysServer_AddBody_004D2300Pv"); // nPhysServer_AddBody_004D2300(void*)
uintptr_t re_stub_fn_409() { return 0; }
extern "C" uintptr_t re_stub_fn_410() asm("__Z28nPhysics_ResetWorld_0052F830v"); // nPhysics_ResetWorld_0052F830()
uintptr_t re_stub_fn_410() { return 0; }
extern "C" uintptr_t re_stub_fn_411() asm("__Z28nPhysics_SetLoading_0053B090i"); // nPhysics_SetLoading_0053B090(int)
uintptr_t re_stub_fn_411() { return 0; }
extern "C" uintptr_t re_stub_fn_412() asm("__Z28nTerrain_FinalizeCompilePassi"); // nTerrain_FinalizeCompilePass(int)
uintptr_t re_stub_fn_412() { return 0; }
extern "C" uintptr_t re_stub_fn_413() asm("__Z28nTransformNode_Ctor_0050FA10Pv"); // nTransformNode_Ctor_0050FA10(void*)
uintptr_t re_stub_fn_413() { return 0; }
extern "C" uintptr_t re_stub_fn_414() asm("__Z28nTransformNode_Dtor_0050FCE0Pv"); // nTransformNode_Dtor_0050FCE0(void*)
uintptr_t re_stub_fn_414() { return 0; }
extern "C" uintptr_t re_stub_fn_415() asm("__Z28nWeapon_AttachDroppedPhysicsPv"); // nWeapon_AttachDroppedPhysics(void*)
uintptr_t re_stub_fn_415() { return 0; }
extern "C" uintptr_t re_stub_fn_416() asm("__Z28nWeapon_RegisterDroppedModelP9mblWeaponPv"); // nWeapon_RegisterDroppedModel(mblWeapon*, void*)
uintptr_t re_stub_fn_416() { return 0; }
extern "C" uintptr_t re_stub_fn_417() asm("__Z29MeAssetFactoryCreate_00889A40Pv"); // MeAssetFactoryCreate_00889A40(void*)
uintptr_t re_stub_fn_417() { return 0; }
extern "C" uintptr_t re_stub_fn_418() asm("__Z29mblSoldier_ActivateA_00490720P8re_nRoot"); // mblSoldier_ActivateA_00490720(re_nRoot*)
uintptr_t re_stub_fn_418() { return 0; }
extern "C" uintptr_t re_stub_fn_419() asm("__Z29mblSoldier_ActivateB_00490800P8re_nRoot"); // mblSoldier_ActivateB_00490800(re_nRoot*)
uintptr_t re_stub_fn_419() { return 0; }
extern "C" uintptr_t re_stub_fn_420() asm("__Z29nArmory_ConfigureSlotForClassP9mblArmoryii"); // nArmory_ConfigureSlotForClass(mblArmory*, int, int)
uintptr_t re_stub_fn_420() { return 0; }
extern "C" uintptr_t re_stub_fn_421() asm("__Z29nCamera_AttachTarget_004D6410P8re_nRoot"); // nCamera_AttachTarget_004D6410(re_nRoot*)
uintptr_t re_stub_fn_421() { return 0; }
extern "C" uintptr_t re_stub_fn_422() asm("__Z29nDeferred4A0_Process_004F8220P8re_nRoot"); // nDeferred4A0_Process_004F8220(re_nRoot*)
uintptr_t re_stub_fn_422() { return 0; }
extern "C" uintptr_t re_stub_fn_423() asm("__Z29nDevSvr_ClearTempTai_0053BC90v"); // nDevSvr_ClearTempTai_0053BC90()
uintptr_t re_stub_fn_423() { return 0; }
extern "C" uintptr_t re_stub_fn_424() asm("__Z29nFsm_GetCurrentState_004B3AE0P18nFinalStateMashine"); // nFsm_GetCurrentState_004B3AE0(nFinalStateMashine*)
uintptr_t re_stub_fn_424() { return 0; }
extern "C" uintptr_t re_stub_fn_425() asm("__Z29nGameMode_HasTickets_0050F9C0v"); // nGameMode_HasTickets_0050F9C0()
uintptr_t re_stub_fn_425() { return 0; }
extern "C" uintptr_t re_stub_fn_426() asm("__Z29nGameServer_BroadcastResupplyPvs"); // nGameServer_BroadcastResupply(void*, short)
uintptr_t re_stub_fn_426() { return 0; }
extern "C" uintptr_t re_stub_fn_427() asm("__Z29nGameServer_NotifyFlagCapturePvi"); // nGameServer_NotifyFlagCapture(void*, int)
uintptr_t re_stub_fn_427() { return 0; }
extern "C" uintptr_t re_stub_fn_428() asm("__Z29nGameServer_PktRelay_00810500P11nGameServerhPKhtj"); // nGameServer_PktRelay_00810500(nGameServer*, unsigned char, unsigned char const*, unsigned short, unsigned int)
uintptr_t re_stub_fn_428() { return 0; }
extern "C" uintptr_t re_stub_fn_429() asm("__Z29nGuiAbeWpn_SelectPod_007C0480P28nGuiAbeWeaponSelectionScreeni"); // nGuiAbeWpn_SelectPod_007C0480(nGuiAbeWeaponSelectionScreen*, int)
uintptr_t re_stub_fn_429() { return 0; }
extern "C" uintptr_t re_stub_fn_430() asm("__Z29nGuiCommandMenu_Hide_00798B10P15nGuiCommandMenu"); // nGuiCommandMenu_Hide_00798B10(nGuiCommandMenu*)
uintptr_t re_stub_fn_430() { return 0; }
extern "C" uintptr_t re_stub_fn_431() asm("__Z29nGuiHud_GetCursorPos_0060D740P21nGuiBaseHudComponentsPf"); // nGuiHud_GetCursorPos_0060D740(nGuiBaseHudComponents*, float*)
uintptr_t re_stub_fn_431() { return 0; }
extern "C" uintptr_t re_stub_fn_432() asm("__Z29nGuiResource_IsValid_005AA0B0Pv"); // nGuiResource_IsValid_005AA0B0(void*)
uintptr_t re_stub_fn_432() { return 0; }
extern "C" uintptr_t re_stub_fn_433() asm("__Z29nGuiServer_CopyEvent_007C7F80PvPKv"); // nGuiServer_CopyEvent_007C7F80(void*, void const*)
uintptr_t re_stub_fn_433() { return 0; }
extern "C" uintptr_t re_stub_fn_434() asm("__Z29nGuiServer_RunScript_0051E910PKc"); // nGuiServer_RunScript_0051E910(char const*)
uintptr_t re_stub_fn_434() { return 0; }
extern "C" uintptr_t re_stub_fn_435() asm("__Z29nLevelRules_CheckWin_007FBE40P8re_nRootPaPj"); // nLevelRules_CheckWin_007FBE40(re_nRoot*, signed char*, unsigned int*)
uintptr_t re_stub_fn_435() { return 0; }
extern "C" uintptr_t re_stub_fn_436() asm("__Z29nOde_GetGeomUserData_0084E3C0Pv"); // nOde_GetGeomUserData_0084E3C0(void*)
uintptr_t re_stub_fn_436() { return 0; }
extern "C" uintptr_t re_stub_fn_437() asm("__Z29nOde_SetGeomMaterial_0084E400PvS_"); // nOde_SetGeomMaterial_0084E400(void*, void*)
uintptr_t re_stub_fn_437() { return 0; }
extern "C" uintptr_t re_stub_fn_438() asm("__Z29nPhysBody_Deactivate_0084C630Pv"); // nPhysBody_Deactivate_0084C630(void*)
uintptr_t re_stub_fn_438() { return 0; }
extern "C" uintptr_t re_stub_fn_439() asm("__Z29nPhysBody_EnablePair_0084C720PvS_"); // nPhysBody_EnablePair_0084C720(void*, void*)
uintptr_t re_stub_fn_439() { return 0; }
extern "C" uintptr_t re_stub_fn_440() asm("__Z29nPhysModel_GetMatrix_0088D7B0Pv"); // nPhysModel_GetMatrix_0088D7B0(void*)
uintptr_t re_stub_fn_440() { return 0; }
extern "C" uintptr_t re_stub_fn_441() asm("__Z29nSoldier_SyncStancePhysBoundsP10mblSoldier"); // nSoldier_SyncStancePhysBounds(mblSoldier*)
uintptr_t re_stub_fn_441() { return 0; }
extern "C" uintptr_t re_stub_fn_442() asm("__Z29nTerrain_GetSurfaceMaterialAtfff"); // nTerrain_GetSurfaceMaterialAt(float, float, float)
uintptr_t re_stub_fn_442() { return 0; }
extern "C" uintptr_t re_stub_fn_443() asm("__Z29nTerrain_VerifyCompiledChunksv"); // nTerrain_VerifyCompiledChunks()
uintptr_t re_stub_fn_443() { return 0; }
extern "C" uintptr_t re_stub_fn_444() asm("__Z29nWeapon_PostLoadInit_00485140P8re_nRoot"); // nWeapon_PostLoadInit_00485140(re_nRoot*)
uintptr_t re_stub_fn_444() { return 0; }
extern "C" uintptr_t re_stub_fn_445() asm("__Z30MeAssetFactoryDestroy_00889AA0Pv"); // MeAssetFactoryDestroy_00889AA0(void*)
uintptr_t re_stub_fn_445() { return 0; }
extern "C" uintptr_t re_stub_fn_446() asm("__Z30nAnimServer_HasTarget_00532990P8re_nRoot"); // nAnimServer_HasTarget_00532990(re_nRoot*)
uintptr_t re_stub_fn_446() { return 0; }
extern "C" uintptr_t re_stub_fn_447() asm("__Z30nDecal_SpawnExplosion_007FEA80iPKfii"); // nDecal_SpawnExplosion_007FEA80(int, float const*, int, int)
uintptr_t re_stub_fn_447() { return 0; }
extern "C" uintptr_t re_stub_fn_448() asm("__Z30nDevSvr_CleanAtlasDir_0053D6E0PKc"); // nDevSvr_CleanAtlasDir_0053D6E0(char const*)
uintptr_t re_stub_fn_448() { return 0; }
extern "C" uintptr_t re_stub_fn_449() asm("__Z30nEventHandler_Trigger_00521430Pv"); // nEventHandler_Trigger_00521430(void*)
uintptr_t re_stub_fn_449() { return 0; }
extern "C" uintptr_t re_stub_fn_450() asm("__Z30nGuiBrush_GetResource_007E6280P9nGuiBrushi"); // nGuiBrush_GetResource_007E6280(nGuiBrush*, int)
uintptr_t re_stub_fn_450() { return 0; }
extern "C" uintptr_t re_stub_fn_451() asm("__Z30nGuiCanvas_DrawCurves_007DCA80P10nGuiCanvas"); // nGuiCanvas_DrawCurves_007DCA80(nGuiCanvas*)
uintptr_t re_stub_fn_451() { return 0; }
extern "C" uintptr_t re_stub_fn_452() asm("__Z30nGuiDeploy_ShowSubTab_0075DFE0P16nGuiDeployScreeni"); // nGuiDeploy_ShowSubTab_0075DFE0(nGuiDeployScreen*, int)
uintptr_t re_stub_fn_452() { return 0; }
extern "C" uintptr_t re_stub_fn_453() asm("__Z30nGuiServer_GrowEvents_007CAD10P10nGuiServer"); // nGuiServer_GrowEvents_007CAD10(nGuiServer*)
uintptr_t re_stub_fn_453() { return 0; }
extern "C" uintptr_t re_stub_fn_454() asm("__Z30nGuiWidget_DrawBorder_007DE3B0P10nGuiWidgeti"); // nGuiWidget_DrawBorder_007DE3B0(nGuiWidget*, int)
uintptr_t re_stub_fn_454() { return 0; }
extern "C" uintptr_t re_stub_fn_455() asm("__Z30nGuiWindow_UpdateFade_007D3AB0P10nGuiWindow"); // nGuiWindow_UpdateFade_007D3AB0(nGuiWindow*)
uintptr_t re_stub_fn_455() { return 0; }
extern "C" uintptr_t re_stub_fn_456() asm("__Z30nLevel_GetTeamFaction_007F1EF0i"); // nLevel_GetTeamFaction_007F1EF0(int)
uintptr_t re_stub_fn_456() { return 0; }
extern "C" uintptr_t re_stub_fn_457() asm("__Z30nLevel_InitSpawnRules_007F0E40P8re_nRoot"); // nLevel_InitSpawnRules_007F0E40(re_nRoot*)
uintptr_t re_stub_fn_457() { return 0; }
extern "C" uintptr_t re_stub_fn_458() asm("__Z30nMusic_PlayLevelTheme_0083B710PKc"); // nMusic_PlayLevelTheme_0083B710(char const*)
uintptr_t re_stub_fn_458() { return 0; }
extern "C" uintptr_t re_stub_fn_459() asm("__Z30nNetServer_GetLocalId_005A4700v"); // nNetServer_GetLocalId_005A4700()
uintptr_t re_stub_fn_459() { return 0; }
extern "C" uintptr_t re_stub_fn_460() asm("__Z30nNetServer_KickClient_005A4600ji"); // nNetServer_KickClient_005A4600(unsigned int, int)
uintptr_t re_stub_fn_460() { return 0; }
extern "C" uintptr_t re_stub_fn_461() asm("__Z30nNetServer_SendPacket_005A4550PKvjiji"); // nNetServer_SendPacket_005A4550(void const*, unsigned int, int, unsigned int, int)
uintptr_t re_stub_fn_461() { return 0; }
extern "C" uintptr_t re_stub_fn_462() asm("__Z30nOpenAL_GenMaxSources_00427230PjS_"); // nOpenAL_GenMaxSources_00427230(unsigned int*, unsigned int*)
uintptr_t re_stub_fn_462() { return 0; }
extern "C" uintptr_t re_stub_fn_463() asm("__Z30nPhysBody_DisablePair_0084C760PvS_"); // nPhysBody_DisablePair_0084C760(void*, void*)
uintptr_t re_stub_fn_463() { return 0; }
extern "C" uintptr_t re_stub_fn_464() asm("__Z30nPhysInstance_Destroy_00889F40Pv"); // nPhysInstance_Destroy_00889F40(void*)
uintptr_t re_stub_fn_464() { return 0; }
extern "C" uintptr_t re_stub_fn_465() asm("__Z30nPhysPart_GetUserData_00883230Pv"); // nPhysPart_GetUserData_00883230(void*)
uintptr_t re_stub_fn_465() { return 0; }
extern "C" uintptr_t re_stub_fn_466() asm("__Z30nPhysPart_SetGeometry_00883370PvS_"); // nPhysPart_SetGeometry_00883370(void*, void*)
uintptr_t re_stub_fn_466() { return 0; }
extern "C" uintptr_t re_stub_fn_467() asm("__Z30nPhysique_ClearModels_004D2C40P15nPhysiqueServer"); // nPhysique_ClearModels_004D2C40(nPhysiqueServer*)
uintptr_t re_stub_fn_467() { return 0; }
extern "C" uintptr_t re_stub_fn_468() asm("__Z30nProp_GetAttachParent_004B4610P8re_nRoot"); // nProp_GetAttachParent_004B4610(re_nRoot*)
uintptr_t re_stub_fn_468() { return 0; }
extern "C" uintptr_t re_stub_fn_469() asm("__Z30nShapeNode_GetTexture_004FF560P8re_nRooti"); // nShapeNode_GetTexture_004FF560(re_nRoot*, int)
uintptr_t re_stub_fn_469() { return 0; }
extern "C" uintptr_t re_stub_fn_470() asm("__Z30nShapeNode_SetTexture_005007B0P8re_nRootiPKc"); // nShapeNode_SetTexture_005007B0(re_nRoot*, int, char const*)
uintptr_t re_stub_fn_470() { return 0; }
extern "C" uintptr_t re_stub_fn_471() asm("__Z30nSoldier_ApplyLagPose_007F2FF0P8re_nRooti"); // nSoldier_ApplyLagPose_007F2FF0(re_nRoot*, int)
uintptr_t re_stub_fn_471() { return 0; }
extern "C" uintptr_t re_stub_fn_472() asm("__Z30nSpider_CheckProximityDetonateP15mblSpiderCharged"); // nSpider_CheckProximityDetonate(mblSpiderCharge*, double)
uintptr_t re_stub_fn_472() { return 0; }
extern "C" uintptr_t re_stub_fn_473() asm("__Z30nTexture2_Load_007E2C00_HelperPvPKc"); // nTexture2_Load_007E2C00_Helper(void*, char const*)
uintptr_t re_stub_fn_473() { return 0; }
extern "C" uintptr_t re_stub_fn_474() asm("__Z30nTransformNode_Attach_0050F7C0P8re_nRootPvS1_"); // nTransformNode_Attach_0050F7C0(re_nRoot*, void*, void*)
uintptr_t re_stub_fn_474() { return 0; }
extern "C" uintptr_t re_stub_fn_475() asm("__Z31mblSoldier_ResetStateA_0048F4E0P8re_nRoot"); // mblSoldier_ResetStateA_0048F4E0(re_nRoot*)
uintptr_t re_stub_fn_475() { return 0; }
extern "C" uintptr_t re_stub_fn_476() asm("__Z31mblSoldier_ResetStateB_0048F890P8re_nRoot"); // mblSoldier_ResetStateB_0048F890(re_nRoot*)
uintptr_t re_stub_fn_476() { return 0; }
extern "C" uintptr_t re_stub_fn_477() asm("__Z31mblSoldier_ResetStateC_00491E00P8re_nRoot"); // mblSoldier_ResetStateC_00491E00(re_nRoot*)
uintptr_t re_stub_fn_477() { return 0; }
extern "C" uintptr_t re_stub_fn_478() asm("__Z31mblSoldier_SetIdentity_00809AF0P8re_nRootPKcS2_i"); // mblSoldier_SetIdentity_00809AF0(re_nRoot*, char const*, char const*, int)
uintptr_t re_stub_fn_478() { return 0; }
extern "C" uintptr_t re_stub_fn_479() asm("__Z31mblSoldier_SetSpawnPos_0048DD40P8re_nRootPKfS2_"); // mblSoldier_SetSpawnPos_0048DD40(re_nRoot*, float const*, float const*)
uintptr_t re_stub_fn_479() { return 0; }
extern "C" uintptr_t re_stub_fn_480() asm("__Z31nAnimServer_SetPreload_00532B80i"); // nAnimServer_SetPreload_00532B80(int)
uintptr_t re_stub_fn_480() { return 0; }
extern "C" uintptr_t re_stub_fn_481() asm("__Z31nBattleHacker_DispatchHackStateP15mblBattleHackerPKj"); // nBattleHacker_DispatchHackState(mblBattleHacker*, unsigned int const*)
uintptr_t re_stub_fn_481() { return 0; }
extern "C" uintptr_t re_stub_fn_482() asm("__Z31nDevSvr_GetAtlasPrefix_0053B6E0P4NStr"); // nDevSvr_GetAtlasPrefix_0053B6E0(NStr*)
uintptr_t re_stub_fn_482() { return 0; }
extern "C" uintptr_t re_stub_fn_483() asm("__Z31nGuiComboBox_CloseList_0079D330P12nGuiComboBoxb"); // nGuiComboBox_CloseList_0079D330(nGuiComboBox*, bool)
uintptr_t re_stub_fn_483() { return 0; }
extern "C" uintptr_t re_stub_fn_484() asm("__Z31nGuiControls_AssignKey_007805A0P10nGuiWidgetii"); // nGuiControls_AssignKey_007805A0(nGuiWidget*, int, int)
uintptr_t re_stub_fn_484() { return 0; }
extern "C" uintptr_t re_stub_fn_485() asm("__Z31nLevel_GetFactionTable_007F2200v"); // nLevel_GetFactionTable_007F2200()
uintptr_t re_stub_fn_485() { return 0; }
extern "C" uintptr_t re_stub_fn_486() asm("__Z31nNetServer_GetClientIp_005A4650ij"); // nNetServer_GetClientIp_005A4650(int, unsigned int)
uintptr_t re_stub_fn_486() { return 0; }
extern "C" uintptr_t re_stub_fn_487() asm("__Z31nNetServer_IsConnected_005A9EF0v"); // nNetServer_IsConnected_005A9EF0()
uintptr_t re_stub_fn_487() { return 0; }
extern "C" uintptr_t re_stub_fn_488() asm("__Z31nNetServer_LockCritSec_005A4DD0iPKc"); // nNetServer_LockCritSec_005A4DD0(int, char const*)
uintptr_t re_stub_fn_488() { return 0; }
extern "C" uintptr_t re_stub_fn_489() asm("__Z31nPhysAsset_AddGeometry_00883B60PvS_"); // nPhysAsset_AddGeometry_00883B60(void*, void*)
uintptr_t re_stub_fn_489() { return 0; }
extern "C" uintptr_t re_stub_fn_490() asm("__Z31nPhysGeom_AddPrimitive_008840C0PvS_"); // nPhysGeom_AddPrimitive_008840C0(void*, void*)
uintptr_t re_stub_fn_490() { return 0; }
extern "C" uintptr_t re_stub_fn_491() asm("__Z31nPhysPart_SetTransform_008835B0PvS_"); // nPhysPart_SetTransform_008835B0(void*, void*)
uintptr_t re_stub_fn_491() { return 0; }
extern "C" uintptr_t re_stub_fn_492() asm("__Z31nPhysique_DefaultTriCB_004D2320v"); // nPhysique_DefaultTriCB_004D2320()
uintptr_t re_stub_fn_492() { return 0; }
extern "C" uintptr_t re_stub_fn_493() asm("__Z31nProp_NeedsNetworkSync_004B32D0P8re_nRoot"); // nProp_NeedsNetworkSync_004B32D0(re_nRoot*)
uintptr_t re_stub_fn_493() { return 0; }
extern "C" uintptr_t re_stub_fn_494() asm("__Z31nSettings_InitDefaults_008074D0P9nSettings"); // nSettings_InitDefaults_008074D0(nSettings*)
uintptr_t re_stub_fn_494() { return 0; }
extern "C" uintptr_t re_stub_fn_495() asm("__Z31nShapeNode_SetAtlasTex_00500A60P8re_nRootiPKc"); // nShapeNode_SetAtlasTex_00500A60(re_nRoot*, int, char const*)
uintptr_t re_stub_fn_495() { return 0; }
extern "C" uintptr_t re_stub_fn_496() asm("__Z31nSoldier_GetHitboxNode_0048F3C0P8re_nRoot"); // nSoldier_GetHitboxNode_0048F3C0(re_nRoot*)
uintptr_t re_stub_fn_496() { return 0; }
extern "C" uintptr_t re_stub_fn_497() asm("__Z31nTeam_MapToTicketIndex_0058D880i"); // nTeam_MapToTicketIndex_0058D880(int)
uintptr_t re_stub_fn_497() { return 0; }
extern "C" uintptr_t re_stub_fn_498() asm("__Z32MstBridgeGetNewMaterial_0088F940Pv"); // MstBridgeGetNewMaterial_0088F940(void*)
uintptr_t re_stub_fn_498() { return 0; }
extern "C" uintptr_t re_stub_fn_499() asm("__Z32nBattleHacker_IsAuthorizedClientv"); // nBattleHacker_IsAuthorizedClient()
uintptr_t re_stub_fn_499() { return 0; }
extern "C" uintptr_t re_stub_fn_500() asm("__Z32nDevSvr_ExtractFilename_0040A7A0PK4NStrPS_"); // nDevSvr_ExtractFilename_0040A7A0(NStr const*, NStr*)
uintptr_t re_stub_fn_500() { return 0; }
extern "C" uintptr_t re_stub_fn_501() asm("__Z32nEventHandler_PostEvent_00521420PvRK10sGameEvent"); // nEventHandler_PostEvent_00521420(void*, sGameEvent const&)
uintptr_t re_stub_fn_501() { return 0; }
extern "C" uintptr_t re_stub_fn_502() asm("__Z32nGameServer_BroadcastFlagMessagePv"); // nGameServer_BroadcastFlagMessage(void*)
uintptr_t re_stub_fn_502() { return 0; }
extern "C" uintptr_t re_stub_fn_503() asm("__Z32nGameServer_Pkt26_Score_0080E3B0P11nGameServerPKh"); // nGameServer_Pkt26_Score_0080E3B0(nGameServer*, unsigned char const*)
uintptr_t re_stub_fn_503() { return 0; }
extern "C" uintptr_t re_stub_fn_504() asm("__Z32nGameServer_PlayMaterialImpactFxPKcjiPKfS2_"); // nGameServer_PlayMaterialImpactFx(char const*, unsigned int, int, float const*, float const*)
uintptr_t re_stub_fn_504() { return 0; }
extern "C" uintptr_t re_stub_fn_505() asm("__Z32nGameServer_ResetScores_0081FC40P11nGameServer"); // nGameServer_ResetScores_0081FC40(nGameServer*)
uintptr_t re_stub_fn_505() { return 0; }
extern "C" uintptr_t re_stub_fn_506() asm("__Z32nGuiAbe_HighlightWeapon_005E0AF0P7nGuiAbei"); // nGuiAbe_HighlightWeapon_005E0AF0(nGuiAbe*, int)
uintptr_t re_stub_fn_506() { return 0; }
extern "C" uintptr_t re_stub_fn_507() asm("__Z32nGuiHud_SetInputCapture_0080A5C0b"); // nGuiHud_SetInputCapture_0080A5C0(bool)
uintptr_t re_stub_fn_507() { return 0; }
extern "C" uintptr_t re_stub_fn_508() asm("__Z32nGuiServer_GetBlinkTime_007C4730P10nGuiServer"); // nGuiServer_GetBlinkTime_007C4730(nGuiServer*)
uintptr_t re_stub_fn_508() { return 0; }
extern "C" uintptr_t re_stub_fn_509() asm("__Z32nGuiServer_GetSkinByTag_006964C0P10nGuiServeri"); // nGuiServer_GetSkinByTag_006964C0(nGuiServer*, int)
uintptr_t re_stub_fn_509() { return 0; }
extern "C" uintptr_t re_stub_fn_510() asm("__Z32nGuiTextEntry_Backspace_005EE8A0P13nGuiTextEntry"); // nGuiTextEntry_Backspace_005EE8A0(nGuiTextEntry*)
uintptr_t re_stub_fn_510() { return 0; }
extern "C" uintptr_t re_stub_fn_511() asm("__Z32nGuiTextEntry_SetActive_005EF070P13nGuiTextEntryb"); // nGuiTextEntry_SetActive_005EF070(nGuiTextEntry*, bool)
uintptr_t re_stub_fn_511() { return 0; }
extern "C" uintptr_t re_stub_fn_512() asm("__Z32nGuiTextTable_ApplySort_006712D0P13nGuiTextTable"); // nGuiTextTable_ApplySort_006712D0(nGuiTextTable*)
uintptr_t re_stub_fn_512() { return 0; }
extern "C" uintptr_t re_stub_fn_513() asm("__Z32nGuiTextView_AppendLine_006708F0P12nGuiTextViewPKc"); // nGuiTextView_AppendLine_006708F0(nGuiTextView*, char const*)
uintptr_t re_stub_fn_513() { return 0; }
extern "C" uintptr_t re_stub_fn_514() asm("__Z32nGuiTrooper_SetAmmoType_005D3180P11nGuiTrooperi"); // nGuiTrooper_SetAmmoType_005D3180(nGuiTrooper*, int)
uintptr_t re_stub_fn_514() { return 0; }
extern "C" uintptr_t re_stub_fn_515() asm("__Z32nGuiWindow_SetDismissed_007D3A20P10nGuiWindowb"); // nGuiWindow_SetDismissed_007D3A20(nGuiWindow*, bool)
uintptr_t re_stub_fn_515() { return 0; }
extern "C" uintptr_t re_stub_fn_516() asm("__Z32nLevel_GetMissionScript_007F2220PKc"); // nLevel_GetMissionScript_007F2220(char const*)
uintptr_t re_stub_fn_516() { return 0; }
extern "C" uintptr_t re_stub_fn_517() asm("__Z32nLocalPlayer_GetSoldier_00468680v"); // nLocalPlayer_GetSoldier_00468680()
uintptr_t re_stub_fn_517() { return 0; }
extern "C" uintptr_t re_stub_fn_518() asm("__Z32nNetServer_AdjustTimers_005A4BB0di"); // nNetServer_AdjustTimers_005A4BB0(double, int)
uintptr_t re_stub_fn_518() { return 0; }
extern "C" uintptr_t re_stub_fn_519() asm("__Z32nPhysAsset_FindGeometry_0088A1A0PvPKc"); // nPhysAsset_FindGeometry_0088A1A0(void*, char const*)
uintptr_t re_stub_fn_519() { return 0; }
extern "C" uintptr_t re_stub_fn_520() asm("__Z32nPhysAsset_GetPartCount_00883920Pv"); // nPhysAsset_GetPartCount_00883920(void*)
uintptr_t re_stub_fn_520() { return 0; }
extern "C" uintptr_t re_stub_fn_521() asm("__Z32nPhysInstance_FindModel_0088A1C0PvPKc"); // nPhysInstance_FindModel_0088A1C0(void*, char const*)
uintptr_t re_stub_fn_521() { return 0; }
extern "C" uintptr_t re_stub_fn_522() asm("__Z32nRender_ResetFrameClock_00471A50v"); // nRender_ResetFrameClock_00471A50()
uintptr_t re_stub_fn_522() { return 0; }
extern "C" uintptr_t re_stub_fn_523() asm("__Z32nShapeNode_RenderShader_004FB340P10nShapeNodePvS1_S1_"); // nShapeNode_RenderShader_004FB340(nShapeNode*, void*, void*, void*)
uintptr_t re_stub_fn_523() { return 0; }
extern "C" uintptr_t re_stub_fn_524() asm("__Z33mblSoldier_GetExpireTime_0048E030P8re_nRoot"); // mblSoldier_GetExpireTime_0048E030(re_nRoot*)
uintptr_t re_stub_fn_524() { return 0; }
extern "C" uintptr_t re_stub_fn_525() asm("__Z33mblSoldier_SetWeaponSlot_0048DB00P8re_nRootii"); // mblSoldier_SetWeaponSlot_0048DB00(re_nRoot*, int, int)
uintptr_t re_stub_fn_525() { return 0; }
extern "C" uintptr_t re_stub_fn_526() asm("__Z33nDedicated_OnLevelLoaded_00953F80v"); // nDedicated_OnLevelLoaded_00953F80()
uintptr_t re_stub_fn_526() { return 0; }
extern "C" uintptr_t re_stub_fn_527() asm("__Z33nGameServer_BroadcastWeaponChangeiPvi"); // nGameServer_BroadcastWeaponChange(int, void*, int)
uintptr_t re_stub_fn_527() { return 0; }
extern "C" uintptr_t re_stub_fn_528() asm("__Z33nGameServer_GetScoreRank_00820AD0P11nGameServerPKc"); // nGameServer_GetScoreRank_00820AD0(nGameServer*, char const*)
uintptr_t re_stub_fn_528() { return 0; }
extern "C" uintptr_t re_stub_fn_529() asm("__Z33nGameServer_LogKillEvent_00823370P11nGameServerP8re_nRootjS2_i"); // nGameServer_LogKillEvent_00823370(nGameServer*, re_nRoot*, unsigned int, re_nRoot*, int)
uintptr_t re_stub_fn_529() { return 0; }
extern "C" uintptr_t re_stub_fn_530() asm("__Z33nGameServer_SetParam12D0_0080A7B0i"); // nGameServer_SetParam12D0_0080A7B0(int)
uintptr_t re_stub_fn_530() { return 0; }
extern "C" uintptr_t re_stub_fn_531() asm("__Z33nGameServer_SetParam12D8_0080C860i"); // nGameServer_SetParam12D8_0080C860(int)
uintptr_t re_stub_fn_531() { return 0; }
extern "C" uintptr_t re_stub_fn_532() asm("__Z33nGameServer_SetParam12DC_0080C7C0i"); // nGameServer_SetParam12DC_0080C7C0(int)
uintptr_t re_stub_fn_532() { return 0; }
extern "C" uintptr_t re_stub_fn_533() asm("__Z33nGameServer_TraceHitscan_008365E0P11nGameServeriPKfS2_P8re_nRootPvS5_"); // nGameServer_TraceHitscan_008365E0(nGameServer*, int, float const*, float const*, re_nRoot*, void*, void*)
uintptr_t re_stub_fn_533() { return 0; }
extern "C" uintptr_t re_stub_fn_534() asm("__Z33nGuiClientWindow_OnEvent_00608360P16nGuiClientWindowRK9nGuiEvent"); // nGuiClientWindow_OnEvent_00608360(nGuiClientWindow*, nGuiEvent const&)
uintptr_t re_stub_fn_534() { return 0; }
extern "C" uintptr_t re_stub_fn_535() asm("__Z33nGuiCreateAccount_Submit_0076B230P26nGuiCreateNewAccountScreen"); // nGuiCreateAccount_Submit_0076B230(nGuiCreateNewAccountScreen*)
uintptr_t re_stub_fn_535() { return 0; }
extern "C" uintptr_t re_stub_fn_536() asm("__Z33nGuiHud_SelectWeaponSlot_005D0140P21nGuiBaseHudComponentsi"); // nGuiHud_SelectWeaponSlot_005D0140(nGuiBaseHudComponents*, int)
uintptr_t re_stub_fn_536() { return 0; }
extern "C" uintptr_t re_stub_fn_537() asm("__Z33nGuiTextEntry_CursorLeft_005EE820P13nGuiTextEntry"); // nGuiTextEntry_CursorLeft_005EE820(nGuiTextEntry*)
uintptr_t re_stub_fn_537() { return 0; }
extern "C" uintptr_t re_stub_fn_538() asm("__Z33nGuiTextEntry_DeleteChar_005EE8E0P13nGuiTextEntry"); // nGuiTextEntry_DeleteChar_005EE8E0(nGuiTextEntry*)
uintptr_t re_stub_fn_538() { return 0; }
extern "C" uintptr_t re_stub_fn_539() asm("__Z33nLevel_GetSpawnTransform_007F2460iiiPfS_"); // nLevel_GetSpawnTransform_007F2460(int, int, int, float*, float*)
uintptr_t re_stub_fn_539() { return 0; }
extern "C" uintptr_t re_stub_fn_540() asm("__Z33nNetServer_UnlockCritSec_005A4000v"); // nNetServer_UnlockCritSec_005A4000()
uintptr_t re_stub_fn_540() { return 0; }
extern "C" uintptr_t re_stub_fn_541() asm("__Z33nResourceServer_Instance_00405E20v"); // nResourceServer_Instance_00405E20()
uintptr_t re_stub_fn_541() { return 0; }
extern "C" uintptr_t re_stub_fn_542() asm("__Z33nShapeNode_LoadResources_004F7940P10nShapeNode"); // nShapeNode_LoadResources_004F7940(nShapeNode*)
uintptr_t re_stub_fn_542() { return 0; }
extern "C" uintptr_t re_stub_fn_543() asm("__Z33nTexture2_GetSize_007E2E70_HelperPvPtS0_"); // nTexture2_GetSize_007E2E70_Helper(void*, unsigned short*, unsigned short*)
uintptr_t re_stub_fn_543() { return 0; }
extern "C" uintptr_t re_stub_fn_544() asm("__Z33nTexture2_Release_007E2B90_HelperPv"); // nTexture2_Release_007E2B90_Helper(void*)
uintptr_t re_stub_fn_544() { return 0; }
extern "C" uintptr_t re_stub_fn_545() asm("__Z34mblSoldier_CleanupPhysics_0048F940P8re_nRoot"); // mblSoldier_CleanupPhysics_0048F940(re_nRoot*)
uintptr_t re_stub_fn_545() { return 0; }
extern "C" uintptr_t re_stub_fn_546() asm("__Z34mblSoldier_IsDeadOrInvuln_0048DE90P8re_nRoot"); // mblSoldier_IsDeadOrInvuln_0048DE90(re_nRoot*)
uintptr_t re_stub_fn_546() { return 0; }
extern "C" uintptr_t re_stub_fn_547() asm("__Z34mblSoldier_SetPlayerIndex_0048E010P8re_nRooti"); // mblSoldier_SetPlayerIndex_0048E010(re_nRoot*, int)
uintptr_t re_stub_fn_547() { return 0; }
extern "C" uintptr_t re_stub_fn_548() asm("__Z34nBattleHacker_OnGridClick_0046A760Pv"); // nBattleHacker_OnGridClick_0046A760(void*)
uintptr_t re_stub_fn_548() { return 0; }
extern "C" uintptr_t re_stub_fn_549() asm("__Z34nGameMode_PostLevelAttach_004A6160v"); // nGameMode_PostLevelAttach_004A6160()
uintptr_t re_stub_fn_549() { return 0; }
extern "C" uintptr_t re_stub_fn_550() asm("__Z34nGameServer_AddPlayerStat_0081FCF0P11nGameServerPKcii"); // nGameServer_AddPlayerStat_0081FCF0(nGameServer*, char const*, int, int)
uintptr_t re_stub_fn_550() { return 0; }
extern "C" uintptr_t re_stub_fn_551() asm("__Z34nGameServer_GetPlayerRole_00820430P11nGameServerPKc"); // nGameServer_GetPlayerRole_00820430(nGameServer*, char const*)
uintptr_t re_stub_fn_551() { return 0; }
extern "C" uintptr_t re_stub_fn_552() asm("__Z34nGameServer_GetPlayerStat_00820300P11nGameServerPKci"); // nGameServer_GetPlayerStat_00820300(nGameServer*, char const*, int)
uintptr_t re_stub_fn_552() { return 0; }
extern "C" uintptr_t re_stub_fn_553() asm("__Z34nGameServer_GetPlayerTeam_00820580P11nGameServerPKc"); // nGameServer_GetPlayerTeam_00820580(nGameServer*, char const*)
uintptr_t re_stub_fn_553() { return 0; }
extern "C" uintptr_t re_stub_fn_554() asm("__Z34nGameServer_GetScoreBadge_00820EC0P11nGameServerPKc"); // nGameServer_GetScoreBadge_00820EC0(nGameServer*, char const*)
uintptr_t re_stub_fn_554() { return 0; }
extern "C" uintptr_t re_stub_fn_555() asm("__Z34nGameServer_GetScoreField_008201B0P11nGameServerPKc"); // nGameServer_GetScoreField_008201B0(nGameServer*, char const*)
uintptr_t re_stub_fn_555() { return 0; }
extern "C" uintptr_t re_stub_fn_556() asm("__Z34nGameServer_GetScoreField_00820980P11nGameServerPKc"); // nGameServer_GetScoreField_00820980(nGameServer*, char const*)
uintptr_t re_stub_fn_556() { return 0; }
extern "C" uintptr_t re_stub_fn_557() asm("__Z34nGameServer_GetScoreField_00820C20P11nGameServerPKc"); // nGameServer_GetScoreField_00820C20(nGameServer*, char const*)
uintptr_t re_stub_fn_557() { return 0; }
extern "C" uintptr_t re_stub_fn_558() asm("__Z34nGameServer_Pkt2E_AdminFF_0081E4D0P11nGameServerPKhj"); // nGameServer_Pkt2E_AdminFF_0081E4D0(nGameServer*, unsigned char const*, unsigned int)
uintptr_t re_stub_fn_558() { return 0; }
extern "C" uintptr_t re_stub_fn_559() asm("__Z34nGameServer_Pkt33_AdminTK_0081ED00P11nGameServerPKhj"); // nGameServer_Pkt33_AdminTK_0081ED00(nGameServer*, unsigned char const*, unsigned int)
uintptr_t re_stub_fn_559() { return 0; }
extern "C" uintptr_t re_stub_fn_560() asm("__Z34nGuiBaseHud_HandleChatKey_0060D8D0P21nGuiBaseHudComponentsi"); // nGuiBaseHud_HandleChatKey_0060D8D0(nGuiBaseHudComponents*, int)
uintptr_t re_stub_fn_560() { return 0; }
extern "C" uintptr_t re_stub_fn_561() asm("__Z34nGuiBriefing_ApplyMapRect_0079FD30P18nGuiBriefingScreen"); // nGuiBriefing_ApplyMapRect_0079FD30(nGuiBriefingScreen*)
uintptr_t re_stub_fn_561() { return 0; }
extern "C" uintptr_t re_stub_fn_562() asm("__Z34nGuiDeploy_FinishPopulate_00760DB0P16nGuiDeployScreen"); // nGuiDeploy_FinishPopulate_00760DB0(nGuiDeployScreen*)
uintptr_t re_stub_fn_562() { return 0; }
extern "C" uintptr_t re_stub_fn_563() asm("__Z34nGuiGameSettings_ShowTabA_00754D40P10nGuiWidgetb"); // nGuiGameSettings_ShowTabA_00754D40(nGuiWidget*, bool)
uintptr_t re_stub_fn_563() { return 0; }
extern "C" uintptr_t re_stub_fn_564() asm("__Z34nGuiGameSettings_ShowTabB_00742600P10nGuiWidgetb"); // nGuiGameSettings_ShowTabB_00742600(nGuiWidget*, bool)
uintptr_t re_stub_fn_564() { return 0; }
extern "C" uintptr_t re_stub_fn_565() asm("__Z34nGuiServer_GetDefaultSkin_005CF210P10nGuiServer"); // nGuiServer_GetDefaultSkin_005CF210(nGuiServer*)
uintptr_t re_stub_fn_565() { return 0; }
extern "C" uintptr_t re_stub_fn_566() asm("__Z34nGuiServer_SendSidePacket_0042E4D0Pvi"); // nGuiServer_SendSidePacket_0042E4D0(void*, int)
uintptr_t re_stub_fn_566() { return 0; }
extern "C" uintptr_t re_stub_fn_567() asm("__Z34nGuiTextEntry_CursorRight_005EE860P13nGuiTextEntry"); // nGuiTextEntry_CursorRight_005EE860(nGuiTextEntry*)
uintptr_t re_stub_fn_567() { return 0; }
extern "C" uintptr_t re_stub_fn_568() asm("__Z34nGuiTextView_UpdateSlider_0066E6E0P12nGuiTextView"); // nGuiTextView_UpdateSlider_0066E6E0(nGuiTextView*)
uintptr_t re_stub_fn_568() { return 0; }
extern "C" uintptr_t re_stub_fn_569() asm("__Z34nGuiWidget_GetOwnerWindow_007DDC30P10nGuiWidget"); // nGuiWidget_GetOwnerWindow_007DDC30(nGuiWidget*)
uintptr_t re_stub_fn_569() { return 0; }
extern "C" uintptr_t re_stub_fn_570() asm("__Z34nLocalSoldier_PostNetTick_0049DCF0P8re_nRoot"); // nLocalSoldier_PostNetTick_0049DCF0(re_nRoot*)
uintptr_t re_stub_fn_570() { return 0; }
extern "C" uintptr_t re_stub_fn_571() asm("__Z34nNetServer_SetClientReady_005A4740ji"); // nNetServer_SetClientReady_005A4740(unsigned int, int)
uintptr_t re_stub_fn_571() { return 0; }
extern "C" uintptr_t re_stub_fn_572() asm("__Z34nResourceServer_LogHandle_00403F40Pv"); // nResourceServer_LogHandle_00403F40(void*)
uintptr_t re_stub_fn_572() { return 0; }
extern "C" uintptr_t re_stub_fn_573() asm("__Z34nShapeNode_RenderGeometry_004FACE0P10nShapeNodePv"); // nShapeNode_RenderGeometry_004FACE0(nShapeNode*, void*)
uintptr_t re_stub_fn_573() { return 0; }
extern "C" uintptr_t re_stub_fn_574() asm("__Z34nTransform_GetWorldMatrix_00468870P8re_nRoot"); // nTransform_GetWorldMatrix_00468870(re_nRoot*)
uintptr_t re_stub_fn_574() { return 0; }
extern "C" uintptr_t re_stub_fn_575() asm("__Z34nVariableServer_GetHandle_00519E20PKc"); // nVariableServer_GetHandle_00519E20(char const*)
uintptr_t re_stub_fn_575() { return 0; }
extern "C" uintptr_t re_stub_fn_576() asm("__Z35nDedicated_NotifyMapChange_00954030PKv"); // nDedicated_NotifyMapChange_00954030(void const*)
uintptr_t re_stub_fn_576() { return 0; }
extern "C" uintptr_t re_stub_fn_577() asm("__Z35nGameServer_ApplyGlassBreakOrImpactPvS_fPKf"); // nGameServer_ApplyGlassBreakOrImpact(void*, void*, float, float const*)
uintptr_t re_stub_fn_577() { return 0; }
extern "C" uintptr_t re_stub_fn_578() asm("__Z35nGameServer_AutoAssignSlot_008176A0P11nGameServeri"); // nGameServer_AutoAssignSlot_008176A0(nGameServer*, int)
uintptr_t re_stub_fn_578() { return 0; }
extern "C" uintptr_t re_stub_fn_579() asm("__Z35nGameServer_CollectSoldiersInRadiusPKffiP6NArrayIPvEi"); // nGameServer_CollectSoldiersInRadius(float const*, float, int, NArray<void*>*, int)
uintptr_t re_stub_fn_579() { return 0; }
extern "C" uintptr_t re_stub_fn_580() asm("__Z35nGameServer_Pkt2C_AdminMap_0081E220P11nGameServerPKhj"); // nGameServer_Pkt2C_AdminMap_0081E220(nGameServer*, unsigned char const*, unsigned int)
uintptr_t re_stub_fn_580() { return 0; }
extern "C" uintptr_t re_stub_fn_581() asm("__Z35nGameServer_Pkt2D_AdminEnd_0081E3C0P11nGameServerPKhj"); // nGameServer_Pkt2D_AdminEnd_0081E3C0(nGameServer*, unsigned char const*, unsigned int)
uintptr_t re_stub_fn_581() { return 0; }
extern "C" uintptr_t re_stub_fn_582() asm("__Z35nGameServer_Pkt30_AdminMsg_008274D0P11nGameServerPKhj"); // nGameServer_Pkt30_AdminMsg_008274D0(nGameServer*, unsigned char const*, unsigned int)
uintptr_t re_stub_fn_582() { return 0; }
extern "C" uintptr_t re_stub_fn_583() asm("__Z35nGameServer_Pkt31_AdminBal_0081E9F0P11nGameServerPKhj"); // nGameServer_Pkt31_AdminBal_0081E9F0(nGameServer*, unsigned char const*, unsigned int)
uintptr_t re_stub_fn_583() { return 0; }
extern "C" uintptr_t re_stub_fn_584() asm("__Z35nGameServer_PrepareSession_00816AD0P11nGameServer"); // nGameServer_PrepareSession_00816AD0(nGameServer*)
uintptr_t re_stub_fn_584() { return 0; }
extern "C" uintptr_t re_stub_fn_585() asm("__Z35nGameServer_RefreshTeamHud_008102E0P11nGameServer"); // nGameServer_RefreshTeamHud_008102E0(nGameServer*)
uintptr_t re_stub_fn_585() { return 0; }
extern "C" uintptr_t re_stub_fn_586() asm("__Z35nGameServer_RoleToScoreCat_0080CA80i"); // nGameServer_RoleToScoreCat_0080CA80(int)
uintptr_t re_stub_fn_586() { return 0; }
extern "C" uintptr_t re_stub_fn_587() asm("__Z35nGameServer_SendWorldState_0081A910P11nGameServerji"); // nGameServer_SendWorldState_0081A910(nGameServer*, unsigned int, int)
uintptr_t re_stub_fn_587() { return 0; }
extern "C" uintptr_t re_stub_fn_588() asm("__Z35nGameServer_SyncPlayerInfo_00809E60P11sPlayerInfoii"); // nGameServer_SyncPlayerInfo_00809E60(sPlayerInfo*, int, int)
uintptr_t re_stub_fn_588() { return 0; }
extern "C" uintptr_t re_stub_fn_589() asm("__Z35nGuiBriefing_ToggleMapMode_0079F9C0P18nGuiBriefingScreenb"); // nGuiBriefing_ToggleMapMode_0079F9C0(nGuiBriefingScreen*, bool)
uintptr_t re_stub_fn_589() { return 0; }
extern "C" uintptr_t re_stub_fn_590() asm("__Z35nGuiCommandMenu_PositionAt_00798090P15nGuiCommandMenuff"); // nGuiCommandMenu_PositionAt_00798090(nGuiCommandMenu*, float, float)
uintptr_t re_stub_fn_590() { return 0; }
extern "C" uintptr_t re_stub_fn_591() asm("__Z35nGuiHud_SetSelectedFaction_0080A6D0i"); // nGuiHud_SetSelectedFaction_0080A6D0(int)
uintptr_t re_stub_fn_591() { return 0; }
extern "C" uintptr_t re_stub_fn_592() asm("__Z35nGuiInternetGame_ClearList_0072BCC0P10nGuiWidget"); // nGuiInternetGame_ClearList_0072BCC0(nGuiWidget*)
uintptr_t re_stub_fn_592() { return 0; }
extern "C" uintptr_t re_stub_fn_593() asm("__Z35nGuiLoginScreen_GetClanTag_005F59F0P15nGuiLoginScreen"); // nGuiLoginScreen_GetClanTag_005F59F0(nGuiLoginScreen*)
uintptr_t re_stub_fn_593() { return 0; }
extern "C" uintptr_t re_stub_fn_594() asm("__Z35nGuiLoginScreen_GetNetNick_005F24F0P15nGuiLoginScreen"); // nGuiLoginScreen_GetNetNick_005F24F0(nGuiLoginScreen*)
uintptr_t re_stub_fn_594() { return 0; }
extern "C" uintptr_t re_stub_fn_595() asm("__Z35nGuiPersonalInfo_SaveField_0042F5F0PKcS0_"); // nGuiPersonalInfo_SaveField_0042F5F0(char const*, char const*)
uintptr_t re_stub_fn_595() { return 0; }
extern "C" uintptr_t re_stub_fn_596() asm("__Z35nGuiSelectionBox_GetItemAt_006C87C0P10nGuiWidgeti"); // nGuiSelectionBox_GetItemAt_006C87C0(nGuiWidget*, int)
uintptr_t re_stub_fn_596() { return 0; }
extern "C" uintptr_t re_stub_fn_597() asm("__Z35nGuiServer_UnloadResources_007C7780P10nGuiServer"); // nGuiServer_UnloadResources_007C7780(nGuiServer*)
uintptr_t re_stub_fn_597() { return 0; }
extern "C" uintptr_t re_stub_fn_598() asm("__Z35nGuiTextTable_UpdateScroll_00671560P13nGuiTextTable"); // nGuiTextTable_UpdateScroll_00671560(nGuiTextTable*)
uintptr_t re_stub_fn_598() { return 0; }
extern "C" uintptr_t re_stub_fn_599() asm("__Z35nGuiTextView_GetTotalLines_0066DD60P12nGuiTextView"); // nGuiTextView_GetTotalLines_0066DD60(nGuiTextView*)
uintptr_t re_stub_fn_599() { return 0; }
extern "C" uintptr_t re_stub_fn_600() asm("__Z35nGuiTextView_SyncScrollBar_0066DDB0P12nGuiTextView"); // nGuiTextView_SyncScrollBar_0066DDB0(nGuiTextView*)
uintptr_t re_stub_fn_600() { return 0; }
extern "C" uintptr_t re_stub_fn_601() asm("__Z35nGuiTrooper_RefreshReticle_005D46E0P11nGuiTrooper"); // nGuiTrooper_RefreshReticle_005D46E0(nGuiTrooper*)
uintptr_t re_stub_fn_601() { return 0; }
extern "C" uintptr_t re_stub_fn_602() asm("__Z35nRenderContext_GetVariable_004230D0Pvi"); // nRenderContext_GetVariable_004230D0(void*, int)
uintptr_t re_stub_fn_602() { return 0; }
extern "C" uintptr_t re_stub_fn_603() asm("__Z35nShapeNode_UnloadResources_004F37F0P10nShapeNode"); // nShapeNode_UnloadResources_004F37F0(nShapeNode*)
uintptr_t re_stub_fn_603() { return 0; }
extern "C" uintptr_t re_stub_fn_604() asm("__Z35nWeapon_GetExplosionFxType_007FEA20i"); // nWeapon_GetExplosionFxType_007FEA20(int)
uintptr_t re_stub_fn_604() { return 0; }
extern "C" uintptr_t re_stub_fn_605() asm("__Z36mblSoldier_SetCrouchOrProne_00492E20P8re_nRooti"); // mblSoldier_SetCrouchOrProne_00492E20(re_nRoot*, int)
uintptr_t re_stub_fn_605() { return 0; }
extern "C" uintptr_t re_stub_fn_606() asm("__Z36mblSoldier_SetOwnerClientId_0048E050P8re_nRootj"); // mblSoldier_SetOwnerClientId_0048E050(re_nRoot*, unsigned int)
uintptr_t re_stub_fn_606() { return 0; }
extern "C" uintptr_t re_stub_fn_607() asm("__Z36nGameServer_ClearLevelPools_0081F7E0P11nGameServer"); // nGameServer_ClearLevelPools_0081F7E0(nGameServer*)
uintptr_t re_stub_fn_607() { return 0; }
extern "C" uintptr_t re_stub_fn_608() asm("__Z36nGameServer_GetPlayerBadges_00820D70P11nGameServerPKc"); // nGameServer_GetPlayerBadges_00820D70(nGameServer*, char const*)
uintptr_t re_stub_fn_608() { return 0; }
extern "C" uintptr_t re_stub_fn_609() asm("__Z36nGameServer_Pkt2B_AdminPass_0081DE40P11nGameServerPKhj"); // nGameServer_Pkt2B_AdminPass_0081DE40(nGameServer*, unsigned char const*, unsigned int)
uintptr_t re_stub_fn_609() { return 0; }
extern "C" uintptr_t re_stub_fn_610() asm("__Z36nGameServer_Pkt2F_AdminTime_0081E6C0P11nGameServerPKhj"); // nGameServer_Pkt2F_AdminTime_0081E6C0(nGameServer*, unsigned char const*, unsigned int)
uintptr_t re_stub_fn_610() { return 0; }
extern "C" uintptr_t re_stub_fn_611() asm("__Z36nGameServer_Pkt32_AdminKick_0081EBE0P11nGameServerPKhj"); // nGameServer_Pkt32_AdminKick_0081EBE0(nGameServer*, unsigned char const*, unsigned int)
uintptr_t re_stub_fn_611() { return 0; }
extern "C" uintptr_t re_stub_fn_612() asm("__Z36nGameServer_Pkt38_AdminHost_0081DA10P11nGameServerPKhj"); // nGameServer_Pkt38_AdminHost_0081DA10(nGameServer*, unsigned char const*, unsigned int)
uintptr_t re_stub_fn_612() { return 0; }
extern "C" uintptr_t re_stub_fn_613() asm("__Z36nGameServer_Pkt3B_AdminWarn_00836CE0P11nGameServerPKhj"); // nGameServer_Pkt3B_AdminWarn_00836CE0(nGameServer*, unsigned char const*, unsigned int)
uintptr_t re_stub_fn_613() { return 0; }
extern "C" uintptr_t re_stub_fn_614() asm("__Z36nGameServer_SetPlayerBadges_00820850P11nGameServerPKch"); // nGameServer_SetPlayerBadges_00820850(nGameServer*, char const*, unsigned char)
uintptr_t re_stub_fn_614() { return 0; }
extern "C" uintptr_t re_stub_fn_615() asm("__Z36nGameServer_TriggerOrdnanceExplosionPfiPvs"); // nGameServer_TriggerOrdnanceExplosion(float*, int, void*, short)
uintptr_t re_stub_fn_615() { return 0; }
extern "C" uintptr_t re_stub_fn_616() asm("__Z36nGameServer_UpdateRadarBlip_008133A0P11nGameServerPKfP8re_nRoot"); // nGameServer_UpdateRadarBlip_008133A0(nGameServer*, float const*, re_nRoot*)
uintptr_t re_stub_fn_616() { return 0; }
extern "C" uintptr_t re_stub_fn_617() asm("__Z36nGuiAudioScreen_ApplySlider_00470DC0P15nGuiAudioScreeni"); // nGuiAudioScreen_ApplySlider_00470DC0(nGuiAudioScreen*, int)
uintptr_t re_stub_fn_617() { return 0; }
extern "C" uintptr_t re_stub_fn_618() asm("__Z36nGuiBaseHud_CheckKeyBinding_007E03C0ii"); // nGuiBaseHud_CheckKeyBinding_007E03C0(int, int)
uintptr_t re_stub_fn_618() { return 0; }
extern "C" uintptr_t re_stub_fn_619() asm("__Z36nGuiControlsSpec_ResetBinds_007756B0P26nGuiControlsSpeceficScreen"); // nGuiControlsSpec_ResetBinds_007756B0(nGuiControlsSpeceficScreen*)
uintptr_t re_stub_fn_619() { return 0; }
extern "C" uintptr_t re_stub_fn_620() asm("__Z36nGuiFormLayout_StringToEdge_007E66D0PKc"); // nGuiFormLayout_StringToEdge_007E66D0(char const*)
uintptr_t re_stub_fn_620() { return 0; }
extern "C" uintptr_t re_stub_fn_621() asm("__Z36nGuiLoginScreen_GetNickname_005F29B0P15nGuiLoginScreen"); // nGuiLoginScreen_GetNickname_005F29B0(nGuiLoginScreen*)
uintptr_t re_stub_fn_621() { return 0; }
extern "C" uintptr_t re_stub_fn_622() asm("__Z36nGuiLoginScreen_OnConnError_005F3C00P15nGuiLoginScreen"); // nGuiLoginScreen_OnConnError_005F3C00(nGuiLoginScreen*)
uintptr_t re_stub_fn_622() { return 0; }
extern "C" uintptr_t re_stub_fn_623() asm("__Z36nGuiOptionsScreen_SwitchTab_00706550P17nGuiOptionsScreeni"); // nGuiOptionsScreen_SwitchTab_00706550(nGuiOptionsScreen*, int)
uintptr_t re_stub_fn_623() { return 0; }
extern "C" uintptr_t re_stub_fn_624() asm("__Z36nGuiServerInfo_BeginConnect_0068CF60P20nGuiServerInfoScreen"); // nGuiServerInfo_BeginConnect_0068CF60(nGuiServerInfoScreen*)
uintptr_t re_stub_fn_624() { return 0; }
extern "C" uintptr_t re_stub_fn_625() asm("__Z36nGuiServer_EnsureSkinLoaded_007CBD50P10nGuiServer"); // nGuiServer_EnsureSkinLoaded_007CBD50(nGuiServer*)
uintptr_t re_stub_fn_625() { return 0; }
extern "C" uintptr_t re_stub_fn_626() asm("__Z36nGuiServer_SetRootWindowObj_007CB2A0P10nGuiServerP10nGuiWindow"); // nGuiServer_SetRootWindowObj_007CB2A0(nGuiServer*, nGuiWindow*)
uintptr_t re_stub_fn_626() { return 0; }
extern "C" uintptr_t re_stub_fn_627() asm("__Z36nGuiServer_SetWaitingCursor_007CCC20b"); // nGuiServer_SetWaitingCursor_007CCC20(bool)
uintptr_t re_stub_fn_627() { return 0; }
extern "C" uintptr_t re_stub_fn_628() asm("__Z36nGuiSideTraining_SetVisible_0067B9C0P10nGuiWidgetb"); // nGuiSideTraining_SetVisible_0067B9C0(nGuiWidget*, bool)
uintptr_t re_stub_fn_628() { return 0; }
extern "C" uintptr_t re_stub_fn_629() asm("__Z36nGuiTrainingScreen_LockTabs_0066C210P18nGuiTrainingScreenb"); // nGuiTrainingScreen_LockTabs_0066C210(nGuiTrainingScreen*, bool)
uintptr_t re_stub_fn_629() { return 0; }
extern "C" uintptr_t re_stub_fn_630() asm("__Z36nGuiTrooper_ApplyWeaponFont_005D1040P11nGuiTrooperPKc"); // nGuiTrooper_ApplyWeaponFont_005D1040(nGuiTrooper*, char const*)
uintptr_t re_stub_fn_630() { return 0; }
extern "C" uintptr_t re_stub_fn_631() asm("__Z36nGuiVideoScreen_ApplyPreset_006647A0P15nGuiVideoScreen"); // nGuiVideoScreen_ApplyPreset_006647A0(nGuiVideoScreen*)
uintptr_t re_stub_fn_631() { return 0; }
extern "C" uintptr_t re_stub_fn_632() asm("__Z36nGuiXRangeScreen_SetVisible_0065F580P10nGuiWidgetb"); // nGuiXRangeScreen_SetVisible_0065F580(nGuiWidget*, bool)
uintptr_t re_stub_fn_632() { return 0; }
extern "C" uintptr_t re_stub_fn_633() asm("__Z36nPhysAsset_GetDefaultRadius_00883B20Pv"); // nPhysAsset_GetDefaultRadius_00883B20(void*)
uintptr_t re_stub_fn_633() { return 0; }
extern "C" uintptr_t re_stub_fn_634() asm("__Z36nPlayerList_RegisterProfile_00432060ji"); // nPlayerList_RegisterProfile_00432060(unsigned int, int)
uintptr_t re_stub_fn_634() { return 0; }
extern "C" uintptr_t re_stub_fn_635() asm("__Z37MeAssetFactoryCreateInstance_00889AF0PvS_PKfiS_S_"); // MeAssetFactoryCreateInstance_00889AF0(void*, void*, float const*, int, void*, void*)
uintptr_t re_stub_fn_635() { return 0; }
extern "C" uintptr_t re_stub_fn_636() asm("__Z37nGameServer_AdjustHitscanAim_0080DE50P11nGameServeriP8re_nRootPf"); // nGameServer_AdjustHitscanAim_0080DE50(nGameServer*, int, re_nRoot*, float*)
uintptr_t re_stub_fn_636() { return 0; }
extern "C" uintptr_t re_stub_fn_637() asm("__Z37nGameServer_DisconnectPlayer_0082EE70P11nGameServerjPKc"); // nGameServer_DisconnectPlayer_0082EE70(nGameServer*, unsigned int, char const*)
uintptr_t re_stub_fn_637() { return 0; }
extern "C" uintptr_t re_stub_fn_638() asm("__Z37nGameServer_GetPartStateSize_00809DF0t"); // nGameServer_GetPartStateSize_00809DF0(unsigned short)
uintptr_t re_stub_fn_638() { return 0; }
extern "C" uintptr_t re_stub_fn_639() asm("__Z37nGameServer_Pkt1A_KickReason_0080B0A0P11nGameServerPKh"); // nGameServer_Pkt1A_KickReason_0080B0A0(nGameServer*, unsigned char const*)
uintptr_t re_stub_fn_639() { return 0; }
extern "C" uintptr_t re_stub_fn_640() asm("__Z37nGameServer_Pkt2A_AdminLogin_0081DC50P11nGameServerPKhj"); // nGameServer_Pkt2A_AdminLogin_0081DC50(nGameServer*, unsigned char const*, unsigned int)
uintptr_t re_stub_fn_640() { return 0; }
extern "C" uintptr_t re_stub_fn_641() asm("__Z37nGameServer_Pkt39_AdminPause_0081D7C0P11nGameServerPKhj"); // nGameServer_Pkt39_AdminPause_0081D7C0(nGameServer*, unsigned char const*, unsigned int)
uintptr_t re_stub_fn_641() { return 0; }
extern "C" uintptr_t re_stub_fn_642() asm("__Z37nGameServer_Pkt3A_PauseState_0080E4B0P11nGameServera"); // nGameServer_Pkt3A_PauseState_0080E4B0(nGameServer*, signed char)
uintptr_t re_stub_fn_642() { return 0; }
extern "C" uintptr_t re_stub_fn_643() asm("__Z37nGameServer_Pkt5D_EntitySync_00812B70P11nGameServerPKh"); // nGameServer_Pkt5D_EntitySync_00812B70(nGameServer*, unsigned char const*)
uintptr_t re_stub_fn_643() { return 0; }
extern "C" uintptr_t re_stub_fn_644() asm("__Z37nGameServer_Pkt6B_AdminUnban_00827390P11nGameServerPKhj"); // nGameServer_Pkt6B_AdminUnban_00827390(nGameServer*, unsigned char const*, unsigned int)
uintptr_t re_stub_fn_644() { return 0; }
extern "C" uintptr_t re_stub_fn_645() asm("__Z37nGuiCanvas_LockAndBuildLines_007DCB80P10nGuiCanvas"); // nGuiCanvas_LockAndBuildLines_007DCB80(nGuiCanvas*)
uintptr_t re_stub_fn_645() { return 0; }
extern "C" uintptr_t re_stub_fn_646() asm("__Z37nGuiControlsScreen_SelectTab_007810A0P18nGuiControlsScreeni"); // nGuiControlsScreen_SelectTab_007810A0(nGuiControlsScreen*, int)
uintptr_t re_stub_fn_646() { return 0; }
extern "C" uintptr_t re_stub_fn_647() asm("__Z37nGuiInternetGame_RefreshList_004467B0P22nGuiInternetGameScreen"); // nGuiInternetGame_RefreshList_004467B0(nGuiInternetGameScreen*)
uintptr_t re_stub_fn_647() { return 0; }
extern "C" uintptr_t re_stub_fn_648() asm("__Z37nGuiInternetGame_RefreshList_00727C00P10nGuiWidget"); // nGuiInternetGame_RefreshList_00727C00(nGuiWidget*)
uintptr_t re_stub_fn_648() { return 0; }
extern "C" uintptr_t re_stub_fn_649() asm("__Z37nGuiLeaderBoards_RequestSort_00432D30PKc"); // nGuiLeaderBoards_RequestSort_00432D30(char const*)
uintptr_t re_stub_fn_649() { return 0; }
extern "C" uintptr_t re_stub_fn_650() asm("__Z37nGuiLoginScreen_AdjustTimers_005F25B0P15nGuiLoginScreend"); // nGuiLoginScreen_AdjustTimers_005F25B0(nGuiLoginScreen*, double)
uintptr_t re_stub_fn_650() { return 0; }
extern "C" uintptr_t re_stub_fn_651() asm("__Z37nGuiLoginScreen_GetSelServer_005F8010P15nGuiLoginScreen"); // nGuiLoginScreen_GetSelServer_005F8010(nGuiLoginScreen*)
uintptr_t re_stub_fn_651() { return 0; }
extern "C" uintptr_t re_stub_fn_652() asm("__Z37nGuiLoginScreen_OnEndSession_005F38D0P15nGuiLoginScreeni"); // nGuiLoginScreen_OnEndSession_005F38D0(nGuiLoginScreen*, int)
uintptr_t re_stub_fn_652() { return 0; }
extern "C" uintptr_t re_stub_fn_653() asm("__Z37nGuiSecondHostSubScreen_Show_006EF6C0P10nGuiWidgetb"); // nGuiSecondHostSubScreen_Show_006EF6C0(nGuiWidget*, bool)
uintptr_t re_stub_fn_653() { return 0; }
extern "C" uintptr_t re_stub_fn_654() asm("__Z37nGuiSelectionScreen_IsActive_006C2E40P10nGuiWidget"); // nGuiSelectionScreen_IsActive_006C2E40(nGuiWidget*)
uintptr_t re_stub_fn_654() { return 0; }
extern "C" uintptr_t re_stub_fn_655() asm("__Z37nGuiServerInfo_CheckSkillReq_0068B9B0P20nGuiServerInfoScreen"); // nGuiServerInfo_CheckSkillReq_0068B9B0(nGuiServerInfoScreen*)
uintptr_t re_stub_fn_655() { return 0; }
extern "C" uintptr_t re_stub_fn_656() asm("__Z37nGuiServer_GetRefDisplaySize_007C7280P10nGuiServerPf"); // nGuiServer_GetRefDisplaySize_007C7280(nGuiServer*, float*)
uintptr_t re_stub_fn_656() { return 0; }
extern "C" uintptr_t re_stub_fn_657() asm("__Z37nGuiServer_SetRootWindowPath_007CDA60P10nGuiServerP10nGuiWidget"); // nGuiServer_SetRootWindowPath_007CDA60(nGuiServer*, nGuiWidget*)
uintptr_t re_stub_fn_657() { return 0; }
extern "C" uintptr_t re_stub_fn_658() asm("__Z37nGuiServer_SetupDefaultFonts_007D2320P10nGuiServer"); // nGuiServer_SetupDefaultFonts_007D2320(nGuiServer*)
uintptr_t re_stub_fn_658() { return 0; }
extern "C" uintptr_t re_stub_fn_659() asm("__Z37nGuiServer_UpdateTeamBalance_007C7050v"); // nGuiServer_UpdateTeamBalance_007C7050()
uintptr_t re_stub_fn_659() { return 0; }
extern "C" uintptr_t re_stub_fn_660() asm("__Z37nGuiTrooper_UpdateAmmoLayout_005D4250P11nGuiTrooper"); // nGuiTrooper_UpdateAmmoLayout_005D4250(nGuiTrooper*)
uintptr_t re_stub_fn_660() { return 0; }
extern "C" uintptr_t re_stub_fn_661() asm("__Z37nGuiVideoTraining_SetVisible_00660C20P10nGuiWidgetb"); // nGuiVideoTraining_SetVisible_00660C20(nGuiWidget*, bool)
uintptr_t re_stub_fn_661() { return 0; }
extern "C" uintptr_t re_stub_fn_662() asm("__Z37nPlayerCtrl_BindLocalSoldier_004842D0P8re_nRoot"); // nPlayerCtrl_BindLocalSoldier_004842D0(re_nRoot*)
uintptr_t re_stub_fn_662() { return 0; }
extern "C" uintptr_t re_stub_fn_663() asm("__Z38nBattleHacker_GetActiveEntity_00468680v"); // nBattleHacker_GetActiveEntity_00468680()
uintptr_t re_stub_fn_663() { return 0; }
extern "C" uintptr_t re_stub_fn_664() asm("__Z38nGameServer_BuildLevelCrcList_00815090P11nGameServerPKcP6NArrayItEPS3_I4NStrE"); // nGameServer_BuildLevelCrcList_00815090(nGameServer*, char const*, NArray<unsigned short>*, NArray<NStr>*)
uintptr_t re_stub_fn_664() { return 0; }
extern "C" uintptr_t re_stub_fn_665() asm("__Z38nGameServer_SetPlayerLastSeen_008206D0P11nGameServerPKcj"); // nGameServer_SetPlayerLastSeen_008206D0(nGameServer*, char const*, unsigned int)
uintptr_t re_stub_fn_665() { return 0; }
extern "C" uintptr_t re_stub_fn_666() asm("__Z38nGameServer_UnregisterSoldier_00810A20P11nGameServerP8re_nRoot"); // nGameServer_UnregisterSoldier_00810A20(nGameServer*, re_nRoot*)
uintptr_t re_stub_fn_666() { return 0; }
extern "C" uintptr_t re_stub_fn_667() asm("__Z38nGameServer_UpdatePlayerScore_00809C50P11sPlayerInfoii"); // nGameServer_UpdatePlayerScore_00809C50(sPlayerInfo*, int, int)
uintptr_t re_stub_fn_667() { return 0; }
extern "C" uintptr_t re_stub_fn_668() asm("__Z38nGameSpy_RequestPlayerProfile_00432060i"); // nGameSpy_RequestPlayerProfile_00432060(int)
uintptr_t re_stub_fn_668() { return 0; }
extern "C" uintptr_t re_stub_fn_669() asm("__Z38nGuiBaseHud_ComputeAlertScale_0060EF50P21nGuiBaseHudComponents"); // nGuiBaseHud_ComputeAlertScale_0060EF50(nGuiBaseHudComponents*)
uintptr_t re_stub_fn_669() { return 0; }
extern "C" uintptr_t re_stub_fn_670() asm("__Z38nGuiComboBox_GetSelectedIndex_0079D110P12nGuiComboBox"); // nGuiComboBox_GetSelectedIndex_0079D110(nGuiComboBox*)
uintptr_t re_stub_fn_670() { return 0; }
extern "C" uintptr_t re_stub_fn_671() asm("__Z38nGuiCommandMenu_ReadSelection_007983D0P15nGuiCommandMenuPi"); // nGuiCommandMenu_ReadSelection_007983D0(nGuiCommandMenu*, int*)
uintptr_t re_stub_fn_671() { return 0; }
extern "C" uintptr_t re_stub_fn_672() asm("__Z38nGuiHostScreen_HideAllSubtabs_00738400P14nGuiHostScreen"); // nGuiHostScreen_HideAllSubtabs_00738400(nGuiHostScreen*)
uintptr_t re_stub_fn_672() { return 0; }
extern "C" uintptr_t re_stub_fn_673() asm("__Z38nGuiServer_NotifySideSelected_007C4D10i"); // nGuiServer_NotifySideSelected_007C4D10(int)
uintptr_t re_stub_fn_673() { return 0; }
extern "C" uintptr_t re_stub_fn_674() asm("__Z38nGuiTextTable_ClearRowWidgets_00670AA0P13nGuiTextTable"); // nGuiTextTable_ClearRowWidgets_00670AA0(nGuiTextTable*)
uintptr_t re_stub_fn_674() { return 0; }
extern "C" uintptr_t re_stub_fn_675() asm("__Z39nGameServer_ClearRoundEntities_0082C990P11nGameServer"); // nGameServer_ClearRoundEntities_0082C990(nGameServer*)
uintptr_t re_stub_fn_675() { return 0; }
extern "C" uintptr_t re_stub_fn_676() asm("__Z39nGameServer_MissionIndexToName_00809D50i"); // nGameServer_MissionIndexToName_00809D50(int)
uintptr_t re_stub_fn_676() { return 0; }
extern "C" uintptr_t re_stub_fn_677() asm("__Z39nGameServer_MissionNameToIndex_00809CA0PKc"); // nGameServer_MissionNameToIndex_00809CA0(char const*)
uintptr_t re_stub_fn_677() { return 0; }
extern "C" uintptr_t re_stub_fn_678() asm("__Z39nGameServer_NotifyShapeDamaged_0081EE50P8re_nRooti"); // nGameServer_NotifyShapeDamaged_0081EE50(re_nRoot*, int)
uintptr_t re_stub_fn_678() { return 0; }
extern "C" uintptr_t re_stub_fn_679() asm("__Z39nGameServer_Pkt09_StartSession_0082C0F0P11nGameServer"); // nGameServer_Pkt09_StartSession_0082C0F0(nGameServer*)
uintptr_t re_stub_fn_679() { return 0; }
extern "C" uintptr_t re_stub_fn_680() asm("__Z39nGameServer_Pkt72_AdminMaxWarn_0081D8E0P11nGameServerPKhj"); // nGameServer_Pkt72_AdminMaxWarn_0081D8E0(nGameServer*, unsigned char const*, unsigned int)
uintptr_t re_stub_fn_680() { return 0; }
extern "C" uintptr_t re_stub_fn_681() asm("__Z39nGameServer_SelectSniperWeapon_00816720i"); // nGameServer_SelectSniperWeapon_00816720(int)
uintptr_t re_stub_fn_681() { return 0; }
extern "C" uintptr_t re_stub_fn_682() asm("__Z39nGameServer_SendServerSettings_0080E680P11nGameServerj"); // nGameServer_SendServerSettings_0080E680(nGameServer*, unsigned int)
uintptr_t re_stub_fn_682() { return 0; }
extern "C" uintptr_t re_stub_fn_683() asm("__Z39nGuiDeploy_OnSelectionFinished_00761400P16nGuiDeployScreen"); // nGuiDeploy_OnSelectionFinished_00761400(nGuiDeployScreen*)
uintptr_t re_stub_fn_683() { return 0; }
extern "C" uintptr_t re_stub_fn_684() asm("__Z39nGuiOptionsScreen_ApplyCurrent_006624F0P17nGuiOptionsScreen"); // nGuiOptionsScreen_ApplyCurrent_006624F0(nGuiOptionsScreen*)
uintptr_t re_stub_fn_684() { return 0; }
extern "C" uintptr_t re_stub_fn_685() asm("__Z39nGuiServer_ShowPopupMsg_00707680_HelperPKc"); // nGuiServer_ShowPopupMsg_00707680_Helper(char const*)
uintptr_t re_stub_fn_685() { return 0; }
extern "C" uintptr_t re_stub_fn_686() asm("__Z39nTransformNode_UnloadResources_0050FE30P8re_nRoot"); // nTransformNode_UnloadResources_0050FE30(re_nRoot*)
uintptr_t re_stub_fn_686() { return 0; }
extern "C" uintptr_t re_stub_fn_687() asm("__Z39nVirtualEntity_OnDynamicUpdate_004B2FC0P12nDynamicNoded"); // nVirtualEntity_OnDynamicUpdate_004B2FC0(nDynamicNode*, double)
uintptr_t re_stub_fn_687() { return 0; }
extern "C" uintptr_t re_stub_fn_688() asm("__Z40nGameServer_InitMissionEntities_0080E880P11nGameServerPKc"); // nGameServer_InitMissionEntities_0080E880(nGameServer*, char const*)
uintptr_t re_stub_fn_688() { return 0; }
extern "C" uintptr_t re_stub_fn_689() asm("__Z40nGameServer_StartSessionClients_0082A790P11nGameServerP6NArrayI11sPlayerInfoE"); // nGameServer_StartSessionClients_0082A790(nGameServer*, NArray<sPlayerInfo>*)
uintptr_t re_stub_fn_689() { return 0; }
extern "C" uintptr_t re_stub_fn_690() asm("__Z40nGuiComboBox_SetDropDownEnabled_0079D330P12nGuiComboBoxb"); // nGuiComboBox_SetDropDownEnabled_0079D330(nGuiComboBox*, bool)
uintptr_t re_stub_fn_690() { return 0; }
extern "C" uintptr_t re_stub_fn_691() asm("__Z40nGuiPersonalProfile_HideAllTabs_006E3890P25nGuiPersonalProfileScreen"); // nGuiPersonalProfile_HideAllTabs_006E3890(nGuiPersonalProfileScreen*)
uintptr_t re_stub_fn_691() { return 0; }
extern "C" uintptr_t re_stub_fn_692() asm("__Z40nGuiServer_IsAutoBalanceEnabled_007C5660v"); // nGuiServer_IsAutoBalanceEnabled_007C5660()
uintptr_t re_stub_fn_692() { return 0; }
extern "C" uintptr_t re_stub_fn_693() asm("__Z40nGuiTextView_GetNumVisibleLines_0066DD20P12nGuiTextView"); // nGuiTextView_GetNumVisibleLines_0066DD20(nGuiTextView*)
uintptr_t re_stub_fn_693() { return 0; }
extern "C" uintptr_t re_stub_fn_694() asm("__Z41nGameServer_GetWeaponDisplayName_0080D110fii"); // nGameServer_GetWeaponDisplayName_0080D110(float, int, int)
uintptr_t re_stub_fn_694() { return 0; }
extern "C" uintptr_t re_stub_fn_695() asm("__Z41nGameServer_PreloadLevelSoldiers_00814AE0P11nGameServer"); // nGameServer_PreloadLevelSoldiers_00814AE0(nGameServer*)
uintptr_t re_stub_fn_695() { return 0; }
extern "C" uintptr_t re_stub_fn_696() asm("__Z41nGameServer_RecordPlayerPlayTime_0081FE10P11nGameServerPKc"); // nGameServer_RecordPlayerPlayTime_0081FE10(nGameServer*, char const*)
uintptr_t re_stub_fn_696() { return 0; }
extern "C" uintptr_t re_stub_fn_697() asm("__Z41nGameServer_RemoveEntityDeferred_00815E20P11nGameServerP8re_nRoot"); // nGameServer_RemoveEntityDeferred_00815E20(nGameServer*, re_nRoot*)
uintptr_t re_stub_fn_697() { return 0; }
extern "C" uintptr_t re_stub_fn_698() asm("__Z41nGameServer_ResolveLoadoutWeapon_00815C00P11nGameServeriiii"); // nGameServer_ResolveLoadoutWeapon_00815C00(nGameServer*, int, int, int, int)
uintptr_t re_stub_fn_698() { return 0; }
extern "C" uintptr_t re_stub_fn_699() asm("__Z41nGuiDroneSettings_CycleCrosshair_0074D500P27nGuiGameSettingsDroneScreenb"); // nGuiDroneSettings_CycleCrosshair_0074D500(nGuiGameSettingsDroneScreen*, bool)
uintptr_t re_stub_fn_699() { return 0; }
extern "C" uintptr_t re_stub_fn_700() asm("__Z41nGuiInternetGame_ConnectSelected_005A41D0P22nGuiInternetGameScreen"); // nGuiInternetGame_ConnectSelected_005A41D0(nGuiInternetGameScreen*)
uintptr_t re_stub_fn_700() { return 0; }
extern "C" uintptr_t re_stub_fn_701() asm("__Z41nGuiSniperWpn_RefreshDescription_006794A0P31nGuiSniperWeaponSelectionScreen"); // nGuiSniperWpn_RefreshDescription_006794A0(nGuiSniperWeaponSelectionScreen*)
uintptr_t re_stub_fn_701() { return 0; }
extern "C" uintptr_t re_stub_fn_702() asm("__Z41nGuiTextEntry_EditLineGet_005EEAA0_HelperPv"); // nGuiTextEntry_EditLineGet_005EEAA0_Helper(void*)
uintptr_t re_stub_fn_702() { return 0; }
extern "C" uintptr_t re_stub_fn_703() asm("__Z41nGuiTextEntry_EditLineSet_005EEAE0_HelperPvPKc"); // nGuiTextEntry_EditLineSet_005EEAE0_Helper(void*, char const*)
uintptr_t re_stub_fn_703() { return 0; }
extern "C" uintptr_t re_stub_fn_704() asm("__Z41nVirtualEntity_ApplyChildImpulse_004B3060P18nVirtualEntityNodefP8re_nRootPKf"); // nVirtualEntity_ApplyChildImpulse_004B3060(nVirtualEntityNode*, float, re_nRoot*, float const*)
uintptr_t re_stub_fn_704() { return 0; }
extern "C" uintptr_t re_stub_fn_705() asm("__Z42nGameServer_ApplyRotationSettings_0080D660P11nGameServerPKv"); // nGameServer_ApplyRotationSettings_0080D660(nGameServer*, void const*)
uintptr_t re_stub_fn_705() { return 0; }
extern "C" uintptr_t re_stub_fn_706() asm("__Z42nGameServer_BroadcastChatOrSysMsg_0080AE10iPKcij"); // nGameServer_BroadcastChatOrSysMsg_0080AE10(int, char const*, int, unsigned int)
uintptr_t re_stub_fn_706() { return 0; }
extern "C" uintptr_t re_stub_fn_707() asm("__Z42nGameServer_NotifyClientLevelLoad_008186B0P11nGameServerj"); // nGameServer_NotifyClientLevelLoad_008186B0(nGameServer*, unsigned int)
uintptr_t re_stub_fn_707() { return 0; }
extern "C" uintptr_t re_stub_fn_708() asm("__Z42nGameServer_QueryEntitiesInRadius_00814E40P11nGameServerPKffiP6NArrayIP8re_nRootEi"); // nGameServer_QueryEntitiesInRadius_00814E40(nGameServer*, float const*, float, int, NArray<re_nRoot*>*, int)
uintptr_t re_stub_fn_708() { return 0; }
extern "C" uintptr_t re_stub_fn_709() asm("__Z42nGameServer_RegisterEntityInLists_00813CE0P11nGameServerP8re_nRooti"); // nGameServer_RegisterEntityInLists_00813CE0(nGameServer*, re_nRoot*, int)
uintptr_t re_stub_fn_709() { return 0; }
extern "C" uintptr_t re_stub_fn_710() asm("__Z42nGameServer_SendVictoryPointState_0080E770P11nGameServerP8re_nRootj"); // nGameServer_SendVictoryPointState_0080E770(nGameServer*, re_nRoot*, unsigned int)
uintptr_t re_stub_fn_710() { return 0; }
extern "C" uintptr_t re_stub_fn_711() asm("__Z42nGuiBattleHacker_TickHackProgress_005C76B0P16nGuiBattleHacker"); // nGuiBattleHacker_TickHackProgress_005C76B0(nGuiBattleHacker*)
uintptr_t re_stub_fn_711() { return 0; }
extern "C" uintptr_t re_stub_fn_712() asm("__Z42nGuiControls_SaveUserInput_0078DBA0_HelperPKc"); // nGuiControls_SaveUserInput_0078DBA0_Helper(char const*)
uintptr_t re_stub_fn_712() { return 0; }
extern "C" uintptr_t re_stub_fn_713() asm("__Z42nGuiMultiLineTextEntry_InsertChar_007D71A0P22nGuiMultiLineTextEntryi"); // nGuiMultiLineTextEntry_InsertChar_007D71A0(nGuiMultiLineTextEntry*, int)
uintptr_t re_stub_fn_713() { return 0; }
extern "C" uintptr_t re_stub_fn_714() asm("__Z43nGameServer_UnregisterEntityHelper_00838A70P8re_nRoot"); // nGameServer_UnregisterEntityHelper_00838A70(re_nRoot*)
uintptr_t re_stub_fn_714() { return 0; }
extern "C" uintptr_t re_stub_fn_715() asm("__Z43nGuiGameSettingsAbe_CycleCrosshair_00754110P25nGuiGameSettingsAbeScreenb"); // nGuiGameSettingsAbe_CycleCrosshair_00754110(nGuiGameSettingsAbeScreen*, bool)
uintptr_t re_stub_fn_715() { return 0; }
extern "C" uintptr_t re_stub_fn_716() asm("__Z44nGuiMultiLineTextEntry_RebuildLines_007D64B0P22nGuiMultiLineTextEntry"); // nGuiMultiLineTextEntry_RebuildLines_007D64B0(nGuiMultiLineTextEntry*)
uintptr_t re_stub_fn_716() { return 0; }
extern "C" uintptr_t re_stub_fn_717() asm("__Z44nGuiSelectionBox_UpdateVisibleItems_006C8190P16nGuiSelectionBox"); // nGuiSelectionBox_UpdateVisibleItems_006C8190(nGuiSelectionBox*)
uintptr_t re_stub_fn_717() { return 0; }
extern "C" uintptr_t re_stub_fn_718() asm("__Z45nGameServer_SendPlayerRosterToClient_00817DD0P11nGameServerj"); // nGameServer_SendPlayerRosterToClient_00817DD0(nGameServer*, unsigned int)
uintptr_t re_stub_fn_718() { return 0; }
extern "C" uintptr_t re_stub_fn_719() asm("__Z48nGuiGameSettingsTroopers_CycleCrosshair_00741EA0P30nGuiGameSettingsTroopersScreenb"); // nGuiGameSettingsTroopers_CycleCrosshair_00741EA0(nGuiGameSettingsTroopersScreen*, bool)
uintptr_t re_stub_fn_719() { return 0; }
extern "C" uintptr_t re_stub_fn_720() asm("__Z6PeerAtP8nNetNodei"); // PeerAt(nNetNode*, int)
uintptr_t re_stub_fn_720() { return 0; }
extern "C" uintptr_t re_stub_fn_721() asm("__Z7RawCopyPvPKvi"); // RawCopy(void*, void const*, int)
uintptr_t re_stub_fn_721() { return 0; }
extern "C" uintptr_t re_stub_fn_722() asm("__Z7SendAckiiii"); // SendAck(int, int, int, int)
uintptr_t re_stub_fn_722() { return 0; }
extern "C" uintptr_t re_stub_fn_723() asm("__Z8ConnInitP10Connection"); // ConnInit(Connection*)
uintptr_t re_stub_fn_723() { return 0; }
extern "C" uintptr_t re_stub_fn_724() asm("__Z9CdKeyHashPKvh"); // CdKeyHash(void const*, unsigned char)
uintptr_t re_stub_fn_724() { return 0; }
extern "C" uintptr_t re_stub_fn_725() asm("__Z9n_CrcPathPKci"); // n_CrcPath(char const*, int)
uintptr_t re_stub_fn_725() { return 0; }
extern "C" uintptr_t re_stub_fn_726() asm("__Z9n_GetTimev"); // n_GetTime()
uintptr_t re_stub_fn_726() { return 0; }
extern "C" uintptr_t re_stub_fn_727() asm("_kConnInitTime"); // kConnInitTime
uintptr_t re_stub_fn_727() { return 0; }
extern "C" uintptr_t re_stub_fn_728() asm("_kPingDefault"); // kPingDefault
uintptr_t re_stub_fn_728() { return 0; }
extern "C" uintptr_t re_stub_fn_729() asm("_kPingScale"); // kPingScale
uintptr_t re_stub_fn_729() { return 0; }
extern "C" uintptr_t re_stub_fn_730() asm("_kSendWindow"); // kSendWindow
uintptr_t re_stub_fn_730() { return 0; }
