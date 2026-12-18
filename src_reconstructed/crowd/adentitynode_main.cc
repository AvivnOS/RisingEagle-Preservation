// adentitynode_main.cc - reconstructed from RisingEagle.exe (\Rising Eagle\code\nebula2\src\crowd\adentitynode_main.cc)
#include "crowd_entities.h"
#include <string.h>

#define ADENTITYNODE_FILE "\\Rising Eagle\\code\\nebula2\\src\\crowd\\adentitynode_main.cc"

// UNVERIFIED Massive Inc. AdServer / D3D9 occlusion query externs
extern void         nAdServer_UnregisterQuery_0042AA40(AdEntityNode* pNode, void* pQuery); // [?] 0x0042AA40
extern bool         nGuiServer_IsInGameplay_007C5850();                                    // [?] 0x007C5850
extern unsigned int nD3D9Server_GetMultiSampleCount_0041AAB0();                            // [?] 0x0041AAB0
extern void         nMaterialNode_SetTexture_005007B0(int paramId, const char* texPath);   // [?] 0x005007B0
extern void         nMaterialNode_ReloadTex_00500280();                                    // [?] 0x00500280

// 0x004B2040
AdEntityNode::AdEntityNode()
{
    m_refAdTexture.Init();
    m_strFallbackTex.Init();
    m_strZoneName.Init();
    m_dField4B8 = 0.0;
    m_iZoneId = -1;
    m_iQueryState = -1;
    pOcclusionQuery = 0;
    m_fAngleMetric = 0.0f;
    m_uiLastFrameId = 0;
    m_uiSampleFrameId = 0;
    m_uiSampleTimeA = 0;
    m_uiSampleTimeB = 0;
    m_uiVisiblePixels = 0;
    m_iField490 = 0;
    m_iField494 = 0;
    m_fVisiblePercent = 0.0f;
    m_fMinAngleMetric = 0.0f;
    m_fOverridePercent = 0.0f;
    m_bForceVisible = false;
    m_bIsVisible = false;
    m_bFlag4B1 = false;
    m_bFlag4B2 = false;
    m_bFlag4B3 = false;
    m_bFlag4B4 = false;
    m_bAdActive = false;
    strcpy(m_szAdType, "Logo"); // [?] _DAT_009745f0 + DAT_009745f4 (5 bytes)
}

// 0x004B2160
AdEntityNode::~AdEntityNode()
{
    if (pOcclusionQuery) {
        int iRef = ((int (*)(void*))(*(void***)pOcclusionQuery)[2])(pOcclusionQuery); // IUnknown::Release()
        if (iRef != 0) {
            n_assert_fail("i == 0", ADENTITYNODE_FILE, 0x35);
        }
        pOcclusionQuery = 0;
    }
    m_strZoneName.Free();
    m_strFallbackTex.Free();
    m_refAdTexture.Unlink();
}

// 0x004B1DB0
void AdEntityNode::ReleaseOcclusionQuery()
{
    if (pOcclusionQuery) {
        if (!g_nAdServer) {
            n_assert_fail("Singleton", "../../code/nebula2/inc\\sdkmodule/nadserver.h", 0xAE);
        }
        nAdServer_UnregisterQuery_0042AA40(this, pOcclusionQuery);
        m_iQueryState = -1;
        int iRef = ((int (*)(void*))(*(void***)pOcclusionQuery)[2])(pOcclusionQuery);
        if (iRef != 0) {
            n_assert_fail("i == 0", ADENTITYNODE_FILE, 0x18B);
        }
        pOcclusionQuery = 0;
    }
}

// 0x004B1E30
void AdEntityNode::ResetOcclusionQuery()
{
    if (pOcclusionQuery) {
        n_assert_fail("pOcclusionQuery == NULL", ADENTITYNODE_FILE, 0x193);
    }
    m_iQueryState = -1;
}

// 0x004B1E80
float AdEntityNode::GetVisibleScreenPercent() const
{
    int iAppMode = g_nApp ? *(int*)((char*)g_nApp + 0x54) : 0;
    if (m_bForceVisible) {
        if (iAppMode != 4 && !nGuiServer_IsInGameplay_007C5850()) {
            return 0.0f;
        }
        return m_fOverridePercent;
    }
    if (m_bIsVisible) {
        if (iAppMode != 4 && !nGuiServer_IsInGameplay_007C5850()) {
            return 0.0f;
        }
        return m_fVisiblePercent;
    }
    return 0.0f;
}

