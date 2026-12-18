/*
 * netnode.h - Network Node Header
 * Reconstructed from Rising Eagle (2008) binary analysis
 * Based on decompiled Ghidra output and OPEN_SOURCE_RE_BLUEPRINT.md
 *
 * The Nebula Device 2 engine - Invasion Interactive networking layer
 */

#ifndef _NETNODE_H_
#define _NETNODE_H_

#include "nebula2_kernel.h"

namespace Nebula2 {

// Forward declarations for HawkNL types
typedef unsigned int NLsocket;
typedef unsigned int NLboolean;

// nNetNode - Core networking node for server/client connections
// Offsets verified from nNetServer singleton at 0x00A6D368
class nNetNode
{
public:
    nNetNode();
    virtual ~nNetNode();

    // Virtual methods from vtable
    virtual void Trigger(int event, int param);
    virtual void OnFrame();
    virtual void OnShow();

    // Connection management
    // Connect at 0x005A5670: Connects to remote host via HawkNL nlConnect
    // Signature: Connect(int port, const char* host) with ret 8 (callee cleans 8 bytes)
    virtual int Connect(int port, const char* host);

    // UDP server/client socket operations via HawkNL thunks
    // OpenUdpServer at 0x005A4F10: Opens server socket
    void OpenUdpServer(int port);
    // OpenUdpClient at 0x005A5000: Opens client socket (uses -1 for broker port 28023)
    void OpenUdpClient(int port);

    // Connection handlers
    void OnConnectionAttempt();
    void OnReceived(const char* data, int len);
    void OnConnected();

    // Check if this is a server node
    inline bool IsServer() const { return m_isServer != 0; }

    // Accessors for network state
    inline int GetPort() const { return m_port; }
    inline NLsocket GetSocket() const { return m_socket; }

protected:
    // Memory layout based on decompiled analysis:
    // This layout must match the original binary exactly

    // NLsocket handle - offset 0x60
    NLsocket m_socket;           // +0x60: NLsocket handle

    // nArray for active connections - offset 0x64
    struct {
        int m_count;            // +0x6C: number of elements
        void* m_data;           // +0x74: data buffer pointer
    } m_connections;             // +0x64

    // nArray for pending broker-approved peers - offset 0x78
    struct {
        unsigned int ip;        // peer IP
        unsigned int localIP;   // local IP
        unsigned int publicIP;  // public IP (NAT mapping)
        int assignedPort;       // +0x2C: assigned port from broker
    } m_brokerPeers;           // +0x78

    // Server/client flag - offset 0x98
    char m_isServer;             // +0x98: 1 = server, 0 = client

    // Port number - offset 0xB8
    int m_port;                  // +0xB8: configured logical port

    // Padding to match original struct size
    // Total size and additional fields are determined from binary analysis
};

// Network message packet types
enum NetPacketType
{
    NET_PACKET_HANDSHAKE = 0x00,
    NET_PACKET_PORT_BROKER_RESPONSE = 0x0B,  // 0x0B <assignedPort>
    NET_PACKET_PORT_BROKER_REJECT = 0x0D,    // 0x0D rejection
    NET_PACKET_CONNECT = 0x20,               // SendLoadRequest
    NET_PACKET_CDKEY_AUTH_21 = 0x21,         // CD-Key auth request
    NET_PACKET_CDKEY_AUTH_22 = 0x22,         // CD-Key auth response
    NET_PACKET_CDKEY_AUTH_23 = 0x23,         // CD-Key auth response
};

// nNetServer singleton access
nNetNode* GetNetServerInstance();
nNetNode* GetNetClientInstance();

} // namespace Nebula2

#endif // _NETNODE_H_