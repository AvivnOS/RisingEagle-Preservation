// nvirtualentitynode_main.cc - reconstructed from RisingEagle.exe (\Rising Eagle\code\nebula2\src\crowd\nvirtualentitynode_main.cc)
#include "crowd_entities.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>

#define NVIRTUALENTITY_FILE "\\Rising Eagle\\code\\nebula2\\src\\crowd\\nvirtualentitynode_main.cc"
#define TICK_SECONDS        0.0166666666

// UNVERIFIED subsystem externs
extern void  nTransformNode_Ctor_0050FA10(void* pThis);                                         // [?] 0x0050FA10
extern void  nTransformNode_Dtor_0050FCE0(void* pThis);                                         // [?] 0x0050FCE0
extern bool  nSceneNode_LoadResources_0051DAA0(nRoot* pThis);                                   // [?] 0x0051DAA0
extern void  nTransformNode_UnloadResources_0050FE30(nRoot* pThis);                             // [?] 0x0050FE30
extern void  nGameServer_UnregisterEntityHelper_00838A70(nRoot* pEnt);                          // [?] 0x00838A70
extern bool  nAnimServer_HasTarget_00532990(nRoot* pEnt);                                       // [?] 0x00532990
extern void  nSoundNode_Stop_007EF5A0(nRoot* pNode);                                            // [?] 0x007EF5A0
extern void  nVirtualEntity_ApplyChildImpulse_004B3060(nVirtualEntityNode* pThis, float dmg, nRoot* child, const float dir[3]); // [?] 0x004B3060
extern void  nQuat_Slerp_0048C8A0(float outQ[4], const float a[4], const float b[4], float t);  // [?] 0x0048C8A0
extern void  nGameServer_NotifyShapeDamaged_0081EE50(nRoot* pShape, int mode);                  // [?] 0x0081EE50
extern void  nSubPart_BindShape_004A5670(void* pSubPart, nRoot* pShape);                        // [?] 0x004A5670
extern int   nFsm_GetCurrentState_004B3AE0(nFinalStateMashine* pFsm);                           // [?] 0x004B3AE0
extern void  nIntersect_SetIgnoreEntity_0052B150(nRoot* pIgnore);                               // [?] 0x0052B150
extern bool  nIntersect_RayTest_00529D30(const float ray[6], void* outHit, float maxDist, int flags, int a); // [?] 0x00529D30
extern void  nIntersect_ClearIgnore_00527B40();                                                 // [?] 0x00527B40
extern void  nVec3_Normalize_004717B0(float v[3]);                                              // [?] 0x004717B0

// 0x004B3BE0
nVirtualEntityNode::nVirtualEntityNode()
{
    nTransformNode_Ctor_0050FA10(this);

    m_refFSM.Init();
    m_bFlag2A4 = false;
    m_refEventServer.Init("/sys/servers/eventserver");
    m_bFlag2BC = false;
    m_usEntityId = 0xFFFF;
    m_iEntityCategory = 0;

    memcpy(m_mat2C8, g_matEntityIdentity, sizeof(m_mat2C8));
    memcpy(m_mat308, g_matEntityIdentity, sizeof(m_mat308));

    m_strAmbientSound.Init();
    m_ref35C.Init();
    m_iField36C = 0;
    m_bField370 = true;
    m_fField374 = 1.0f;
    m_iField378 = 20;
    m_iMaxHealth = -1;
    m_fHealth = 0.0f;
    m_aField384[0] = m_aField384[1] = m_aField384[2] = 0.0f;
    m_fField390 = 1.0f;
    m_iNextShapeId = 0;
    m_arrShapes.Init(16);
    m_pArrSubParts = 0;
    m_bCollidable = true;
    m_fCullDistance = 60.0f;
    m_dField3B8 = 0.0;
    m_iField3C0 = 0;
    m_iField3C4 = -1;
    for (int i = 0; i < 8; ++i) {
        m_aField3C8[i] = 0;
    }
    m_bField3E8 = false;
    m_arrLosPoints.Init(16);
    memset(m_ucNetCache, 0, sizeof(m_ucNetCache));
    m_bNetPosCached = false;
    m_bNetHealthCached = false;
    m_pBreakablesBuf = 0;
    m_usBreakablesSize = 0;
    m_usBreakablesUsed = 0;
    m_arrAllDamagedShapes.Init(16);
    m_bField454 = false;

    g_pTransformNodeClass = nKernelServer_FindClass_00404700("ntransformnode");
    g_pShapeNodeClassVE   = nKernelServer_FindClass_00404700("nshapenode");
    g_pSoldierClassVE     = nKernelServer_FindClass_00404700("mblsoldier");
    g_pPartsClassVE       = nKernelServer_FindClass_00404700("mblparts");
}

