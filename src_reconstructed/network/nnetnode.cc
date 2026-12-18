// nnetnode.cc - reconstructed from RisingEagle.exe (original \Rising Eagle\code\nebula2\src\network\nnetnode.cc)
// Only functions fully read in Ghidra are included; remaining functions of this file:
//   0x005A6860 0x005A6D60 0x005A6DB0 0x005A78A0 0x005A8160 0x005A8630 (+ helpers) - TODO, see RE_EXECUTION_PLAN.md
#include "nnetnode.h"
#include <stdio.h>

// 0x005A5580
int nNetNode::Open(int port)
{
    if (m_Socket != 0) {
        // original calls HawkNL 0x009533D0(sock) then 0x00953450(sock) (shutdown/close); m_Opened = 0
        nl_Close(m_Socket);
        m_Opened = 0;
    }
    char addr[16];
    // original builds the port string via 0x00401040/0x00427160 (nString::SetInt-like)
    snprintf(addr, sizeof(addr), "%d", port);
    if (nl_Open(&m_Socket, addr) == 0) {
        // server: handlers LAB_005A53E0 (+0x009545B0 thunk) and LAB_005A54F0; client: LAB_005A5520 (UNVERIFIED bodies)
        m_Port = port;
        return port;
    }
    return -1;
}

// 0x005A5670 nNetNode::Connect(port, host) - matched against decomp_005a5670.c
//   info = "<LocalIP>:<m_Port>:<port>:<PublicIP>"  (separator byte at 0x00988538 read from the binary == ':')
//   then HawkNL connect thunk 0x009531C0(m_Socket, &addrOut, host, info, info.len, 10000 ms, this+0x50, 0).
extern void nl_ConnectEx(int sock, void* addrOut, const char* host, const char* info, unsigned short infoLen,
                         int timeoutMs, void* scratch, int zero);        // 0x009531C0
void nNetNode::Connect(int port, const char* host)
{
    if (m_Socket == 0) n_assert_fail("m_Socket", NN_FILE, 0xAF);
    char info[160];                                   // original builds this in an NStr (heap if > 13 chars)
    const char* local = nGameSpy_GetLocalIP();        // 0x00438260
    const char* pub   = nGameSpy_GetPublicIP();       // 0x004380E0
    if (local == 0 || pub == 0) n_assert_fail("s", "../../code/nebula2/inc\\util/nstring.h", 0x1C5);
    snprintf(info, sizeof(info), "%s:%d:%d:%s", local, m_Port, port, pub);
    unsigned char addrOut[8];
    nl_ConnectEx(m_Socket, addrOut, host ? host : "", info, (unsigned short)strlen(info), 10000, (char*)this + 0x50, 0);
}

// 0x005A74E0 - mode 1: n_assert(m_arrConnections.Size()==1) at nnetnode.cc:0x245; send packet:
//   byte 0x20, 3 bytes copied from world config (*0x00A72060 + 0x14AC..0x14AF), u16 CRC of "home:bin/gameserver.tcl"
//   (0x0083BD90), u16 nickname length + nickname (0x007C53B0), via 0x005A4550(packet,len,1,0,0); logs "Load request sent to server."
// SendLoadRequest implemented below (needs SendPacket decl)

// ---------------------------------------------------------------------------------------------
// Additional functions, each read in Ghidra decompiles (E:\scratch\agent\out\decomp_<addr>.c)
// Helpers still unreconstructed: 0x00403B60 n_assert, 0x00403970 n_printf, 0x004059B0 nTimeServer::GetTime,
//   HawkNL thunks 0x009533F0 (socket state), 0x009532F0 (write), 0x005A5C40 (nArray grow), 0x005A5860/0x005A85C0/
//   0x005A51D0/0x005A76A0/0x005A7260/0x00422DE0 (packet handlers)  - VERIFIED call sites, bodies pending.
// ---------------------------------------------------------------------------------------------
extern int  nl_State(int sock);                              // 0x009533F0
extern void nl_Write(int sock, int a, int b, int c);         // 0x009532F0
extern double n_GetTime();                                   // 0x004059B0
extern void n_printf(const char* fmt);                       // 0x00403970
extern void n_assert_fail(const char* exp, const char* file, int line); // 0x00403B60
extern const double kPingDefault;                            // _DAT_0096F1D0
extern const double kPingScale;                              // _DAT_0097B8F8
extern const double kSendWindow;                             // _DAT_009783F0
extern const double kConnInitTime;                           // _DAT_00975660
extern void ConnArrayGrow(nNetNode* n, int newAlloc);        // 0x005A5C40
extern void HandlePkt21(const unsigned char* p);             // 0x005A5860
extern void HandlePkt23(const unsigned char* p);             // 0x005A85C0
extern void HandleDefault(int sock, const unsigned char* d, int len); // 0x005A51D0
extern void HandleAuthReply(const unsigned char* p, int sock);        // 0x005A76A0
extern void SendAck(int arg, int one, int zero, int minusOne);       // 0x005A7260

