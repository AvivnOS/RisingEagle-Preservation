// terrainnode_paint.cc - TerrainNode D3DX splat-map painting & layer texture sync reconstruction
// Verified against RisingEagle.exe decompiles:
//   0x004C6E10 BackupSplatTexture, 0x004C70E0 FlushPaintCanvasToLayers,
//   0x004C8060 InitPainterResources.
// Unverified helper thunks marked [?] / UNVERIFIED.

#include "crowd_world.h"
#include <string.h>

extern void* g_nGfxServer2;                                                     // 0x00A30908 (+0x1E44 IDirect3DDevice9*)
extern const char* g_szPaintCanvasName;                                         // 0x0097EACC [?]

extern void  nRef_LinkNode(void* pRefNode, void* pTargetList);                  // 0x00403CD0 [?]
extern void  nTerrain_SetRenderMode(int a, int b, int c, int d, int e);         // 0x005467E0 [?]
extern bool  nTerrain_IsRenderModeReady();                                      // 0x00546130 [?]
extern void  nTerrain_EnablePaintOverlay(int bEnable);                          // 0x005117D0 [?]
extern void* nTerrain_GetLayerTextureAt(TerrainNode* pSelf, int iIdx);          // 0x004D6310 [?]
extern void* nResource_GetD3DTexture(void* pTexNode);                           // 0x00414160 [?]
extern void  nResource_WaitAndLoad(void* pRes, const char* szFile, int iLine);  // [?] Win32 mutex + Load

// D3DX9 helper imports (verified in 0x004C6E10, 0x004C70E0)
extern int __stdcall D3DXCreateTexture_RE(void* pDev, unsigned int w, unsigned int h,
                                          unsigned int levels, unsigned int usage,
                                          unsigned int fmt, unsigned int pool, void** ppTex);
extern int __stdcall D3DXLoadSurfaceFromSurface_RE(void* pDst, void* pDstPal, void* pDstRect,
                                                   void* pSrc, void* pSrcPal, void* pSrcRect,
                                                   unsigned int filter, unsigned int colorKey);
extern int __stdcall D3DXFilterTexture_RE(void* pTex, void* pPal, unsigned int srcLevel, unsigned int filter);

static void UnlinkPaintNRef(NRef<nRoot>& ref)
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

static void EnsurePainterTexture(NRef<nRoot>& refTex, const char* szPath, int iAssertLine)
{
    if (!refTex.targetObject) {
        if (!g_nGfxServer2) {
            n_assert_fail("Singleton", "../../code/nebula2/inc\\gfx2/ngfxserver2.h", 0x1D6);
        }
        typedef nRoot* (__thiscall *NewTexFn)(void*, const char*);
        NewTexFn newTex = *(NewTexFn*)(*(unsigned char**)g_nGfxServer2 + 0x34);
        nRoot* pTex = newTex(g_nGfxServer2, szPath);
        if (pTex) {
            NStr* pFilename = (NStr*)((unsigned char*)pTex + 0x90);
            pFilename->Set(szPath);
            UnlinkPaintNRef(refTex);
            refTex.targetObject = pTex;
            nRef_LinkNode(&refTex, (unsigned char*)pTex + 0x28);
        }
    }
    nResource_WaitAndLoad(refTex.targetObject,
                          "\\Rising Eagle\\code\\nebula2\\src\\crowd\\terrainnode_paint.cc", iAssertLine);
}

