// ndevsvr_vic.cc - Reconstructed from RisingEagle.exe
// Verified functions (texture atlas .tai I/O, AtlasCreationTool orchestration, runtime remapping):
//   0x0053B1A0  nDevSvr::SaveTempTaiFile
//   0x0053B440  nDevSvr::SaveMasterTaiFile
//   0x0053BB90  nDevSvr::FlushD3DAtlasResources
//   0x0053C800  nDevSvr::LoadTaiFile
//   0x0053DF60  cAtlasBuilder::ResetAtlases
//   0x0053E420  cAtlasBuilder::BuildAtlases
//   0x0053FD90  cAtlasBuilder::RegisterShapeTexture

#include "ndevsvr.h"
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

extern "C" {
    struct RE_STARTUPINFOA
    {
        unsigned long cb;
        char*         lpReserved;
        char*         lpDesktop;
        char*         lpTitle;
        unsigned long dwX, dwY, dwXSize, dwYSize;
        unsigned long dwXCountChars, dwYCountChars, dwFillAttribute, dwFlags;
        unsigned short wShowWindow, cbReserved2;
        unsigned char* lpReserved2;
        void*         hStdInput;
        void*         hStdOutput;
        void*         hStdError;
    };
    struct RE_PROCESS_INFORMATION
    {
        void*         hProcess;
        void*         hThread;
        unsigned long dwProcessId;
        unsigned long dwThreadId;
    };

    int  __stdcall CreateProcessA(const char* app, char* cmdLine, void* procAttr, void* thrAttr,
                                  int inherit, unsigned long flags, void* env, const char* cwd,
                                  RE_STARTUPINFOA* si, RE_PROCESS_INFORMATION* pi);
    void __stdcall Sleep(unsigned long ms);
    int  __stdcall GetExitCodeProcess(void* hProcess, unsigned long* exitCode);
    int  __stdcall CloseHandle(void* hObject);
    unsigned long __stdcall WaitForSingleObject(void* hHandle, unsigned long ms);
    int  __stdcall ReleaseMutex(void* hMutex);
}

static void StripQuotesInPlace(char* s)
{
    if (!s) return;
    char* p = strchr(s, '"');
    while (p) {
        memmove(p, p + 1, strlen(p + 1) + 1);
        p = strchr(s, '"');
    }
}

static void NormalizePathLowerSlashes(char* s)
{
    if (!s) return;
    for (char* p = s; *p; ++p) {
        *p = (char)tolower((unsigned char)*p);
        if (*p == '\\') *p = '/';
    }
}

static void WriteTaiArray(const char* szPath, const NArray<sAtlasEntry>& arr)
{
    if (!g_nFileServer2) {
        n_assert_fail("Singleton", "../../code/nebula2/inc\\kernel/nfileserver2.h", 0x73);
    }
    typedef void* (*NewFileObjFn)(void*);
    typedef bool  (*OpenFileFn)(void*, const char*, const char*);
    typedef void  (*CloseFileFn)(void*);
    typedef void  (*DtorFn)(void*, int);

    void** fsVtbl = *(void***)g_nFileServer2;
    int* pFile = (int*)((NewFileObjFn)fsVtbl[0x1C / 4])(g_nFileServer2);
    if (!pFile) {
        n_assert_fail("file", NDEVSVR_VIC_FILE, 0x5CF);
        return;
    }

    void** fVtbl = *(void***)pFile;
    if (((OpenFileFn)fVtbl[1])(pFile, szPath, "w")) {
        NStr unSrc, unAtlas;
        unSrc.Init();
        unAtlas.Init();
        char lineBuf[1036];

        for (int i = 0; i < arr.numElements; ++i) {
            const sAtlasEntry& e = arr[i];
            nFileServer2_Unmangle_00407760(NStr_CStr(&e.strSrcFile), &unSrc);
            nFileServer2_Unmangle_00407760(NStr_CStr(&e.strAtlasFile), &unAtlas);
            snprintf(lineBuf, sizeof(lineBuf),
                     "\"%s\"\t\"%s\"\t0\t2D\t%f\t%f\t%f\t%f\t%f\n",
                     NStr_CStr(&unSrc), NStr_CStr(&unAtlas),
                     (double)e.fUOffset, (double)e.fVOffset, (double)e.fWOffset,
                     (double)e.fUScale,  (double)e.fVScale);
            nFile_PutS_0040B630(pFile, lineBuf);
        }

        ((CloseFileFn)fVtbl[2])(pFile);
        unAtlas.Free();
        unSrc.Free();
    }

    // nRefCounted::Release()
    if (pFile[1] < 0) {
        n_assert_fail("this->refCount >= 0", "../../code/nebula2/inc\\kernel/nrefcounted.h", 0x3D);
    }
    if (pFile[1] == 0) {
        ((DtorFn)fVtbl[0])(pFile, 1);
    } else {
        --pFile[1];
    }
}

