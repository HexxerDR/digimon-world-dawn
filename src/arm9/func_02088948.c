#include "types.h"

// tcp_send_rst (NitroWiFi CPS; hgss libCPS cps_tcp.c template)

typedef struct {
    u8 pad0[0xa];
    u16 localPort;      // 0x0a
    u8 padc[0xc];
    u16 remotePort;     // 0x18
    u8 pad1a[2];
    u32 remoteIp;       // 0x1c
    u8 pad20[4];
    u32 recvNext;       // 0x24
    u32 sendNext;       // 0x28
    u8 pad2c[0x38];
} CpsSocket;

typedef struct {
    u16 sourcePort;
    u16 destPort;
    u16 seq[2];
    u16 ack[2];
    u8 dataOffset;
    u8 flags;
} CpsTcpHeader;

typedef struct {
    u8 pad[0xc];
    u16 source[2];
} CpsIpHeader;

extern CpsSocket g_arm9_021F35D8;

void func_02007528(void *p, u8 v, s32 n);
void func_02088AAC(CpsSocket *p, s32 a, s32 b);

static inline u16 CpsSwap16(u16 value) {
    return (value >> 8) | (value << 8);
}

static inline u32 CpsRead32(const u16 *p) {
    return ((u32)CpsSwap16(p[0]) << 16) | CpsSwap16(p[1]);
}

void func_arm9_02088948(CpsIpHeader *ip, CpsTcpHeader *tcp, u32 length, s32 arg)
{
    CpsSocket *socket = &g_arm9_021F35D8;
    func_02007528(socket, 0, sizeof(CpsSocket));
    g_arm9_021F35D8.localPort = CpsSwap16(tcp->destPort);
    g_arm9_021F35D8.remotePort = CpsSwap16(tcp->sourcePort);
    g_arm9_021F35D8.remoteIp = CpsRead32(ip->source);
    if (tcp->flags & 0x10) {
        socket->sendNext = CpsRead32(tcp->ack);
        func_02088AAC(socket, 4, arg);
        return;
    }
    socket->sendNext = 0;
    socket->recvNext = length + CpsRead32(tcp->seq);
    if (tcp->flags & 3) {
        socket->recvNext++;
    }
    func_02088AAC(socket, 0x14, arg);
}