#define NN_ASSERT(e, l) do { if (!(e)) n_assert_fail(#e, NN_FILE, l); } while (0)
#include <string.h>

// 0x005A5F70 - nArray::At(i) with lazy growth; growSize must be > 0 (narray.h:0x21D)
Connection& nNetNode::GetConnection(int i)
{
    if (m_connSize <= i) {
        if (m_connAlloc <= i) {
            if (m_connGrow < 1) n_assert_fail("this->growSize > 0", "../../code/nebula2/inc\\util/narray.h", 0x21D);
            ConnArrayGrow(this, m_connGrow + i);
        }
        m_connSize = i + 1;
    }
    return m_connData[i];
}

// 0x005A6860 - only when exactly one connection and socket state == 1; zero arg d if last recv older than window
void nNetNode::Send(int sock, int a, int b, int c)
{
    if (m_connSize == 0) return;
    NN_ASSERT(m_connSize == 1, 0x143);
    if (nl_State(GetConnection(0).sock) == 1) {
        if (kSendWindow < n_GetTime() - GetConnection(0).lastRecvTime) c = 0;
        nl_Write(GetConnection(0).sock, a, b, c);
    }
    (void)sock;
}

// 0x005A6D60
double nNetNode::GetPing()
{
    if (m_connSize == 0) return kPingDefault;
    NN_ASSERT(m_connSize == 1, 400);
    return GetConnection(0).lastPing * kPingScale;
}

// 0x005A6DB0
int nNetNode::GetFirstSocket()
{
    if (m_connSize == 0) return 0;
    NN_ASSERT(m_connSize == 1, 0x198);
    return GetConnection(0).sock;
}

// 0x005A78A0 - error != 0: "Unable to connect.\n"; else register the socket in m_arrConnections (once)
void nNetNode::OnConnected(int sock, int error)
{
    if (error != 0) { n_printf("Unable to connect.\n"); return; }
    n_printf("Connection established.\n");
    for (int i = 0; i < m_connSize; i++)
        if (GetConnection(i).sock == sock) return;
    int idx = m_connSize;
    if (m_isServer == 0 && idx != 0) n_assert_fail("iIndex == 0", NN_FILE, 0x2A5); // client holds <= 1 connection
    Connection& c = GetConnection(idx);
    memset(&c, 0, sizeof(c));
    c.lastPing = kPingDefault;       // +0x08  (original stores _DAT_0096F1D0)
    c.lastRecvTime = kConnInitTime;  // +0x68  (original stores _DAT_00975660)
    // Re-fetch like the original (it grows again before the final store):
    GetConnection(idx).sock = sock;
}

// 0x005A8630 - datagram dispatcher. Packet type byte data[0]:
//   0 or >0x75 dropped; 0x21 -> HandlePkt21; 0x23 -> HandlePkt23; 0x22 -> server-side peer check against
//   (localIP, publicIP) strings then SendAck(...) else HandleAuthReply; others -> HandleDefault + refresh lastRecvTime when >0x1F
extern const char* nGameSpy_GetPublicIP();
void nNetNode::OnReceived(int sock, const unsigned char* data, int len)
{
    if (len > 11999) n_assert_fail("len < MAX_UDPBUFFERSIZE", NN_FILE, 0x2B1); // original uses 3-arg assert with message
    if (len == 0) return;
    if (data[0] > 0x75 || data[0] == 0) return;
    if (nl_State(sock) == 2) return;
    unsigned char t = data[0];
    bool haveServer = (g_usvrSingletonProbe != 0); // original: *(DAT_00A6D368 + 0x84) != 0
    if (haveServer) {
        if (m_isServer == 0 && t > 0x3E) return;
        if (t == 0x22) {
            for (int i = 0; i < m_connSize; i++) {
                if (GetConnection(i).sock != sock) continue;
                const char* pub = nGameSpy_GetPublicIP();
                if (strlen(pub) > 1) {
                    if (strcmp(pub, GetConnection(i).publicIP) == 0 &&
                        strcmp(nGameSpy_GetLocalIP(), GetConnection(i).localIP) == 0) {
                        SendAck(GetConnection(i).field64, 1, 0, -1); // 0x005A7260
                        continue;
                    }
                    OnAuthReply(data + 1, sock); // 0x005A76A0
                }
            }
            return;
        }
    }
    if (t == 0x21) { HandlePkt21(data + 1); return; }
    if (t == 0x23) { HandlePkt23(data + 1); return; }
    HandleDefault(sock, data, len);
    if (t > 0x1F) {
        for (int i = 0; i < m_connSize; i++)
            if (GetConnection(i).sock == sock) { GetConnection(i).lastRecvTime = n_GetTime(); break; }
    }
}

