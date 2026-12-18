// nnetnode.h - reconstructed from RisingEagle.exe (Ghidra 12.1.4 headless; addresses verified in decompiles).
// Only offsets actually observed in decompiled code are named; gaps are UNVERIFIED padding.
#ifndef N_NETNODE_H
#define N_NETNODE_H

#include <stddef.h>
#include "re_externs.h"

// One entry of m_arrConnections, stride 0x170 (verified: 0x005A78A0 init loop, 0x005A8630 field reads)
struct Connection
{
    int    sock;              // +0x00 NLsocket
    char   pad0[4];           // +0x04 UNVERIFIED
    double lastPing;          // +0x08 (read by 0x005A6D60; init from _DAT_0096F1D0)
    char   pad1a[0x1C - 0x10];// UNVERIFIED
    int    state;             // +0x1C auth state 0=new 1=authed 2=reauth (0x005A7260/0x005A76A0)
    char   key[8];            // +0x20 8-byte token from 0x00953520(8) (0x005A7260)
    char   pad1b[0x60 - 0x28];// UNVERIFIED
    int    field60;           // +0x60 set from arg5 in the reauth path of 0x005A7260
    int    field64;           // +0x64 connection id (lookup key in 0x005A7260)
    double lastRecvTime;      // +0x68 nTimeServer time of last datagram (0x005A8630, 0x005A74E0)
    char   localIP[0x80];     // +0x70 compared to GetLocalIP in 0x005A8630 (extent inferred from +0xF0 neighbour)
    char   publicIP[0x80];    // +0xF0 compared to GetPublicIP in 0x005A8630 (extent inferred from stride 0x170)
};
typedef char Connection_size_is_0x170[(sizeof(Connection) == 0x170) ? 1 : -1];
typedef char Connection_state_is_0x1C[(offsetof(Connection, state) == 0x1C) ? 1 : -1];
typedef char Connection_key_is_0x20[(offsetof(Connection, key) == 0x20) ? 1 : -1];
typedef char Connection_f60_is_0x60[(offsetof(Connection, field60) == 0x60) ? 1 : -1];
typedef char Connection_f64_is_0x64[(offsetof(Connection, field64) == 0x64) ? 1 : -1];
typedef char Connection_rx_is_0x68[(offsetof(Connection, lastRecvTime) == 0x68) ? 1 : -1];

class nNetNode : public nRoot
{
public:
    // 0x005A5550: class registration (n_init_nnetnode): "nNetNode", instance size 0xD8, super "nroot"
    int  Open(int port);                                          // 0x005A5580
    void Connect(int port, const char* host);                     // 0x005A5670
    void SendLoadRequest(int mode, const char* buf);              // 0x005A74E0 (STUB body)
    void OnConnectionAttempt(int a, int sock, int peerId, int d, int e, const char* message, int len); // 0x005A8160 (STUB body)
    Connection& GetConnection(int i);                             // 0x005A5F70
    void   Send(int sock, int a, int b, int c);                   // 0x005A6860
    double GetPing();                                             // 0x005A6D60
    int    GetFirstSocket();                                      // 0x005A6DB0
    void   OnConnected(int sock, int error);                      // 0x005A78A0
    void   OnReceived(int sock, const unsigned char* data, int len); // 0x005A8630
    void   OnAuthReply(const unsigned char* block48, int sock);       // 0x005A76A0
    void   SendAuthState(int connId, int stage, char flag, int arg5); // 0x005A7260 (thiscall, 4 args per decompile; ret imm unverified)

    enum {
        OFF_SOCKET      = 0x60,
        OFF_CONN_COUNT  = 0x6C,
        OFF_IS_SERVER   = 0x98,
        OFF_PORT        = 0xB8,
        OFF_OPENED_FLAG = 0xBC
    };

protected:
    char        pad0[0x60 - sizeof(nRoot)]; // UNVERIFIED: 0x50 holds scratch passed to nlConnect
    int         m_Socket;                   // +0x60
    int         m_connGrow;                 // +0x64 nArray growSize (0x005A78A0)
    int         m_connAlloc;                // +0x68 allocSize
    int         m_connSize;                 // +0x6C Size()
    int         m_connPad;                  // +0x70 UNVERIFIED
    Connection* m_connData;                 // +0x74
    char        pad1[0x98 - 0x78];          // UNVERIFIED (second nArray: broker peers at +0x78)
    char        m_isServer;                 // +0x98
    char        pad2[0xB8 - 0x99];          // UNVERIFIED
    int         m_Port;                     // +0xB8
    int         m_Opened;                   // +0xBC
    char        pad3[0xD8 - 0xC0];          // UNVERIFIED up to instance size 0xD8
};

#endif
