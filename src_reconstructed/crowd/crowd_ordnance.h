// crowd_ordnance.h - Phase 3 Batch 3B class layouts:
//   mblParts        (0x0049DF60..0x0049E4D0, vtable 0x0097C948, sizeof 0x570)
//   mblGrenade      (0x004768F0..0x004770F0, vtable 0x0097A218)
//   mblAirburst     (0x00477490..0x004778C0, vtable 0x0097A510)
//   mblSpiderCharge (0x00472B30..0x004737A0, vtable 0x00979C40)
//   mblVictoryPoint (0x00478130..0x00478B80, vtable 0x0097ABB0)
//   mblSupport      (0x00470EE0..0x00471470, vtable 0x00979760)
#ifndef CROWD_ORDNANCE_H
#define CROWD_ORDNANCE_H

#include <stddef.h>
#include <stdint.h>
#include "crowd_entities.h"
#include "crowd_externs.h"

// Base class for thrown/deployed/ordnance dynamic entities (ctor 0x0049DF60, dtor 0x0049E000)
class mblParts : public nDynamicNode
{
public:
    mblParts();                                             // 0x0049DF60
    virtual ~mblParts() {}                                  // 0x0049E000 UNVERIFIED dtor body

    void UpdatePartBase(double dTime);                      // 0x0049E160
    void UnloadPartBase();                                  // 0x0049E210 UNVERIFIED

    char    m_pad520[0x528 - 0x520];        // +0x520..+0x527 UNVERIFIED
    int     m_iPartOwnerSlot;               // +0x528 (init 0)
    int     m_iSpawnSessionId;              // +0x52C (init 0)
    float   m_fFuseDuration;                // +0x530 (init 5.0f; grenade overrides to 4.0f)
    float   m_fCleanupDuration;             // +0x534 (init 30.0f; support overrides to 0.0f)
    double  m_dSpawnTime;                   // +0x538..+0x53F (init 0.0)
    double  m_dHackTimer;                   // +0x540..+0x547 (init -1.0)
    bool    m_bPartActive;                  // +0x548 (init 0)
    bool    m_bPartFinished;                // +0x549 (init 0)
    bool    m_bPartCleanedUp;               // +0x54A (init 0)
    bool    m_bPartFlag54B;                 // +0x54B (init 1) UNVERIFIED
    int     m_iPartSubType;                 // +0x54C (0x8000 grenade, 0x2000 Light_ATGM, 0x4000 Heavy_ATGM)
    float   m_vImpactPos[3];                // +0x550..+0x55B
    float   m_vImpactNormal[3];             // +0x55C..+0x567
    void*   m_pOwnerSoldier;                // +0x568 (+0x2BE entity id)
    int     m_pad56C;                       // +0x56C..+0x56F UNVERIFIED
};
typedef char mblParts_size_is_0x570[(sizeof(mblParts) == 0x570) ? 1 : -1];
typedef char mblParts_fuse_is_0x530[(offsetof(mblParts, m_fFuseDuration) == 0x530) ? 1 : -1];
typedef char mblParts_active_is_0x548[(offsetof(mblParts, m_bPartActive) == 0x548) ? 1 : -1];
typedef char mblParts_owner_is_0x568[(offsetof(mblParts, m_pOwnerSoldier) == 0x568) ? 1 : -1];

// mblGrenade (grenade_main.cc, vtable 0x0097A218)
class mblGrenade : public mblParts
{
public:
    mblGrenade();                                           // 0x004768F0
    virtual ~mblGrenade();                                  // 0x00476970

    static unsigned int MapWeaponTypeMask(unsigned int uiType); // 0x00476790
    void Throw(void* pOwnerSoldier);                        // 0x004769F0
    void Trigger(double dTime);                             // 0x00476B20
    void LoadResources();                                   // 0x00476FD0
    void SetPhysicsEnabled(bool bEnable);                   // 0x00477080
    void OnCollision(int* pContactPair);                    // 0x004770F0

