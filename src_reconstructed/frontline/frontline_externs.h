// frontline_externs.h - minimal Nebula2 base/container stand-ins and externs for frontline/ reconstruction.
#ifndef FRONTLINE_EXTERNS_H
#define FRONTLINE_EXTERNS_H

#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include "../network/nstring_re.h"

#ifndef RE_NROOT_DEFINED
#define RE_NROOT_DEFINED
// Binary-layout-matched stand-in for Rising Eagle nRoot (sizeof == 0x50).
// Decoupled as re_nRoot so its empty inline dtor never collides with vendor Nebula2 nRoot::~nRoot().
struct re_nRoot
{
public:
    virtual ~re_nRoot() {}
protected:
    char nroot_body[0x4C];
};
using nRoot = re_nRoot;
#endif

// Stand-in for Nebula2 nSceneNode base up to +0x134 (observed in nfsm_main.cc 0x007FC910).
class nSceneNode : public nRoot
{
public:
    virtual ~nSceneNode() {}
protected:
    char nscenenode_body[0x134 - sizeof(nRoot)];
};
typedef char nSceneNode_size_is_0x134[(sizeof(nSceneNode) == 0x134) ? 1 : -1];

// Stand-in for Nebula2 nArray<T> (sizeof == 0x14). Verified against 0x007FC680, 0x007FC910, 0x008083B0.
template <typename T>
struct NArray
{
    int growSize;       // +0x00
    int allocSize;      // +0x04
    int numElements;    // +0x08
    int flags;          // +0x0C (bit 0 = DoubleGrow)
    T*  elements;       // +0x10

    void Init(int grow = 16)
    {
        growSize = grow;
        allocSize = 0;
        numElements = 0;
        flags = 0;
        elements = 0;
    }

    void Clear()
    {
        numElements = 0;
    }

    void Free()
    {
        if (elements) {
            free(elements);
            elements = 0;
        }
        growSize = 0;
        allocSize = 0;
        numElements = 0;
        flags = 0;
    }

    void GrowTo(int newAlloc)
    {
        if (newAlloc <= allocSize) return;
        T* next = (T*)realloc(elements, (size_t)newAlloc * sizeof(T));
        if (!next) {
            n_assert_fail("elements", "../../code/nebula2/inc\\util/narray.h", 0x168);
            return;
        }
        if (newAlloc > allocSize) {
            memset(next + allocSize, 0, (size_t)(newAlloc - allocSize) * sizeof(T));
        }
        elements = next;
        allocSize = newAlloc;
    }

    void Append(const T& val)
    {
        if (numElements == allocSize) {
            if (growSize < 1) n_assert_fail("this->growSize > 0", "../../code/nebula2/inc\\util/narray.h", 0x168);
            int nextAlloc = (flags & 1) ? (allocSize ? allocSize * 2 : growSize) : (allocSize + growSize);
            GrowTo(nextAlloc);
        }
        elements[numElements++] = val;
    }

    void Erase(int idx)
    {
        if (!elements || idx < 0 || idx >= numElements) return;
        for (int i = idx; i + 1 < numElements; ++i) {
            elements[i] = elements[i + 1];
        }
        --numElements;
    }

    T& operator[](int idx)
    {
        if (!elements || idx < 0 || idx >= numElements) {
            n_assert_fail("this->elements && (index >= 0) && (index < this->numElements)",
                          "../../code/nebula2/inc\\util/narray.h", 0x25c);
        }
        return elements[idx];
    }

    const T& operator[](int idx) const
    {
        if (!elements || idx < 0 || idx >= numElements) {
            n_assert_fail("this->elements && (index >= 0) && (index < this->numElements)",
                          "../../code/nebula2/inc\\util/narray.h", 0x25c);
        }
        return elements[idx];
    }
};
typedef char NArray_size_is_0x14[(sizeof(NArray<int>) == 0x14) ? 1 : -1];

// Global singletons and external Nebula2 calls referenced by frontline/
extern double nTimeServer_GetTime();                                            // 0x004059B0
extern int*   g_nApp;                                                           // 0x00A21F8C ([+0x54] state)
extern void*  g_nGfxServer2;                                                    // 0x00A30908
extern void*  g_nSceneServer;                                                   // 0x00A30950
extern void*  g_nResourceServer;                                                // 0x00A309AC
extern void*  g_nAudioServer3;                                                  // 0x00A30A74
extern void*  g_nVideoServer;                                                   // 0x00A2F698
extern void*  g_nGameServer;                                                    // 0x00A72068
extern void*  g_nGameSpyServer;                                                 // 0x00A224A0

#endif
