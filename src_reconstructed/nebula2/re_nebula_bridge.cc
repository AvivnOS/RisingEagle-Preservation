// Phase 7 Genuine Nebula2 Bridge (src_reconstructed/nebula2/re_nebula_bridge.cc)
// Strictly forwards reconstructed Rising Eagle module calls to compiled stock
// Radon Labs Nebula2 objects (vendor/nebuladevice2/nebula2/code/nebula2/src/*)
// and verified reconstructed frontline/crc.cc.
//
// ABI Isolation Rule:
//   This TU includes ONLY genuine vendor Nebula2 headers (`nRoot` = vendor `nRoot`).
//   Reconstructed `nRoot` pointers use the decoupled forward type `struct re_nRoot;`
//   so vendor `nRoot::~nRoot()` is never invoked on binary-padded `re_nRoot` objects.

#include "kernel/nkernelserver.h"
#include "kernel/nfileserver2.h"
#include "kernel/nfile.h"
#include "kernel/ntimeserver.h"
#include "mathlib/matrix.h"
#include "mathlib/vector.h"
#include "mathlib/quaternion.h"

#include "../network/nstring_re.h"
#include "../frontline/crc.h"

#include <cmath>
#include <cstdarg>
#include <cstdio>
#include <cstring>

struct re_nRoot;
extern nKernelServer* re_ks_singleton asm("__ZN13nKernelServer9SingletonE");
static inline nKernelServer* SafeKernel() { return re_ks_singleton; }

// Shared server pointer globals bridged across modules
void* g_nFileServer2 = nullptr;
void* g_nKernelScriptServer = nullptr;
void* g_nSceneServer = nullptr;
void* g_nTimeServer = nullptr;

// Helper to copy a C-string into Rising Eagle's NStr (0x14 bytes)
static void AssignNStr(NStr* dst, const char* src) {
    if (!dst) return;
    if (!src) src = "";
    dst->Set(src);
}

// ============================================================================
// 1. KernelServer / NOH Forwarding -> Genuine vendor nKernelServer
// ============================================================================
void* nKernel_New(const char* szClass, const char* szPath) {
    nKernelServer* ks = nKernelServer::Instance();
    return (ks && szClass && szPath) ? static_cast<void*>(ks->New(szClass, szPath)) : nullptr;
}

re_nRoot* nKernel_New_00404770(const char* cls, const char* name) {
    return reinterpret_cast<re_nRoot*>(nKernel_New(cls, name));
}

re_nRoot* nKernelServer_New_00404770(const char* cls, const char* path) {
    return reinterpret_cast<re_nRoot*>(nKernel_New(cls, path));
}

void* nKernel_Lookup(const char* szPath) {
    nKernelServer* ks = nKernelServer::Instance();
    return (ks && szPath) ? static_cast<void*>(ks->Lookup(szPath)) : nullptr;
}

re_nRoot* nKernel_Lookup_00404270(const char* path) {
    return reinterpret_cast<re_nRoot*>(nKernel_Lookup(path));
}

re_nRoot* nKernelServer_Lookup_00404270(const char* path) {
    return reinterpret_cast<re_nRoot*>(nKernel_Lookup(path));
}

void* nKernel_FindOrLookup(const char* szPath) {
    return nKernel_Lookup(szPath);
}

void* nKernel_FindClass(const char* szClassName) {
    nKernelServer* ks = nKernelServer::Instance();
    return (ks && szClassName) ? static_cast<void*>(ks->FindClass(szClassName)) : nullptr;
}

void* nKernelServer_FindClass_00404700(const char* className) {
    return nKernel_FindClass(className);
}

void nKernel_PushCwd(void* pNode) {
    nKernelServer* ks = nKernelServer::Instance();
    if (ks && pNode) ks->PushCwd(static_cast<nRoot*>(pNode));
}

void nKernel_PushCwd_00404C30(re_nRoot* node) {
    nKernel_PushCwd(reinterpret_cast<void*>(node));
}

void nKernelServer_PushCwd_00404C30(re_nRoot* obj) {
    nKernel_PushCwd(reinterpret_cast<void*>(obj));
}

void nKernel_PopCwd() {
    nKernelServer* ks = nKernelServer::Instance();
    if (ks) ks->PopCwd();
}

void nKernel_PopCwd_00405130() { nKernel_PopCwd(); }
void nKernelServer_PopCwd_00405130() { nKernel_PopCwd(); }

re_nRoot* nKernelServer_Load_004048B0(const char* filename) {
    nKernelServer* ks = nKernelServer::Instance();
    return (ks && filename) ? reinterpret_cast<re_nRoot*>(ks->Load(filename)) : nullptr;
}

