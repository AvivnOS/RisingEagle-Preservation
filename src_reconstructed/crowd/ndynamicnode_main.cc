// ndynamicnode_main.cc - reconstructed from RisingEagle.exe (\Rising Eagle\code\nebula2\src\crowd\ndynamicnode_main.cc)
#include "crowd_entities.h"
#include <stdlib.h>

#define NDYNAMICNODE_FILE "\\Rising Eagle\\code\\nebula2\\src\\crowd\\ndynamicnode_main.cc"

// UNVERIFIED physics/asset middleware externs (0x0084..0x0089)
extern void  nPhysIter_Init_0088BB60(void* iter, void* bodyList);                       // [?] 0x0088BB60
extern void** nPhysIter_Next_0088BB80(void* iter);                                      // [?] 0x0088BB80
extern void* nPhysBody_GetHandle_0088D6B0(void* pBody);                                 // [?] 0x0088D6B0
extern void  nPhysBody_EnablePair_0084C720(void* a, void* b);                           // [?] 0x0084C720
extern void  nPhysBody_DisablePair_0084C760(void* a, void* b);                          // [?] 0x0084C760
extern void  nPhysBody_Activate_0084C610(void* body);                                   // [?] 0x0084C610
extern void  nPhysBody_Deactivate_0084C630(void* body);                                 // [?] 0x0084C630
extern void  nPhysServer_AddBody_004D2300(void* body);                                  // [?] 0x004D2300
extern void* nOde_GetGeomUserData_0084E3C0(void* pModel);                               // [?] 0x0084E3C0
extern void* nPhysModel_GetSpace_00890020(void* pModel);                                // [?] 0x00890020
extern void  nPhysSpace_Attach_008699D0(void* pSpace, void* pModel);                    // [?] 0x008699D0
extern void  nPhysSpace_Detach_0086A110(void* pSpace);                                  // [?] 0x0086A110
extern const float* nPhysModel_GetMatrix_0088D7B0(void* pMatSrc);                       // [?] 0x0088D7B0
extern void  nPhysAsset_AddGeometry_00883B60(void* pAsset, void* pGeom);                // [?] 0x00883B60
extern void  nPhysGeom_AddPrimitive_008840C0(void* pGeom, void* pPrim);                 // [?] 0x008840C0
extern void* nPhysAsset_FindGeometry_0088A1A0(void* pAsset, const char* name);          // [?] 0x0088A1A0
extern void* nPhysPrim_Create_008841D0(const char* type, int flags);                    // [?] 0x008841D0
extern float nPhysAsset_GetDefaultRadius_00883B20(void* pAsset);                        // [?] 0x00883B20
extern void  nPhysPrim_SetRadius_00884340(void* pPrim, float r);                        // [?] 0x00884340
extern void* nPhysGeom_Create_00883F50(const char* name);                               // [?] 0x00883F50
extern void* nPhysPart_Create_00882E80(const char* name, void* arg2);                   // [?] 0x00882E80
extern void  nPhysPart_SetGeometry_00883370(void* pPart, void* pGeom);                  // [?] 0x00883370
extern void  nPhysPart_SetTransform_008835B0(void* pPart, void* arg4);                  // [?] 0x008835B0
extern void  nPhysAsset_Destroy_00883790(void* pAsset);                                 // [?] 0x00883790
extern void  nPhysInstance_Destroy_00889F40(void* pInst);                               // [?] 0x00889F40
extern int   nPhysAsset_GetPartCount_00883920(void* pAsset);                            // [?] 0x00883920
extern void  nPhysAsset_GetParts_00883A00(void* pAsset, void** outParts);               // [?] 0x00883A00
extern const char* nPhysPart_GetName_0084E680(void* pPart);                             // [?] 0x0084E680
extern void* nPhysInstance_FindModel_0088A1C0(void* pInst, const char* name);           // [?] 0x0088A1C0
extern void  nPhysModel_Reset_0084E250(void* pModel);                                   // [?] 0x0084E250
extern void  nPhysServer_BindModel_004D2640(void* pServer, void* pModel);               // [?] 0x004D2640
extern void* nPhysPart_GetUserData_00883230(void* pPart);                               // [?] 0x00883230
extern void  nOde_SetGeomMaterial_0084E400(void* pModel, void* pMat);                   // [?] 0x0084E400
extern void  nVirtualEntity_OnDynamicUpdate_004B2FC0(nDynamicNode* pThis, double t);    // [?] 0x004B2FC0

