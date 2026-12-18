// crowd_externs.h - canonical shared engine/crowd extern declarations for src_reconstructed/crowd/
// Eliminates per-TU duplicate extern declarations and prevents ODR/signature drift.
// All addresses verified from RisingEagle.exe decompiles; signatures inferred from call sites marked [?].
#ifndef CROWD_EXTERNS_H
#define CROWD_EXTERNS_H

#include <stdint.h>
#include "crowd_entities.h"

// Global singletons / engine servers (verified addresses)
extern void*  g_nTimeServer;                        // 0x00A21F90
extern void*  g_nNetServer;                         // 0x00A6D368 (+0x84 isServer, +0x94 isClient)
extern void*  g_nGameServerPtr;                     // 0x00A72068 (+0x604 sessionId, +0x3648 sessionTime)
extern void*  g_nAudioServer;                       // 0x00A21F6C [?]
extern void*  g_nInputServer;                       // 0x00A2F5B4 [?]

// Core Nebula2 / kernel / math helpers
extern double nTimeServer_GetTime();                                            // 0x004059B0 [?]
extern void   nRef_SetTarget(void* pRef, void* pTarget);                        // 0x004019F0 [?]
extern void   nRef_Release(void* pRef);                                         // 0x004019C0 [?]
extern void*  nNode_GetNextSibling(void* pNode);                                // 0x00404010 [?]
extern void*  nKernel_FindOrLookup(const char* szPath);                         // 0x005F1B00 [?]
extern bool   nGame_IsClientOrLocal();                                          // 0x00532990 [?]
extern void*  nCrowd_GetEntityManager();                                        // 0x00470DC0 [?]
extern void*  nCrowd_GetSoundOrFxNode(void* pArg);                              // 0x00470DF0 [?]

// Network packet / game server event dispatchers
extern void   nNet_SendPacket(void* pBuf, int iLen, int bReliable, int iPeer, int iFlags); // 0x005A4550 [?]
extern void   nGameServer_TriggerOrdnanceExplosion(float pos[3], int iWeaponType,
                                                   void* pOwner, short sEntityId); // 0x00837C20 [?]
extern void   nGameServer_NotifyFlagCapture(void* pFlagNode, int iParam);       // 0x0080E770 [?]
extern void   nGameServer_BroadcastFlagMessage(void* pMsgStr);                  // 0x00828B00 [?]
extern void   nNetEvent_Init(void* pEv);                                        // 0x00410B40 [?]
extern void   nNetEvent_Pack(void* pEv);                                        // 0x00410BD0 [?]
extern void   nNetEvent_Free(void* pEv);                                        // 0x004111F0 [?]
extern void   nGui_PushGameEvent(void* pEv);                                    // 0x007CDEC0 [?]

// Audio / FX / Physics / Transform helpers used across crowd/
extern void*  nSound_CreateOrPlay3D(void* pOut, const char* szName, int a2,
                                    void* pAttachNode, int a4, int a5, int a6); // 0x00801830 [?]
extern void   nAudio_RegisterInstance(void* pInst);                             // 0x004690D0 [?]
extern void   nAudio_StopInstance(void* pInst);                                 // 0x007EF5A0 [?]
extern void   nShape_UpdateRenderAlpha(void* pShape);                           // 0x0051E1B0 [?]
extern void   nVec3_TransformPoint(float outVec[3], const float inVec[3]);      // 0x004718B0 [?]
extern void   nVec3_TransformDir(float outVec[3], const float inVec[3]);        // 0x00471940 [?]
extern void   nVec3_CrossProduct(float outVec[3], const float a[3], const float b[3]); // 0x00484330 [?]
extern void   nVec3_Normalize(float v[3]);                                      // 0x004717B0 [?]
extern void   nMath_BuildLookAtMatrix(float outMat[16], const float eye[3],
                                      const float target[3], const float up[3]); // 0x00474050 [?]

// Battlehacker / Radar / Deployable helpers
extern void   nBattleHacker_ClearHackLink(void* pEntity);                       // 0x0046AE10 [?]
extern void   nBattleHacker_NotifyState(int iPartType, int iState);             // 0x0046C7D0 [?]

// Matrix identity constants verified in .data/.rdata
extern float  g_matIdentity_009F2148[16];                                       // 0x009F2148
extern float  g_matIdentity_009F21B0[16];                                       // 0x009F21B0

#endif // CROWD_EXTERNS_H
