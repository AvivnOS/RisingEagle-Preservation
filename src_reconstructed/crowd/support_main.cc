// support_main.cc - mblSupport airstrike / griffin bomb reconstruction
// Verified against RisingEagle.exe decompiles:
//   0x00471290 ctor, 0x00470FF0 dtor, 0x00470EE0 StartStrike,
//   0x00471110 UnloadResources, 0x004711B0 LoadResources,
//   0x00471350 PlayFlybySound, 0x00471470 Trigger.
// Unverified helper thunks marked [?] / UNVERIFIED.

#include "crowd_ordnance.h"
#include <string.h>

extern void* g_nAudioServer3;                                                   // 0x00A30A74
extern void  nKernel_PushCwd(void* pNode);                                      // 0x00404C30 [?]
extern void* nKernel_Lookup(const char* szName);                                // 0x00404270 [?]
extern void  nKernel_PopCwd();                                                  // 0x00405130 [?]
extern void  nRef_LinkNode(void* pRefNode, void* pTargetList);                  // 0x00403CD0 [?]
extern int   nAudio_GetSourceState(void* pSound);                               // 0x007EF240 [?]
extern void  nGameServer_RegisterSupport(mblSupport* pSelf, int iMode);         // 0x00813CE0 [?]
extern void  nParts_DestroyBase(mblParts* pSelf);                               // 0x0049E000 [?]
extern void  nParts_UnloadBase(mblParts* pSelf);                                // 0x0049E210 [?]

extern float g_fSupportDropAltitude;                                            // 0x00979A24 [?]
extern float g_fSupportGravityAccel;                                            // 0x00979A28 [?]
extern float g_fSupportSoundScaleY;                                             // 0x009781F0 [?]

// 0x00471290 - mblSupport::mblSupport()
mblSupport::mblSupport()
{
    m_refBodyNode.succ = 0;
    m_refBodyNode.pred = 0;
    m_refBodyNode.ptr  = 0;
    m_refBodyNode.targetObject = 0;

    m_vTargetPos[0] = m_vTargetPos[1] = m_vTargetPos[2] = 0.0f;
    m_vCurBombPos[0] = m_vCurBombPos[1] = m_vCurBombPos[2] = 0.0f;
    m_fFallSpeed      = 4.0f;
    m_dLastUpdateTime = 0.0;
    m_dDropStartTime  = 0.0;
    m_iSupportType    = 0;

    m_refFlybySound.succ = 0;
    m_refFlybySound.pred = 0;
    m_refFlybySound.ptr  = 0;
    m_refFlybySound.targetObject = 0;

    m_iSoundParam      = 0;
    m_bSoundMuted      = true;
    m_strFlybySoundName.Init();
    m_fCleanupDuration = 0.0f;
}

// 0x00470FF0 - mblSupport::~mblSupport()
mblSupport::~mblSupport()
{
    m_strFlybySoundName.Free();

    if (m_refFlybySound.targetObject) {
        if (m_refFlybySound.succ) {
            void** pSucc = (void**)m_refFlybySound.succ;
            void** pPred = (void**)m_refFlybySound.pred;
            pSucc[1] = pPred;
            *pPred = pSucc;
            m_refFlybySound.succ = 0;
            m_refFlybySound.pred = 0;
        }
        m_refFlybySound.targetObject = 0;
    }
    if (m_refFlybySound.succ) {
        n_assert_fail("!this->succ", "../../code/nebula2/inc\\util/nnode.h", 0x51);
    }

    if (m_refBodyNode.targetObject) {
        if (m_refBodyNode.succ) {
            void** pSucc = (void**)m_refBodyNode.succ;
            void** pPred = (void**)m_refBodyNode.pred;
            pSucc[1] = pPred;
            *pPred = pSucc;
            m_refBodyNode.succ = 0;
            m_refBodyNode.pred = 0;
        }
        m_refBodyNode.targetObject = 0;
    }
    if (m_refBodyNode.succ) {
        n_assert_fail("!this->succ", "../../code/nebula2/inc\\util/nnode.h", 0x51);
    }

    nParts_DestroyBase(this);
}