// ---------------------------------------------------------------------------------------------
// 0x005A5860 - packet 0x21 (auth challenge): builds 0x22 reply: [0x22][0x48 bytes from 0x009534D0(&seed, key)]
// VERIFIED structure; semantics of 0x009534D0 (presumably the CD-key hash) UNVERIFIED.
extern const unsigned char* CdKeyHash(const void* seed, unsigned char key); // 0x009534D0, returns 0x48 bytes
extern void SendPacket(const void* buf, int len, int reliable, int a, int b); // 0x005A4550
void HandlePkt21(const unsigned char* p)
{
    unsigned char out[0x49];
    unsigned int seed[3];
    seed[0] = *(const unsigned int*)(p + 1);
    seed[1] = *(const unsigned int*)(p + 5);
    seed[2] = 0;                                  // local_88 = 0
    out[0] = 0x22;
    memcpy(out + 1, CdKeyHash(seed, p[0]), 0x48); // original copies 0x12 dwords
    SendPacket(out, 0x49, 1, 0, 0);
}

// 0x005A85C0 - packet 0x23: zeroed 0x80-byte buffer; when p[0]==0 copies p[5 .. 5+len) with len = u32 at p+1
// (no bounds check against 0x80 in the original); then SendLoadRequest(p[0]==1, buf).
// nNetNode::SendLoadRequest is the method at 0x005A74E0; called here as a free call, ECX supplied by the caller (UNVERIFIED which node).
extern void CallSendLoadRequest(int mode, const char* buf);                  // 0x005A74E0
void HandlePkt23(const unsigned char* p)
{
    char buf[0x85];
    memset(buf, 0, sizeof(buf));
    if (p[0] == 0) {
        unsigned int n = *(const unsigned int*)(p + 1);
        memcpy(buf, p + 5, n);
    }
    CallSendLoadRequest(p[0] == 1, buf);
}

// -------------------------------------------------------------------------------------------
// 0x005A8160 nNetNode::OnConnectionAttempt - server side of the 2-phase handshake (matched against decomp_005a8160.c).
// message = "<A>:<B>:<C>" (split at the first two ':'); assert(message) at nnetnode.cc:0xCD.
//   local copy of the message is truncated to `len` when len < its length.
//   B == "28023": phase 1 -> reply [0x0B][u32 port]; otherwise phase 2 (B is the port) -> accept or reply [0x0D].
#include "nstring_re.h"
struct BrokerPeer { NStr host; NStr info; int peerId; int port; };          // stride 0x30 (0x005A6060)
typedef char BrokerPeer_size_is_0x30[(sizeof(BrokerPeer) == 0x30) ? 1 : -1];
typedef char BrokerPeer_peerId_is_0x28[(offsetof(BrokerPeer, peerId) == 0x28) ? 1 : -1];
typedef char BrokerPeer_port_is_0x2C[(offsetof(BrokerPeer, port) == 0x2C) ? 1 : -1];
extern BrokerPeer* PeerAt(nNetNode* n, int i);        // 0x005A6060 (nArray::At at this+0x78; Size() is *(int*)(this+0x80))
extern void PeerRemove(nNetNode* n, int i);           // 0x005A7E30
extern void ConnInit(Connection* c);                  // 0x005A5370 [?] initialises a fresh connection slot
extern int  nl_AddrPort(int sock);                    // 0x00953430
extern void nl_CopyAddr(int sock, void* dst);         // 0x00956320 (dst = this+0x50)
extern void nl_SendRaw(int sock, const void* buf, int len); // 0x00956380
extern const char* nl_AddrToString(int peerId, int e, int z); // 0x00953640
void n_printf_s(const char* fmt, const char* arg);    // 0x00403970 with one %s

