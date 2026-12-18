// victorypoint_main.cc - mblVictoryPoint capture objective reconstruction
// Verified against RisingEagle.exe decompiles:
//   0x00478A30 ctor, 0x00478B80 dtor, 0x00478130 MoveFlag,
//   0x00478320 ResetFlag, 0x00478480 UpdateCapture, 0x00478860 NetSyncFlag.
// Unverified helper thunks marked [?] / UNVERIFIED.

#include "crowd_ordnance.h"
#include <stdlib.h>
#include <string.h>

extern void  nVP_SetFlagVisualTeam(mblVictoryPoint* pSelf, int iVisualTeam);     // 0x00478250 [?]
extern bool  nVP_IsContestedOrLocked(mblVictoryPoint* pSelf);                    // 0x00478100 [?]
extern void  nGameServer_RegisterFlagSync(mblVictoryPoint* pSelf, int iMode);    // 0x00813CE0 [?]
extern void  nGameServer_CollectSoldiersInRadius(const float pos[3], float fRadius,
                                                 int iTeamId, NArray<void*>* pOut, int iFlags); // 0x00814E40 [?]
extern void  nVirtualEntity_ResetBase(nVirtualEntityNode* pSelf);                // 0x004B42F0 [?]
extern void  nStaticNode_DestroyBase(nStaticNode* pSelf);                        // 0x004AED80 [?]
extern void  nMem_Delete(void* p);                                               // 0x004D4A60 [?]
extern void* g_nGuiServer;                                                       // 0x00A6F3E0

static const float kFlagUint32Wrap = 4294967296.0f; // 0x0097ABA8

// 0x00478A30 - mblVictoryPoint::mblVictoryPoint()
mblVictoryPoint::mblVictoryPoint()
{
    for (int i = 0; i < 3; ++i) m_strFlagMsgs[i].Init();
    for (int i = 0; i < 2; ++i) {
        m_arrTeamSoldiers[i].Init(0x10);
    }

    m_dCapturedTime      = 0.0;
    m_vFlagLocalPos[0]   = 0.0f;
    m_vFlagLocalPos[1]   = 0.0f;
    m_vFlagLocalPos[2]   = 0.0f;
    m_pFlagNode          = 0;
    m_iField524          = 0;
    m_iLastTickSessionId = 0;
    m_bResetTimer        = true;
    m_bInitialized       = false;
    m_bDirtyTeamColor    = false;
    m_iCapturePoints     = 0x3C;
    m_fCaptureRadius     = 8.0f;
    m_iFlagIndex         = -1;
    m_iField3C4          = 0; // owner team = neutral

    // Raise/lower velocity curve indexed by clamped delta [-4..+4] around +0x4EC
    m_afFlagSpeedTable[0] = -0.4f;  // 0xBECCCCCD
    m_afFlagSpeedTable[1] = -0.3f;  // 0xBE99999A
    m_afFlagSpeedTable[2] = -0.2f;  // 0xBE4CCCCD
    m_afFlagSpeedTable[3] = -0.1f;  // 0xBDCCCCCD
    m_afFlagSpeedTable[4] = -0.05f; // 0xBD4CCCCD
    m_afFlagSpeedTable[5] =  0.1f;  // 0x3DCCCCCD
    m_afFlagSpeedTable[6] =  0.2f;  // 0x3E4CCCCD
    m_afFlagSpeedTable[7] =  0.3f;  // 0x3E99999A
    m_afFlagSpeedTable[8] =  0.4f;  // 0x3ECCCCCD
}

// 0x00478B80 - mblVictoryPoint::~mblVictoryPoint()
mblVictoryPoint::~mblVictoryPoint()
{
    for (int i = 1; i >= 0; --i) {
        m_arrTeamSoldiers[i].growSize    = 0;
        m_arrTeamSoldiers[i].allocSize   = 0;
        m_arrTeamSoldiers[i].numElements = 0;
        m_arrTeamSoldiers[i].flags       = 0;
        if (m_arrTeamSoldiers[i].elements) {
            nMem_Delete(m_arrTeamSoldiers[i].elements);
            m_arrTeamSoldiers[i].elements = 0;
        }
    }
    for (int i = 2; i >= 0; --i) {
        m_strFlagMsgs[i].Free();
    }
    nStaticNode_DestroyBase(this);
}

