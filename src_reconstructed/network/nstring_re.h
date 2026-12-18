// nstring_re.h - nString layout/behaviour reconstructed from decompiles.
// Verified against: 0x004067F0 Find(char,start), 0x00428D30 TruncateAt(idx), 0x004229B0 CStrAt(off).
// Layout (sizeof 0x14): [+0x00] char* heap; [+0x04] char inl[14]; [+0x12] unsigned short length.
// [?] = behaviour inferred from call sites only: NStr_Set (0x00401040), NStr_Equals (0x0040BEA0), NStr_Free.
#ifndef NSTRING_RE_H
#define NSTRING_RE_H
#include <stddef.h>
#include <string.h>
#include <stdlib.h>

struct NStr
{
    char*          heap;
    char           inl[14];
    unsigned short len;

    void Init() { heap = 0; inl[0] = 0; len = 0; }
    const char* Get() const { return heap ? heap : (inl[0] ? inl : ""); }
    void Free() { if (heap) { free(heap); heap = 0; } inl[0] = 0; len = 0; }
    void Set(const char* p)
    {
        if (p && (p == heap || p == inl)) return;
        char* oldHeap = heap;
        heap = 0;
        if (!p) { if (oldHeap) free(oldHeap); inl[0] = 0; len = 0; return; }
        int n = (int)strlen(p);
        if (n < 14) { memmove(inl, p, (size_t)n); inl[n] = 0; }
        else { heap = (char*)malloc((size_t)n + 1); memcpy(heap, p, (size_t)n); heap[n] = 0; inl[0] = 0; }
        if (oldHeap) free(oldHeap);
        len = (unsigned short)n;
    }
    void Append(const char* p)
    {
        if (!p || !*p) return;
        const char* cur = Get();
        size_t curLen = (size_t)len;
        size_t addLen = strlen(p);
        size_t tot = curLen + addLen;
        if (tot < 14) {
            if (cur != inl) memcpy(inl, cur, curLen);
            memcpy(inl + curLen, p, addLen);
            inl[tot] = 0;
        } else {
            char* buf = (char*)malloc(tot + 1);
            memcpy(buf, cur, curLen);
            memcpy(buf + curLen, p, addLen);
            buf[tot] = 0;
            if (heap) free(heap);
            heap = buf;
            inl[0] = 0;
        }
        len = (unsigned short)tot;
    }
};
typedef char NStr_size_is_0x14[(sizeof(NStr) == 0x14) ? 1 : -1];
typedef char NStr_inl_is_4[(offsetof(NStr, inl) == 4) ? 1 : -1];
typedef char NStr_len_is_0x12[(offsetof(NStr, len) == 0x12) ? 1 : -1];

extern void n_assert_fail(const char* exp, const char* file, int line); // 0x00403B60

inline const char* NStr_CStr(const NStr* s)
{
    if (s->heap) return s->heap;
    return s->inl[0] ? s->inl : "";
}
inline void NStr_Free(NStr* s)                                 // [?]
{
    if (s->heap) { free(s->heap); s->heap = 0; }
    s->inl[0] = 0;
    s->len = 0;
}
inline void NStr_Set(NStr* s, const char* p, int n)            // [?] 0x00401040
{
    char* oldHeap = s->heap;
    s->heap = 0;
    if (!p || n <= 0) {
        if (oldHeap) free(oldHeap);
        s->inl[0] = 0;
        s->len = 0;
        return;
    }
    if (n < 14) { memmove(s->inl, p, (size_t)n); s->inl[n] = 0; }
    else { s->heap = (char*)malloc((size_t)n + 1); memcpy(s->heap, p, (size_t)n); s->heap[n] = 0; s->inl[0] = 0; }
    if (oldHeap) free(oldHeap);
    s->len = (unsigned short)n;
}
inline void NStr_Init(NStr* s, const char* p)                  // [?]
{
    s->heap = 0; s->inl[0] = 0; s->len = 0;
    NStr_Set(s, p, p ? (int)strlen(p) : 0);
}
inline int NStr_Find(const NStr* s, char c, int start)         // 0x004067F0 (verified)
{
    if (s->len != 0) {
        if ((int)s->len <= start) n_assert_fail("startIndex < this->Length()", "../../code/nebula2/inc\\util/nstring.h", 0x321);
        const char* base = NStr_CStr(s);
        const char* f = strchr(base + start, c);
        if (f) return (int)(f - base);
    }
    return -1;
}
inline void NStr_TruncateAt(NStr* s, int idx)                  // 0x00428D30 (verified)
{
    if ((int)s->len <= idx) n_assert_fail("index < this->Length()", "../../code/nebula2/inc\\util/nstring.h", 0x333);
    if (s->heap) s->heap[idx] = 0; else s->inl[idx] = 0;
    s->len = (unsigned short)idx;
}
inline bool NStr_Equals(const NStr* a, const NStr* b)          // [?] 0x0040BEA0 assumed strcmp==0
{
    return strcmp(NStr_CStr(a), NStr_CStr(b)) == 0;
}
#endif