// 0x004B0D40
nDynamicNode::~nDynamicNode()
{
    if (m_pAsset) {
        nPhysAsset_Destroy_00883790(m_pAsset);
        m_pAsset = 0;
    }
    DestroyAssetInstance();

    if (m_refFSM.IsValid()) {
        nFinalStateMashine* pFsm = m_refFSM.Get();
        ((void (*)(nRoot*))(*(void***)pFsm)[1])(pFsm); // Release()
    }
    UnloadResources();

    m_arrDyn500.Free();
    m_arrDyn4EC.Free();
    m_arrDyn4D8.Free();
    m_strFsmPath.Free();
    m_str478.Free();
    m_str464.Free();
}

// 0x004AF5A0 - Enable/disable pairwise physics collisions between two nDynamicNode instances
void nDynamicNode::SetPairCollision(nDynamicNode* pOther, bool bEnable)
{
    if (!m_pAssetInstance || !pOther || !pOther->m_pAssetInstance) {
        return;
    }

    unsigned char iterA[12], iterB[12];
    nPhysIter_Init_0088BB60(iterA, *(void**)((char*)m_pAssetInstance + 0x18));
    void** pA = nPhysIter_Next_0088BB80(iterA);
    while (pA) {
        nPhysIter_Init_0088BB60(iterB, *(void**)((char*)pOther->m_pAssetInstance + 0x18));
        void** pB = nPhysIter_Next_0088BB80(iterB);
        while (pB) {
            if (nPhysBody_GetHandle_0088D6B0(*pA) && nPhysBody_GetHandle_0088D6B0(*pB)) {
                if (bEnable) nPhysBody_EnablePair_0084C720(*pA, *pB);
                else         nPhysBody_DisablePair_0084C760(*pA, *pB);
            }
            pB = nPhysIter_Next_0088BB80(iterB);
        }
        pA = nPhysIter_Next_0088BB80(iterA);
    }
}

// 0x004AF810
void nDynamicNode::RegisterBodiesWithPhysics()
{
    if (!m_pAssetInstance) return;
    void* pDynClass = nKernelServer_FindClass_00404700("ndynamicnode");
    if (*(void**)((char*)this + 0x30) != pDynClass) return;

    unsigned char iter[12];
    nPhysIter_Init_0088BB60(iter, *(void**)((char*)m_pAssetInstance + 0x18));
    void** pBody = nPhysIter_Next_0088BB80(iter);
    while (pBody) {
        if (!g_nPhysiqueServer) {
            n_assert_fail("Singleton", "../../code/nebula2/inc\\physiq/nphysiqueserver.h", 0x17C);
        }
        nPhysServer_AddBody_004D2300(*pBody);
        pBody = nPhysIter_Next_0088BB80(iter);
    }
}

// 0x004AF8B0
void nDynamicNode::SetBodiesActive(bool bActive)
{
    if (!m_pAssetInstance) return;
    unsigned char iter[12];
    nPhysIter_Init_0088BB60(iter, *(void**)((char*)m_pAssetInstance + 0x18));
    void** pBody = nPhysIter_Next_0088BB80(iter);
    while (pBody) {
        if (nPhysBody_GetHandle_0088D6B0(*pBody)) {
            if (bActive) nPhysBody_Activate_0084C610(*pBody);
            else         nPhysBody_Deactivate_0084C630(*pBody);
        }
        pBody = nPhysIter_Next_0088BB80(iter);
    }
}

