// spidercharge_main.cc - mblSpiderCharge sticky C4 / spider-mine reconstruction
// Verified against RisingEagle.exe decompiles:
//   0x00472FE0 ctor, 0x00472B30 LoadResources, 0x00472E20 AlignToSurface,
//   0x00473250 OnCollision, 0x004735E0 StickToSurface, 0x004737A0 Trigger,
//   0x00474050 BuildLookAtMatrix (shared math helper).
// Unverified helper thunks marked [?] / UNVERIFIED.

#include "crowd_ordnance.h"
#include <string.h>

extern void*  g_nVariableServer;                                                // 0x00A30948
extern void*  g_pVarName_Alpha;                                                 // 0x00973D30 [?]
extern double g_dSpiderExpireDefault;                                           // 0x00979AF8 [?]
extern double g_dSpiderFadeWindow;                                              // 0x00971118 [?]
extern double g_dSpiderHackFadeDelay;                                           // 0x00974308 [?]

extern void  nKernel_PushCwd(void* pNode);                                      // 0x00404C30 [?]
extern void* nKernel_Lookup(const char* szName);                                // 0x00404270 [?]
extern void  nKernel_PopCwd();                                                  // 0x00405130 [?]
extern void* nKernel_FindClass(const char* szClassName);                        // 0x00404700 [?]
extern void  nRef_LinkNode(void* pRefNode, void* pTargetList);                  // 0x00403CD0 [?]
extern void  nVirtualEntity_SetCategory(nVirtualEntityNode* pSelf, int iCat);   // 0x004B2F10 [?]
extern int   nVarServer_GetHandleByName(void* pName);                           // 0x00519E20 [?]
extern void  nVec3_BuildOrthogonalUp(float outUp[3], const float dir[3]);       // 0x00471810 [?]
extern void  nSpider_SyncVisualMatrix(mblSpiderCharge* pSelf);                  // 0x004727F0 [?]
extern void  nSpider_CommitAttachPose(mblSpiderCharge* pSelf);                  // 0x00472730 [?]
extern void  nSpider_ApplySurfaceMatrix(mblSpiderCharge* pSelf, const float mat[16]); // 0x00472F90 [?]
extern void  nSpider_CheckProximityDetonate(mblSpiderCharge* pSelf, double dTime); // 0x00473450 [?]
extern void* nSpider_GetAttachParent(mblSpiderCharge* pSelf);                   // 0x004728B0 [?]
extern void  nSpider_DetonateAndRemove(mblSpiderCharge* pSelf);                 // 0x00472230 [?]
extern void  nSpider_SetAttachShape(mblSpiderCharge* pSelf, void* pTarget);     // 0x004A5670 [?]
extern void  nSpider_SetSurfaceMaterial(mblSpiderCharge* pSelf, const char* szMat); // 0x0040A710 [?]
extern void  nSpider_StartLegFold(void* pLegNode);                              // 0x0050FFB0 [?]
extern void  nSpider_SetLegAnimStart(void* pLegNode, double dTime);             // 0x004FC850 [?]
extern void  nBattleHacker_OnSpiderStuck(void* pHacker, mblSpiderCharge* pSelf); // 0x0046C730 [?]
extern void* nPhys_GetGeomUserData(int iGeom);                                  // 0x0084E3C0 [?]
extern int   nPhys_GetGeomGroup(int iGeom);                                     // 0x0084E410 [?]
extern void  nPhys_IgnoreContactPair(int iGeomA, int iGeomB);                   // 0x0084C760 [?]
extern void* nPhys_GetServerSingleton();                                        // 0x00405E20 [?]
extern void  nGameServer_ApplyGlassBreakOrImpact(void* pOwner, void* pTarget,
                                                 float fPower, const float* pPos); // 0x0082B9D0 [?]