void nNetNode::OnConnectionAttempt(int a, int sock, int peerId, int e, int d, const char* message, int len)
{
    (void)a;
    if (message == 0) n_assert_fail("message", NN_FILE, 0xCD);
    NStr s;   NStr_Init(&s, message);                       // local_28
    NStr info; info.heap = 0; info.inl[0] = 0; info.len = 0; // local_14
    if (len < (int)s.len) NStr_TruncateAt(&s, len);
    int c1 = NStr_Find(&s, ':', 0);
    unsigned char reply[5];
    if (c1 + 1 < 1) { NStr_Free(&s); return; }
    int c2 = NStr_Find(&s, ':', c1 + 1);
    if (c2 + 1 < 1) { NStr_Free(&s); return; }
    {   const char* tail = ((int)s.len < c2) ? "" : NStr_CStr(&s) + c2 + 1;   // 0x004229B0-style access
        NStr_Set(&info, tail, (int)strlen(tail));                              // C part -> local_14
    }
    NStr_TruncateAt(&s, c2);                                // s = "A:B"
    const char* B = ((int)s.len < c1) ? "" : NStr_CStr(&s) + c1 + 1;
    int replyLen;
    if (strncmp(B, "28023", 6) == 0) {                      // phase 1: port broker request
        NStr_TruncateAt(&s, c1);                            // s = "A"
        int assigned = 0x6D78;                              // 28024
        for (int i = 0; i < m_connSize; ) {
            if (nl_AddrPort(GetConnection(i).sock) == nl_AddrPort(sock) &&
                *(int*)((char*)&GetConnection(i) + 0x14) == assigned) {
                assigned++;
                i = 0;                                      // original resets to 0 then increments (skips index 0 recheck)
            }
            i++;
        }
        int idx = *(int*)((char*)this + 0x80);              // broker peer count
        BrokerPeer* p = PeerAt(this, idx);  p->port = assigned;
        p = PeerAt(this, idx);              p->peerId = peerId;
        p = PeerAt(this, idx);              NStr_Set(&p->host, NStr_CStr(&s), s.len);
        p = PeerAt(this, idx);              NStr_Set(&p->info, NStr_CStr(&info), info.len);
        reply[0] = 0x0B; memcpy(reply + 1, &assigned, 4); replyLen = 5;
    } else {                                                // phase 2: authenticated connect
        long port = atol(B);
        NStr_TruncateAt(&s, c1);
        int count = *(int*)((char*)this + 0x80);
        for (int i = 0; i < count; i++) {
            BrokerPeer* p = PeerAt(this, i);
            if (p->peerId == peerId && NStr_Equals(&p->host, &s) && NStr_Equals(&p->info, &info) && p->port == port) {
                NStr_Free(&p->info);
                PeerRemove(this, i);
                int idx = m_connSize;
                GetConnection(idx); ConnInit(&GetConnection(idx));
                GetConnection(idx).sock = sock;
                *(int*)((char*)&GetConnection(idx) + 0x14) = (int)port;
                GetConnection(idx).field64 = m_Opened;      // +0xBC counter
                m_Opened++;
                strcpy(GetConnection(idx).localIP,  NStr_CStr(&s));     // original: 0x00401140 = c_str()
                strcpy(GetConnection(idx).publicIP, NStr_CStr(&info));
                nl_CopyAddr(sock, (char*)this + 0x50);
                n_printf_s("Accepted connection from %s\n", nl_AddrToString(peerId, e, 0));
                SendAuthState(GetConnection(idx).field64, 1, 1, -1);    // 0x005A7260
                NStr_Free(&info); NStr_Free(&s);
                (void)d;
                return;
            }
        }
        reply[0] = 0x0D; replyLen = 1;                      // unknown peer -> reject
    }
    nl_SendRaw(sock, reply, replyLen);                      // thunk 0x00956380
    NStr_Free(&info); NStr_Free(&s);
}