// 0x00470EE0 - mblSupport::StartStrike(...)
void mblSupport::StartStrike(int iSupportType, unsigned short usStrikeId, double dDelay, void* pOwner)
{
    if (!g_nTimeServer) {
        n_assert_fail("0 != Singleton", "../../code/nebula2/inc\\kernel/ntimeserver.h", 0x5D);
    }
    m_dDropStartTime = nTimeServer_GetTime() + dDelay;
    m_iSupportType   = iSupportType;
    m_pOwnerSoldier  = pOwner;
    m_usStrikeId     = usStrikeId;

    if (!g_nAudioServer3) {
        n_assert_fail("Singleton", "../../code/nebula2/inc\\audio3/naudioserver3.h", 0x92);
    }
    typedef void (__thiscall *RegisterAudioFn)(void*, mblSupport*, int);
    RegisterAudioFn regFn = *(RegisterAudioFn*)(*(unsigned char**)g_nAudioServer3 + 0xC0);
    regFn(g_nAudioServer3, this, 1);

    nGameServer_RegisterSupport(this, 1);
}

// 0x00471110 - mblSupport::UnloadResources()
void mblSupport::UnloadResources()
{
    if (nGame_IsClientOrLocal()) {
        if (!m_refFlybySound.targetObject) {
            n_assert_fail("this->targetObject", "../../code/nebula2/inc\\kernel/nref.h", 0xCC);
        }
        nAudio_StopInstance(m_refFlybySound.targetObject);
    }
    if (!g_nAudioServer3) {
        n_assert_fail("Singleton", "../../code/nebula2/inc\\audio3/naudioserver3.h", 0x92);
    }
    typedef void (__thiscall *RegisterAudioFn)(void*, mblSupport*, int);
    RegisterAudioFn regFn = *(RegisterAudioFn*)(*(unsigned char**)g_nAudioServer3 + 0xC0);
    regFn(g_nAudioServer3, this, 0);

    nParts_UnloadBase(this);
}

// 0x004711B0 - mblSupport::LoadResources()
void mblSupport::LoadResources()
{
    nKernel_PushCwd(this);
    nRoot* pBody = (nRoot*)nKernel_Lookup("griffin_bomb");
    if (m_refBodyNode.targetObject && m_refBodyNode.succ) {
        void** pSucc = (void**)m_refBodyNode.succ;
        void** pPred = (void**)m_refBodyNode.pred;
        pSucc[1] = pPred;
        *pPred = pSucc;
        m_refBodyNode.succ = 0;
        m_refBodyNode.pred = 0;
    }
    m_refBodyNode.targetObject = pBody;
    if (pBody) {
        nRef_LinkNode(&m_refBodyNode, (unsigned char*)pBody + 0x28);
    }
    nKernel_PopCwd();

    if (!m_refBodyNode.targetObject) {
        n_assert_fail("this->targetObject", "../../code/nebula2/inc\\kernel/nref.h", 0xFC);
        n_assert_fail("refBodyNode", "\\Rising Eagle\\code\\nebula2\\src\\crowd\\support_main.cc", 0x2E);
        n_assert_fail("this->targetObject", "../../code/nebula2/inc\\kernel/nref.h", 0xCC);
    }

    typedef void (__thiscall *SetVisibleFn)(nRoot*, int);
    SetVisibleFn setVis = *(SetVisibleFn*)(*(unsigned char**)m_refBodyNode.targetObject + 0xFC);
    setVis(m_refBodyNode.targetObject, 0);

    nVirtualEntityNode::LoadResources();
}

// 0x00471350 - mblSupport::PlayFlybySound()
void mblSupport::PlayFlybySound()
{
    if (!m_bSoundMuted && m_refBodyNode.targetObject) {
        if (m_refFlybySound.targetObject) {
            if (nAudio_GetSourceState(m_refFlybySound.targetObject) == 0x1012) { // AL_PLAYING
                return;
            }
        }
        const char* szSound = m_strFlybySoundName.Get();
        unsigned char tmpSound[0x18];
        void* pCreated = nSound_CreateOrPlay3D(tmpSound, szSound, 0, m_refBodyNode.targetObject, 0, 0, 0);
        nAudio_RegisterInstance(pCreated);
        nRef_SetTarget(&m_refFlybySound, pCreated);

        if (m_refFlybySound.targetObject) {
            float vel[3];
            vel[0] = 0.0f;
            vel[1] = m_fFallSpeed * g_fSupportSoundScaleY;
            vel[2] = 0.0f;
            nCrowd_GetSoundOrFxNode(vel);
        }
    }
}

