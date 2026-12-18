// ndevsvr.h - Reconstructed developer & texture-atlas manager server for Rising Eagle (2008).
// Covers verified functions in ndevsvr_dan.cc (0x0059A360) and ndevsvr_vic.cc
// (0x0053B1A0, 0x0053B440, 0x0053BB90, 0x0053C800, 0x0053DF60, 0x0053E420, 0x0053FD90).
// [?] marks inferred struct names or unverified helper signatures.
#ifndef NDEVSVR_H
#define NDEVSVR_H

#include <stddef.h>
#include <stdint.h>
#include "../frontline/frontline_externs.h"
#include "../crowd/crowd_entities.h"

#define NDEVSVR_DAN_FILE "\\Rising Eagle\\code\\nebula2\\src\\devsvr\\ndevsvr_dan.cc"
#define NDEVSVR_VIC_FILE "\\Rising Eagle\\code\\nebula2\\src\\devsvr\\ndevsvr_vic.cc"

// Texture atlas .tai entry (stride == 0x44 verified in 0x0053B1A0, 0x0053B440, 0x0053C800)
struct sAtlasEntry
{
    NStr  strSrcFile;       // +0x00..+0x13
    NStr  strAtlasFile;     // +0x14..+0x27
    int   iAtlasIndex;      // +0x28 (parsed via atol in 0x0053C800)
    int   iTexDimType;      // +0x2C (1="1D", 2="2D", 3="3D")
    float fUOffset;         // +0x30
    float fVOffset;         // +0x34
    float fWOffset;         // +0x38
    float fUScale;          // +0x3C
    float fVScale;          // +0x40
};
typedef char sAtlasEntry_size_is_0x44[(sizeof(sAtlasEntry) == 0x44) ? 1 : -1];
typedef char sAtlasEntry_atlas_is_0x14[(offsetof(sAtlasEntry, strAtlasFile) == 0x14) ? 1 : -1];
typedef char sAtlasEntry_uv_is_0x30[(offsetof(sAtlasEntry, fUOffset) == 0x30) ? 1 : -1];

// Texture atlas batch group entry (stride == 0x6C verified in 0x0053DF60, 0x0053E420, 0x0053FD90)
struct sAtlasGroup
{
    NStr                 strOrigTex;       // +0x00..+0x13
    NStr                 strResolvedTex;   // +0x14..+0x27
    NStr                 strAtlasTex;      // +0x28..+0x3B
    unsigned int         uFormatClass;     // +0x3C (1..4: DXT/RGBA bucket)
    char                 pad40[0x10];      // +0x40..+0x4F [?]
    NArray<NRef<nRoot> > arrNodes;         // +0x50..+0x63 (count @ +0x58, elements @ +0x60)
    int                  iPad64;           // +0x64 [?]
    int                  iTaiIndex;        // +0x68 (master TAI entry index)
};
typedef char sAtlasGroup_size_is_0x6C[(sizeof(sAtlasGroup) == 0x6C) ? 1 : -1];
typedef char sAtlasGroup_fmt_is_0x3C[(offsetof(sAtlasGroup, uFormatClass) == 0x3C) ? 1 : -1];
typedef char sAtlasGroup_nodes_is_0x50[(offsetof(sAtlasGroup, arrNodes) == 0x50) ? 1 : -1];
typedef char sAtlasGroup_tai_is_0x68[(offsetof(sAtlasGroup, iTaiIndex) == 0x68) ? 1 : -1];

// Texture atlas builder / runtime state object passed as `this` to 0x0053DF60, 0x0053E420, 0x0053FD90 [?]
struct cAtlasBuilder
{
    char                pad00[0x14];       // +0x00..+0x13 [?]
    int                 iActiveFlag;       // +0x14 (cleared in 0x0053DF60)
    bool                bSkipCleanDir;     // +0x18 (checked in 0x0053E420)
    char                pad19[3];          // +0x19
    NArray<sAtlasGroup> arrPending;        // +0x1C..+0x2F (count @ +0x24, elements @ +0x2C)
    NArray<sAtlasGroup> arrActive;         // +0x30..+0x43 (count @ +0x38, elements @ +0x40)

    void ResetAtlases();                                                        // 0x0053DF60
    bool BuildAtlases(const char* szTargetDir, int iAtlasSize);                 // 0x0053E420
    bool RegisterShapeTexture(nRoot* pShape, int iTexParam, NStr* outAtlasPath, int* outTaiIdx); // 0x0053FD90
};
typedef char cAtlasBuilder_pend_is_0x1C[(offsetof(cAtlasBuilder, arrPending) == 0x1C) ? 1 : -1];
typedef char cAtlasBuilder_act_is_0x30[(offsetof(cAtlasBuilder, arrActive) == 0x30) ? 1 : -1];

// Developer server (nDevSvr) layout covering verified offsets across ndevsvr_dan.cc & ndevsvr_vic.cc
class nDevSvr : public nRoot
{
public:
    virtual ~nDevSvr() {}

    // ndevsvr_dan.cc
    void SpawnDebugSoldier();                                                   // 0x0059A360