extern unsigned char* g_worldCfg;                      // *(0x00A72060); bytes +0x14AC..+0x14AF are a 4-byte version tag
extern int  g_appState;                                // *(0x00A21F8C + 0x54); 4 == dedicated server (no GUI)
extern unsigned short n_CrcPath(const char* path, int flag); // 0x0083BD90
extern const char* n_GetNickname();                    // 0x007C53B0 (nGuiServer::GetNickname)
void n_log(const char* msg);                           // 0x00403970 (n_printf)
// 0x005A74E0 - mode 1: client asks server to load; mode 0 on non-dedicated: error path (calls 0x00410BD0/0x007C51C0, UNVERIFIED).
// Packet: [0x20][ver0][ver1][ver2][ver3][u16 crc("home:bin/gameserver.tcl")][u16 nickLen][nick...]
void nNetNode::SendLoadRequest(int mode, const char* buf)
{
    (void)buf;
    if (mode != 1) return; // mode==0 branch: UNVERIFIED UI error path
    NN_ASSERT(m_connSize == 1, 0x245);
    GetConnection(0).lastRecvTime = n_GetTime();
    unsigned char pkt[0x108];
    pkt[0] = 0x20;
    memcpy(pkt + 1, g_worldCfg + 0x14AC, 4);
    unsigned short crc = n_CrcPath("home:bin/gameserver.tcl", 1);
    memcpy(pkt + 5, &crc, 2);
    const char* nick = (g_appState != 4) ? n_GetNickname() : 0;
    unsigned short nlen = nick ? (unsigned short)strlen(nick) : 0;
    memcpy(pkt + 7, &nlen, 2);
    unsigned int total = 9;
    if ((short)nlen > 0) { memcpy(pkt + 9, nick, nlen); total = 9u + nlen; }
    n_printf("Load request sent to server.");
    SendPacket(pkt, (int)(total & 0xFFFF), 1, 0, 0);
}

// ---------------------------------------------------------------------------------------------
// 0x005A7260 - per-connection auth state machine, VERIFIED against decomp_005a7260.c except the helper bodies
//   (0x00953520 key generator, 0x00953430/009537D0/00953420/00953640 address formatting for the log line).
// Finds the connection whose id (+0x64) == connId; silently returns if none.
//   stage == 2: send [0x21][flag][key 8 bytes] (len 10). flag==1 -> generate fresh key; otherwise mark state=2,
//               store arg5 at +0x60 and log "Reauthorization Needed on %s (%s)."
//   stage != 2 and state == 0: state=1, lastRecvTime=now, send [0x23][1] (len 2).
extern const char* GenAuthKey(int n);                         // 0x00953520
extern const char* FormatPeer(int sock, int slot);            // composite of 0x00953430/009537D0/00953420/00953640
void nNetNode::SendAuthState(int connId, int stage, char flag, int arg5)
{
    int i = 0;
    for (; i < m_connSize; i++)
        if (GetConnection(i).field64 == connId) break;
    if (i >= m_connSize) return;
    unsigned char pkt[10];
    if (stage == 2) {
        pkt[0] = 0x21;
        if (flag == 1) {
            const char* k = GenAuthKey(8);
            strcpy(GetConnection(i).key, k ? k : "");        // original copies the NUL-terminated string (UNVERIFIED: key is 8 bytes, no overflow guard in original)
        } else {
            GetConnection(i).state = 2;
            GetConnection(i).field60 = arg5;
            n_printf("Reauthorization Needed on %s (%s).");   // original formats peer address args (FormatPeer)
        }
        pkt[1] = (unsigned char)flag;
        memcpy(pkt + 2, GetConnection(i).key, 8);
        SendPacket(pkt, 10, 1, GetConnection(i).sock, 1);
        return;
    }
    if (GetConnection(i).state == 0) {
        pkt[0] = 0x23;
        GetConnection(i).state = 1;
        pkt[1] = 1;
        GetConnection(i).lastRecvTime = n_GetTime();
        SendPacket(pkt, 2, 1, GetConnection(i).sock, 1);
    }
}

// ---------------------------------------------------------------------------------------------
// 0x005A76A0 - handles a 0x48-byte auth block (packet 0x22 payload) for connection with socket == sock.
// Copies the block to a local buffer (+ NUL terminator at [0x48]); if no connection matches, the original
// still calls GetConnection(size) (which grows the array) - kept as is. Then:
//   state == 0: 0x009535E0(&conn.key, block, conn.field64, addrOf(sock))   (key derivation / verification, body UNVERIFIED)
//   state == 2: 0x009534B0(block, conn.field64, conn.field60)              (re-auth response, body UNVERIFIED)
extern void AuthVerify(char* keyOut, const void* block, int connId, int addr);  // 0x009535E0
extern void AuthReauth(const void* block, int connId, int field60);             // 0x009534B0
extern int  nl_AddrOf(int sock);                                                // 0x00953430
void nNetNode::OnAuthReply(const unsigned char* block48, int sock)
{
    unsigned char block[0x49];
    memcpy(block, block48, 0x48);
    block[0x48] = 0;
    int i = 0;
    for (; i < m_connSize; i++)
        if (GetConnection(i).sock == sock) break;
    Connection& cn = GetConnection(i);
    if (cn.state == 0) {
        AuthVerify(cn.key, block, cn.field64, nl_AddrOf(sock));
    } else if (cn.state == 2) {
        AuthReauth(block, GetConnection(i).field64, GetConnection(i).field60);
    }
}