    NRef<nRoot> m_refBodyNode;              // +0x570..+0x57F (targetObject @ +0x57C, "grenade")
    NStr        m_strBounceMaterial;        // +0x580..+0x593 (len @ +0x592)
    float       m_fThrowSpeed;              // +0x594 (init 17.0f = 0x41880000)
    bool        m_bVisibleArmed;            // +0x598
    bool        m_bBouncePending;           // +0x599
    bool        m_bBounceFxPlayed;          // +0x59A
    char        m_pad59B;                   // +0x59B
};
typedef char mblGrenade_body_is_0x57C[(offsetof(mblGrenade, m_refBodyNode) + offsetof(NRef<nRoot>, targetObject) == 0x57C) ? 1 : -1];
typedef char mblGrenade_mat_is_0x580[(offsetof(mblGrenade, m_strBounceMaterial) == 0x580) ? 1 : -1];
typedef char mblGrenade_spd_is_0x594[(offsetof(mblGrenade, m_fThrowSpeed) == 0x594) ? 1 : -1];
typedef char mblGrenade_vis_is_0x598[(offsetof(mblGrenade, m_bVisibleArmed) == 0x598) ? 1 : -1];

// mblAirburst (airburst_main.cc, vtable 0x0097A510)
class mblAirburst : public mblParts
{
public:
    mblAirburst();                                          // 0x00477490
    virtual ~mblAirburst();                                 // 0x004774E0

    void Launch(const float vDir[3], void* pOwner, int iWeaponId); // 0x00477540
    void Trigger();                                         // 0x00477660
    void LoadResources();                                   // 0x00477810
    void SetPhysicsEnabled(bool bEnable);                   // 0x004778C0

    NRef<nRoot> m_refBodyNode;              // +0x570..+0x57F (targetObject @ +0x57C, "airburstgrenade")
    int         m_pad580;                   // +0x580..+0x583 UNVERIFIED
    int         m_iWeaponId;                // +0x584
    bool        m_bDetonatePending;         // +0x588
    char        m_pad589[3];                // +0x589..+0x58B
    float       m_fLaunchSpeed;             // +0x58C (init 40.0f)
    bool        m_bVisibleArmed;            // +0x590
    char        m_pad591[3];                // +0x591..+0x593
};
typedef char mblAirburst_speed_is_0x58C[(offsetof(mblAirburst, m_fLaunchSpeed) == 0x58C) ? 1 : -1];
typedef char mblAirburst_vis_is_0x590[(offsetof(mblAirburst, m_bVisibleArmed) == 0x590) ? 1 : -1];

// mblSpiderCharge (spidercharge_main.cc, vtable 0x00979C40)
class mblSpiderCharge : public mblParts
{
public:
    mblSpiderCharge();                                      // 0x00472FE0
    virtual ~mblSpiderCharge() {}                           // UNVERIFIED

    void LoadResources();                                   // 0x00472B30
    void AlignToSurface(const float pos[3], const float normal[3]); // 0x00472E20
    void OnCollision(int iSelfGeom, int* pContactPair);     // 0x00473250
    void StickToSurface(double dDeployTime);                // 0x004735E0
    void Trigger(double dTime);                             // 0x004737A0
    static void BuildLookAtMatrix(float outMat[16], const float target[3], const float up[3]); // 0x00474050

