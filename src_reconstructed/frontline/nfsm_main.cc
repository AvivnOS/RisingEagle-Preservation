// nfsm_main.cc - reconstructed from RisingEagle.exe (\Rising Eagle\code\nebula2\src\frontline\nfsm_main.cc)
#include "nfsm.h"

#define NFSM_FILE "\\Rising Eagle\\code\\nebula2\\src\\frontline\\nfsm_main.cc"

// 0x00845150
cState::cState(int stateId, short maxTransitions)
    : m_sMaxTransitions(maxTransitions < 1 ? 1 : maxTransitions),
      m_pad06(0),
      m_iNumTransitions(0),
      m_iStateId(0),
      m_bFlag4C(false)
{
    m_arrInputA.Init(16);
    m_arrInputB.Init(16);
    m_arrTargetState.Init(16);
    m_pad4D[0] = m_pad4D[1] = m_pad4D[2] = 0;

    if (stateId > 0 && stateId < 0x10000001) {
        m_iStateId = stateId;
    }
    m_arrInputA.GrowTo((int)m_sMaxTransitions);
    m_arrInputB.GrowTo((int)m_sMaxTransitions);
    m_arrTargetState.GrowTo((int)m_sMaxTransitions);
}

// 0x00845240
int cState::FindTransition(int inputA, int inputB) const
{
    for (int i = 0; i < m_arrInputA.numElements; ++i) {
        if (m_arrInputA[i] == inputA && m_arrInputB[i] == inputB) {
            return m_arrTargetState[i];
        }
    }
    return -1;
}

// 0x00845680
bool cState::AddTransition(int inputA, int inputB, int targetState)
{
    if (FindTransition(inputA, inputB) != -1) {
        return false;
    }
    if (m_iNumTransitions < (int)m_sMaxTransitions) {
        if (m_iNumTransitions >= m_arrInputA.numElements) {
            m_arrInputA.Append(inputA);
            m_arrInputB.Append(inputB);
            m_arrTargetState.Append(targetState);
        } else {
            m_arrInputA[m_iNumTransitions] = inputA;
            m_arrInputB[m_iNumTransitions] = inputB;
            m_arrTargetState[m_iNumTransitions] = targetState;
        }
        ++m_iNumTransitions;
        return true;
    }
    m_arrInputA.Append(inputA);
    m_arrInputB.Append(inputB);
    m_arrTargetState.Append(targetState);
    ++m_sMaxTransitions;
    ++m_iNumTransitions;
    return true;
}

// 0x007FC860
nFinalStateMashine::~nFinalStateMashine()
{
    for (int i = 0; i < m_arrStates.numElements; ++i) {
        if (m_arrStates[i]) {
            delete m_arrStates[i];
            m_arrStates[i] = 0;
        }
    }
    m_arrStates.Free();
}

// 0x007FC4E0
void nFinalStateMashine::SetCurrState(short state)
{
    m_sCurrState = state;
    m_iCurrState = (int)state;
}

// 0x007FC500
void nFinalStateMashine::AssertTempStatesEmpty()
{
    if (m_sTempStateCounter != 0) {
        n_assert_fail("!m_sTempStateCounter", NFSM_FILE, 0x3a);
    }
}

// 0x007FC520
const char* nFinalStateMashine::GetCurrStateName() const
{
    switch (m_iCurrState) {
    case 1:
    case 2:
    case 4:
        return "step";
    case 8:
        return "prun";
    case 0x10:
    case 0x20:
        return "crouch";
    case 0x40:
    case 0x80:
        return "prone";
    case 0x100:
    case 0x200:
    case 0x4000000:
        return "climb";
    default:
        return "";
    }
}

// 0x007FC5C0
void nFinalStateMashine::AddTransitionToLast(int inputA, int inputB, int targetState)
{
    if (m_arrStates.numElements != 0) {
        if (!m_arrStates.elements || m_arrStates.numElements < 1) {
            n_assert_fail("this->elements && (this->numElements > 0)", "../../code/nebula2/inc\\util/narray.h", 0x272);
        }
        m_arrStates[m_arrStates.numElements - 1]->AddTransition(inputA, inputB, targetState);
        --m_sTempStateCounter;
    }
}

// 0x007FC910
void nFinalStateMashine::AddState(int stateId, short transitionCount)
{
    for (int i = 0; i < m_arrStates.numElements; ++i) {
        if (m_arrStates[i]->m_iStateId == stateId) {
            return;
        }
    }
    cState* ptState = new cState(stateId, transitionCount);
    if (!ptState) {
        n_assert_fail("ptState", NFSM_FILE, 0x26);
        return;
    }
    m_arrStates.Append(ptState);
    m_sTempStateCounter = transitionCount;
}

// 0x007FCA50
cState* nFinalStateMashine::FindState(int stateId)
{
    for (int i = 0; i < m_arrStates.numElements; ++i) {
        if (m_arrStates[i]->m_iStateId == stateId) {
            return m_arrStates[i];
        }
    }
    return 0;
}

// 0x007FCB10
int nFinalStateMashine::Transition(int inputA, int inputB)
{
    cState* st = FindState(m_iCurrState);
    if (st) {
        int next = st->FindTransition(inputA, inputB);
        if (next > 0) {
            m_iCurrState = next;
        }
    }
    return m_iCurrState;
}

// 0x007FCB50
void nFinalStateMashine::CopyFrom(nFinalStateMashine* other)
{
    if (!other) return;
    for (int i = 0; i < m_arrStates.numElements; ++i) {
        if (m_arrStates[i]) {
            delete m_arrStates[i];
            m_arrStates[i] = 0;
        }
    }
    m_arrStates.Clear();

    for (int i = 0; i < other->m_arrStates.numElements; ++i) {
        cState* src = other->m_arrStates[i];
        AddState(src->m_iStateId, src->m_sMaxTransitions);
        for (int j = 0; j < src->m_sMaxTransitions; ++j) {
            int inA = (j < src->m_arrInputA.numElements) ? src->m_arrInputA[j] : -1;
            int inB = (j < src->m_arrInputB.numElements) ? src->m_arrInputB[j] : -1;
            int tgt = src->FindTransition(inA, inB);
            AddTransitionToLast(inA, inB, tgt);
        }
        AssertTempStatesEmpty();
    }
}