// 0x0053B1A0: Serialize temporary TAI array (m_arrTempTai @ +0x20C) to disk.
void nDevSvr::SaveTempTaiFile(const char* szPath)
{
    WriteTaiArray(szPath, nDevSvr_Instance_0052EDC0()->m_arrTempTai);
}

// 0x0053B440: Serialize master TAI array (m_arrMasterTai @ +0x220) to disk.
void nDevSvr::SaveMasterTaiFile(const char* szPath)
{
    WriteTaiArray(szPath, nDevSvr_Instance_0052EDC0()->m_arrMasterTai);
}

// 0x0053BB90: Log/flush tracked atlas resource handles and query IDirect3DDevice9::GetAvailableTextureMem (+0x10).
void nDevSvr::FlushD3DAtlasResources()
{
    (void)nResourceServer_Instance_00405E20();
    nResourceServer_LogHandle_00403F40(m_pAtlasRes37C);
    (void)nResourceServer_Instance_00405E20();
    nResourceServer_LogHandle_00403F40(m_pAtlasRes380);
    (void)nResourceServer_Instance_00405E20();
    nResourceServer_LogHandle_00403F40(m_pAtlasRes384);
    m_bAtlasLoaded391 = false;

    if (!g_nGfxServer2) {
        n_assert_fail("Singleton", "../../code/nebula2/inc\\gfx2/ngfxserver2.h", 0x1D6);
    }
    void* pD3DDev = *(void**)((char*)g_nGfxServer2 + 0x1E44);
    if (!pD3DDev) {
        n_assert_fail("m_pd3dDevice", NDEVSVR_VIC_FILE, 0x74F);
        return;
    }

    // IDirect3DDevice9::GetAvailableTextureMem() is vtable offset +0x10
    typedef unsigned int (__stdcall *GetAvailTexMemFn)(void*);
    void** d3dVtbl = *(void***)pD3DDev;
    unsigned int uAvailMem = ((GetAvailTexMemFn)d3dVtbl[0x10 / 4])(pD3DDev);
    (void)nResourceServer_Instance_00405E20();
    nResourceServer_LogHandle_00403F40((void*)(uintptr_t)uAvailMem);
    (void)nResourceServer_Instance_00405E20();
    nResourceServer_LogHandle_00403F40(m_pAtlasRes38C);
}