extern double nSpider_GetAnimClock();                                           // 0x004719C0 [?]
extern void  nSpider_PreStickAudioA();                                          // 0x00471A50 [?]
extern void  nSpider_PreStickAudioB();                                          // 0x004230D0 [?]
extern void  nTransform_ResetEuler(void* pNode, const float v[3]);              // 0x00422E10 [?]
extern void  nMat44_Invert(float mat[16]);                                      // 0x0041E960 [?]
extern void* nScene_GetAttachShapeRef(mblSpiderCharge* pSelf, int iSlot);       // 0x006964C0 [?]
extern bool  nEntity_IsOfClass(void* pEnt, void* pClass);                       // 0x0040F3F0 [?]
extern void* nScene_GetBreakableClass();                                        // 0x00412D90 [?]
extern const char* nShape_GetTextureName(void* pShape);                         // 0x004FF560 [?]

void* mblSpiderCharge::m_pBattleHackerClass = 0; // 0x00A2684C

static void UnlinkNRef(NRef<nRoot>& ref)
{
    if (ref.targetObject && ref.succ) {
        void** pSucc = (void**)ref.succ;
        void** pPred = (void**)ref.pred;
        pSucc[1] = pPred;
        *pPred = pSucc;
        ref.succ = 0;
        ref.pred = 0;
    }
    ref.targetObject = 0;
}

// 0x00472FE0 - mblSpiderCharge::mblSpiderCharge()
mblSpiderCharge::mblSpiderCharge()
{
    m_refBodyNode.succ = m_refBodyNode.pred = m_refBodyNode.ptr = 0;
    m_refBodyNode.targetObject = 0;

    m_bStuckToSurface   = false;
    m_bCollisionPending = false;
    m_strSurfaceMat.Init();

    m_arrSpiderLinks.Init(0x10);

    m_dExpireTime = g_dSpiderExpireDefault;
    m_pHackedBy   = 0;

    m_refAttachEntity.succ = m_refAttachEntity.pred = m_refAttachEntity.ptr = 0;
    m_refAttachEntity.targetObject = 0;
    m_refAttachShape.succ = m_refAttachShape.pred = m_refAttachShape.ptr = 0;
    m_refAttachShape.targetObject = 0;

    m_vLocalTangent[0]    = m_vLocalTangent[1]    = m_vLocalTangent[2]    = 0.0f;
    m_vWorldAttachPos[0]  = m_vWorldAttachPos[1]  = m_vWorldAttachPos[2]  = 0.0f;
    m_vWorldAttachNorm[0] = m_vWorldAttachNorm[1] = m_vWorldAttachNorm[2] = 0.0f;
    m_vWorldAttachTan[0]  = m_vWorldAttachTan[1]  = m_vWorldAttachTan[2]  = 0.0f;
    m_strAttachSound.Init();

    memcpy(m_matAttachWorld, g_matIdentity_009F21B0, sizeof(m_matAttachWorld));
    m_dLastTriggerTime = 0.0;

    m_refSound.succ = m_refSound.pred = m_refSound.ptr = 0;
    m_refSound.targetObject = 0;
    m_iSoundParam  = 0;
    m_bSoundActive = true;
    m_dFadeEndTime = g_dSpiderExpireDefault;

    m_ucPhysCollisionFlag = 1;
    nVirtualEntity_SetCategory(this, 5);

    m_apLegUpper[0] = 0;
    m_apLegUpper[1] = 0;
    m_apLegUpper[2] = 0;
    m_iMaxHealth    = 50;
    m_fHealth       = 50.0f; // 0x42480000

    m_pBattleHackerClass = nKernel_FindClass("mblbattlehacker");
    if (!g_nVariableServer) {
        n_assert_fail("Singleton", "../../code/nebula2/inc\\variable/nvariableserver.h", 0x6F);
    }
    m_iAlphaVarHandle = nVarServer_GetHandleByName(g_pVarName_Alpha);
}

// 0x00472B30 - mblSpiderCharge::LoadResources()
void mblSpiderCharge::LoadResources()
{
    nKernel_PushCwd(this);
    nRoot* pBody = (nRoot*)nKernel_Lookup("SpiderBody");
    UnlinkNRef(m_refBodyNode);
    m_refBodyNode.targetObject = pBody;
    if (pBody) {
        nRef_LinkNode(&m_refBodyNode, (unsigned char*)pBody + 0x28);
    }
    nKernel_PopCwd();

    if (!m_refBodyNode.targetObject) {
        n_assert_fail("this->targetObject", "../../code/nebula2/inc\\kernel/nref.h", 0xFC);
        n_assert_fail("refBodyNode", "\\Rising Eagle\\code\\nebula2\\src\\crowd\\spidercharge_main.cc", 0x41);
    }
    nVirtualEntityNode::LoadResources();
}

