// nphysiqueserver.h - Reconstructed Karma / MathEngine physics server for Rising Eagle (2008).
// Binary class size: sizeof(nPhysiqueServer) == 0x140 (verified from n_init @ 0x004D2137).
// Base class: nRoot (0x50).
// Singleton pointer: g_nPhysiqueServer @ 0x00A2F6B4 (verified in 0x00471A20 & 0x004D4160).
// All verified addresses from RisingEagle.exe decompiles; [?] marks inferred signatures.
#ifndef NPHYSIQUESERVER_H
#define NPHYSIQUESERVER_H

#include <stddef.h>
#include <stdint.h>
#include "../frontline/frontline_externs.h"
#include "../crowd/crowd_entities.h"

#define NPHYSIQUE_MAIN_FILE "\\Rising Eagle\\code\\nebula2\\src\\physiq\\nphysique_main.cc"
#define NPHYSIQUE_HDR_FILE  "../../code/nebula2/inc\\physiq/nphysiqueserver.h"

enum
{
    PHM_DEFAULT = 0,
    PHM_MAX     = 9
};

struct sPhysUserData
{
    void* pField0;      // +0x00 [?]
    void* pOwnerNode;   // +0x04 (vtable +0x118 OnCollision callback verified in 0x004D2AA0)
    void* pEntity;      // +0x08 (bounding/entity info in 0x004D26B0 & 0x004D2ED0)
    bool  bNotify;      // +0x0C (checked in 0x004D2AA0)
    char  padD[3];
};
typedef char sPhysUserData_size_is_0x10[(sizeof(sPhysUserData) == 0x10) ? 1 : -1];

class nPhysiqueServer : public nRoot
{
public:
    nPhysiqueServer();                                                          // 0x004D4160
    virtual ~nPhysiqueServer();                                                 // 0x004D2D30

    static nPhysiqueServer* Instance();                                         // 0x00471A20
    void* GetMaterial(int type);                                                // 0x004719F0

    void  InitMaterials(void* pDefaultProps);                                   // 0x004D25F0
    void  BindModelUserData(void* pModel);                                      // 0x004D2640
    void  UpdateModelAABB(void* pModel);                                        // 0x004D26B0
    void* InstantiateAsset(const float mat[16], void* pAsset);                  // 0x004D2730
    void* InstantiateAssetByName(const float mat[16], const char* nameAsset);   // 0x004D2780
    bool  StepPhysics(float fDeltaTime);                                        // 0x004D2AA0
    void  EndSetXML();                                                          // 0x004D2C90
    void  Trigger();                                                            // 0x004D2ED0
    void  RemoveStaticModel(void* model);                                       // 0x004D30A0
    void  AddStaticModel(void* model);                                          // 0x004D3100
    void* CreateStaticMeshFromShape(nRoot* pShape);                             // 0x004D32E0
    void* CreateStaticBox(const float minPt[3], const float maxPt[3],
                          void* userData, const float* mat, void* cb);          // 0x004D3450
    void  AddXMLFile(const char* szPath);                                       // 0x004D35C0
    void  InitUniverse();                                                       // 0x004D3870

public:
    void*           m_pUniverse;            // +0x50 MstUniverse*
    void*           m_pBridge;              // +0x54 MstBridge*
    void*           m_pSpace;               // +0x58 McdSpace*
    void*           m_pFramework;           // +0x5C McdFramework*
    void*           m_pWorld;               // +0x60 MdtWorld*
    void*           m_pAssetDB;             // +0x64 MeAssetDB*
    void*           m_pAssetFactory;        // +0x68 MeAssetFactory*
    int             m_iPad6C;               // +0x6C [?]
    double          m_dTimeStep;            // +0x70
    bool            m_bFlag78;              // +0x78 [?]
    bool            m_bFlag79;              // +0x79 [?]
    char            m_pad7A[2];             // +0x7A
    float           m_fMaxRange;            // +0x7C (default 400.0f)
    char            m_pad80[0x14];          // +0x80..+0x93 [?]
    void*           m_arrMaterials[PHM_MAX];// +0x94..+0xB7 (9 material IDs)
    int             m_iLoadedXmlCount;      // +0xB8
    NArray<void*>   m_arrStaticModels;      // +0xBC..+0xCF
    NArray<void*>   m_arrDynamicObjects;    // +0xD0..+0xE3
    NArray<void*>   m_arrObjectsE4;         // +0xE4..+0xF7
    NArray<NStr>    m_arrXmlFiles;          // +0xF8..+0x10B
    bool            m_bBeginSetXML;         // +0x10C
    char            m_pad10D[3];            // +0x10D
    double          m_dTimer110;            // +0x110
    double          m_dTimer118;            // +0x118
    int             m_iField120;            // +0x120
    NAutoRef<nRoot> m_refOctree;            // +0x124..+0x137 ("/sys/servers/octree")
    bool            m_bFlag138;             // +0x138 [?]
    char            m_pad139[3];            // +0x139
    void*           m_pCollisionPool;       // +0x13C
};