// 0x0053C800: Parse a .tai (Texture Atlas Info) file into m_arrTempTai (+0x20C).
int nDevSvr::LoadTaiFile(const char* szPath)
{
    if (!g_nFileServer2) {
        n_assert_fail("Singleton", "../../code/nebula2/inc\\kernel/nfileserver2.h", 0x73);
    }
    typedef void* (*NewFileObjFn)(void*);
    typedef bool  (*OpenFileFn)(void*, const char*, const char*);
    typedef void  (*CloseFileFn)(void*);
    typedef void  (*DtorFn)(void*, int);

    void** fsVtbl = *(void***)g_nFileServer2;
    int* pFile = (int*)((NewFileObjFn)fsVtbl[0x1C / 4])(g_nFileServer2);
    if (!pFile) {
        n_assert_fail("file", NDEVSVR_VIC_FILE, 0x5CF);
        return 0;
    }

    nDevSvr_ClearTempTai_0053BC90();
    m_arrTempTai.Clear();

    void** fVtbl = *(void***)pFile;
    if (((OpenFileFn)fVtbl[1])(pFile, szPath, "r")) {
        char lineBuf[1032];
        while (nFile_GetS_0040B690(pFile, lineBuf, 0x400)) {
            if (strchr(lineBuf, '#') != 0) continue;

            char* tokSrc   = strtok(lineBuf, "\r\n\t");
            if (!tokSrc) continue;
            char* tokAtlas = strtok(0, "\r\n\t");
            char* tokIdx   = strtok(0, "\r\n\t");
            char* tokDim   = strtok(0, "\r\n\t");
            char* tokU     = strtok(0, "\r\n\t");
            char* tokV     = strtok(0, "\r\n\t");
            char* tokW     = strtok(0, "\r\n\t");
            char* tokUS    = strtok(0, "\r\n\t");
            char* tokVS    = strtok(0, "\r\n\t");
            if (!tokAtlas || !tokIdx || !tokDim || !tokU || !tokV || !tokW || !tokUS || !tokVS) {
                continue;
            }

            sAtlasEntry entry;
            memset(&entry, 0, sizeof(entry));
            if (strcmp(tokDim, "1D") == 0)      entry.iTexDimType = 1;
            else if (strcmp(tokDim, "2D") == 0) entry.iTexDimType = 2;
            else if (strcmp(tokDim, "3D") == 0) entry.iTexDimType = 3;

            StripQuotesInPlace(tokSrc);
            StripQuotesInPlace(tokAtlas);

            NStr mangledSrc, mangledAtlas;
            mangledSrc.Init();
            mangledAtlas.Init();
            nFileServer2_ManglePath_004074E0(&mangledSrc, tokSrc);
            nFileServer2_ManglePath_004074E0(&mangledAtlas, tokAtlas);

            entry.strSrcFile.Set(NStr_CStr(&mangledSrc));
            entry.strAtlasFile.Set(NStr_CStr(&mangledAtlas));
            mangledSrc.Free();
            mangledAtlas.Free();

            // Convert backslashes to forward slashes in src path
            char* pSrcBuf = entry.strSrcFile.heap ? entry.strSrcFile.heap : entry.strSrcFile.inl;
            for (int i = 0; i < (int)entry.strSrcFile.len; ++i) {
                if (pSrcBuf[i] == '\\') pSrcBuf[i] = '/';
            }

            entry.iAtlasIndex = (int)atol(tokIdx);
            entry.fUOffset    = (float)atof(tokU);
            entry.fVOffset    = (float)atof(tokV);
            entry.fWOffset    = (float)atof(tokW);
            entry.fUScale     = (float)atof(tokUS);
            entry.fVScale     = (float)atof(tokVS);

            m_arrTempTai.Append(entry);
        }
        ((CloseFileFn)fVtbl[2])(pFile);
    }

    if (pFile[1] < 0) {
        n_assert_fail("this->refCount >= 0", "../../code/nebula2/inc\\kernel/nrefcounted.h", 0x3D);
    }
    if (pFile[1] == 0) {
        ((DtorFn)fVtbl[0])(pFile, 1);
    } else {
        --pFile[1];
    }

    return m_arrTempTai.numElements;
}