// 0x00472E20 - mblSpiderCharge::AlignToSurface(...)
void mblSpiderCharge::AlignToSurface(const float pos[3], const float normal[3])
{
    if (m_pPhysModel) {
        typedef void (__thiscall *DisablePhysFn)(mblSpiderCharge*);
        DisablePhysFn disablePhys = *(DisablePhysFn*)(*(unsigned char**)this + 0x124);
        disablePhys(this);
        m_pPhysModel = 0;
    }

    m_vLocalPos[0] = 0.0f;
    m_vLocalPos[1] = 0.0f;
    m_vLocalPos[2] = 0.0f;
    m_ucTransformFlags |= 1;
    m_bWorldDirty = true;

    float mat[16];
    memcpy(mat, g_matIdentity_009F21B0, sizeof(mat));

    float tangent[3] = { 0.0f, 0.0f, 0.0f };
    nVec3_BuildOrthogonalUp(tangent, normal);
    nVec3_Normalize(tangent);

    float bitan[3];
    bitan[0] = tangent[1] * normal[2] - tangent[2] * normal[1];
    bitan[1] = tangent[2] * normal[0] - normal[2] * tangent[0];
    bitan[2] = normal[1]  * tangent[0] - tangent[1] * normal[0];

    mat[0]  = tangent[0]; mat[1]  = tangent[1]; mat[2]  = tangent[2];
    mat[4]  = normal[0];  mat[5]  = normal[1];  mat[6]  = normal[2];
    mat[8]  = bitan[0];   mat[9]  = bitan[1];   mat[10] = bitan[2];
    mat[12] = pos[0];     mat[13] = pos[1];     mat[14] = pos[2];

    typedef void (__thiscall *UpdateMatFn)(mblSpiderCharge*, const float*);
    UpdateMatFn updateMat = *(UpdateMatFn*)(*(unsigned char**)this + 0x38);
    updateMat(this, mat);
    nSpider_SyncVisualMatrix(this);
}

// 0x00473250 - mblSpiderCharge::OnCollision(int iSelfGeom, int* pContactPair)
void mblSpiderCharge::OnCollision(int iSelfGeom, int* pContactPair)
{
    if (m_bCollisionPending) return;

    int* pGeoms = (int*)pContactPair[0];
    int iOtherGeom = (pGeoms[0] == iSelfGeom) ? pGeoms[1] : pGeoms[0];
    void* pUserData = nPhys_GetGeomUserData(iOtherGeom);
    int iGrp = nPhys_GetGeomGroup(iOtherGeom);
    if (iGrp == 2 || iGrp == 7) return;

    void* pPhysSrv = nPhys_GetServerSingleton();
    if (pUserData) {
        void* pShape = *(void**)((unsigned char*)pUserData + 8);
        if (!pShape) {
            int iIgnoreGrp = *(int*)((unsigned char*)pPhysSrv + 0x9C);
            if (iGrp == iIgnoreGrp) return;
            nSpider_SetAttachShape(this, *(void**)((unsigned char*)pUserData + 4));
        } else {
            int iGlassGrp = *(int*)((unsigned char*)pPhysSrv + 0xAC); // [?]
            if (iGrp == iGlassGrp) {
                nPhys_IgnoreContactPair(pGeoms[0], pGeoms[1]);
                nGameServer_ApplyGlassBreakOrImpact(m_pOwnerSoldier, pShape, -1.0f, (const float*)pContactPair[1]);
                return;
            }
            int iSkipGrp = *(int*)((unsigned char*)pPhysSrv + 0xA8); // [?]
            if (iGrp == iSkipGrp) {
                nPhys_IgnoreContactPair(pGeoms[0], pGeoms[1]);
                return;
            }
            typedef const char* (__thiscall *GetMatFn)(void*);
            GetMatFn getMat = *(GetMatFn*)(*(unsigned char**)pShape + 0xD4);
            nSpider_SetSurfaceMaterial(this, getMat(pShape));
            nSpider_SetAttachShape(this, pShape);
        }
    }

    const float* pHitPos = (const float*)pContactPair[1];
    m_vImpactPos[0]    = pHitPos[0];
    m_vImpactPos[1]    = pHitPos[1];
    m_vImpactPos[2]    = pHitPos[2];
    m_vImpactNormal[0] = *(const float*)&pContactPair[4];
    m_vImpactNormal[1] = *(const float*)&pContactPair[5];
    m_vImpactNormal[2] = *(const float*)&pContactPair[6];

    if (pUserData) {
        void* pShape = *(void**)((unsigned char*)pUserData + 8);
        if (pShape && *((unsigned char*)pShape + 0x285) != 0) {
            m_vImpactNormal[0] = -m_vImpactNormal[0];
            m_vImpactNormal[1] = -m_vImpactNormal[1];
            m_vImpactNormal[2] = -m_vImpactNormal[2];
        }
    }
    m_bCollisionPending = true;
}