    // ndevsvr_vic.cc
    void SaveTempTaiFile(const char* szPath);                                   // 0x0053B1A0
    void SaveMasterTaiFile(const char* szPath);                                 // 0x0053B440
    void FlushD3DAtlasResources();                                              // 0x0053BB90
    int  LoadTaiFile(const char* szPath);                                       // 0x0053C800

public:
    char                m_pad50[0xF0];      // +0x50..+0x13F [?]
    bool                m_bDanSpawned;      // +0x140 (checked/set in 0x0059A360)
    char                m_pad141[0x50];     // +0x141..+0x190 [?]
    bool                m_bAtlasEnabled;    // +0x191 (checked in 0x0053FD90)
    char                m_pad192[0x7A];     // +0x192..+0x20B [?]
    NArray<sAtlasEntry> m_arrTempTai;       // +0x20C..+0x21F (count @ +0x214, elements @ +0x21C)
    NArray<sAtlasEntry> m_arrMasterTai;     // +0x220..+0x233 (count @ +0x228, elements @ +0x230)
    char                m_pad234[0x148];    // +0x234..+0x37B [?]
    void*               m_pAtlasRes37C;     // +0x37C
    void*               m_pAtlasRes380;     // +0x380
    void*               m_pAtlasRes384;     // +0x384 (decimal 900)
    void*               m_pAtlasRes388;     // +0x388 [?]
    void*               m_pAtlasRes38C;     // +0x38C
    char                m_pad390;           // +0x390 [?]
    bool                m_bAtlasLoaded391;  // +0x391 (cleared in 0x0053BB90)
};

// Verified binary layout assertions
typedef char nDevSvr_dan_is_0x140[(offsetof(nDevSvr, m_bDanSpawned) == 0x140) ? 1 : -1];
typedef char nDevSvr_en_is_0x191[(offsetof(nDevSvr, m_bAtlasEnabled) == 0x191) ? 1 : -1];
typedef char nDevSvr_temp_is_0x20C[(offsetof(nDevSvr, m_arrTempTai) == 0x20C) ? 1 : -1];
typedef char nDevSvr_mast_is_0x220[(offsetof(nDevSvr, m_arrMasterTai) == 0x220) ? 1 : -1];
typedef char nDevSvr_res_is_0x37C[(offsetof(nDevSvr, m_pAtlasRes37C) == 0x37C) ? 1 : -1];
typedef char nDevSvr_flg_is_0x391[(offsetof(nDevSvr, m_bAtlasLoaded391) == 0x391) ? 1 : -1];

// Verified globals & externs referenced by ndevsvr_dan.cc & ndevsvr_vic.cc
extern void*    g_nFileServer2;                                                 // 0x00A21F98
extern nDevSvr* nDevSvr_Instance_0052EDC0();                                    // 0x0052EDC0 [?]
extern nRoot*   nKernel_New_00404770(const char* cls, const char* name);        // 0x00404770
extern nRoot*   nKernel_Lookup_00404270(const char* path);                      // 0x00404270
extern void     nSoldier_BindDebug_004842D0(nRoot* soldier);                    // 0x004842D0 [?]
extern void     nSoldier_InitDebug_00483EA0(int mode);                          // 0x00483EA0 [?]
extern void     nFileServer2_ManglePath_004074E0(NStr* outPath, const char* p); // 0x004074E0 [?]
extern void     nFileServer2_MakePath_00408680(const char* dirPath);            // 0x00408680 [?]
extern void     nFileServer2_Unmangle_00407760(const char* inPath, NStr* out);  // 0x00407760 [?]
extern bool     nFile_PutS_0040B630(void* file, const char* line);              // 0x0040B630 [?]
extern bool     nFile_GetS_0040B690(void* file, char* buf, int bufSize);        // 0x0040B690 [?]
extern void     nResourceServer_LogHandle_00403F40(void* handle);               // 0x00403F40 [?]
extern void*    nResourceServer_Instance_00405E20();                            // 0x00405E20 [?]
extern void     nDevSvr_ClearTempTai_0053BC90();                                // 0x0053BC90 [?]
extern void     nDevSvr_CleanAtlasDir_0053D6E0(const char* dirPath);            // 0x0053D6E0 [?]
extern void     nDevSvr_GetAtlasPrefix_0053B6E0(NStr* outPrefix);               // 0x0053B6E0 [?]
extern void     nDevSvr_ExtractFilename_0040A7A0(const NStr* inPath, NStr* out);// 0x0040A7A0 [?]
extern void     nShapeNode_SetTexture_005007B0(nRoot* node, int param, const char* path); // 0x005007B0 [?]
extern void     nShapeNode_SetAtlasTex_00500A60(nRoot* node, int param, const char* path); // 0x00500A60 [?]
extern const char* nShapeNode_GetTexture_004FF560(nRoot* node, int param);      // 0x004FF560 [?]
extern void*    nShapeNode_GetTexRes_004FF630(nRoot* node, int idx);            // 0x004FF630 [?]
extern void     nKernel_Printf_00403970(const char* fmt, ...);                  // 0x00403970
extern void     nKernel_Error_004038D0(const char* fmt, ...);                   // 0x004038D0

#endif // NDEVSVR_H
