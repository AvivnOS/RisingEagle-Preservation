// terrainnode_compile.cc - TerrainNode D3D9 mesh compilation & nvx2/CRC16 export reconstruction
// Verified against RisingEagle.exe decompiles:
//   0x004C4800 CompileTerrainMesh.
// Unverified helper thunks marked [?] / UNVERIFIED.

#include "crowd_world.h"
#include <stdio.h>
#include <string.h>

extern void*          g_nGfxServer2;                                            // 0x00A30908 (+0x1E44 IDirect3DDevice9*)
extern void*          g_nFileServer2;                                           // 0x00A21F98
extern int            g_iTerrainCompileCounter;                                 // 0x00A2A674
extern int            g_iTerrainCompileVerts;                                   // 0x00A2A68C
extern unsigned char  g_bTerrainCompileBakeMode;                                // 0x00A2A690

extern void*          nMem_New(unsigned int uiBytes);                           // 0x004D4A10 [?]
extern void           nMem_Delete(void* p);                                     // 0x004D4A60 [?]
extern void           nTerrain_SetRenderMode(int a, int b, int c, int d, int e);// 0x005467E0 [?]
extern void           nTerrain_PrepareCompileBufs(void* pA, void* pB);          // 0x00546310 [?]
extern void           nTerrain_SubmitCompileDraw(int iCount);                   // 0x00546460 [?]
extern void           nTerrain_FinalizeCompilePass(int iMode);                  // 0x004C34D0 [?]
extern bool           nTerrain_VerifyCompiledChunks();                          // 0x004C3DA0 [?]
extern void           nNvx2_BeginExport(int iMode);                             // 0x0094FDD0 [?]
extern void           nNvx2_SaveFile(void* pFileServer, const char* szPath);    // 0x009509B0 [?]
extern void           nNvx2_EndExport();                                        // 0x0094FDC0 [?]
extern unsigned short nCrc16File(const char* szPath, int bResolveAssign);       // 0x0083BD90