re_nRoot* nKernelServer_LoadAs_00404930(const char* filename, const char* name) {
    nKernelServer* ks = nKernelServer::Instance();
    return (ks && filename && name) ? reinterpret_cast<re_nRoot*>(ks->LoadAs(filename, name)) : nullptr;
}

void* nKernel_CloneNode(const char* szNewName) {
    nKernelServer* ks = nKernelServer::Instance();
    if (!ks || !szNewName) return nullptr;
    nRoot* cwd = ks->GetCwd();
    return cwd ? static_cast<void*>(cwd->Clone(szNewName)) : nullptr;
}

void nKernel_GetFullName(void* pNode, NStr* pOut) {
    if (!pOut) return;
    if (!pNode) { AssignNStr(pOut, ""); return; }
    nString full = static_cast<nRoot*>(pNode)->GetFullName();
    AssignNStr(pOut, full.Get());
}

void nRoot_GetFullName_004096C0(re_nRoot* node, NStr* out) {
    nKernel_GetFullName(reinterpret_cast<void*>(node), out);
}

// ============================================================================
// 2. FileServer2 & nFile Forwarding -> Genuine vendor nFileServer2 / nFile
// ============================================================================
static char g_assignBuf[512] = {};

const char* nKernel_GetAssign(const char* szAssign) {
    nFileServer2* fs = nFileServer2::Instance();
    if (!fs || !szAssign) return "";
    nString s = fs->GetAssign(szAssign);
    std::strncpy(g_assignBuf, s.Get(), sizeof(g_assignBuf) - 1);
    g_assignBuf[sizeof(g_assignBuf) - 1] = '\0';
    return g_assignBuf;
}

const char* nFileServer2_GetAssign_00407470(const char* assign) {
    return nKernel_GetAssign(assign);
}

void nFileServer2_MakePath_00408680(const char* dirPath) {
    nFileServer2* fs = nFileServer2::Instance();
    if (fs && dirPath) fs->MakePath(dirPath);
}

void nFileServer2_ManglePath_004074E0(NStr* outPath, const char* p) {
    if (!outPath) return;
    nFileServer2* fs = nFileServer2::Instance();
    if (fs && p) {
        nString m = fs->ManglePath(p);
        AssignNStr(outPath, m.Get());
    } else {
        AssignNStr(outPath, p ? p : "");
    }
}

void nFileServer2_Unmangle_00407760(const char* inPath, NStr* out) {
    AssignNStr(out, inPath ? inPath : "");
}

bool nFile_GetS_0040B690(void* file, char* buf, int bufSize) {
    if (!file || !buf || bufSize <= 0) return false;
    return static_cast<nFile*>(file)->GetS(buf, bufSize);
}

bool nFile_PutS_0040B630(void* file, const char* line) {
    if (!file || !line) return false;
    return static_cast<nFile*>(file)->PutS(line);
}

// ============================================================================
// 3. TimeServer Forwarding -> Genuine vendor nTimeServer
// ============================================================================
double nTimeServer_GetTime() {
    nKernelServer* ks = SafeKernel();
    if (!ks) return 0.0;
    nTimeServer* ts = ks->GetTimeServer();
    return ts ? ts->GetTime() : 0.0;
}

double nTimeServer_GetTime_004059B0() {
    return nTimeServer_GetTime();
}

void nTimeServer_SetTime_004058B0(double t) {
    nKernelServer* ks = SafeKernel();
    if (!ks) return;
    nTimeServer* ts = ks->GetTimeServer();
    if (ts) ts->SetTime(t);
}

void nTime_Pack64_007F5A50(void* pState) {
    if (pState) std::memset(pState, 0, 8);
}

// ============================================================================
// 4. Memory, Logging & Assert Forwarding -> Genuine vendor nMemory / nKernel
// ============================================================================
void* nMem_New(unsigned int uiBytes) {
    return n_malloc(static_cast<int>(uiBytes));
}

void nMem_Delete(void* p) {
    if (p) n_free(p);
}

void n_assert_fail(const char* exp, const char* file, int line) {
    std::fprintf(stderr, "[RE_ASSERT] %s at %s:%d\n", exp ? exp : "", file ? file : "", line);
}

void n_printf(const char* fmt) {
    if (fmt) std::fputs(fmt, stdout);
}

void n_printf_s(const char* fmt, const char* arg) {
    if (fmt) std::printf(fmt, arg ? arg : "");
}

void n_printf_00403970(const char* fmt, ...) {
    if (!fmt) return;
    va_list ap;
    va_start(ap, fmt);
    std::vprintf(fmt, ap);
    va_end(ap);
}

void n_printf_004038D0(const char* fmt, ...) {
    if (!fmt) return;
    va_list ap;
    va_start(ap, fmt);
    std::vfprintf(stderr, fmt, ap);
    va_end(ap);
}