// 0x0053DF60: Unload active atlas textures, restore original textures on bound shape nodes, EvictManagedResources.
void cAtlasBuilder::ResetAtlases()
{
    iActiveFlag = 0;
    if (!g_nFileServer2) {
        n_assert_fail("Singleton", "../../code/nebula2/inc\\kernel/nfileserver2.h", 0x73);
    }
    NStr atlasRoot;
    atlasRoot.Init();
    nFileServer2_ManglePath_004074E0(&atlasRoot, "atlastextures:");
    nDevSvr_ClearTempTai_0053BC90();

    typedef void* (*FindResFn)(void*, const char*, int);
    typedef void  (*UnloadFn)(void*);
    typedef void  (*ReloadNodeFn)(nRoot*);

    for (int i = 0; i < arrActive.numElements; ++i) {
        sAtlasGroup& grp = arrActive[i];
        for (int j = 0; j < grp.arrNodes.numElements; ++j) {
            nRoot* pNode = grp.arrNodes[j].targetObject;
            if (!pNode) continue;

            if (!g_nResourceServer) {
                n_assert_fail("0 != Singleton", "../../code/nebula2/inc\\resource/nresourceserver.h", 0x61);
            }
            void** rsrcVtbl = *(void***)g_nResourceServer;
            FindResFn findRes = (FindResFn)rsrcVtbl[0x18 / 4];

            void* pRes1 = findRes(g_nResourceServer, NStr_CStr(&grp.strResolvedTex), 4);
            if (pRes1) {
                void** v = *(void***)pRes1;
                ((UnloadFn)v[0x24 / 4])(pRes1);
            }

            void* pRes2 = findRes(g_nResourceServer, NStr_CStr(&grp.strAtlasTex), 4);
            if (pRes2) {
                void** v = *(void***)pRes2;
                ((UnloadFn)v[0x24 / 4])(pRes2);
            }

            // Clear atlas flags on nShapeNode (+0x730, +0x294) and restore DiffMap0 (param 0x25)
            *(unsigned char*)((char*)pNode + 0x730) = 0;
            *(unsigned char*)((char*)pNode + 0x294) = 0;
            nShapeNode_SetTexture_005007B0(pNode, 0x25, NStr_CStr(&grp.strOrigTex));
            void** nodeVtbl = *(void***)pNode;
            ((ReloadNodeFn)nodeVtbl[0x18 / 4])(pNode);
            *(int*)((char*)pNode + 0x734) = -1;
        }
    }

    if (!g_nGfxServer2) {
        n_assert_fail("Singleton", "../../code/nebula2/inc\\gfx2/ngfxserver2.h", 0x1D6);
    }
    void* pD3DDev = *(void**)((char*)g_nGfxServer2 + 0x1E44);
    if (!pD3DDev) {
        n_assert_fail("m_pd3dDevice", NDEVSVR_VIC_FILE, 0x1F1);
    } else {
        // IDirect3DDevice9::EvictManagedResources() is vtable offset +0x14
        typedef long (__stdcall *EvictFn)(void*);
        void** d3dVtbl = *(void***)pD3DDev;
        ((EvictFn)d3dVtbl[0x14 / 4])(pD3DDev);
    }

    arrPending.Clear();
    arrActive.Clear();
    atlasRoot.Free();
}