// 0x004B5420
nVirtualEntityNode::~nVirtualEntityNode()
{
    if (!refPhysiqueServer.targetObject && refPhysiqueServer.targetName) {
        refPhysiqueServer.targetObject = nKernelServer_Lookup_00404270(refPhysiqueServer.targetName);
    }
    if (!m_refEventServer.targetObject && m_refEventServer.targetName) {
        m_refEventServer.targetObject = nKernelServer_Lookup_00404270(m_refEventServer.targetName);
    }
    if (m_refEventServer.targetObject) {
        nGameServer_UnregisterEntityHelper_00838A70(this);
    }

    if (m_pArrSubParts) {
        for (int i = 0; i < m_pArrSubParts->numElements; ++i) {
            void* pPart = (*m_pArrSubParts)[i];
            if (pPart) {
                NAutoRef<nRoot>* pPartRef = (NAutoRef<nRoot>*)((char*)pPart + 0xC0);
                if (pPartRef->targetObject) {
                    ((void (*)(nRoot*))(*(void***)pPartRef->targetObject)[1])(pPartRef->targetObject);
                }
                pPartRef->Unlink();
                if (pPartRef->targetName) {
                    free((void*)pPartRef->targetName);
                    pPartRef->targetName = 0;
                }
                free(pPart);
            }
        }
        m_pArrSubParts->Free();
        free(m_pArrSubParts);
        m_pArrSubParts = 0;
    }

    if (m_iEntityCategory == 3 && g_nGameServerInstance) {
        g_nGameServerInstance->RegisterEntity(this, false, 0xFFFF);
    }
    if (m_pBreakablesBuf) {
        free(m_pBreakablesBuf);
        m_pBreakablesBuf = 0;
    }

    m_arrAllDamagedShapes.Free();
    m_arrLosPoints.Free();
    m_arrShapes.Free();
    m_ref35C.Unlink();
    m_strAmbientSound.Free();
    m_refEventServer.Unlink();
    m_refFSM.Unlink();
    nTransformNode_Dtor_0050FCE0(this);
}

// 0x004B2DE0
bool nVirtualEntityNode::LoadResources()
{
    if (!nSceneNode_LoadResources_0051DAA0(this)) {
        return false;
    }

    if (!nRoot_IsA_0040F3F0(this, g_pPartsClassVE) &&
        !nRoot_IsA_0040F3F0(this, g_pSceneSoldierClass) &&
        g_nGameServerInstance) {
        g_nGameServerInstance->RegisterEntity(this, true, 0xFFFF);
    }

    const char* szName = ((NStr*)((char*)this + 0x10))->Get();
    if (strstr(szName, "grass") != 0 || strstr(szName, "border") != 0) {
        m_bCollidable = false;
    }

    if (m_strAmbientSound.Get()[0] != '\0') {
        if (!g_nAudioServer3) {
            n_assert_fail("Singleton", "../../code/nebula2/inc\\audio3/naudioserver3.h", 0x92);
        }
        ((void (*)(void*, nRoot*, int))(*(void***)g_nAudioServer3)[0xC0 / 4])(g_nAudioServer3, this, 1);
    }
    return true;
}