// 0x004735E0 - mblSpiderCharge::StickToSurface(double dDeployTime)
void mblSpiderCharge::StickToSurface(double dDeployTime)
{
    if (m_bStuckToSurface) return;
    m_bStuckToSurface = true;

    for (int i = 0; i < 6; ++i) {
        if (m_apLegUpper[i]) {
            nSpider_StartLegFold(m_apLegUpper[i]);
            nSpider_SetLegAnimStart(m_apLegUpper[i], dDeployTime);
        }
        if (m_apLegLower[i]) {
            nSpider_StartLegFold(m_apLegLower[i]);
            nSpider_SetLegAnimStart(m_apLegLower[i], dDeployTime);
        }
    }

    if (!m_refBodyNode.targetObject) {
        n_assert_fail("this->targetObject", "../../code/nebula2/inc\\kernel/nref.h", 0xAA);
    }

    unsigned char sndTmp[0x20];
    void* pSnd = nSound_CreateOrPlay3D(sndTmp, m_strAttachSound.Get(), 0,
                                       m_refBodyNode.targetObject, 0, 0, 0);
    UnlinkNRef(m_refSound);
    nRoot* pSndTarget = *(nRoot**)((unsigned char*)pSnd + 0x0C);
    m_refSound.targetObject = pSndTarget;
    if (pSndTarget) {
        nRef_LinkNode(&m_refSound, (unsigned char*)pSndTarget + 0x28);
    }
    m_iSoundParam  = *(int*)((unsigned char*)pSnd + 0x10);
    m_bSoundActive = *((unsigned char*)pSnd + 0x14) != 0;

    m_pPhysModel = 0;
    typedef void (__thiscall *DisablePhysFn)(mblSpiderCharge*);
    DisablePhysFn disablePhys = *(DisablePhysFn*)(*(unsigned char**)this + 0x124);
    disablePhys(this);

    if (m_pHackedBy) {
        nBattleHacker_OnSpiderStuck(m_pHackedBy, this);
    }
    nSpider_SyncVisualMatrix(this);
}

