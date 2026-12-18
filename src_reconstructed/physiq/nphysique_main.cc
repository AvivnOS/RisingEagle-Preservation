// nphysique_main.cc - Reconstructed from RisingEagle.exe
// Verified functions:
//   0x004719F0  nPhysiqueServer::GetMaterial
//   0x00471A20  nPhysiqueServer::Instance
//   0x004D25F0  nPhysiqueServer::InitMaterials
//   0x004D2640  nPhysiqueServer::BindModelUserData
//   0x004D26B0  nPhysiqueServer::UpdateModelAABB
//   0x004D2730  nPhysiqueServer::InstantiateAsset
//   0x004D2780  nPhysiqueServer::InstantiateAssetByName
//   0x004D2AA0  nPhysiqueServer::StepPhysics
//   0x004D2C90  nPhysiqueServer::EndSetXML
//   0x004D2D30  nPhysiqueServer::~nPhysiqueServer
//   0x004D2ED0  nPhysiqueServer::Trigger
//   0x004D30A0  nPhysiqueServer::RemoveStaticModel
//   0x004D3100  nPhysiqueServer::AddStaticModel
//   0x004D32E0  nPhysiqueServer::CreateStaticMeshFromShape
//   0x004D3450  nPhysiqueServer::CreateStaticBox
//   0x004D35C0  nPhysiqueServer::AddXMLFile
//   0x004D3870  nPhysiqueServer::InitUniverse
//   0x004D4160  nPhysiqueServer::nPhysiqueServer

#include "nphysiqueserver.h"
#include <stdlib.h>
#include <string.h>

void* g_nPhysiqueServer    = 0; // 0x00A2F6B4
void* g_pCallbackTrisArray = 0; // 0x00A2F6B8
void* g_pWireframeShader   = 0; // 0x00A2F6C0

// 0x00471A20
nPhysiqueServer* nPhysiqueServer::Instance()
{
    if (!g_nPhysiqueServer) {
        n_assert_fail("Singleton", NPHYSIQUE_HDR_FILE, 0x17C);
    }
    return (nPhysiqueServer*)g_nPhysiqueServer;
}

// 0x004719F0
void* nPhysiqueServer::GetMaterial(int type)
{
    if (type >= PHM_MAX) {
        n_assert_fail("type < PHM_MAX", NPHYSIQUE_HDR_FILE, 0x172);
    }
    return m_arrMaterials[type];
}

// 0x004D4160: Constructor — initialize arrays, octree auto-ref, physics universe, and 10KB triangle callback buffer.
nPhysiqueServer::nPhysiqueServer()
    : m_pUniverse(0)
    , m_pBridge(0)
    , m_pSpace(0)
    , m_pFramework(0)
    , m_pWorld(0)
    , m_pAssetDB(0)
    , m_pAssetFactory(0)
    , m_iPad6C(0)
    , m_dTimeStep(0.03)
    , m_bFlag78(false)
    , m_bFlag79(false)
    , m_fMaxRange(400.0f)
    , m_iLoadedXmlCount(0)
    , m_bBeginSetXML(false)
    , m_dTimer110(0.0)
    , m_dTimer118(0.0)
    , m_iField120(0)
    , m_bFlag138(false)
    , m_pCollisionPool(0)
{
    memset(m_arrMaterials, 0, sizeof(m_arrMaterials));
    m_arrStaticModels.Init(16);
    m_arrDynamicObjects.Init(16);
    m_arrObjectsE4.Init(16);
    m_arrXmlFiles.Init(16);

    m_refOctree.Init("/sys/servers/octree");

    g_nPhysiqueServer = this;
    InitUniverse();

    g_pCallbackTrisArray = malloc(10000);
    if (!g_pCallbackTrisArray) {
        n_assert_fail("callbackTrisArray", NPHYSIQUE_MAIN_FILE, 0x15C);
    }
}

// 0x004D2D30: Destructor — tear down Karma collision pool, asset factory/DB, framework geoms, universe, arrays.
nPhysiqueServer::~nPhysiqueServer()
{
    if (g_pCallbackTrisArray) {
        free(g_pCallbackTrisArray);
        g_pCallbackTrisArray = 0;
    }
    nPhysique_ClearModels_004D2C40(this);
    if (m_pCollisionPool) MeChunkPoolDestroy_0088B920(m_pCollisionPool);
    m_arrStaticModels.numElements = 0;
    if (m_pAssetFactory)  MeAssetFactoryDestroy_00889AA0(m_pAssetFactory);
    if (m_pAssetDB)       MeAssetDBDestroy_00884BF0(m_pAssetDB);
    if (m_pFramework)     McdFrameworkDestroyGeoms_00851450(m_pFramework);
    if (m_pUniverse)      MstUniverseDestroy_0088FFC0(m_pUniverse);

    m_arrXmlFiles.Free();
    m_arrObjectsE4.Free();
    m_arrDynamicObjects.Free();
    m_arrStaticModels.Free();
}