// 0x004AF920
void nDynamicNode::BindPhysicsModel(void* pModel, const char* szChildName)
{
    if (!pModel) {
        n_assert_fail("model", NDYNAMICNODE_FILE, 0x11C);
    }

    nRoot* pChild = 0;
    if (szChildName) {
        nKernelServer_PushCwd_00404C30(this);
        pChild = nKernelServer_Lookup_00404270(szChildName);
        nKernelServer_PopCwd_00405130();
    }

    void* pUserData = nOde_GetGeomUserData_0084E3C0(pModel);
    void* pSpace = nPhysModel_GetSpace_00890020(pModel);
    if (pSpace) {
        nPhysSpace_Attach_008699D0(pSpace, pModel);
    }
    if (pUserData) {
        *(nRoot**)((char*)pUserData + 4) = this;
        *(nRoot**)((char*)pUserData + 8) = pChild;
        *((unsigned char*)pUserData + 12) = m_ucPhysCollisionFlag;
    }
    if (pChild) {
        const float* pMat = nPhysModel_GetMatrix_0088D7B0((char*)pModel + 0x44);
        ((void (*)(nRoot*, const float*))(*(void***)pChild)[0x38 / 4])(pChild, pMat);
    }
}

// 0x004AFAE0
void nDynamicNode::EndGeometry()
{
    if (!m_pGeometry) n_assert_fail("this->m_pGeometry", NDYNAMICNODE_FILE, 0x1BC);
    if (!m_pAsset)    n_assert_fail("this->m_pAsset", NDYNAMICNODE_FILE, 0x1BD);
    nPhysAsset_AddGeometry_00883B60(m_pAsset, m_pGeometry);
    m_pGeometry = 0;
}

// 0x004AFC60
void nDynamicNode::EndPrimitive()
{
    if (!m_pPrimitive) n_assert_fail("this->m_pPrimitive", NDYNAMICNODE_FILE, 500);
    if (!m_pGeometry)  n_assert_fail("this->m_pGeometry", NDYNAMICNODE_FILE, 0x1F5);
    nPhysGeom_AddPrimitive_008840C0(m_pGeometry, m_pPrimitive);
    m_pPrimitive = 0;
}

// 0x004AFDA0
void nDynamicNode::BeginAssetPart(const char* szName, void* pArg2, const char* szGeomName, void* pArg4)
{
    if (m_pAssetPart) n_assert_fail("!this->m_pAssetPart", NDYNAMICNODE_FILE, 0x224);
    if (!m_pAsset)    n_assert_fail("this->m_pAsset", NDYNAMICNODE_FILE, 0x225);

    void* pGeom = 0;
    if (!szGeomName) {
        pGeom = nPhysAsset_FindGeometry_0088A1A0(m_pAsset, "Default Geometry");
        if (!pGeom) {
            void* pSphere = nPhysPrim_Create_008841D0("sphere", 1);
            nPhysPrim_SetRadius_00884340(pSphere, nPhysAsset_GetDefaultRadius_00883B20(m_pAsset));
            pGeom = nPhysGeom_Create_00883F50("Default Geometry");
            nPhysGeom_AddPrimitive_008840C0(pGeom, pSphere);
            nPhysAsset_AddGeometry_00883B60(m_pAsset, pGeom);
        }
    } else {
        pGeom = nPhysAsset_FindGeometry_0088A1A0(m_pAsset, szGeomName);
    }

    m_pAssetPart = nPhysPart_Create_00882E80(szName, pArg2);
    nPhysPart_SetGeometry_00883370(m_pAssetPart, pGeom);
    if (pArg4) {
        nPhysPart_SetTransform_008835B0(m_pAssetPart, pArg4);
    }
}

// 0x004B0B50
void nDynamicNode::DestroyAssetInstance()
{
    if (!m_pAssetInstance) return;
    if (!refPhysiqueServer.targetObject && refPhysiqueServer.targetName) {
        refPhysiqueServer.targetObject = nKernelServer_Lookup_00404270(refPhysiqueServer.targetName);
    }
    if (!refPhysiqueServer.targetObject) return;

    unsigned char iter[12];
    nPhysIter_Init_0088BB60(iter, *(void**)((char*)m_pAssetInstance + 0x18));
    void** pBody = nPhysIter_Next_0088BB80(iter);
    while (pBody) {
        void* pSpace = nPhysModel_GetSpace_00890020(*pBody);
        nPhysSpace_Detach_0086A110(pSpace);
        pBody = nPhysIter_Next_0088BB80(iter);
    }

    nPhysInstance_Destroy_00889F40(m_pAssetInstance);
    m_pField4B0 = 0;
    m_pAssetInstance = 0;
    m_arrDyn4EC.numElements = 0;
    m_arrDyn500.numElements = 0;
}