// 0x00478130 - mblVictoryPoint::MoveFlag(float fSpeed)
void mblVictoryPoint::MoveFlag(float fSpeed)
{
    m_vFlagLocalPos[1] = m_pFlagNode->m_vLocalPos[1];
    int iCurTick = *(int*)((unsigned char*)g_nGameServerPtr + 0x604);

    if (!m_bResetTimer) {
        int iDelta = iCurTick - m_iLastTickSessionId;
        float fDelta = (float)iDelta;
        if (iDelta < 0) fDelta += kFlagUint32Wrap;
        fSpeed = fDelta * fSpeed;
    } else {
        m_bResetTimer = false;
    }

    m_vFlagLocalPos[1] += fSpeed;

    typedef void (__thiscall *SetFlagAnimFn)(mblVictoryPoint*, int);
    SetFlagAnimFn setAnim = *(SetFlagAnimFn*)(*(unsigned char**)this + 0x1B8); // UNVERIFIED vslot +0x1B8
    setAnim(this, 1);

    if (m_vFlagLocalPos[1] > m_fMaxFlagHeight) {
        m_vFlagLocalPos[1] = m_fMaxFlagHeight;
        setAnim(this, 0);
    }
    if (m_vFlagLocalPos[1] < m_fMinFlagHeight) {
        m_vFlagLocalPos[1] = m_fMinFlagHeight;
        setAnim(this, 0);
    }

    m_pFlagNode->m_vLocalPos[0] = m_vFlagLocalPos[0];
    m_pFlagNode->m_vLocalPos[1] = m_vFlagLocalPos[1];
    m_pFlagNode->m_vLocalPos[2] = m_vFlagLocalPos[2];
    m_pFlagNode->m_ucTransformFlags |= 1;
    m_pFlagNode->m_bWorldDirty = true;

    typedef void (__thiscall *UpdateMatrixFn)(nCrowdTransformBase*, const float*);
    UpdateMatrixFn updateMat = *(UpdateMatrixFn*)(*(unsigned char**)m_pFlagNode + 0x38);
    updateMat(m_pFlagNode, m_matWorld);

    m_iLastTickSessionId = *(int*)((unsigned char*)g_nGameServerPtr + 0x604);
}

// 0x00478320 - mblVictoryPoint::ResetFlag()
void mblVictoryPoint::ResetFlag()
{
    if (m_bInitialized) {
        m_iField3C4          = 0;
        nVP_SetFlagVisualTeam(this, 2);
        m_dCapturedTime      = 0.0;
        m_vFlagLocalPos[1]   = m_fMinFlagHeight;
        m_iLastTickSessionId = 0;
        m_bResetTimer        = true;
        m_bDirtyTeamColor    = false;

        m_pFlagNode->m_vLocalPos[0] = m_vFlagLocalPos[0];
        m_pFlagNode->m_vLocalPos[1] = m_vFlagLocalPos[1];
        m_pFlagNode->m_vLocalPos[2] = m_vFlagLocalPos[2];
        m_pFlagNode->m_ucTransformFlags |= 1;
        m_pFlagNode->m_bWorldDirty = true;

        typedef void (__thiscall *UpdateMatrixFn)(nCrowdTransformBase*, const float*);
        UpdateMatrixFn updateMat = *(UpdateMatrixFn*)(*(unsigned char**)m_pFlagNode + 0x38);
        updateMat(m_pFlagNode, m_matWorld);

        nGameServer_RegisterFlagSync(this, 1);

        if (*(int*)((unsigned char*)g_nNetServer + 0x94) != 0) {
            unsigned char guiEv[0x70];
            memset(guiEv, 0, sizeof(guiEv));
            nNetEvent_Init(guiEv);
            *(int*)(guiEv + 0x00)            = 0x58;
            *(int*)(guiEv + 0x3C)            = m_iFlagIndex;
            *(float*)(guiEv + 0x50)          = m_matWorld[12];
            *(float*)(guiEv + 0x54)          = m_matWorld[13];
            *(float*)(guiEv + 0x58)          = m_matWorld[14];
            *(unsigned char*)(guiEv + 0x60)  = 2;
            *(unsigned short*)(guiEv + 0x62) = m_usEntityId;
            if (!g_nGuiServer) {
                n_assert_fail("Singleton", "../../code/nebula2/inc\\gui/nguiserver.h", 0x44A);
            }
            nGui_PushGameEvent(guiEv);
            nNetEvent_Free(guiEv);
        }
    }
    nVirtualEntity_ResetBase(this);
}