// 0x004B1F10
float AdEntityNode::GetViewAngleMetric()
{
    int iAppMode = g_nApp ? *(int*)((char*)g_nApp + 0x54) : 0;
    if (m_bForceVisible) {
        if (iAppMode != 4 && !nGuiServer_IsInGameplay_007C5850()) {
            return 0.0f;
        }
        return m_fMinAngleMetric;
    }
    if (m_bIsVisible) {
        if (iAppMode != 4 && !nGuiServer_IsInGameplay_007C5850()) {
            return 0.0f;
        }
        if (m_fAngleMetric < 90.0f) { // [?] _DAT_0097db54
            m_fMinAngleMetric = m_fAngleMetric;
        }
        return m_fAngleMetric;
    }
    return 0.0f;
}

// 0x004B1FC0
void AdEntityNode::SetAdType(const char* szType)
{
    if (!szType) return;
    if (strcmp(szType, "Billboard") != 0 &&
        strcmp(szType, "Logo") != 0 &&
        strcmp(szType, "Video") != 0 &&
        strcmp(szType, "Audio") != 0 &&
        strcmp(szType, "Beacon") != 0) {
        return;
    }
    strcpy(m_szAdType, szType);
}

// 0x004B2280 - Poll D3D9 occlusion query result and compute % screen coverage
void AdEntityNode::UpdateOcclusionResult()
{
    if (!m_bAdActive || m_iQueryState != 2 || !pOcclusionQuery) {
        return;
    }

    unsigned int uiPixels = 0;
    // IDirect3DQuery9::GetData(this, &uiPixels, 4, 0) at vtable +0x1C
    int hr = ((int (*)(void*, void*, unsigned int, unsigned int))(*(void***)pOcclusionQuery)[0x1C / 4])(
        pOcclusionQuery, &uiPixels, 4, 0);
    if (hr == 1) { // S_FALSE: GPU not ready yet
        m_uiSampleFrameId = m_uiLastFrameId;
        return;
    }
    if (hr == 0 && g_nGfxServer2) { // S_OK
        unsigned int uiMsaa = nD3D9Server_GetMultiSampleCount_0041AAB0();
        void** gfxVtbl = *(void***)g_nGfxServer2;
        int iMsaaEnabled = ((int (*)(void*))gfxVtbl[0x150 / 4])(g_nGfxServer2);
        unsigned int uiDiv = (iMsaaEnabled == 1 && (int)uiMsaa > 1) ? uiMsaa : 1;

        void* pMode = ((void* (*)(void*))gfxVtbl[0x54 / 4])(g_nGfxServer2);
        float fW = (float)(*(unsigned short*)((char*)pMode + 0x30));
        float fH = (float)(*(unsigned short*)((char*)pMode + 0x32));

        m_fVisiblePercent = (((float)uiPixels / (fW * fH)) * 100.0f) / (float)uiDiv;
        m_uiVisiblePixels = uiPixels / uiDiv;
        unsigned int uiNow = (unsigned int)nTimeServer_GetTime();
        m_uiSampleFrameId = uiNow;
        m_uiSampleTimeA = uiNow;
        m_uiSampleTimeB = uiNow;
        m_iQueryState = 0;
    }
    ReleaseOcclusionQuery();
}

// 0x004B2AD0 - Unload dynamic ad texture, restore fallback texture, release occlusion query
void AdEntityNode::UnloadAdTexture()
{
    if (m_refAdTexture.IsValid()) {
        nRoot* pResSrv = nKernelServer_Lookup_00404270("/sys/servers/resource");
        if (pResSrv) {
            const char* szTexName = ((NStr*)((char*)m_refAdTexture.Get() + 0x10))->Get();
            ((void (*)(nRoot*, const char*, int))(*(void***)pResSrv)[0x20 / 4])(pResSrv, szTexName, 4);
        }
        nRoot* pTex = m_refAdTexture.Get();
        ((void (*)(nRoot*))(*(void***)pTex)[1])(pTex); // Release()
        m_refAdTexture.Unlink();
        m_bAdActive = false;

        if (m_strFallbackTex.Get()[0] != '\0') {
            nMaterialNode_SetTexture_005007B0(0x25, m_strFallbackTex.Get());
            nMaterialNode_ReloadTex_00500280();
        }
    }
    if (pOcclusionQuery) {
        if (!g_nAdServer) {
            n_assert_fail("Singleton", "../../code/nebula2/inc\\sdkmodule/nadserver.h", 0xAE);
        }
        nAdServer_UnregisterQuery_0042AA40(this, pOcclusionQuery);
        m_iQueryState = -1;
        int iRef = ((int (*)(void*))(*(void***)pOcclusionQuery)[2])(pOcclusionQuery);
        if (iRef != 0) {
            n_assert_fail("i == 0", ADENTITYNODE_FILE, 0x179);
        }
        pOcclusionQuery = 0;
    }
}