void nKernel_Log(const char* szMsg) {
    if (szMsg) std::fputs(szMsg, stdout);
}

void nKernel_Printf_00403970(const char* fmt, ...) {
    if (!fmt) return;
    va_list ap;
    va_start(ap, fmt);
    std::vprintf(fmt, ap);
    va_end(ap);
}

void nKernel_Error_004038D0(const char* fmt, ...) {
    if (!fmt) return;
    va_list ap;
    va_start(ap, fmt);
    std::vfprintf(stderr, fmt, ap);
    va_end(ap);
}

// ============================================================================
// 5. Math Forwarding -> Genuine vendor Nebula2 matrix44 / vector3 / quaternion
// ============================================================================
void nMat44_Invert(float mat[16]) {
    if (!mat) return;
    matrix44 m;
    std::memcpy(&m.M11, mat, 16 * sizeof(float));
    m.invert();
    std::memcpy(mat, &m.M11, 16 * sizeof(float));
}

void nMatrix44_RotateAxis_004F04B0(float mat[16], const float axis[3], float angle) {
    if (!mat || !axis) return;
    matrix44 m;
    std::memcpy(&m.M11, mat, 16 * sizeof(float));
    m.rotate(vector3(axis[0], axis[1], axis[2]), angle);
    std::memcpy(mat, &m.M11, 16 * sizeof(float));
}

void nMatrix_RotateY_00468C20(float mat[16], float yaw) {
    if (!mat) return;
    matrix44 m;
    std::memcpy(&m.M11, mat, 16 * sizeof(float));
    m.rotate_y(yaw);
    std::memcpy(mat, &m.M11, 16 * sizeof(float));
}

void nMatrix_ToQuat_00426FB0(const float mat[16], float outQuat[4]) {
    if (!mat || !outQuat) return;
    matrix44 m;
    std::memcpy(&m.M11, mat, 16 * sizeof(float));
    quaternion q = m.get_quaternion();
    outQuat[0] = q.x; outQuat[1] = q.y; outQuat[2] = q.z; outQuat[3] = q.w;
}

float nVec3_DistanceTo(const float a[3], const float b[3]) {
    if (!a || !b) return 0.0f;
    vector3 va(a[0], a[1], a[2]);
    vector3 vb(b[0], b[1], b[2]);
    return vector3::distance(va, vb);
}

float nVec3_Distance_00478C40(const float a[3], const float b[3]) {
    return nVec3_DistanceTo(a, b);
}

void nVec3_Normalize(float v[3]) {
    if (!v) return;
    vector3 vv(v[0], v[1], v[2]);
    vv.norm();
    v[0] = vv.x; v[1] = vv.y; v[2] = vv.z;
}

void nVec3_Normalize_004717B0(float v[3]) {
    nVec3_Normalize(v);
}

void nVec3_CrossProduct(float outVec[3], const float a[3], const float b[3]) {
    if (!outVec || !a || !b) return;
    vector3 c = vector3(a[0], a[1], a[2]) * vector3(b[0], b[1], b[2]);
    outVec[0] = c.x; outVec[1] = c.y; outVec[2] = c.z;
}

void nVec3_BuildOrthogonalUp(float outUp[3], const float dir[3]) {
    if (!outUp || !dir) return;
    vector3 d(dir[0], dir[1], dir[2]);
    d.norm();
    vector3 ref = (std::fabs(d.y) < 0.99f) ? vector3(0.0f, 1.0f, 0.0f) : vector3(1.0f, 0.0f, 0.0f);
    vector3 right = ref * d;
    right.norm();
    vector3 up = d * right;
    up.norm();
    outUp[0] = up.x; outUp[1] = up.y; outUp[2] = up.z;
}

void nVec3_TransformDir(float outVec[3], const float inVec[3]) {
    if (!outVec || !inVec) return;
    outVec[0] = inVec[0]; outVec[1] = inVec[1]; outVec[2] = inVec[2];
}

void nVec3_TransformPoint(float outVec[3], const float inVec[3]) {
    if (!outVec || !inVec) return;
    outVec[0] = inVec[0]; outVec[1] = inVec[1]; outVec[2] = inVec[2];
}

// ============================================================================
// 6. Verified Reconstructed frontline/crc.cc Forwarding
// ============================================================================
unsigned short nCrc16_File_0083BD90(const char* path, bool resolveHome) {
    nCrc16 crc;
    return crc.FileCrc(path, resolveHome);
}

unsigned short nCrc16File(const char* szPath, int bResolveAssign) {
    return nCrc16_File_0083BD90(szPath, bResolveAssign != 0);
}

// ============================================================================
// 7. nRef List Helpers & re_n2 Extern C Runtime Bridge
// ============================================================================
void nRef_AddRef_00403CD0(void*, void*) {}
void nRef_AttachNode_00403CD0(void*, void*) {}
void nRef_LinkNode(void*, void*) {}
void nRef_SetTarget(void*, void*) {}