// 0x0053E420: Invoke external AtlasCreationTool.exe across 4 texture format buckets, reload generated .tai & textures.
bool cAtlasBuilder::BuildAtlases(const char* szTargetDir, int iAtlasSize)
{
    if (arrPending.numElements == 0) {
        return false;
    }

    NStr homeDir;
    homeDir.Init();
    nFileServer2_ManglePath_004074E0(&homeDir, "home:");

    char toolCmdBase[512];
    snprintf(toolCmdBase, sizeof(toolCmdBase),
             "%s/bin/win32/AtlasCreationTool.exe -width %d -height %d -nomipmap",
             NStr_CStr(&homeDir), iAtlasSize, iAtlasSize);

    nDevSvr* pDevSvr = nDevSvr_Instance_0052EDC0();

    for (int bucket = 0; bucket < 4; ++bucket) {
        NStr outDir;
        outDir.Init();
        if (!szTargetDir) {
            nFileServer2_ManglePath_004074E0(&outDir, "atlastextures:");
            outDir.Append("/temp");
        } else {
            nFileServer2_ManglePath_004074E0(&outDir, szTargetDir);
        }

        nFileServer2_MakePath_00408680(NStr_CStr(&outDir));
        if (!bSkipCleanDir) {
            nDevSvr_CleanAtlasDir_0053D6E0(NStr_CStr(&outDir));
        }

        NStr prefix, baseName;
        prefix.Init();
        baseName.Init();
        nDevSvr_GetAtlasPrefix_0053B6E0(&prefix);
        nDevSvr_ExtractFilename_0040A7A0(&prefix, &baseName);

        char cmdLine[16000];
        char taiPath[256];
        snprintf(cmdLine, sizeof(cmdLine), "%s -o \"%s/%s%d\"",
                 toolCmdBase, NStr_CStr(&outDir), NStr_CStr(&baseName), bucket);
        snprintf(taiPath, sizeof(taiPath), "%s/%s%d.tai",
                 NStr_CStr(&outDir), NStr_CStr(&baseName), bucket);

        unsigned int targetFormat = (unsigned int)(bucket + 1);
        for (int i = 0; i < arrPending.numElements; ++i) {
            if (arrPending[i].uFormatClass == targetFormat) {
                NStr mangled;
                mangled.Init();
                nFileServer2_ManglePath_004074E0(&mangled, NStr_CStr(&arrPending[i].strOrigTex));
                char argBuf[256];
                snprintf(argBuf, sizeof(argBuf), " \"%s\" ", NStr_CStr(&mangled));
                strncat(cmdLine, argBuf, sizeof(cmdLine) - strlen(cmdLine) - 1);
                mangled.Free();
            }
        }

        RE_STARTUPINFOA si;
        RE_PROCESS_INFORMATION pi;
        memset(&si, 0, sizeof(si));
        memset(&pi, 0, sizeof(pi));
        si.cb = sizeof(si);

        // CREATE_NO_WINDOW == 0x08000000
        if (CreateProcessA(0, cmdLine, 0, 0, 1, 0x08000000UL, 0, 0, &si, &pi)) {
            unsigned long exitCode = 259; // STILL_ACTIVE
            do {
                Sleep(100);
                GetExitCodeProcess(pi.hProcess, &exitCode);
            } while (exitCode == 259);

            pDevSvr->LoadTaiFile(taiPath);

            for (int k = 0; k < pDevSvr->m_arrTempTai.numElements; ++k) {
                const sAtlasEntry& te = pDevSvr->m_arrTempTai[k];
                pDevSvr->m_arrMasterTai.Append(te);
                int masterIdx = pDevSvr->m_arrMasterTai.numElements - 1;

                NStr keyFile;
                keyFile.Init();
                nDevSvr_ExtractFilename_0040A7A0(&te.strSrcFile, &keyFile);
                char* kbuf = keyFile.heap ? keyFile.heap : keyFile.inl;
                NormalizePathLowerSlashes(kbuf);

                for (int g = 0; g < arrPending.numElements; ++g) {
                    NStr grpFile;
                    grpFile.Init();
                    nDevSvr_ExtractFilename_0040A7A0(&arrPending[g].strOrigTex, &grpFile);
                    if (NStr_Equals(&grpFile, &keyFile)) {
                        arrPending[g].strAtlasTex.Set(NStr_CStr(&te.strAtlasFile));
                        arrPending[g].iTaiIndex = masterIdx;
                        grpFile.Free();
                        break;
                    }
                    grpFile.Free();
                }
                keyFile.Free();

                // Preload generated atlas texture via nGfxServer2::NewTexture (+0x34)
                if (!g_nGfxServer2) {
                    n_assert_fail("Singleton", "../../code/nebula2/inc\\gfx2/ngfxserver2.h", 0x1D6);
                }
                typedef void* (*NewTexFn)(void*, const char*);
                typedef bool  (*LoadTexFn)(void*);
                void** gfxVtbl = *(void***)g_nGfxServer2;
                void* pTex = ((NewTexFn)gfxVtbl[0x34 / 4])(g_nGfxServer2, NStr_CStr(&te.strAtlasFile));
                if (!pTex) {
                    n_assert_fail("tex", NDEVSVR_VIC_FILE, 0x26D);
                } else {
                    void* hMutex = *(void**)((char*)pTex + 0xB8);
                    WaitForSingleObject(hMutex, 0xFFFFFFFFUL);
                    bool bLoaded = (*(unsigned char*)((char*)pTex + 0xBC) != 0);
                    ReleaseMutex(hMutex);
                    if (!bLoaded) {
                        ((NStr*)((char*)pTex + 0x90))->Set(NStr_CStr(&te.strAtlasFile));
                        void** texVtbl = *(void***)pTex;
                        if (!((LoadTexFn)texVtbl[0x20 / 4])(pTex)) {
                            nKernel_Printf_00403970("Error loading texture '%s'\n", NStr_CStr(&te.strAtlasFile));
                        }
                    }
                }
            }
        }

        if (pi.hProcess) CloseHandle(pi.hProcess);
        if (pi.hThread)  CloseHandle(pi.hThread);
        baseName.Free();
        prefix.Free();
        outDir.Free();
    }

    // Commit pending groups into active list and rebind each nShapeNode's DiffMap0 (0x25) to its atlas
    typedef void (*ReloadNodeFn)(nRoot*);
    for (int i = 0; i < arrPending.numElements; ++i) {
        sAtlasGroup& grp = arrPending[i];
        arrActive.Append(grp);
        for (int j = 0; j < grp.arrNodes.numElements; ++j) {
            nRoot* pNode = grp.arrNodes[j].targetObject;
            if (!pNode) continue;
            nShapeNode_SetAtlasTex_00500A60(pNode, 0x25, NStr_CStr(&grp.strAtlasTex));
            void** nodeVtbl = *(void***)pNode;
            ((ReloadNodeFn)nodeVtbl[0x18 / 4])(pNode);
            *(unsigned char*)((char*)pNode + 0x730) = 1;
            *(int*)((char*)pNode + 0x734) = grp.iTaiIndex;
        }
    }

    arrPending.Clear();
    homeDir.Free();
    return true;
}