// 0x00471470 - mblSupport::Trigger(double dTime)
void mblSupport::Trigger(double dTime)
{
    if (!m_bPartActive || m_bPartFinished) {
        if (m_dDropStartTime <= dTime && !m_bPartFinished) {
            m_vCurBombPos[0] = m_vTargetPos[0];
            m_vCurBombPos[1] = m_vTargetPos[1] + g_fSupportDropAltitude;
            m_vCurBombPos[2] = m_vTargetPos[2];

            m_vLocalPos[0] = m_vCurBombPos[0];
            m_vLocalPos[1] = m_vCurBombPos[1];
            m_vLocalPos[2] = m_vCurBombPos[2];
            m_ucTransformFlags |= 1;
            m_bWorldDirty = true;

            float matId[16];
            memcpy(matId, g_matIdentity_009F2148, sizeof(matId));
            typedef void (__thiscall *UpdateMatFn)(mblSupport*, const float*);
            typedef void (__thiscall *VoidFn)(mblSupport*);
            UpdateMatFn updateMat = *(UpdateMatFn*)(*(unsigned char**)this + 0x38);
            updateMat(this, matId);
            VoidFn onDrop = *(VoidFn*)(*(unsigned char**)this + 0x25C);
            onDrop(this);

            m_dLastUpdateTime = m_dSpawnTime;
            if (!m_refBodyNode.targetObject) {
                n_assert_fail("this->targetObject", "../../code/nebula2/inc\\kernel/nref.h", 0xCC);
            }
            typedef void (__thiscall *SetVisibleFn)(nRoot*, int);
            SetVisibleFn setVis = *(SetVisibleFn*)(*(unsigned char**)m_refBodyNode.targetObject + 0xFC);
            setVis(m_refBodyNode.targetObject, 1);

            unsigned char tmpSound[0x18];
            void* pInst = nSound_CreateOrPlay3D(tmpSound, m_strFlybySoundName.Get(), 0,
                                                m_refBodyNode.targetObject, 0, 0, 0);
            nAudio_RegisterInstance(pInst);
            nRef_SetTarget(&m_refFlybySound, pInst);
        }
        return;
    }

    double dt = dTime - m_dLastUpdateTime;
    m_fFallSpeed = (float)(dt * (double)g_fSupportGravityAccel + (double)m_fFallSpeed);

    if (nGame_IsClientOrLocal()) {
        float vel[3];
        vel[0] = 0.0f;
        vel[1] = m_fFallSpeed * g_fSupportSoundScaleY;
        vel[2] = 0.0f;
        nCrowd_GetSoundOrFxNode(vel);
    }

    m_vCurBombPos[1] = (float)((double)m_vCurBombPos[1] - dt * (double)m_fFallSpeed);
    m_dLastUpdateTime = dTime;

    if (m_vCurBombPos[1] < m_vTargetPos[1]) {
        if (*(int*)((unsigned char*)g_nNetServer + 0x84) != 0) {
            int iWeaponType;
            if (m_iSupportType == 1)      iWeaponType = 0x0D;
            else if (m_iSupportType == 3) iWeaponType = 0x0F;
            else                          iWeaponType = 0x0E;

            // Pack 0x19-byte detonation packet (opcode 0x5A)
            unsigned char pkt[0x19];
            unsigned int uiSession = *(unsigned int*)((unsigned char*)g_nGameServerPtr + 0x604);
            pkt[0] = 0x5A;
            memcpy(pkt + 1, &uiSession, 4);
            unsigned short usOwnerId = *(unsigned short*)((unsigned char*)m_pOwnerSoldier + 0x2BE);
            memcpy(pkt + 5,  &usOwnerId, 2);
            memcpy(pkt + 7,  &iWeaponType, 4);
            memcpy(pkt + 11, &m_vTargetPos[0], 4);
            memcpy(pkt + 15, &m_vTargetPos[1], 4);
            memcpy(pkt + 19, &m_vTargetPos[2], 4);
            memcpy(pkt + 23, &m_usStrikeId, 2);
            nNet_SendPacket(pkt, 0x19, 1, 0, 1);

            nGameServer_TriggerOrdnanceExplosion(m_vTargetPos, iWeaponType, m_pOwnerSoldier, (short)m_usStrikeId);
        }

        if (m_refBodyNode.targetObject) {
            typedef void (__thiscall *SetVisibleFn)(nRoot*, int);
            SetVisibleFn setVis = *(SetVisibleFn*)(*(unsigned char**)m_refBodyNode.targetObject + 0xFC);
            setVis(m_refBodyNode.targetObject, 0);
        }
        typedef void (__thiscall *VoidFn)(mblSupport*);
        VoidFn onFinish = *(VoidFn*)(*(unsigned char**)this + 0x260);
        onFinish(this);

        if (nGame_IsClientOrLocal() && m_refFlybySound.targetObject) {
            nAudio_StopInstance(m_refFlybySound.targetObject);
        }

        void* pMgr = nCrowd_GetEntityManager();
        typedef void (__thiscall *UnregFn)(void*, mblSupport*, int);
        UnregFn unreg = *(UnregFn*)(*(unsigned char**)pMgr + 0xC0);
        unreg(pMgr, this, 0);
    }
}