    NRef<nRoot>   m_refBodyNode;            // +0x570..+0x57F (targetObject @ +0x57C, "SpiderBody")
    void*         m_apLegUpper[6];          // +0x580..+0x597 (0x160..0x165)
    void*         m_apLegLower[6];          // +0x598..+0x5AF (0x166..0x16B)
    bool          m_bStuckToSurface;        // +0x5B0
    bool          m_bCollisionPending;      // +0x5B1
    char          m_pad5B2[2];              // +0x5B2..+0x5B3
    NStr          m_strSurfaceMat;          // +0x5B4..+0x5C7
    NArray<void*> m_arrSpiderLinks;         // +0x5C8..+0x5DB
    int           m_pad5DC;                 // +0x5DC..+0x5DF
    double        m_dExpireTime;            // +0x5E0..+0x5E7
    void*         m_pHackedBy;              // +0x5E8
    NRef<nRoot>   m_refAttachEntity;        // +0x5EC..+0x5FB (targetObject @ +0x5F8)
    NRef<nRoot>   m_refAttachShape;         // +0x5FC..+0x60B (targetObject @ +0x608)
    float         m_vLocalTangent[3];       // +0x60C..+0x617
    float         m_vWorldAttachPos[3];     // +0x618..+0x623
    float         m_vWorldAttachNorm[3];    // +0x624..+0x62F
    float         m_vWorldAttachTan[3];     // +0x630..+0x63B
    NStr          m_strAttachSound;         // +0x63C..+0x64F
    float         m_matAttachWorld[16];     // +0x650..+0x68F
    double        m_dLastTriggerTime;       // +0x690..+0x697
    NRef<nRoot>   m_refSound;               // +0x698..+0x6A7 (targetObject @ +0x6A4)
    int           m_iSoundParam;            // +0x6A8
    bool          m_bSoundActive;           // +0x6AC
    char          m_pad6AD[3];              // +0x6AD..+0x6AF
    double        m_dFadeEndTime;           // +0x6B0..+0x6B7
    int           m_iAlphaVarHandle;        // +0x6B8
    int           m_pad6BC;                 // +0x6BC..+0x6BF

    static void* m_pBattleHackerClass;      // 0x00A2684C ("mblbattlehacker")
};
typedef char mblSpiderCharge_stuck_is_0x5B0[(offsetof(mblSpiderCharge, m_bStuckToSurface) == 0x5B0) ? 1 : -1];
typedef char mblSpiderCharge_attEnt_is_0x5F8[(offsetof(mblSpiderCharge, m_refAttachEntity) + offsetof(NRef<nRoot>, targetObject) == 0x5F8) ? 1 : -1];
typedef char mblSpiderCharge_snd_is_0x63C[(offsetof(mblSpiderCharge, m_strAttachSound) == 0x63C) ? 1 : -1];
typedef char mblSpiderCharge_mat_is_0x650[(offsetof(mblSpiderCharge, m_matAttachWorld) == 0x650) ? 1 : -1];
typedef char mblSpiderCharge_alpha_is_0x6B8[(offsetof(mblSpiderCharge, m_iAlphaVarHandle) == 0x6B8) ? 1 : -1];

// mblVictoryPoint (victorypoint_main.cc, vtable 0x0097ABB0, inherits nStaticNode)
class mblVictoryPoint : public nStaticNode
{
public:
    mblVictoryPoint();                                      // 0x00478A30
    virtual ~mblVictoryPoint();                             // 0x00478B80

    void MoveFlag(float fSpeed);                            // 0x00478130
    void ResetFlag();                                       // 0x00478320
    void UpdateCapture(double dTime);                       // 0x00478480
    void NetSyncFlag(float fHeight, int iOwnerTeam);        // 0x00478860

