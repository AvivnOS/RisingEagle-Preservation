// nfsm.h - reconstructed from RisingEagle.exe (\Rising Eagle\code\nebula2\src\frontline\nfsm_main.cc)
// Verified against decompiles: 0x007FC4A0..0x007FCB50, 0x00845150..0x00845680.
#ifndef FRONTLINE_NFSM_H
#define FRONTLINE_NFSM_H

#include <stddef.h>
#include "frontline_externs.h"

// cState helper class (sizeof == 0x50, vtable 0x009B21F0). Verified against 0x00845150, 0x00845240, 0x00845680.
class cState
{
public:
    cState(int stateId, short maxTransitions);                                  // 0x00845150
    virtual ~cState() {}                                                        // 0x009B21F0

    int  FindTransition(int inputA, int inputB) const;                          // 0x00845240
    bool AddTransition(int inputA, int inputB, int targetState);                // 0x00845680

    short       m_sMaxTransitions;      // +0x04
    short       m_pad06;                // +0x06
    NArray<int> m_arrInputA;            // +0x08..+0x1B
    NArray<int> m_arrInputB;            // +0x1C..+0x2F
    NArray<int> m_arrTargetState;       // +0x30..+0x43
    int         m_iNumTransitions;      // +0x44
    int         m_iStateId;             // +0x48
    bool        m_bFlag4C;              // +0x4C
    char        m_pad4D[3];             // +0x4D..+0x4F
};
typedef char cState_size_is_0x50[(sizeof(cState) == 0x50) ? 1 : -1];
typedef char cState_id_is_0x48[(offsetof(cState, m_iStateId) == 0x48) ? 1 : -1];

// nFinalStateMashine (original spelling in binary RTTI): inherits nSceneNode (0x134), total sizeof == 0x150.
class nFinalStateMashine : public nSceneNode
{
public:
    virtual ~nFinalStateMashine();                                              // 0x007FC860

    void        AssertTempStatesEmpty();                                        // 0x007FC500
    void        SetCurrState(short state);                                      // 0x007FC4E0
    const char* GetCurrStateName() const;                                       // 0x007FC520
    void        AddTransitionToLast(int inputA, int inputB, int targetState);   // 0x007FC5C0
    void        AddState(int stateId, short transitionCount);                   // 0x007FC910
    cState*     FindState(int stateId);                                         // 0x007FCA50
    int         Transition(int inputA, int inputB);                             // 0x007FCB10
    void        CopyFrom(nFinalStateMashine* other);                            // 0x007FCB50

    NArray<cState*> m_arrStates;            // +0x134..+0x147
    int             m_iCurrState;           // +0x148
    short           m_sCurrState;           // +0x14C
    short           m_sTempStateCounter;    // +0x14E
};
typedef char nFinalStateMashine_size_is_0x150[(sizeof(nFinalStateMashine) == 0x150) ? 1 : -1];
typedef char nFinalStateMashine_curr_is_0x148[(offsetof(nFinalStateMashine, m_iCurrState) == 0x148) ? 1 : -1];
typedef char nFinalStateMashine_tmp_is_0x14E[(offsetof(nFinalStateMashine, m_sTempStateCounter) == 0x14E) ? 1 : -1];

#endif