// 0x004737A0 - mblSpiderCharge::Trigger(double dTime)
void mblSpiderCharge::Trigger(double dTime)
{
    if (m_bPartActive && m_pPhysModel) {
        if (m_bCollisionPending) {
            if (!m_bStuckToSurface) {
                nSpider_PreStickAudioA();
                nSpider_PreStickAudioB();
                StickToSurface(nSpider_GetAnimClock() + 0.5);
            }

            float mat[16];
            memcpy(mat, g_matIdentity_009F21B0, sizeof(mat));
            float tanVec[3] = { 0.0f, 0.0f, 0.0f };
            nVec3_BuildOrthogonalUp(tanVec, m_vImpactNormal);
            nVec3_Normalize(tanVec);
            m_vLocalTangent[0] = tanVec[0];
            m_vLocalTangent[1] = tanVec[1];
            m_vLocalTangent[2] = tanVec[2];

            float bitan[3];
            bitan[0] = tanVec[1] * m_vImpactNormal[2] - tanVec[2] * m_vImpactNormal[1];
            bitan[1] = tanVec[2] * m_vImpactNormal[0] - tanVec[0] * m_vImpactNormal[2];
            bitan[2] = tanVec[0] * m_vImpactNormal[1] - tanVec[1] * m_vImpactNormal[0];

            mat[0]  = tanVec[0];          mat[1]  = tanVec[1];          mat[2]  = tanVec[2];
            mat[4]  = m_vImpactNormal[0]; mat[5]  = m_vImpactNormal[1]; mat[6]  = m_vImpactNormal[2];
            mat[8]  = bitan[0];           mat[9]  = bitan[1];           mat[10] = bitan[2];
            mat[12] = m_vImpactPos[0];    mat[13] = m_vImpactPos[1];    mat[14] = m_vImpactPos[2];
            nSpider_ApplySurfaceMatrix(this, mat);

            m_pPhysModel = 0;
            typedef void (__thiscall *DisablePhysFn)(mblSpiderCharge*);
            DisablePhysFn disablePhys = *(DisablePhysFn*)(*(unsigned char**)this + 0x124);
            disablePhys(this);

            if (m_refBodyNode.targetObject) {
                float zeroV[3] = { 0.0f, 0.0f, 0.0f };
                nTransform_ResetEuler(m_refBodyNode.targetObject, zeroV);
                typedef void (__thiscall *UpdateMatFn)(mblSpiderCharge*, const float*);
                UpdateMatFn updateMat = *(UpdateMatFn*)(*(unsigned char**)this + 0x38);
                updateMat(this, mat);
            }

            nCrowdTransformBase* pParent = (nCrowdTransformBase*)(
                m_refAttachEntity.targetObject ? m_refAttachEntity.targetObject : m_refAttachShape.targetObject);
            if (pParent) {
                float invParent[16];
                memcpy(invParent, pParent->m_matWorld, sizeof(invParent));
                nMat44_Invert(invParent);
                float tmp[3];
                nVec3_TransformPoint(tmp, m_vImpactPos);
                m_vImpactPos[0] = tmp[0]; m_vImpactPos[1] = tmp[1]; m_vImpactPos[2] = tmp[2];
                nVec3_TransformDir(tmp, m_vImpactNormal);
                m_vImpactNormal[0] = tmp[0]; m_vImpactNormal[1] = tmp[1]; m_vImpactNormal[2] = tmp[2];
                nVec3_TransformDir(tmp, m_vLocalTangent);
                m_vLocalTangent[0] = tmp[0]; m_vLocalTangent[1] = tmp[1]; m_vLocalTangent[2] = tmp[2];
            }
            nSpider_CommitAttachPose(this);
            nSpider_SyncVisualMatrix(this);
        } else {
            nSpider_SyncVisualMatrix(this);
        }
    }

    // Fade-out alpha interpolation when approaching m_dFadeEndTime
    if (dTime <= m_dFadeEndTime) {
        if (m_dFadeEndTime - g_dSpiderFadeWindow < dTime) {
            double dRem = m_dFadeEndTime - dTime;
            if (dRem < 0.0) dRem = 0.0;
            if (dRem > g_dSpiderFadeWindow) dRem = g_dSpiderFadeWindow;
            float fAlpha = (float)dRem;

            if (!m_refBodyNode.targetObject) {
                n_assert_fail("this->targetObject", "../../code/nebula2/inc\\kernel/nref.h", 0xCC);
            }
            unsigned char* pBody = (unsigned char*)m_refBodyNode.targetObject;
            *(pBody + 0x28D) = 1;
            *(float*)(pBody + 0x104) = fAlpha;
            nShape_UpdateRenderAlpha(pBody);

            void** pChildLink = *(void***)(pBody + 0x38);
            if (pChildLink && *pChildLink) {
                unsigned char* pChild = (unsigned char*)(pChildLink - 1);
                while (pChild) {
                    *(float*)(pChild + 0x104) = fAlpha;
                    *(pChild + 0x28D) = 1;
                    nShape_UpdateRenderAlpha(pChild);
                    pChild = (unsigned char*)nNode_GetNextSibling(pChild);
                }
            }
        }
    } else {
        typedef void (__thiscall *VoidFn)(mblSpiderCharge*);
        VoidFn onFinish = *(VoidFn*)(*(unsigned char**)this + 0x260);
        onFinish(this);
    }

    if (!g_nTimeServer) {
        n_assert_fail("0 != Singleton", "../../code/nebula2/inc\\kernel/ntimeserver.h", 0x5D);
    }
    if (m_dField3B8 < nTimeServer_GetTime()) {
        nSpider_CheckProximityDetonate(this, dTime);
    }

    typedef void (__thiscall *SetMovingFn)(mblSpiderCharge*, int);
    SetMovingFn setMoving = *(SetMovingFn*)(*(unsigned char**)this + 0x1B8);

    if (m_refAttachEntity.targetObject && m_fHealth > 0.0f) {
        typedef void* (__thiscall *GetOwnerFn)(nRoot*);
        typedef bool  (__thiscall *IsAliveFn)(void*);
        GetOwnerFn getOwner = *(GetOwnerFn*)(*(unsigned char**)m_refAttachEntity.targetObject + 0xC0);
        void* pEnt = getOwner(m_refAttachEntity.targetObject);
        IsAliveFn isAlive = *(IsAliveFn*)(*(unsigned char**)pEnt + 0x1BC);
        if (!isAlive(pEnt)) {
            setMoving(this, 0);
        } else if (!nSpider_GetAttachParent(this)) {
            UnlinkNRef(m_refAttachEntity);
            setMoving(this, 0);
        } else {
            nCrowdTransformBase* pAtt = (nCrowdTransformBase*)m_refAttachEntity.targetObject;
            memcpy(m_matAttachWorld, pAtt->m_matWorld, sizeof(m_matAttachWorld));
            nVec3_TransformPoint(m_vWorldAttachPos,  m_vImpactPos);
            nVec3_TransformDir(m_vWorldAttachNorm,   m_vImpactNormal);
            nVec3_TransformDir(m_vWorldAttachTan,    m_vLocalTangent);

            float bitan[3];
            nVec3_CrossProduct(bitan, m_vWorldAttachTan, m_vWorldAttachNorm);
            nVec3_Normalize(bitan);

            m_matAttachWorld[0]  = m_vWorldAttachTan[0];  m_matAttachWorld[1]  = m_vWorldAttachTan[1];  m_matAttachWorld[2]  = m_vWorldAttachTan[2];
            m_matAttachWorld[4]  = m_vWorldAttachNorm[0]; m_matAttachWorld[5]  = m_vWorldAttachNorm[1]; m_matAttachWorld[6]  = m_vWorldAttachNorm[2];
            m_matAttachWorld[8]  = bitan[0];              m_matAttachWorld[9]  = bitan[1];              m_matAttachWorld[10] = bitan[2];
            m_matAttachWorld[12] = m_vWorldAttachPos[0];  m_matAttachWorld[13] = m_vWorldAttachPos[1];  m_matAttachWorld[14] = m_vWorldAttachPos[2];

            typedef void (__thiscall *UpdateMatFn)(mblSpiderCharge*, const float*);
            UpdateMatFn updateMat = *(UpdateMatFn*)(*(unsigned char**)this + 0x38);
            updateMat(this, m_matAttachWorld);
            nSpider_SyncVisualMatrix(this);
            setMoving(this, 1);
        }
    } else {
        setMoving(this, 0);
    }

    // Detach and re-enable gravity if parent surface was destroyed (ignoring Ad_ billboards)
    if (!m_bCollisionPending && m_bStuckToSurface) {
        bool bKeepAttached = false;
        if (m_refAttachEntity.targetObject) {
            unsigned char* pAtt = (unsigned char*)m_refAttachEntity.targetObject;
            if ((pAtt[0x21C] & 1) != 0) {
                bKeepAttached = true;
            } else {
                void* pSh = nScene_GetAttachShapeRef(this, 0x25);
                const char* szTex = nShape_GetTextureName(pSh);
                if (szTex && strstr(szTex, "textures:ads/Ad_") != 0) {
                    bKeepAttached = true;
                } else {
                    void* pBrkCls = nScene_GetBreakableClass();
                    if (nEntity_IsOfClass(pAtt, pBrkCls)) {
                        bKeepAttached = true;
                    }
                }
            }
        }
        if (!bKeepAttached) {
            UnlinkNRef(m_refAttachEntity);
            UnlinkNRef(m_refAttachShape);
            if (!m_refBodyNode.targetObject) {
                n_assert_fail("this->targetObject", "../../code/nebula2/inc\\kernel/nref.h", 0xCC);
            }
            nCrowdTransformBase* pBody = (nCrowdTransformBase*)m_refBodyNode.targetObject;
            m_vLocalPos[0] = pBody->m_matWorld[12];
            m_vLocalPos[1] = pBody->m_matWorld[13];
            m_vLocalPos[2] = pBody->m_matWorld[14];
            m_ucTransformFlags |= 1;
            m_bWorldDirty = true;

            float matId[16];
            memcpy(matId, g_matIdentity_009F21B0, sizeof(matId));
            typedef void (__thiscall *UpdateMatFn)(mblSpiderCharge*, const float*);
            typedef void (__thiscall *EnablePhysFn)(mblSpiderCharge*, int);
            UpdateMatFn updateMat = *(UpdateMatFn*)(*(unsigned char**)this + 0x38);
            EnablePhysFn enablePhys = *(EnablePhysFn*)(*(unsigned char**)this + 0x78);
            updateMat(this, matId);
            enablePhys(this, 1);
        }
    }

    UpdatePartBase(dTime);

    if (m_fHealth == 0.0f || m_dExpireTime < dTime) {
        nSpider_DetonateAndRemove(this);
    }

    double dSessionTime = *(double*)((unsigned char*)g_nGameServerPtr + 0x3648);
    if (m_dHackTimer > -1.0 && (dSessionTime - m_dHackTimer) > g_dSpiderHackFadeDelay) {
        m_dHackTimer   = -1.0;
        m_dFadeEndTime = dSessionTime + g_dSpiderHackFadeDelay;
        if (m_iField3C0 != 0) {
            nBattleHacker_ClearHackLink(this);
        }
        if (m_pHackedBy) {
            nBattleHacker_NotifyState(m_iPartSubType, 1);
        }
    }

    m_bCollisionPending = false;
}