// 0x00478480 - mblVictoryPoint::UpdateCapture(double dTime)
void mblVictoryPoint::UpdateCapture(double dTime)
{
    if (m_bDirtyTeamColor) {
        m_bDirtyTeamColor = false;
        int iVis = 2;
        if (m_iField3C4 == m_iTeamAId)      iVis = 0;
        else if (m_iField3C4 == m_iTeamBId) iVis = 1;
        nVP_SetFlagVisualTeam(this, iVis);
    }

    m_sCapDelta                     = 0;
    m_arrTeamSoldiers[0].numElements = 0;
    m_arrTeamSoldiers[1].numElements = 0;

    const float* pfPos = &m_matWorld[12];
    nGameServer_CollectSoldiersInRadius(pfPos, m_fCaptureRadius, m_iTeamAId, &m_arrTeamSoldiers[1], 3);
    nGameServer_CollectSoldiersInRadius(pfPos, m_fCaptureRadius, m_iTeamBId, &m_arrTeamSoldiers[0], 3);

    float fCurY = m_pFlagNode->m_vLocalPos[1];
    if (fCurY <= m_fMinFlagHeight) {
        if (m_arrTeamSoldiers[1].numElements < m_arrTeamSoldiers[0].numElements) {
            if (m_iField3C4 != m_iTeamAId) {
                nVP_SetFlagVisualTeam(this, 0);
                m_iField3C4 = m_iTeamAId;
            }
        } else if (m_arrTeamSoldiers[0].numElements < m_arrTeamSoldiers[1].numElements) {
            if (m_iField3C4 != m_iTeamBId) {
                nVP_SetFlagVisualTeam(this, 1);
                m_iField3C4 = m_iTeamBId;
            }
        } else if (m_iField3C4 != 0) {
            nVP_SetFlagVisualTeam(this, 2);
            m_iField3C4 = 0;
            if (*(int*)((unsigned char*)g_nNetServer + 0x84) != 0) {
                nGameServer_NotifyFlagCapture(this, 0);
            }
            m_bResetTimer = true;
            return;
        }
    }

    int iCount0 = m_arrTeamSoldiers[0].numElements;
    int iCount1 = m_arrTeamSoldiers[1].numElements;
    int iDiff   = iCount0 - iCount1;
    int iAbs    = (iDiff < 0) ? -iDiff : iDiff;
    if (iAbs >= 4) iAbs = 4;
    m_sCapDelta = (short)iAbs;

    bool bOwnerAdvancing =
        ((iCount1 < iCount0) && (m_iField3C4 == m_iTeamAId)) ||
        ((iCount0 < iCount1) && (m_iField3C4 == m_iTeamBId));

    if (bOwnerAdvancing) {
        if (m_fMaxFlagHeight <= m_pFlagNode->m_vLocalPos[1]) {
            m_bResetTimer = true;
            return;
        }
    } else {
        if ((m_pFlagNode->m_vLocalPos[1] <= m_fMinFlagHeight) ||
            ((iCount0 == iCount1) && ((iCount0 > 0) || nVP_IsContestedOrLocked(this)))) {
            m_bResetTimer = true;
            return;
        }
        m_sCapDelta = (short)(-m_sCapDelta);
    }

    MoveFlag(m_afFlagSpeedTable[4 + m_sCapDelta]);

    unsigned char guiEv[0x70];
    memset(guiEv, 0, sizeof(guiEv));
    bool bEmitGui = false;
    unsigned char ucTeamEv = 2;

    if (m_pFlagNode->m_vLocalPos[1] < m_fMaxFlagHeight) {
        if (m_dCapturedTime <= 0.0) return;
        m_dCapturedTime = 0.0;
        if (*(int*)((unsigned char*)g_nNetServer + 0x84) != 0) {
            nGameServer_NotifyFlagCapture(this, 0);
        }
        if (*(int*)((unsigned char*)g_nNetServer + 0x94) == 0) return;
        ucTeamEv = 2;
        bEmitGui = true;
    } else {
        if (m_dCapturedTime != 0.0) return;
        m_dCapturedTime = dTime;
        unsigned char ucTeamIdx = (m_iField3C4 != m_iTeamAId) ? 1 : 0;
        if (*(int*)((unsigned char*)g_nNetServer + 0x84) != 0) {
            nGameServer_NotifyFlagCapture(this, 0);
            nGameServer_BroadcastFlagMessage(&m_strFlagMsgs[ucTeamIdx]); // [?] decomp uses +0x4B4+bVar*0x14
        }
        if (*(int*)((unsigned char*)g_nNetServer + 0x94) == 0) return;
        ucTeamEv = ucTeamIdx;
        bEmitGui = true;
    }

    if (bEmitGui) {
        nNetEvent_Init(guiEv);
        *(int*)(guiEv + 0x00)            = 0x58;
        *(int*)(guiEv + 0x3C)            = m_iFlagIndex;
        *(float*)(guiEv + 0x50)          = pfPos[0];
        *(float*)(guiEv + 0x54)          = pfPos[1];
        *(float*)(guiEv + 0x58)          = pfPos[2];
        *(unsigned char*)(guiEv + 0x60)  = ucTeamEv;
        *(unsigned short*)(guiEv + 0x62) = m_usEntityId;
        nNetEvent_Pack(guiEv);
        nGui_PushGameEvent(guiEv);
        nNetEvent_Free(guiEv);
    }
}