// 0x004B3F20
void nVirtualEntityNode::UnloadResources()
{
    bool bLoaded = *((unsigned char*)this + 0xD0) != 0;
    if (bLoaded && g_nGameServerInstance) {
        nGameServer_RegisterEntityInLists_00813CE0(g_nGameServerInstance, this, 0);
        if (m_iEntityCategory != 3) {
            g_nGameServerInstance->RegisterEntity(this, false, 0xFFFF);
        }
    }

    if (nAnimServer_HasTarget_00532990(this)) {
        nSoundNode_Stop_007EF5A0(m_ref35C.Get());
    }

    if (m_strAmbientSound.Get()[0] != '\0') {
        if (!g_nAudioServer3) {
            n_assert_fail("Singleton", "../../code/nebula2/inc\\audio3/naudioserver3.h", 0x92);
        }
        ((void (*)(void*, nRoot*, int))(*(void***)g_nAudioServer3)[0xC0 / 4])(g_nAudioServer3, this, 0);
    }

    if (m_pArrSubParts) {
        for (int i = 0; i < m_pArrSubParts->numElements; ++i) {
            void* pPart = (*m_pArrSubParts)[i];
            if (!pPart) continue;
            NAutoRef<nRoot>* pPartRef = (NAutoRef<nRoot>*)((char*)pPart + 0xC0);
            if (!pPartRef->targetObject && pPartRef->targetName) {
                pPartRef->targetObject = nKernelServer_Lookup_00404270(pPartRef->targetName);
            }
            if (pPartRef->targetObject) {
                ((void (*)(nRoot*))(*(void***)pPartRef->targetObject)[1])(pPartRef->targetObject);
            }
            pPartRef->Unlink();
            if (pPartRef->targetName) {
                free((void*)pPartRef->targetName);
                pPartRef->targetName = 0;
            }
        }
    }

    nTransformNode_UnloadResources_0050FE30(this);
}

// 0x004B32D0
bool nVirtualEntityNode::HasDamagedBreakables() const
{
    return m_pBreakablesBuf != 0 && m_usBreakablesUsed != 0;
}

// 0x004B34D0
void nVirtualEntityNode::ApplyImpulseToChildren(float fDmg, const float dir[3])
{
    void** pChildNode = *(void***)((char*)this + 0x38);
    while (pChildNode && *pChildNode) {
        nRoot* pChild = (nRoot*)((char*)pChildNode - 4);
        nVirtualEntity_ApplyChildImpulse_004B3060(this, fDmg, pChild, dir);
        void** pNext = (void**)((void**)pChild)[1];
        if (!pNext || !*pNext) return;
        pChildNode = pNext;
    }
}

// 0x004B3560 - Serialize entity transform (0x100), velocity (0x40), health (0x10), breakables (0x8000)
unsigned short nVirtualEntityNode::PackNetworkState(unsigned char* pOut, unsigned int uiFlags, int iTick)
{
    if (!pOut) {
        return 0;
    }

    unsigned short usWritten = 0;
    void** vtbl = *(void***)this;

    if ((uiFlags & 0x100) != 0) {
        if (!m_bNetPosCached) {
            float pos[3] = {0.0f, 0.0f, 0.0f};
            float rot[4] = {0.0f, 0.0f, 0.0f, 1.0f};
            bool bOk = false;
            if (iTick == -1) {
                bOk = ((bool (*)(nRoot*, float*, float*))vtbl[0x18C / 4])(this, pos, rot);
            } else {
                bOk = ((bool (*)(nRoot*, double, float*, float*))vtbl[0x1FC / 4])(
                    this, (double)iTick * TICK_SECONDS, pos, rot);
            }
            if (bOk) {
                memcpy(m_ucNetCache + 0x15, pos, 12);
                memcpy(m_ucNetCache + 0x21, rot, 12);
                m_bNetPosCached = true;
            }
        }
        if (m_bNetPosCached) {
            unsigned short usSz = nGameServer_GetPartStateSize_00809DF0(0x100);
            memcpy(pOut + usWritten, m_ucNetCache + 0x15, usSz);
            usWritten = (unsigned short)(usWritten + usSz);
        }
    }

    if ((uiFlags & 0x40) != 0) {
        const float* pVel = ((const float* (*)(nRoot*))vtbl[0x150 / 4])(this);
        if (pVel) {
            memcpy(pOut + usWritten, pVel, 12);
            usWritten = (unsigned short)(usWritten + 12);
        }
    }

    if ((uiFlags & 0x10) != 0) {
        if (!m_bNetHealthCached) {
            memcpy(m_ucNetCache + 0x32, &m_fHealth, 4);
            m_bNetHealthCached = true;
        }
        memcpy(pOut + usWritten, &m_fHealth, 4);
        usWritten = (unsigned short)(usWritten + 4);
    }

    if ((uiFlags & 0x8000) != 0) {
        if (m_pBreakablesBuf && m_usBreakablesUsed != 0) {
            memcpy(pOut + usWritten, &m_usBreakablesUsed, 2);
            memcpy(pOut + usWritten + 2, m_pBreakablesBuf, m_usBreakablesUsed);
            return (unsigned short)(usWritten + 2 + m_usBreakablesUsed);
        }
        pOut[usWritten] = 0;
        usWritten = (unsigned short)(usWritten + 1);
    }

    return usWritten;
}