// 0x004B0EA0
void nDynamicNode::BindAssetPartsToScene()
{
    if (!m_pAsset)         n_assert_fail("this->m_pAsset", NDYNAMICNODE_FILE, 0x42);
    if (!m_pAssetInstance) n_assert_fail("this->m_pAssetInstance", NDYNAMICNODE_FILE, 0x43);

    int iCount = nPhysAsset_GetPartCount_00883920(m_pAsset);
    if (iCount < 1) return;

    void** pParts = (void**)malloc((size_t)iCount * sizeof(void*));
    nPhysAsset_GetParts_00883A00(m_pAsset, pParts);

    if (!refPhysiqueServer.targetObject && refPhysiqueServer.targetName) {
        refPhysiqueServer.targetObject = nKernelServer_Lookup_00404270(refPhysiqueServer.targetName);
    }

    for (int i = 0; i < iCount; ++i) {
        const char* szPartName = nPhysPart_GetName_0084E680(pParts[i]);
        void* pModel = nPhysInstance_FindModel_0088A1C0(m_pAssetInstance, szPartName);
        nPhysModel_Reset_0084E250(pModel);
        if (refPhysiqueServer.targetObject) {
            nPhysServer_BindModel_004D2640(refPhysiqueServer.targetObject, pModel);
        }

        const char* szChildName = (const char*)nPhysBody_GetHandle_0088D6B0(nPhysPart_GetUserData_00883230(pParts[i]));
        BindPhysicsModel(pModel, szChildName);

        if (m_iPhysMaterialType > 0) {
            if (m_iPhysMaterialType > 8) {
                n_assert_fail("type < PHM_MAX", "../../code/nebula2/inc\\physiq/nphysiqueserver.h", 0x172);
            }
            if (refPhysiqueServer.targetObject) {
                void* pMat = *(void**)((char*)refPhysiqueServer.targetObject + 0x94 + m_iPhysMaterialType * 4);
                nOde_SetGeomMaterial_0084E400(pModel, pMat);
            }
        }
    }

    free(pParts);
}

// 0x004B1210 - Instantiate per-entity nFinalStateMashine clone from m_strFsmPath (+0x4B4)
void nDynamicNode::CloneAssignedFSM()
{
    if (m_refFSM.IsValid()) return;

    nFinalStateMashine* ptOriginalFSM = (nFinalStateMashine*)nKernelServer_Lookup_00404270(m_strFsmPath.Get());
    if (!ptOriginalFSM) {
        n_assert_fail("ptOriginalFSM", NDYNAMICNODE_FILE, 0x321);
    }

    NStr fullPath;
    fullPath.Init();
    nRoot_GetFullName_004096C0(this, &fullPath);
    fullPath.Append("/");
    fullPath.Append(((NStr*)((char*)ptOriginalFSM + 0x10))->Get());

    nFinalStateMashine* pNewFsm = (nFinalStateMashine*)nKernelServer_New_00404770("nfinalstatemashine", fullPath.Get());
    m_refFSM.Unlink();
    m_refFSM.targetObject = pNewFsm;
    if (pNewFsm) {
        nRef_AddRef_00403CD0(&m_refFSM, (char*)pNewFsm + 0x28);
    }
    m_refFSM.Get()->CopyFrom(ptOriginalFSM);
    fullPath.Free();
}

// 0x004B0860
int nDynamicNode::TransitionFSM(int inputA, int inputB)
{
    if (m_refFSM.IsValid()) {
        return m_refFSM.Get()->Transition(inputA, inputB);
    }
    return 0;
}

// 0x004B08B0
void nDynamicNode::UpdateDynamic(double dTime)
{
    m_iLastFsmState = m_refFSM.IsValid() ? m_refFSM.Get()->m_iCurrState : 0;
    nVirtualEntity_OnDynamicUpdate_004B2FC0(this, dTime);
}