// Verified binary layout assertions
typedef char nPhysiqueServer_size_is_0x140[(sizeof(nPhysiqueServer) == 0x140) ? 1 : -1];
typedef char nPhysiqueServer_univ_is_0x50[(offsetof(nPhysiqueServer, m_pUniverse) == 0x50) ? 1 : -1];
typedef char nPhysiqueServer_space_is_0x58[(offsetof(nPhysiqueServer, m_pSpace) == 0x58) ? 1 : -1];
typedef char nPhysiqueServer_world_is_0x60[(offsetof(nPhysiqueServer, m_pWorld) == 0x60) ? 1 : -1];
typedef char nPhysiqueServer_mat_is_0x94[(offsetof(nPhysiqueServer, m_arrMaterials) == 0x94) ? 1 : -1];
typedef char nPhysiqueServer_stat_is_0xBC[(offsetof(nPhysiqueServer, m_arrStaticModels) == 0xBC) ? 1 : -1];
typedef char nPhysiqueServer_dyn_is_0xD0[(offsetof(nPhysiqueServer, m_arrDynamicObjects) == 0xD0) ? 1 : -1];
typedef char nPhysiqueServer_xml_is_0xF8[(offsetof(nPhysiqueServer, m_arrXmlFiles) == 0xF8) ? 1 : -1];
typedef char nPhysiqueServer_bxml_is_0x10C[(offsetof(nPhysiqueServer, m_bBeginSetXML) == 0x10C) ? 1 : -1];
typedef char nPhysiqueServer_oct_is_0x124[(offsetof(nPhysiqueServer, m_refOctree) == 0x124) ? 1 : -1];
typedef char nPhysiqueServer_pool_is_0x13C[(offsetof(nPhysiqueServer, m_pCollisionPool) == 0x13C) ? 1 : -1];

// Global state
extern void*  g_pCallbackTrisArray;         // 0x00A2F6B8 (10000-byte tri buffer)
extern void*  g_pWireframeShader;           // 0x00A2F6C0
extern float  g_matIdentity_009F3890[16];   // 0x009F3890

// Cross-TU free-function bridge declarations matching crowd/nstaticnode_main.cc & crowd/ndynamicnode_main.cc
void  nPhysServer_BindModel_004D2640(void* pServer, void* pModel);
void* nPhysique_CreateStaticMesh_004D32E0(void* pServer, nRoot* pShape);
void* nPhysique_CreateStaticBox_004D3450(void* pServer, const float bounds[6]);
void* nPhysique_GetMaterial_004719F0(int matIdx);

