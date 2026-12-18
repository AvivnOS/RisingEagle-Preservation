// re_externs.h - minimal declarations for symbols referenced by reconstructed network code.
// Each unresolved original callee is named by its verified address in RisingEagle.exe.
#ifndef RE_EXTERNS_H
#define RE_EXTERNS_H

#include <string.h>
#define NN_FILE "\\Rising Eagle\\code\\nebula2\\src\\network\\nnetnode.cc"
typedef int NLsocket;

// Stand-in for Nebula2 nRoot (vendor/nebuladevice); real build uses upstream header. sizeof must be 0x50.
#ifndef RE_NROOT_DEFINED
#define RE_NROOT_DEFINED
struct re_nRoot { public: virtual ~re_nRoot() {} protected: char nroot_body[0x4C]; };
using nRoot = re_nRoot;
#endif

// Verified callee addresses (not yet reconstructed):
//   0x00438260 nGameSpyServer::GetLocalIP()   -> const char*
//   0x004380E0 nGameSpyServer::GetPublicIP()  -> const char*
//   0x00404770 nKernelServer::New(className, path) -> nRoot*
//   0x009531C0 HawkNL nlConnect thunk; 0x00953130 nlOpen thunk; 0x009533D0/0x00953450 close-related thunks
const char* nGameSpy_GetLocalIP();
const char* nGameSpy_GetPublicIP();
nRoot*      nKernel_New(const char* className, const char* path);
int         nl_Open(NLsocket* sock, const char* addr);
void        nl_Close(NLsocket sock);
void        nl_Connect(NLsocket sock, const char* a, const char* b, unsigned short c, int timeoutMs, void* scratch);

class nNetNode;
// RE placeholder for *(nNetServer::Instance(DAT_00A6D368) + 0x84), i.e. the usvr nRef target. Name is invented.
extern nNetNode* g_usvrSingletonProbe;

void n_assert_fail(const char* exp, const char* file, int line); // 0x00403B60

#define n_assert2(exp, file, line) ((void)0)

#endif