// 0x004B37E0 - Interpolate historical pose (position lerp + quaternion slerp)
bool nVirtualEntityNode::SamplePoseHistory(float fTime, const NArray<sPoseSample>* pHist,
                                           float outPos[3], float outRot[4])
{
    if (!pHist || pHist->numElements < 2) {
        return false;
    }

    const sPoseSample& first = (*pHist)[0];
    const sPoseSample& last  = (*pHist)[pHist->numElements - 1];

    if (fTime >= last.fTime) {
        memcpy(outPos, last.pos, 12);
        memcpy(outRot, last.rot, 16);
        return true;
    }
    if (fTime <= first.fTime) {
        memcpy(outPos, first.pos, 12);
        memcpy(outRot, first.rot, 16);
        return true;
    }

    int idx = 0;
    while (idx < pHist->numElements && (*pHist)[idx].fTime < fTime) {
        ++idx;
    }
    const sPoseSample& a = (*pHist)[idx > 0 ? idx - 1 : 0];
    const sPoseSample& b = (*pHist)[idx < pHist->numElements ? idx : pHist->numElements - 1];
    float t = (b.fTime <= a.fTime) ? 1.0f : (fTime - a.fTime) / (b.fTime - a.fTime);

    outPos[0] = (b.pos[0] - a.pos[0]) * t + a.pos[0];
    outPos[1] = (b.pos[1] - a.pos[1]) * t + a.pos[1];
    outPos[2] = (b.pos[2] - a.pos[2]) * t + a.pos[2];
    nQuat_Slerp_0048C8A0(outRot, a.rot, b.rot, t);
    return true;
}

// 0x004B4130 - Apply health delta and record breakable shape damage into network sync buffer
bool nVirtualEntityNode::AddHealth(float fDelta, void* /*pArg3*/, nRoot* pDamagedShape)
{
    if (m_fHealth == 0.0f && fDelta < 0.0f) {
        return false;
    }

    m_fHealth += fDelta;
    if (pDamagedShape != 0) {
        nGameServer_NotifyShapeDamaged_0081EE50(pDamagedShape, 2);
        if (m_pBreakablesBuf) {
            int foundIdx = -1;
            for (int i = 0; i < m_arrAllDamagedShapes.numElements; ++i) {
                if (m_arrAllDamagedShapes[i] == pDamagedShape) {
                    foundIdx = i;
                    break;
                }
            }
            if (foundIdx >= 0) {
                unsigned int uOff = (unsigned int)foundIdx * 6 + 2;
                if (uOff >= (unsigned int)m_usBreakablesSize * 6) {
                    n_assert_fail("iIndex < (m_usBreakablesSize * (sizeof(short) + sizeof(float)))",
                                  NVIRTUALENTITY_FILE, 0x115);
                }
                float fAccum = 0.0f;
                memcpy(&fAccum, m_pBreakablesBuf + uOff, 4);
                fAccum += fDelta;
                memcpy(m_pBreakablesBuf + uOff, &fAccum, 4);
            } else {
                m_arrAllDamagedShapes.Append(pDamagedShape);
                if (m_arrAllDamagedShapes.numElements > (int)m_usBreakablesSize) {
                    n_assert_fail("m_arrAllDamagedShapes.Size() <= m_usBreakablesSize",
                                  NVIRTUALENTITY_FILE, 0x11E);
                }
                unsigned short usShapeId = *(unsigned short*)((char*)pDamagedShape + 0x864);
                memcpy(m_pBreakablesBuf + m_usBreakablesUsed, &usShapeId, 2);
                m_usBreakablesUsed = (unsigned short)(m_usBreakablesUsed + 2);
                memcpy(m_pBreakablesBuf + m_usBreakablesUsed, &fDelta, 4);
                m_usBreakablesUsed = (unsigned short)(m_usBreakablesUsed + 4);
            }
        }
        m_bNetHealthCached = false;
    }

    if (m_fHealth < 0.0f) {
        m_fHealth = 0.0f;
    }
    return true;
}