    NStr                 m_strFlagMsgs[3];      // +0x470..+0x4AB
    int                  m_iTeamAId;            // +0x4AC
    int                  m_iTeamBId;            // +0x4B0
    NArray<void*>        m_arrTeamSoldiers[2];  // +0x4B4..+0x4DB (+0x4BC & +0x4D0 counts)
    float                m_afFlagSpeedTable[9]; // +0x4DC..+0x4FF (center index 4 @ +0x4EC)
    double               m_dCapturedTime;       // +0x500..+0x507
    short                m_sCapDelta;           // +0x508 (-4..+4)
    short                m_pad50A;              // +0x50A..+0x50B
    float                m_fMinFlagHeight;      // +0x50C
    float                m_fMaxFlagHeight;      // +0x510
    float                m_vFlagLocalPos[3];    // +0x514..+0x51F
    nCrowdTransformBase* m_pFlagNode;           // +0x520
    int                  m_iField524;           // +0x524 UNVERIFIED
    int                  m_iLastTickSessionId;  // +0x528
    bool                 m_bResetTimer;         // +0x52C (init 1)
    bool                 m_bInitialized;        // +0x52D (init 0)
    bool                 m_bDirtyTeamColor;     // +0x52E (init 0)
    char                 m_pad52F;              // +0x52F
    int                  m_iCapturePoints;      // +0x530 (init 60)
    float                m_fCaptureRadius;      // +0x534 (init 8.0f)
    int                  m_iFlagIndex;          // +0x538 (init -1)
    int                  m_pad53C;              // +0x53C..+0x53F
};
typedef char mblVictoryPoint_teamA_is_0x4AC[(offsetof(mblVictoryPoint, m_iTeamAId) == 0x4AC) ? 1 : -1];
typedef char mblVictoryPoint_spd_is_0x4EC[(offsetof(mblVictoryPoint, m_afFlagSpeedTable) + 4 * sizeof(float) == 0x4EC) ? 1 : -1];
typedef char mblVictoryPoint_flag_is_0x520[(offsetof(mblVictoryPoint, m_pFlagNode) == 0x520) ? 1 : -1];
typedef char mblVictoryPoint_rad_is_0x534[(offsetof(mblVictoryPoint, m_fCaptureRadius) == 0x534) ? 1 : -1];

// mblSupport (support_main.cc, vtable 0x00979760, inherits mblParts)
class mblSupport : public mblParts
{
public:
    mblSupport();                                           // 0x00471290
    virtual ~mblSupport();                                  // 0x00470FF0

    void StartStrike(int iSupportType, unsigned short usStrikeId, double dDelay, void* pOwner); // 0x00470EE0
    void UnloadResources();                                 // 0x00471110
    void LoadResources();                                   // 0x004711B0
    void PlayFlybySound();                                  // 0x00471350
    void Trigger(double dTime);                             // 0x00471470

    NRef<nRoot>    m_refBodyNode;           // +0x570..+0x57F (targetObject @ +0x57C, "griffin_bomb")
    float          m_vTargetPos[3];         // +0x580..+0x58B
    float          m_vCurBombPos[3];        // +0x58C..+0x597
    float          m_fFallSpeed;            // +0x598 (init 4.0f)
    int            m_pad59C;                // +0x59C..+0x59F
    double         m_dLastUpdateTime;       // +0x5A0..+0x5A7
    double         m_dDropStartTime;        // +0x5A8..+0x5AF
    int            m_iSupportType;          // +0x5B0 (1=0xD, 3=0xF, other=0xE)
    NRef<nRoot>    m_refFlybySound;         // +0x5B4..+0x5C3 (targetObject @ +0x5C0)
    int            m_iSoundParam;           // +0x5C4
    bool           m_bSoundMuted;           // +0x5C8 (init 1)
    char           m_pad5C9[3];             // +0x5C9..+0x5CB
    NStr           m_strFlybySoundName;     // +0x5CC..+0x5DF
    unsigned short m_usStrikeId;            // +0x5E0
    unsigned short m_pad5E2;                // +0x5E2..+0x5E3
};
typedef char mblSupport_fall_is_0x598[(offsetof(mblSupport, m_fFallSpeed) == 0x598) ? 1 : -1];
typedef char mblSupport_drop_is_0x5A8[(offsetof(mblSupport, m_dDropStartTime) == 0x5A8) ? 1 : -1];
typedef char mblSupport_snd_is_0x5CC[(offsetof(mblSupport, m_strFlybySoundName) == 0x5CC) ? 1 : -1];
typedef char mblSupport_id_is_0x5E0[(offsetof(mblSupport, m_usStrikeId) == 0x5E0) ? 1 : -1];

#endif // CROWD_ORDNANCE_H
