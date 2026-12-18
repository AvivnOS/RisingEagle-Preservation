// nopenalserver_update.cc - Reconstructed from RisingEagle.exe
// Verified functions:
//   0x0042BAD0  nOpenALServer::StartSound
//   0x0042BB00  nOpenALServer::UpdateSound
//   0x0042BB30  nOpenALServer::StopSound
//   0x0042BB60  nOpenALServer::StopAllInList
//   0x0042BBE0  nOpenALServer::ReleaseSound
//   0x0042BCC0  nOpenALServer::StopAllSounds
//   0x0042BE10  nOpenALServer::UpdateSoundList
//   0x0042C110  nOpenALServer::UpdateSounds

#include "nopenalserver.h"

// Helper: extract first child nRoot* from an nRoot parent's child nList (+0x38 head)
static nRoot* nOpenAL_GetHeadChild(nRoot* parent)
{
    if (!parent) return 0;
    int* pNode = *(int**)((char*)parent + 0x38);
    if (!pNode || *pNode == 0) return 0;
    return (nRoot*)(pNode - 1);
}

// Helper: advance to next sibling nRoot* via nNode::succ (+0x04)
static nRoot* nOpenAL_GetNextSibling(nRoot* node)
{
    if (!node) return 0;
    int* pSucc = *(int**)((char*)node + 0x04);
    if (!pSucc) {
        const char* name = NStr_CStr((const NStr*)((char*)node + 0x10));
        nKernel_Printf_00403970("GetSucc() failed %s", name);
        n_assert_fail("this->succ", "../../code/nebula2/inc\\util/nnode.h", 0x5F);
        return 0;
    }
    if (*pSucc == 0) return 0;
    return (nRoot*)(pSucc - 1);
}

// 0x0042BAD0: Start a sound node.
void nOpenALServer::StartSound(void* sound)
{
    if (!sound) {
        n_assert_fail("sound", NOPENAL_UPDATE_FILE, 0x48);
    }
    nSoundNode_Start_007EF280(sound);
}

// 0x0042BB00: Update a single sound node via virtual slot +0x3C.
void nOpenALServer::UpdateSound(void* sound)
{
    if (!sound) {
        n_assert_fail("sound", NOPENAL_UPDATE_FILE, 0x4F);
    }
    typedef void (*UpdateFn)(void*);
    void** vtbl = *(void***)sound;
    ((UpdateFn)vtbl[0x3C / 4])(sound);
}

// 0x0042BB30: Stop a sound node.
void nOpenALServer::StopSound(void* sound)
{
    if (!sound) {
        n_assert_fail("sound", NOPENAL_UPDATE_FILE, 0x58);
    }
    nSoundNode_Stop_007EF5A0(sound);
}

// 0x0042BB60: Iterate sibling chain and dispatch StopSound (+0x5C) on each node.
void nOpenALServer::StopAllInList(nRoot* pFirst)
{
    nRoot* cur = pFirst;
    while (cur) {
        nRoot* next = nOpenAL_GetNextSibling(cur);
        StopSound(cur);
        cur = next;
    }
}

// 0x0042BBE0: Reset/unbind OpenAL source on sound node and Release().
void nOpenALServer::ReleaseSound(void* sound)
{
    if (!sound) {
        n_assert_fail("sound", NOPENAL_UPDATE_FILE, 0xA4);
    }
    nSoundNode_Reset_007EF690(sound);
    typedef void (*ReleaseFn)(void*);
    void** vtbl = *(void***)sound;
    ((ReleaseFn)vtbl[1])(sound);
}

// 0x0042BCC0: Stop every sound under stock, vis, vus, and ambient containers.
void nOpenALServer::StopAllSounds()
{
    NRef<nRoot>* aRoots[4] = { &m_refStock, &m_refVis, &m_refVus, &m_refAmbient };
    for (int i = 0; i < 4; ++i) {
        if (aRoots[i]->targetObject) {
            StopAllInList(nOpenAL_GetHeadChild(aRoots[i]->targetObject));
        }
    }
}

// 0x0042BE10: Tick each sound in list; recycle finished sounds back into m_refStock.
void nOpenALServer::UpdateSoundList(nRoot* pFirst, float fDeltaTime)
{
    nRoot* cur = pFirst;
    while (cur) {
        nRoot* next = nOpenAL_GetNextSibling(cur);
        if (!nSoundNode_Update_007F02D0(cur, fDeltaTime)) {
            nSoundNode_Reset_007EF690(cur);

            // Unlink node from current parent nList (+0x04 succ, +0x08 pred)
            int** pSucc = *(int***)((char*)cur + 0x04);
            int** pPred = *(int***)((char*)cur + 0x08);
            if (pSucc) {
                pSucc[1] = (int*)pPred;
                if (pPred) *pPred = (int*)pSucc;
                *(void**)((char*)cur + 0x04) = 0;
                *(void**)((char*)cur + 0x08) = 0;
            }
            *(nRoot**)((char*)cur + 0x34) = 0; // parent = 0

            // Re-attach under stock container
            if (m_refStock.targetObject) {
                *(nRoot**)((char*)cur + 0x34) = m_refStock.targetObject;
                nRef_AttachNode_00403CD0((char*)m_refStock.targetObject + 0x3C, (char*)cur + 0x04);
            }
        }
        cur = next;
    }
}

// 0x0042C110: Tick streaming sounds array and update vis, vus, ambient sound lists.
void nOpenALServer::UpdateSounds(float fDeltaTime)
{
    for (int i = 0; i < m_arrStreamingSounds.numElements; ++i) {
        void* pStream = m_arrStreamingSounds.elements[i];
        if (pStream) {
            typedef void (*StreamTickFn)(void*);
            void** vtbl = *(void***)pStream;
            ((StreamTickFn)vtbl[0x194 / 4])(pStream);
        }
    }

    NRef<nRoot>* aActive[3] = { &m_refVis, &m_refVus, &m_refAmbient };
    for (int i = 0; i < 3; ++i) {
        if (aActive[i]->targetObject) {
            UpdateSoundList(nOpenAL_GetHeadChild(aActive[i]->targetObject), fDeltaTime);
        }
    }
}