// 0x004C6E10 - TerrainNode::BackupSplatTexture()
void TerrainNode::BackupSplatTexture()
{
    if (!g_nGfxServer2) {
        n_assert_fail("Singleton", "../../code/nebula2/inc\\gfx2/ngfxserver2.h", 0x1D6);
    }
    void* pD3D9Dev = *(void**)((unsigned char*)g_nGfxServer2 + 0x1E44);
    m_pBackupD3DTex  = 0;
    m_pBackupD3DSurf = 0;

    if (!m_refSplatMapTex.targetObject) {
        n_assert_fail("this->targetObject", "../../code/nebula2/inc\\kernel/nref.h", 0xAA);
        return;
    }
    void* pSrcTex = *(void**)((unsigned char*)m_refSplatMapTex.targetObject + 0xFC);

    struct D3DSurfaceDescPartial { unsigned int pad[6]; unsigned int width; unsigned int height; };
    D3DSurfaceDescPartial desc;
    memset(&desc, 0, sizeof(desc));

    typedef int (__stdcall *GetLevelDescFn)(void*, unsigned int, void*);
    typedef int (__stdcall *GetSurfaceLevelFn)(void*, unsigned int, void**);
    typedef unsigned int (__stdcall *ReleaseComFn)(void*);

    unsigned char* srcVtbl = *(unsigned char**)pSrcTex;
    if ((*(GetLevelDescFn*)(srcVtbl + 0x44))(pSrcTex, 0, &desc) != 0) {
        n_assert_fail("hres == S_OK", "\\Rising Eagle\\code\\nebula2\\src\\crowd\\terrainnode_paint.cc", 0x45B);
    }

    void* pSrcSurf = 0;
    if ((*(GetSurfaceLevelFn*)(srcVtbl + 0x48))(pSrcTex, 0, &pSrcSurf) != 0) {
        n_assert_fail("hres== S_OK", "\\Rising Eagle\\code\\nebula2\\src\\crowd\\terrainnode_paint.cc", 0x45D);
    }

    // D3DFMT_A8R8G8B8 = 0x15, D3DPOOL_MANAGED = 1
    if (D3DXCreateTexture_RE(pD3D9Dev, desc.width, desc.height, 1, 0, 0x15, 1, &m_pBackupD3DTex) != 0) {
        n_assert_fail("hres == S_OK", "\\Rising Eagle\\code\\nebula2\\src\\crowd\\terrainnode_paint.cc", 0x461);
    }

    unsigned char* dstVtbl = *(unsigned char**)m_pBackupD3DTex;
    if ((*(GetSurfaceLevelFn*)(dstVtbl + 0x48))(m_pBackupD3DTex, 0, &m_pBackupD3DSurf) != 0) {
        n_assert_fail("hres == S_OK", "\\Rising Eagle\\code\\nebula2\\src\\crowd\\terrainnode_paint.cc", 0x464);
    }

    if (D3DXLoadSurfaceFromSurface_RE(m_pBackupD3DSurf, 0, 0, pSrcSurf, 0, 0, 0xFFFFFFFFu, 0) != 0) {
        n_assert_fail("hres == S_OK", "\\Rising Eagle\\code\\nebula2\\src\\crowd\\terrainnode_paint.cc", 0x467);
    }

    (*(ReleaseComFn*)(*(unsigned char**)m_pBackupD3DSurf + 8))(m_pBackupD3DSurf);
    (*(ReleaseComFn*)(srcVtbl + 8))(pSrcTex);
}