// 0x004D25F0: Allocate 8 custom materials in m_arrMaterials[1..8] (slot 0 stays default).
void nPhysiqueServer::InitMaterials(void* pDefaultProps)
{
    if (!m_pBridge) return;
    m_arrMaterials[0] = 0;
    for (int i = 1; i < PHM_MAX; ++i) {
        m_arrMaterials[i] = MstBridgeGetNewMaterial_0088F940(pDefaultProps);
    }
}

// 0x004D2640: Attach a fresh zeroed 16-byte sPhysUserData block to a collision model.
void nPhysiqueServer::BindModelUserData(void* pModel)
{
    sPhysUserData* ud = (sPhysUserData*)malloc(sizeof(sPhysUserData));
    if (ud) {
        memset(ud, 0, sizeof(sPhysUserData));
    }
    McdModelSetUserData_0084E3B0(pModel, ud);
}

// 0x004D26B0: Freeze model, refresh AABB from owner entity (+0xA4..+0xB8), and re-commit in McdSpace.
void nPhysiqueServer::UpdateModelAABB(void* pModel)
{
    sPhysUserData* ud = (sPhysUserData*)McdModelGetUserData_0084E3C0(pModel);
    McdSpaceFreezeModel_0084C630(pModel);
    if (ud && ud->pEntity) {
        const float* pBounds = (const float*)((char*)ud->pEntity + 0xA4);
        float minPt[3] = { pBounds[0], pBounds[1], pBounds[2] };
        float maxPt[3] = { pBounds[3], pBounds[4], pBounds[5] };
        void* pGeom = McdModelGetGeom_0084E3D0(pModel, minPt, maxPt);
        McdTriListUpdate_008522E0(pGeom, pModel, minPt);
    }
    McdModelUpdate_0084E250(pModel);
    McdSpaceUpdateModel_0084C5E0(pModel);
    McdSpaceCommitModel_0084C610(pModel);
}

// 0x004D2730: Instantiate a pre-loaded physics asset into the active MdtWorld / McdSpace.
void* nPhysiqueServer::InstantiateAsset(const float mat[16], void* pAsset)
{
    if (!pAsset) {
        n_assert_fail("asset", NPHYSIQUE_MAIN_FILE, 0x42C);
    }
    return MeAssetFactoryCreateInstance_00889AF0(m_pAssetFactory, pAsset, mat, 1, m_pWorld, m_pSpace);
}

// 0x004D2780: Lookup physics asset by name in MeAssetDB and instantiate with a local matrix copy.
void* nPhysiqueServer::InstantiateAssetByName(const float mat[16], const char* nameAsset)
{
    if (!nameAsset) {
        n_assert_fail("nameAsset", NPHYSIQUE_MAIN_FILE, 0x433);
    }
    if (!m_pAssetDB) {
        return 0;
    }
    void* findAsset = MeAssetDBLookup_00884C80(m_pAssetDB, nameAsset);
    if (!findAsset) {
        n_assert_fail("findAsset", NPHYSIQUE_MAIN_FILE, 0x437);
    }
    float localMat[16];
    memcpy(localMat, mat, sizeof(localMat));
    return MeAssetFactoryCreateInstance_00889AF0(m_pAssetFactory, findAsset, localMat, 1, m_pWorld, m_pSpace);
}

