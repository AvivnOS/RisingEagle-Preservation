// nnetserver.cc - reconstructed from RisingEagle.exe (original path \Rising Eagle\code\nebula2\src\network\nnetserver.cc)
#include "nnetserver.h"
#include <stdio.h>

// 0x005A4F10 - creates "/udpserver" nNetNode (class "netnode"), binds it via nNetNode::Open
bool nNetServer::OpenUdpServer(int port)
{
    if (usvr == 0) {
        usvr = (nNetNode*)nKernel_New("netnode", "/udpserver"); // path built by 0x004096C0 + "/udpserver" (UNVERIFIED prefix)
        return usvr->Open(port) != -1;
    }
    return false;
}

// 0x005A5000 - replaces existing client node; port -1 means broker port 0x6D77 (28023)
int nNetServer::OpenUdpClient(int port)
{
    if (port == -1) port = 0x6D77;
    // original: if (ucli) release it via vtable slot +4 (UNVERIFIED which method; probably Release())
    ucli = (nNetNode*)nKernel_New("netnode", "/udpclient");
    return ucli->Open(port);
}

// 0x005A5120 - n_assert(m_refServer.isvalid()) at nnetserver.cc:0x80; connects loopback client to own server
void nNetServer::ConnectToLocalServer()
{
    OpenUdpClient(0x6D77);
    int serverPort = *(int*)((char*)usvr + nNetNode::OFF_PORT);
    const char* ip = nGameSpy_GetLocalIP();
    if (ucli) ucli->Connect(serverPort, ip);
}

// 0x005A4180
void nNetServer::Connect(int port, const char* host)
{
    if (ucli) ucli->Connect(port, host);
}

// 0x005A5250 - when isReply and data[0]==0x0B ('\v'): reopen client on the brokered port
// UNVERIFIED branch bodies: 0x005F1B00 (returns object with port at +0xB8), 0x00410BD0/0x007C5140/0x00437E40 (no-usvr path)
void nNetServer::OnMsg(int a, int isReply, const char* data, int len)
{
    if (!ucli) return;
    if (isReply == 0) { /* 0x005A78A0 nNetNode::OnConnected(a, 0, data, len) - not yet reconstructed */ return; }
    if (data && data[0] == 0x0B) {
        int assigned = *(const int*)(data + 1);
        if (usvr) {
            OpenUdpClient(assigned);
            /* then Connect(port of obj from 0x005F1B00 + 0xB8, GetLocalIP) */
        }
    }
}

// ---------------------------------------------------------------------------------------------
// 0x005A51D0 - queues an incoming game datagram. `this` in the original is the node whose nArray<NetMsg>
// lives at +0x64 (grow +0x64, alloc +0x68, size +0x6C, data +0x74) with element stride 0x2EE8:
//   [+0x0000] int  sock, [+0x0004] payload bytes (copied by 0x00403B20), [+0x2EE4] short length.
// UNVERIFIED: whether `this` is nNetServer (singleton 0x00A6D368) or the calling nNetNode; the call site in
// 0x005A8630 passes ECX straight through. Implemented offset-based against the singleton pointer below.
extern unsigned char* g_nNetServerInstance;          // *(0x00A6D368)
extern unsigned char* g_nGameServerInstance;         // *(0x00A72068); [+0x30C] = active session
extern int g_netMsgQueueIndex;                       // DAT_00A6D36C
extern void NetMsgArrayGrow(void* arr, int newAlloc);// 0x005A40A0
extern void RawCopy(void* dst, const void* src, int n); // 0x00403B20
static unsigned char* NetMsgAt(unsigned char* base, int idx)  // 0x005A4E70 (nArray::At with grow)
{
    int* a = (int*)(base + 0x64);                    // a[0]=grow a[1]=alloc a[2]=size a[4]=data
    if (a[2] <= idx) {
        if (a[1] <= idx) {
            if (a[0] < 1) n_assert_fail("this->growSize > 0", "../../code/nebula2/inc\\util/narray.h", 0x21D);
            NetMsgArrayGrow(a, a[0] + idx);
        }
        a[2] = idx + 1;
    }
    return (unsigned char*)a[4] + idx * 0x2EE8;
}
void HandleDefault(int sock, const unsigned char* data, int len)
{
    unsigned char* self = g_nNetServerInstance;      // UNVERIFIED `this`
    if (sock != 0 && (*(int*)(self + 0x84) == 0 || *(int*)(g_nGameServerInstance + 0x30C) != 0)) {
        g_netMsgQueueIndex = *(int*)(self + 0x6C);
        unsigned char* m = NetMsgAt(self, g_netMsgQueueIndex);
        *(int*)m = sock;
        *(short*)(NetMsgAt(self, g_netMsgQueueIndex) + 0x2EE4) = (short)len;
        RawCopy(NetMsgAt(self, g_netMsgQueueIndex) + 4, data, len);
    }
}