// 0x004C70E0 - TerrainNode::FlushPaintCanvasToLayers(int iLayerA, int iLayerB)
void TerrainNode::FlushPaintCanvasToLayers(int iLayerA, int iLayerB)
{
    if (!g_nGfxServer2) {
        n_assert_fail("Singleton", "../../code/nebula2/inc\\gfx2/ngfxserver2.h", 0x1D6);
    }

    typedef void* (__thiscall *GetCanvasTexFn)(void*);
    GetCanvasTexFn getCanvas = *(GetCanvasTexFn*)(*(unsigned char**)m_pPaintCanvasTex + 0x48);
    void* pCanvasRes = getCanvas(m_pPaintCanvasTex);
    if (!pCanvasRes || *((unsigned char*)pCanvasRes + 0xBC) == 0) {
        n_assert_fail("this->IsValid()", "\\Rising Eagle\\code\\nebula2\\src\\crowd\\terrainnode_paint.cc", 0x4D8);
        return;
    }

    void* pCanvasTex = *(void**)((unsigned char*)pCanvasRes + 0xFC);
    typedef int (__stdcall *GetLevelCountFn)(void*);
    typedef int (__stdcall *GetLevelDescFn)(void*, unsigned int, void*);
    typedef int (__stdcall *GetSurfaceLevelFn)(void*, unsigned int, void**);
    typedef unsigned int (__stdcall *ReleaseComFn)(void*);

    unsigned char* cVtbl = *(unsigned char**)pCanvasTex;
    int iCanvasMips = (*(GetLevelCountFn*)(cVtbl + 0x34))(pCanvasTex);
    unsigned char descBuf[32];
    if ((*(GetLevelDescFn*)(cVtbl + 0x44))(pCanvasTex, 0, descBuf) != 0) {
        n_assert_fail("hr==S_OK", "\\Rising Eagle\\code\\nebula2\\src\\crowd\\terrainnode_paint.cc", 0x4E3);
    }

    // Flush base mip & rebuild mip chain on primary layer texture
    if (iLayerA != -1 && m_iPaintActiveChunk != -1 && m_iPaintBrushLayer != -1) {
        void* pLayerNode = nTerrain_GetLayerTextureAt(this, iLayerA);
        void* pLayerTex  = nResource_GetD3DTexture(pLayerNode);
        unsigned char* lVtbl = *(unsigned char**)pLayerTex;

        void* pSrcSurf = 0;
        void* pDstSurf = 0;
        (*(GetSurfaceLevelFn*)(cVtbl + 0x48))(pCanvasTex, 0, &pSrcSurf);
        (*(GetSurfaceLevelFn*)(lVtbl + 0x48))(pLayerTex,  0, &pDstSurf);
        D3DXLoadSurfaceFromSurface_RE(pDstSurf, 0, 0, pSrcSurf, 0, 0, 0xFFFFFFFFu, 0);
        if (pSrcSurf) (*(ReleaseComFn*)(*(unsigned char**)pSrcSurf + 8))(pSrcSurf);
        if (pDstSurf) (*(ReleaseComFn*)(*(unsigned char**)pDstSurf + 8))(pDstSurf);

        // D3DX_FILTER_BOX = 4
        if (D3DXFilterTexture_RE(pLayerTex, 0, 0xFFFFFFFFu, 4) != 0) {
            n_assert_fail("hr==S_OK", "\\Rising Eagle\\code\\nebula2\\src\\crowd\\terrainnode_paint.cc", 0x4F6);
        }
    }

    // Copy all shared mip levels into secondary target layer
    if (iLayerB != -1) {
        if (!m_arrLayerTextures.elements || iLayerB < 0 || m_arrLayerTextures.numElements <= iLayerB) {
            n_assert_fail("this->elements && (index >= 0) && (index < this->numElements)",
                          "../../code/nebula2/inc\\util/narray.h", 0x25C);
            return;
        }
        void* pTargetTex = nResource_GetD3DTexture(m_arrLayerTextures.elements[iLayerB]);
        unsigned char* tVtbl = *(unsigned char**)pTargetTex;
        int iTargetMips = (*(GetLevelCountFn*)(tVtbl + 0x34))(pTargetTex);
        int iMips = (iTargetMips < iCanvasMips) ? iTargetMips : iCanvasMips;
        for (int m = 0; m < iMips; ++m) {
            void* pSrcSurf = 0;
            void* pDstSurf = 0;
            (*(GetSurfaceLevelFn*)(cVtbl + 0x48))(pCanvasTex, (unsigned int)m, &pSrcSurf);
            (*(GetSurfaceLevelFn*)(tVtbl + 0x48))(pTargetTex, (unsigned int)m, &pDstSurf);
            D3DXLoadSurfaceFromSurface_RE(pDstSurf, 0, 0, pSrcSurf, 0, 0, 0xFFFFFFFFu, 0);
            if (pSrcSurf) (*(ReleaseComFn*)(*(unsigned char**)pSrcSurf + 8))(pSrcSurf);
            if (pDstSurf) (*(ReleaseComFn*)(*(unsigned char**)pDstSurf + 8))(pDstSurf);
        }
    }
}

// 0x004C8060 - TerrainNode::InitPainterResources(sTerrainPainter* pPainter)
void TerrainNode::InitPainterResources(sTerrainPainter* pPainter)
{
    if (!nTerrain_IsRenderModeReady()) {
        nTerrain_SetRenderMode(3, 7, 0, 0, 1);
    }

    EnsurePainterTexture(pPainter->m_refTex1, "common:tex1.dds", 0x33);
    EnsurePainterTexture(pPainter->m_refTex2, "common:tex2.tga", 0x45);
    EnsurePainterTexture(pPainter->m_refTex3, "common:tex3.tga", 0x57);

    if (!g_nGfxServer2) {
        n_assert_fail("Singleton", "../../code/nebula2/inc\\gfx2/ngfxserver2.h", 0x1D6);
    }
    typedef void* (__thiscall *NewRenderTargetFn)(void*, const char*, int);
    NewRenderTargetFn newRt = *(NewRenderTargetFn*)(*(unsigned char**)g_nGfxServer2 + 0x4C);
    pPainter->m_pOwner->m_pPaintCanvasTex = newRt(g_nGfxServer2, g_szPaintCanvasName,
                                                  pPainter->m_pOwner->m_iDetailMapSize);
    nTerrain_EnablePaintOverlay(1);
}