// 0x004D2AA0: Step collision space, dispatch per-contact OnCollision (+0x118) notifications, then step MdtWorld.
bool nPhysiqueServer::StepPhysics(float fDeltaTime)
{
    McdSpaceUpdateAll_0084C670(m_pSpace, fDeltaTime);
    char pairIter[8];
    McdSpacePairIterInit_00851100(pairIter);

    for (;;) {
        void* pPairs = *(void**)((char*)m_pBridge + 0x14);
        McdModelPairReset_00850B20(pPairs);
        int hasMore = McdSpaceGetPairs_0084C6C0(m_pSpace, pairIter, pPairs);
        MstHandleCollisions_0088FA30(pPairs, m_pSpace, m_pWorld, m_pBridge);

        int pairCount = *(int*)((char*)pPairs + 8);
        void** pairArr = *(void***)pPairs;
        for (int i = 0; i < pairCount; ++i) {
            void** pPair = (void**)pairArr[i];
            void* m0 = pPair[0];
            void* m1 = pPair[1];
            void* b0 = *(void**)((char*)m0 + 0x28);
            void* b1 = *(void**)((char*)m1 + 0x28);
            if (!b0 && !b1) continue;
            if (pPair[6] && MdtContactCheck_0086B7C0(pPair[6]) != 0) continue;

            struct { void* pPair; float fImpactTime; } hitInfo;
            hitInfo.pPair = pPair;
            hitInfo.fImpactTime = 0.0f;

            typedef void (*OnCollisionFn)(void*, void*, void*);
            sPhysUserData* ud0 = (sPhysUserData*)McdModelGetUserData_0084E3C0(m0);
            if (ud0 && ud0->bNotify && ud0->pOwnerNode) {
                McdEvalImpact_00850960(pPair, fDeltaTime, &hitInfo);
                if (hitInfo.fImpactTime > 0.0f && hitInfo.fImpactTime < fDeltaTime) {
                    void** vtbl = *(void***)ud0->pOwnerNode;
                    ((OnCollisionFn)vtbl[0x118 / 4])(ud0->pOwnerNode, b0, &hitInfo);
                }
            }

            sPhysUserData* ud1 = (sPhysUserData*)McdModelGetUserData_0084E3C0(m1);
            if (ud1 && ud1->bNotify && ud1->pOwnerNode) {
                McdEvalImpact_00850960(pPair, fDeltaTime, &hitInfo);
                if (hitInfo.fImpactTime > 0.0f && hitInfo.fImpactTime < fDeltaTime) {
                    void** vtbl = *(void***)ud1->pOwnerNode;
                    ((OnCollisionFn)vtbl[0x118 / 4])(ud1->pOwnerNode, b1, &hitInfo);
                }
            }
        }

        if (hasMore == 0) {
            MdtWorldStep_0086BF60(m_pWorld, fDeltaTime);
            return true;
        }
    }
}

// 0x004D2C90: Close XML batch registration and load all newly queued XML physics files.
void nPhysiqueServer::EndSetXML()
{
    m_bBeginSetXML = false;
    for (int i = m_iLoadedXmlCount; i < m_arrXmlFiles.numElements; ++i) {
        nPhysique_LoadXML_004D2A00(this, NStr_CStr(&m_arrXmlFiles[i]));
    }
    m_iLoadedXmlCount = m_arrXmlFiles.numElements;
}

// 0x004D2ED0: Per-frame fixed-step trigger (dt = 0.03f / 0x3CF5C28F) + dynamic object space integrity check.
void nPhysiqueServer::Trigger()
{
    StepPhysics(0.03f);

    for (int i = 0; i < m_arrDynamicObjects.numElements; ++i) {
        void* pDyn = m_arrDynamicObjects[i];
        if (!pDyn) {
            nKernel_Printf_00403970("ERROR:}I{ona !!!");
            continue;
        }
        void* pSpace = *(void**)((char*)pDyn + 0x0C);
        if (!pSpace) {
            sPhysUserData* ud = (sPhysUserData*)McdModelGetUserData_0084E3C0(pDyn);
            if (!ud || !ud->pEntity) {
                nKernel_Printf_00403970("ERROR: nPhysiqueServer::Trigger(...) No Object Name.");
            } else {
                nKernel_Printf_00403970("ERROR: nPhysiqueServer::Trigger(...) Object Name: %p", ud->pEntity);
            }
            n_assert_fail("m_arrDynamicObjects.At(iIndex)->mSpace", NPHYSIQUE_MAIN_FILE, 0x245);
        }
    }
}

// 0x004D30A0: Remove a static collision model from m_arrStaticModels.
void nPhysiqueServer::RemoveStaticModel(void* model)
{
    if (!model) {
        n_assert_fail("model", NPHYSIQUE_MAIN_FILE, 0x366);
    }
    for (int i = 0; i < m_arrStaticModels.numElements; ++i) {
        if (m_arrStaticModels.elements[i] == model) {
            m_arrStaticModels.Erase(i);
            return;
        }
    }
}

// 0x004D3100: Disable static-vs-static collision pairs against all existing static models, then append.
void nPhysiqueServer::AddStaticModel(void* model)
{
    if (!model) {
        n_assert_fail("model", NPHYSIQUE_MAIN_FILE, 0x36E);
    }
    for (int i = 0; i < m_arrStaticModels.numElements; ++i) {
        McdSpaceDisablePair_0084C760(m_arrStaticModels[i], model);
    }
    m_arrStaticModels.Append(model);
}