// 0x00478860 - mblVictoryPoint::NetSyncFlag(float fHeight, int iOwnerTeam)
void mblVictoryPoint::NetSyncFlag(float fHeight, int iOwnerTeam)
{
    m_vFlagLocalPos[1] = fHeight;

    typedef void (__thiscall *SetFlagAnimFn)(mblVictoryPoint*, int);
    SetFlagAnimFn setAnim = *(SetFlagAnimFn*)(*(unsigned char**)this + 0x1B8);
    setAnim(this, 1);

    if (m_vFlagLocalPos[1] > m_fMaxFlagHeight) {
        m_vFlagLocalPos[1] = m_fMaxFlagHeight;
        setAnim(this, 0);
    }
    if (m_vFlagLocalPos[1] < m_fMinFlagHeight) {
        m_vFlagLocalPos[1] = m_fMinFlagHeight;
        setAnim(this, 0);
    }

    m_pFlagNode->m_vLocalPos[0] = m_vFlagLocalPos[0];
    m_pFlagNode->m_vLocalPos[1] = m_vFlagLocalPos[1];
    m_pFlagNode->m_vLocalPos[2] = m_vFlagLocalPos[2];
    m_pFlagNode->m_ucTransformFlags |= 1;
    m_pFlagNode->m_bWorldDirty = true;

    typedef void (__thiscall *UpdateMatrixFn)(nCrowdTransformBase*, const float*);
    UpdateMatrixFn updateMat = *(UpdateMatrixFn*)(*(unsigned char**)m_pFlagNode + 0x38);
    updateMat(m_pFlagNode, m_matWorld);

    m_dCapturedTime   = (double)fHeight;
    m_iField3C4       = iOwnerTeam;
    m_bDirtyTeamColor = true;

    if (*(int*)((unsigned char*)g_nNetServer + 0x94) != 0) {
        unsigned char guiEv[0x78];
        memset(guiEv, 0, sizeof(guiEv));
        nNetEvent_Init(guiEv);
        *(int*)(guiEv + 0x00) = 0x58;
        if (!g_nGuiServer) {
            n_assert_fail("Singleton", "../../code/nebula2/inc\\gui/nguiserver.h", 0x44A);
        }
        nGui_PushGameEvent(guiEv);
        nNetEvent_Free(guiEv);
    }
}