// External Karma / MathEngine middleware symbols (0x0084..0x0089; signatures inferred [?])
extern void* MstBridgeGetNewMaterial_0088F940(void* pProps);                    // [?] 0x0088F940
extern void  McdModelSetUserData_0084E3B0(void* pModel, void* pData);           // [?] 0x0084E3B0
extern void* McdModelGetUserData_0084E3C0(void* pModel);                        // [?] 0x0084E3C0
extern void  McdSpaceFreezeModel_0084C630(void* pModel);                        // [?] 0x0084C630
extern void  McdSpaceUpdateModel_0084C5E0(void* pModel);                        // [?] 0x0084C5E0
extern void  McdSpaceCommitModel_0084C610(void* pModel);                        // [?] 0x0084C610
extern void  McdSpaceInsertModel_0084C510(void* pSpace, void* pModel, int flg); // [?] 0x0084C510
extern void  McdSpaceDisablePair_0084C760(void* pA, void* pB);                  // [?] 0x0084C760
extern void  McdSpaceUpdateAll_0084C670(void* pSpace, float dt);                // [?] 0x0084C670
extern int   McdSpaceGetPairs_0084C6C0(void* pSpace, void* iter, void* pairs);  // [?] 0x0084C6C0
extern void  McdSpacePairIterInit_00851100(void* iter);                         // [?] 0x00851100
extern void  McdModelPairReset_00850B20(void* pairs);                           // [?] 0x00850B20
extern void  MstHandleCollisions_0088FA30(void* pairs, void* space, void* world, void* bridge); // [?] 0x0088FA30
extern int   MdtContactCheck_0086B7C0(void* pContact);                          // [?] 0x0086B7C0
extern void  McdEvalImpact_00850960(void* pPair, float dt, void* outInfo);      // [?] 0x00850960
extern void  MdtWorldStep_0086BF60(void* pWorld, float dt);                     // [?] 0x0086BF60
extern void* McdModelGetGeom_0084E3D0(void* pModel, float minPt[3], float maxPt[3]); // [?] 0x0084E3D0
extern void  McdTriListUpdate_008522E0(void* pGeom, void* pModel, float minPt[3]); // [?] 0x008522E0
extern void  McdModelUpdate_0084E250(void* pModel);                             // [?] 0x0084E250
extern void* MeAssetFactoryCreateInstance_00889AF0(void* factory, void* asset,
                                                   const float* mat, int bInit,
                                                   void* world, void* space);   // [?] 0x00889AF0
extern void* MeAssetDBLookup_00884C80(void* db, const char* name);              // [?] 0x00884C80
extern void* MeAssetDBCreate_00884BC0();                                        // [?] 0x00884BC0
extern void  MeAssetDBDestroy_00884BF0(void* db);                               // [?] 0x00884BF0
extern void* MeAssetFactoryCreate_00889A40(void* fw);                           // [?] 0x00889A40
extern void  MeAssetFactoryDestroy_00889AA0(void* factory);                     // [?] 0x00889AA0
extern void* McdBoxCreate_00852C10(void* fw, float dx, float dy, float dz);     // [?] 0x00852C10
extern void* McdAggregateCreate_0084E840(void* fw, int maxElems);               // [?] 0x0084E840
extern void  McdAggregateAddElement_0084E950(void* agg, void* g, const float* m); // [?] 0x0084E950
extern void* McdTriListCreate_00852240(void* fw, const float minPt[3], const float maxPt[3],
                                       void* userData, void* cb);               // [?] 0x00852240
extern void* McdModelCreate_0084E0A0(void* geom);                               // [?] 0x0084E0A0
extern void  McdModelSetTransformPtr_0084E360(void* pModel, const void* pMat);  // [?] 0x0084E360
extern void  McdModelSetBody_0088F420(void* pModel, void* pBody);               // [?] 0x0088F420
extern void  McdFrameworkDestroyGeoms_00851450(void* fw);                       // [?] 0x00851450
extern void  MstUniverseDestroy_0088FFC0(void* univ);                           // [?] 0x0088FFC0
extern void* MeChunkPoolCreate_0088B870(int sz);                                // [?] 0x0088B870
extern void  MeChunkPoolDestroy_0088B920(void* pool);                           // [?] 0x0088B920
extern void  nPhysique_LoadXML_004D2A00(nPhysiqueServer* self, const char* szPath); // [?] 0x004D2A00
extern void  nPhysique_ClearModels_004D2C40(nPhysiqueServer* self);             // [?] 0x004D2C40
extern void  nPhysique_DefaultTriCB_004D2320();                                 // [?] 0x004D2320
extern void  nKernel_Printf_00403970(const char* fmt, ...);                     // 0x00403970

#endif // NPHYSIQUESERVER_H