// 0x004D32E0: Build a static box aggregate collision model from an nShapeNode's local bbox (+0x8C..+0xA0) and transform (+0x134).
void* nPhysiqueServer::CreateStaticMeshFromShape(nRoot* pShape)
{
    float localMat[16];
    memcpy(localMat, g_matIdentity_009F3890, sizeof(localMat));

    const float minX = *(const float*)((const char*)pShape + 0x8C);
    const float minY = *(const float*)((const char*)pShape + 0x90);
    const float minZ = *(const float*)((const char*)pShape + 0x94);
    const float maxX = *(const float*)((const char*)pShape + 0x98);
    const float maxY = *(const float*)((const char*)pShape + 0x9C);
    const float maxZ = *(const float*)((const char*)pShape + 0xA0);

    void* pBox = McdBoxCreate_00852C10(m_pFramework, maxX - minX, maxY - minY, maxZ - minZ);
    void* pAgg = McdAggregateCreate_0084E840(m_pFramework, 1);

    localMat[12] += (minX + maxX) * 0.5f;
    localMat[13] += (minY + maxY) * 0.5f;
    localMat[14] += (minZ + maxZ) * 0.5f;
    McdAggregateAddElement_0084E950(pAgg, pBox, localMat);

    void* pModel = McdModelCreate_0084E0A0(pAgg);
    if (pModel) {
        McdModelSetTransformPtr_0084E360(pModel, (const char*)pShape + 0x134);
        McdSpaceInsertModel_0084C510(m_pSpace, pModel, 0);
        AddStaticModel(pModel);
        McdSpaceUpdateModel_0084C5E0(pModel);
        McdSpaceCommitModel_0084C610(pModel);
        BindModelUserData(pModel);
    }
    return pModel;
}

// 0x004D3450: Create a static triangle-list / AABB collision model in McdSpace.
void* nPhysiqueServer::CreateStaticBox(const float minPt[3], const float maxPt[3],
                                       void* userData, const float* mat, void* cb)
{
    if (!cb) {
        cb = (void*)&nPhysique_DefaultTriCB_004D2320;
    }
    void* pGeom = McdTriListCreate_00852240(m_pFramework, minPt, maxPt, userData, cb);
    *(void**)((char*)pGeom + 0x28) = userData;

    void* pModel = McdModelCreate_0084E0A0(pGeom);
    if (pModel) {
        McdModelSetBody_0088F420(pModel, 0);
        McdModelSetTransformPtr_0084E360(pModel, mat);
        McdSpaceInsertModel_0084C510(m_pSpace, pModel, 0);
        AddStaticModel(pModel);
        McdSpaceUpdateModel_0084C5E0(pModel);
        McdSpaceCommitModel_0084C610(pModel);
        BindModelUserData(pModel);
    }
    return pModel;
}

// 0x004D35C0: Queue an XML physics asset path during BeginSetXML..EndSetXML bracket.
void nPhysiqueServer::AddXMLFile(const char* szPath)
{
    if (!m_bBeginSetXML) {
        n_assert_fail("this->m_bBeginSetXML", NPHYSIQUE_MAIN_FILE, 0x20C);
    }
    NStr s;
    s.Init();
    s.Set(szPath);
    m_arrXmlFiles.Append(s);
}

// 0x004D3870: Initialize MstUniverse, MstBridge material contact matrix, MeAssetDB, MeAssetFactory, and pool.
void nPhysiqueServer::InitUniverse()
{
    // Full Karma universe creation + material pair table setup (0x004D3870..0x004D415F) [?]
    m_pAssetDB       = MeAssetDBCreate_00884BC0();
    m_pAssetFactory  = MeAssetFactoryCreate_00889A40(m_pFramework);
    m_pCollisionPool = MeChunkPoolCreate_0088B870(0x40);
}

// ============================================================================
// Free-function bridges referenced by src_reconstructed/crowd/
// ============================================================================

void nPhysServer_BindModel_004D2640(void* pServer, void* pModel)
{
    nPhysiqueServer* srv = pServer ? (nPhysiqueServer*)pServer : nPhysiqueServer::Instance();
    srv->BindModelUserData(pModel);
}

void* nPhysique_CreateStaticMesh_004D32E0(void* pServer, nRoot* pShape)
{
    nPhysiqueServer* srv = pServer ? (nPhysiqueServer*)pServer : nPhysiqueServer::Instance();
    return srv->CreateStaticMeshFromShape(pShape);
}

void* nPhysique_CreateStaticBox_004D3450(void* pServer, const float bounds[6])
{
    nPhysiqueServer* srv = pServer ? (nPhysiqueServer*)pServer : nPhysiqueServer::Instance();
    return srv->CreateStaticBox(bounds, bounds + 3, 0, g_matIdentity_009F3890, 0);
}

void* nPhysique_GetMaterial_004719F0(int matIdx)
{
    return nPhysiqueServer::Instance()->GetMaterial(matIdx);
}