// 0x0053FD90: Query or queue a shape node's texture for atlas remapping; returns true if already mapped in arrActive.
bool cAtlasBuilder::RegisterShapeTexture(nRoot* pShape, int iTexParam, NStr* outAtlasPath, int* outTaiIdx)
{
    const char* szTex = nShapeNode_GetTexture_004FF560(pShape, iTexParam);
    if (!szTex) return false;

    NStr texPath;
    texPath.Init();
    texPath.Set(szTex);

    unsigned int uFmtClass = 0;
    nDevSvr* pDevSvr = nDevSvr_Instance_0052EDC0();
    if (pDevSvr && pDevSvr->m_bAtlasEnabled) {
        // Inspect or load texture to classify its pixel format (nTexture2::Format @ +0xC4 / dword[0x31])
        void* pTex = 0;
        if (!g_nGfxServer2) {
            n_assert_fail("Singleton", "../../code/nebula2/inc\\gfx2/ngfxserver2.h", 0x1D6);
        }
        typedef void* (*NewTexFn)(void*, const char*);
        typedef bool  (*LoadTexFn)(void*);
        void** gfxVtbl = *(void***)g_nGfxServer2;
        pTex = ((NewTexFn)gfxVtbl[0x34 / 4])(g_nGfxServer2, NStr_CStr(&texPath));
        if (!pTex) {
            n_assert_fail("tex", NDEVSVR_VIC_FILE, 0x300);
        } else {
            void* hMutex = *(void**)((char*)pTex + 0xB8);
            WaitForSingleObject(hMutex, 0xFFFFFFFFUL);
            bool bLoaded = (*(unsigned char*)((char*)pTex + 0xBC) != 0);
            ReleaseMutex(hMutex);
            if (!bLoaded) {
                ((NStr*)((char*)pTex + 0x90))->Set(NStr_CStr(&texPath));
                void** texVtbl = *(void***)pTex;
                bLoaded = ((LoadTexFn)texVtbl[0x20 / 4])(pTex);
                if (!bLoaded) {
                    nKernel_Printf_00403970("Error loading texture '%s'\n", NStr_CStr(&texPath));
                    texPath.Free();
                    return false;
                }
            }
            int iFmt = *(int*)((char*)pTex + 0xC4);
            switch (iFmt) {
                case 1:  uFmtClass = 4; break;
                case 2:  uFmtClass = 3; break;
                case 7:  uFmtClass = 1; break;
                case 11: uFmtClass = 2; break;
                default:
                    nKernel_Error_004038D0("Unsupported texture format! in shape:%p texture:%s",
                                           (void*)pShape, NStr_CStr(&texPath));
                    break;
            }
        }
    }

    char* pNorm = texPath.heap ? texPath.heap : texPath.inl;
    NormalizePathLowerSlashes(pNorm);

    NStr baseTex;
    baseTex.Init();
    nDevSvr_ExtractFilename_0040A7A0(&texPath, &baseTex);

    // 1. Check pending queue first
    for (int i = 0; i < arrPending.numElements; ++i) {
        NStr cand;
        cand.Init();
        nDevSvr_ExtractFilename_0040A7A0(&arrPending[i].strOrigTex, &cand);
        bool match = NStr_Equals(&baseTex, &cand);
        cand.Free();
        if (match) {
            bool exists = false;
            for (int j = 0; j < arrPending[i].arrNodes.numElements; ++j) {
                if (arrPending[i].arrNodes[j].targetObject == pShape) { exists = true; break; }
            }
            if (!exists) {
                NRef<nRoot> ref;
                memset(&ref, 0, sizeof(ref));
                ref.targetObject = pShape;
                arrPending[i].arrNodes.Append(ref);
            }
            baseTex.Free();
            texPath.Free();
            return false;
        }
    }

    // 2. Check already-built active atlases
    for (int i = 0; i < arrActive.numElements; ++i) {
        NStr cand;
        cand.Init();
        nDevSvr_ExtractFilename_0040A7A0(&arrActive[i].strOrigTex, &cand);
        bool match = NStr_Equals(&baseTex, &cand);
        cand.Free();
        if (match) {
            if (outAtlasPath) outAtlasPath->Set(NStr_CStr(&arrActive[i].strAtlasTex));
            if (outTaiIdx)    *outTaiIdx = arrActive[i].iTaiIndex;
            bool exists = false;
            for (int j = 0; j < arrActive[i].arrNodes.numElements; ++j) {
                if (arrActive[i].arrNodes[j].targetObject == pShape) { exists = true; break; }
            }
            if (!exists) {
                NRef<nRoot> ref;
                memset(&ref, 0, sizeof(ref));
                ref.targetObject = pShape;
                arrActive[i].arrNodes.Append(ref);
            }
            baseTex.Free();
            texPath.Free();
            return true;
        }
    }

    // 3. Not found — enqueue a new sAtlasGroup into arrPending
    sAtlasGroup newGrp;
    memset(&newGrp, 0, sizeof(newGrp));
    newGrp.strOrigTex.Set(NStr_CStr(&texPath));
    newGrp.uFormatClass = uFmtClass;
    newGrp.arrNodes.Init(16);
    newGrp.iTaiIndex = -1;

    NRef<nRoot> ref;
    memset(&ref, 0, sizeof(ref));
    ref.targetObject = pShape;
    newGrp.arrNodes.Append(ref);
    arrPending.Append(newGrp);

    baseTex.Free();
    texPath.Free();
    return false;
}