// 0x004B4410 - Register or unregister child nShapeNode in m_arrShapes (+0x398)
void nVirtualEntityNode::RegisterShape(nRoot* pShape, bool bUnregister)
{
    if (!pShape || !nRoot_IsA_0040F3F0(pShape, g_pShapeNodeClassVE)) {
        return;
    }

    short* pShapeId = (short*)((char*)pShape + 0x864);
    if (!bUnregister) {
        short sID = (short)m_iNextShapeId++;
        *pShapeId = sID;
        if (m_arrShapes.numElements != (int)sID) {
            n_assert_fail("m_arrShapes.Size() == sID", NVIRTUALENTITY_FILE, 0x1A8);
        }
        m_arrShapes.Append(pShape);

        if (m_pArrSubParts) {
            const char* szShapeName = ((NStr*)((char*)pShape + 0x10))->Get();
            for (int i = 0; i < m_pArrSubParts->numElements; ++i) {
                const char* szPartName = (const char*)((*m_pArrSubParts)[i]) + 0x80;
                if (strcmp(szPartName, szShapeName) == 0) {
                    nSubPart_BindShape_004A5670((*m_pArrSubParts)[i], pShape);
                }
            }
        }
    } else if (*pShapeId >= 0 && (int)*pShapeId < m_arrShapes.numElements) {
        m_arrShapes[(int)*pShapeId] = 0;
    }
}

// 0x004B4730
int nVirtualEntityNode::GetFsmStateOrZero()
{
    if (m_refFSM.IsValid()) {
        return nFsm_GetCurrentState_004B3AE0(m_refFSM.Get());
    }
    return 0;
}

// 0x004B48C0 - Multi-point line-of-sight raycast from origin/entity to transformed m_arrLosPoints
bool nVirtualEntityNode::CheckLineOfSight(nRoot* pIgnoreEnt, const float* pfOrigin,
                                          float* pfOutHitPos, int iMaxPoints)
{
    if ((!pIgnoreEnt && !pfOrigin) || m_arrLosPoints.numElements == 0) {
        return false;
    }
    if (!g_nIntersectServer) {
        n_assert_fail("Singleton", "../../code/nebula2/inc\\intersect/nintersectserver.h", 0xE3);
    }
    nIntersect_SetIgnoreEntity_0052B150(pIgnoreEnt);

    int iCount = (iMaxPoints == 0 || iMaxPoints > m_arrLosPoints.numElements)
        ? m_arrLosPoints.numElements : iMaxPoints;

    const float* pFrom = pIgnoreEnt ? (const float*)((char*)pIgnoreEnt + 0x268) : pfOrigin;
    for (int i = 0; i < iCount; ++i) {
        const float* pt = m_arrLosPoints[i]; // [?] stride 12 vec3 array in binary
        float wx = m_matWorld[0] * pt[0] + m_matWorld[4] * pt[1] + m_matWorld[8]  * pt[2] + m_matWorld[12];
        float wy = m_matWorld[1] * pt[0] + m_matWorld[5] * pt[1] + m_matWorld[9]  * pt[2] + m_matWorld[13];
        float wz = m_matWorld[2] * pt[0] + m_matWorld[6] * pt[1] + m_matWorld[10] * pt[2] + m_matWorld[14];

        float ray[6] = {
            pFrom[0], pFrom[1], pFrom[2],
            wx - pFrom[0], wy - pFrom[1], wz - pFrom[2]
        };
        float fDistSq = ray[3] * ray[3] + ray[4] * ray[4] + ray[5] * ray[5];
        if (fDistSq < 0.0f) fDistSq = 0.0f;
        nVec3_Normalize_004717B0(ray + 3);

        nRoot* hitObj = 0;
        if (!nIntersect_RayTest_00529D30(ray, &hitObj, sqrtf(fDistSq), 1, 0)) {
            if (pfOutHitPos) { pfOutHitPos[0] = wx; pfOutHitPos[1] = wy; pfOutHitPos[2] = wz; }
            nIntersect_ClearIgnore_00527B40();
            return true;
        }
        if (hitObj) {
            nRoot* pOwner = ((nRoot* (*)(nRoot*))(*(void***)hitObj)[0xC0 / 4])(hitObj);
            if (pOwner == this) {
                if (pfOutHitPos) { pfOutHitPos[0] = wx; pfOutHitPos[1] = wy; pfOutHitPos[2] = wz; }
                nIntersect_ClearIgnore_00527B40();
                return true;
            }
        }
    }

    nIntersect_ClearIgnore_00527B40();
    return false;
}