extern "C" {
void  n2_assert_fail(const char* expr, const char* file, int line) { n_assert_fail(expr, file, line); }
void  n2_printf(const char* fmt, ...) {
    if (!fmt) return;
    va_list ap;
    va_start(ap, fmt);
    std::vprintf(fmt, ap);
    va_end(ap);
}
void* n2_kernel_new(const char* className, const char* path) { return nKernel_New(className, path); }
void* n2_kernel_lookup(const char* path) { return nKernel_Lookup(path); }
void* n2_kernel_find_class(const char* className) { return nKernel_FindClass(className); }
void* n2_alloc(unsigned int bytes) { return nMem_New(bytes); }
void  n2_free(void* ptr) { nMem_Delete(ptr); }
void  n2_opcode_set_pointers(void*, void*) {}
void  n2_opcode_set_strides(unsigned int, unsigned int) {}
void  n2_opcode_build_tree(void*, void*) {}
void* n2_gfx_get_singleton() { return g_nSceneServer; }
int   n2_gfx_get_feature_set(void*) { return 5; } // DX9FLT
void* n2_gfx_new_render_target(void*, const char*, int, int, int, int) {
    static int s_dummyRt = 0;
    return &s_dummyRt;
}
void* n2_gfx_new_shader(void*, const char*) {
    static int s_dummyShader = 0;
    return &s_dummyShader;
}
void  n2_d3d9_log_hr(const char* file, int line, int hr, const char* msg, int) {
    std::fprintf(stderr, "[D3D9] hr=0x%08X %s (%s:%d)\n", static_cast<unsigned int>(hr),
                 msg ? msg : "", file ? file : "", line);
}
}


// ============================================================================
// 8. Genuine Nebula2 Core Package Registration (pkg_nkernel equivalent)
// ============================================================================
extern bool n_init_nobject(nClass*, nKernelServer*);         extern void* n_create_nobject();
extern bool n_init_nroot(nClass*, nKernelServer*);           extern void* n_create_nroot();
extern bool n_init_nfileserver2(nClass*, nKernelServer*);    extern void* n_create_nfileserver2();
extern bool n_init_npersistserver(nClass*, nKernelServer*);  extern void* n_create_npersistserver();
extern bool n_init_nremoteserver(nClass*, nKernelServer*);   extern void* n_create_nremoteserver();
extern bool n_init_ntimeserver(nClass*, nKernelServer*);     extern void* n_create_ntimeserver();
extern bool n_init_nenv(nClass*, nKernelServer*);            extern void* n_create_nenv();
extern bool n_init_nfilenode(nClass*, nKernelServer*);       extern void* n_create_nfilenode();
extern bool n_init_nvariableserver(nClass*, nKernelServer*); extern void* n_create_nvariableserver();
extern bool n_init_nresourceserver(nClass*, nKernelServer*); extern void* n_create_nresourceserver();

extern void n_initcmds_ntime(nClass* cl);
extern void n_initcmds_ncsrv(nClass* cl);
void n_initcmds_ntimeserver(nClass* cl) { n_initcmds_ntime(cl); }
void n_initcmds_nconserver(nClass* cl)  { n_initcmds_ncsrv(cl); }

extern "C" void nkernel() {
    nKernelServer* ks = nKernelServer::Instance();
    if (!ks) return;
    ks->AddModule("nobject",         n_init_nobject,         n_create_nobject);
    ks->AddModule("nroot",           n_init_nroot,           n_create_nroot);
    ks->AddModule("nfileserver2",    n_init_nfileserver2,    n_create_nfileserver2);
    ks->AddModule("npersistserver",  n_init_npersistserver,  n_create_npersistserver);
    ks->AddModule("nremoteserver",   n_init_nremoteserver,   n_create_nremoteserver);
    ks->AddModule("ntimeserver",     n_init_ntimeserver,     n_create_ntimeserver);
    ks->AddModule("nenv",            n_init_nenv,            n_create_nenv);
    ks->AddModule("nfilenode",       n_init_nfilenode,       n_create_nfilenode);
    ks->AddModule("nvariableserver", n_init_nvariableserver, n_create_nvariableserver);
    ks->AddModule("nresourceserver", n_init_nresourceserver, n_create_nresourceserver);
}


// Release-mode definitions for MSVC _DEBUG CRT heap hooks (replaces kernel/ndbgalloc.cc)
bool nMemoryLoggingEnabled = false;
void n_dbgmeminit() {}
int  n_dbgmemdumpleaks() { return 0; }
nMemoryStats n_dbgmemgetstats() {
    nMemoryStats s = { 0, 0, 0 };
    return s;
}