// 0x004C4800 - TerrainNode::CompileTerrainMesh()
void TerrainNode::CompileTerrainMesh()
{
    if (!m_bCompilerInit || m_bNeedsRecompile) {
        nTerrain_SetRenderMode(3, 7, 4, 0, 1);
        typedef void (__thiscall *InitHelperFn)(void*, sTerrainCell*, TerrainNode*);
        InitHelperFn initFn = *(InitHelperFn*)(*(unsigned char**)m_pCompilerHelper + 0x00);
        initFn(m_pCompilerHelper, m_pGridCells, this);
        m_bNeedsRecompile        = false;
        g_iTerrainCompileCounter = 0;
    }

    if (!m_bDirtyGeometry) return;

    // Rebuild 32x32 chunk table from mirror bounds and pre-allocate 1000x16-byte geometry slots
    for (int z = 0; z < g_iTerrainChunkDim; ++z) {
        for (int x = 0; x < g_iTerrainChunkDim; ++x) {
            sTerrainChunk* pOld = m_apChunks[z][x];
            if (pOld) {
                pOld->arrGeom.growSize    = 0;
                pOld->arrGeom.allocSize   = 0;
                pOld->arrGeom.numElements = 0;
                pOld->arrGeom.flags       = 0;
                if (pOld->arrGeom.elements) {
                    nMem_Delete(pOld->arrGeom.elements);
                    pOld->arrGeom.elements = 0;
                }
                nMem_Delete(pOld);
            }

            sTerrainChunk* pChk = (sTerrainChunk*)nMem_New(sizeof(sTerrainChunk));
            if (pChk) {
                memset(pChk, 0, sizeof(sTerrainChunk));
                pChk->arrGeom.growSize = 0x10;
            }
            m_apChunks[z][x] = pChk;
            pChk->iGridX = x;
            pChk->iGridZ = z;

            sTerrainChunk* pSrc = m_apChunkMirror[z][x];
            if (pSrc) {
                memcpy(pChk->aBounds, pSrc->aBounds, sizeof(pChk->aBounds));
            }

            // Pre-allocate 1000 x 16-byte chunk geometry entries (16000 bytes)
            pChk->arrGeom.growSize    = 0;
            pChk->arrGeom.allocSize   = 1000;
            pChk->arrGeom.numElements = 0;
            unsigned char* pBuf = (unsigned char*)nMem_New(16000);
            if (pBuf) {
                for (int k = 0; k < 1000; ++k) {
                    unsigned char* e = pBuf + k * 16;
                    *(int*)(e + 0x00) = 0;
                    *(int*)(e + 0x04) = -1;
                    *(int*)(e + 0x08) = 0;
                    *(e + 0x0C)       = 1;
                }
            }
            pChk->arrGeom.elements    = (void**)pBuf;
            pChk->arrGeom.numElements = 1000;
        }
    }

    typedef void (__thiscall *HelperVoidFn)(void*);
    HelperVoidFn stepA = *(HelperVoidFn*)(*(unsigned char**)m_pCompilerHelper + 0x08);
    HelperVoidFn stepB = *(HelperVoidFn*)(*(unsigned char**)m_pCompilerHelper + 0x0C);
    stepA(m_pCompilerHelper);
    stepB(m_pCompilerHelper);

    if (g_bTerrainCompileBakeMode == 0) {
        if (!g_nGfxServer2) {
            n_assert_fail("Singleton", "../../code/nebula2/inc\\gfx2/ngfxserver2.h", 0x1D6);
        }
        void* pD3D9Dev = *(void**)((unsigned char*)g_nGfxServer2 + 0x1E44);
        if (!pD3D9Dev) {
            n_assert_fail("d3d9Dev",
                          "\\Rising Eagle\\code\\nebula2\\src\\crowd\\terrainnode_compile.cc", 0x4E);
        }

        // Fixed-function D3D9 render-state setup for terrain compile pass (vtable slots 0x170..0x114)
        typedef int (__stdcall *SetShaderFn)(void*, void*);
        typedef int (__stdcall *SetFvfFn)(void*, unsigned int);
        typedef int (__stdcall *SetRenderStateFn)(void*, unsigned int, unsigned int);
        typedef int (__stdcall *SetTexStageFn)(void*, unsigned int, unsigned int, unsigned int);
        typedef int (__stdcall *SetSamplerFn)(void*, unsigned int, unsigned int, unsigned int);
        typedef int (__stdcall *SetTexFn)(void*, unsigned int, void*);

        unsigned char* vtbl = *(unsigned char**)pD3D9Dev;
        (*(SetShaderFn*)(vtbl + 0x170))(pD3D9Dev, 0);          // SetVertexShader(NULL)
        (*(SetShaderFn*)(vtbl + 0x1AC))(pD3D9Dev, 0);          // SetPixelShader(NULL)
        (*(SetFvfFn*)(vtbl + 0x164))(pD3D9Dev, 0x112);         // SetFVF(XYZ | NORMAL | TEX1)

        SetRenderStateFn setRS = *(SetRenderStateFn*)(vtbl + 0xE4);
        setRS(pD3D9Dev, 0x16, 2);   // D3DRS_CULLMODE = CW
        setRS(pD3D9Dev, 0x0F, 0);   // D3DRS_ALPHABLENDENABLE = FALSE
        setRS(pD3D9Dev, 0x08, 2);   // D3DRS_FILLMODE = SOLID
        setRS(pD3D9Dev, 0x1B, 0);   // D3DRS_ALPHABLENDENABLE / SPECULAR = FALSE
        setRS(pD3D9Dev, 0x1C, 0);   // D3DRS_FOGENABLE = FALSE
        setRS(pD3D9Dev, 0xA8, 7);   // D3DRS_COLORWRITEENABLE = RGB

        (*(SetTexFn*)(vtbl + 0x104))(pD3D9Dev, 1, 0);

        SetTexStageFn setTSS = *(SetTexStageFn*)(vtbl + 0x10C);
        setTSS(pD3D9Dev, 0, 4, 1);
        setTSS(pD3D9Dev, 0, 1, 2);
        setTSS(pD3D9Dev, 0, 2, 0);
        setTSS(pD3D9Dev, 1, 1, 1);
        setTSS(pD3D9Dev, 1, 4, 1);
        setTSS(pD3D9Dev, 0, 0x18, 2);
        setTSS(pD3D9Dev, 0, 0x0B, 0);

        SetSamplerFn setSamp = *(SetSamplerFn*)(vtbl + 0x114);
        setSamp(pD3D9Dev, 0, 7, 0);
        setSamp(pD3D9Dev, 0, 6, 2);
        setSamp(pD3D9Dev, 0, 5, 2);
        setSamp(pD3D9Dev, 0, 1, 1);
        setSamp(pD3D9Dev, 0, 2, 1);

        if (g_bTerrainCompileBakeMode == 0) {
            nTerrain_PrepareCompileBufs(&m_compileState[0x40], &m_compileState[0x3C]);
        }
    }

    g_iTerrainCompileVerts = 0;
    typedef void (__thiscall *CompileEmitFn)(void*, void*, void*, void*);
    CompileEmitFn emitFn = *(CompileEmitFn*)(*(unsigned char**)m_pCompilerHelper + 0x14);
    emitFn(m_pCompilerHelper, &m_compileState[0], &m_compileState[0x40], &m_compileState[0x3C]);

    if (g_bTerrainCompileBakeMode != 0 ||
        (nTerrain_SubmitCompileDraw(g_iTerrainCompileVerts), g_bTerrainCompileBakeMode != 0)) {
        g_bTerrainCompileBakeMode = 0;
        nTerrain_FinalizeCompilePass(0);

        char szMeshPath[268];
        sprintf(szMeshPath, "%s/terrainmesh.nvx2", m_strLevelDir.Get());

        nNvx2_BeginExport(0);
        if (!g_nFileServer2) {
            n_assert_fail("Singleton", "../../code/nebula2/inc\\kernel/nfileserver2.h", 0x73);
        }
        nNvx2_SaveFile(g_nFileServer2, szMeshPath);
        nNvx2_EndExport();

        g_iTerrainCompileCounter = 0;
        m_bMeshCompiled          = nTerrain_VerifyCompiledChunks();
        m_bCrcComputed           = true;
        m_usTerrainMeshCrc16     = nCrc16File(szMeshPath, 1);
    }
}