// 0x00474050 - BuildLookAtMatrix(float outMat[16], const float target[3], const float up[3])
void mblSpiderCharge::BuildLookAtMatrix(float outMat[16], const float target[3], const float up[3])
{
    float zAxis[3];
    zAxis[0] = outMat[12] - target[0];
    zAxis[1] = outMat[13] - target[1];
    zAxis[2] = outMat[14] - target[2];
    nVec3_Normalize(zAxis);

    float xAxis[3];
    xAxis[0] = zAxis[2] * up[1] - zAxis[1] * up[2];
    xAxis[1] = zAxis[0] * up[2] - zAxis[2] * up[0];
    xAxis[2] = zAxis[1] * up[0] - zAxis[0] * up[1];
    nVec3_Normalize(xAxis);

    outMat[0]  = xAxis[0];
    outMat[1]  = xAxis[1];
    outMat[2]  = xAxis[2];
    outMat[3]  = 0.0f;
    outMat[4]  = zAxis[1] * xAxis[2] - zAxis[2] * xAxis[1];
    outMat[5]  = zAxis[2] * xAxis[0] - zAxis[0] * xAxis[2];
    outMat[6]  = zAxis[0] * xAxis[1] - zAxis[1] * xAxis[0];
    outMat[7]  = 0.0f;
    outMat[8]  = zAxis[0];
    outMat[9]  = zAxis[1];
    outMat[10] = zAxis[2];
    outMat[11] = 0.0f;
}
