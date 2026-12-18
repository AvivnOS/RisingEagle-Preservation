// nnetserver.h - reconstructed from RisingEagle.exe. Offsets verified from decompiles at 0x005A4F10/5000/5120/5250/4180.
#ifndef N_NETSERVER_H
#define N_NETSERVER_H

#include "nnetnode.h"

// nNetServer singleton: *(0x00A6D368). Holds nRef<nNetNode> usvr at +0x84 and ucli at +0x94.
class nNetServer : public nRoot
{
public:
    bool OpenUdpServer(int port);                       // 0x005A4F10
    int  OpenUdpClient(int port);                       // 0x005A5000 (-1 => 0x6D77 = 28023)
    void ConnectToLocalServer();                        // 0x005A5120 (client opens 28023, connects to usvr port on local IP)
    void Connect(int port, const char* host);           // 0x005A4180 (forwards to ucli->Connect)
    void OnMsg(int a, int isReply, const char* data, int len); // 0x005A5250: reply byte 0x0B = assigned port

    // nRef<nNetNode> slots. UNVERIFIED: intrusive-list node at +0x78/+0x7C (usvr) and +0x88/+0x8C (ucli).
    char       pad[0x78 - sizeof(nRoot)];
    void*      usvrLink0; void* usvrLink1;              // +0x78,+0x7C
    int        usvrPad;                                 // +0x80
    nNetNode*  usvr;                                    // +0x84
    void*      ucliLink0; void* ucliLink1;              // +0x88,+0x8C
    int        ucliPad;                                 // +0x90
    nNetNode*  ucli;                                    // +0x94
};

#endif
