#include "types.h"

/* NitroWiFi CPS: dispatch_udp (shape of hgss cps_udp.c) */
typedef struct {
    u8 pad0[0xc];
    u16 source[2];
    u16 dest[2];
} CpsIpHeader;

typedef struct {
    u16 sourcePort;
    u16 destPort;
    u16 len;
    u16 checksum;
} CpsUdpHeader;

typedef struct CpsSocket {
    void *thread;
    s32 waiting;
    u8 state;
    u8 pad9;
    u16 localPort;
    u8 padc[8];
    u32 localIp;
    u16 remotePort;
    u8 pad1a[2];
    u32 remoteIp;
    u8 pad20[0x38 - 0x20];
    s32 (*udpCallback)(u8 *, u32, struct CpsSocket *);
    u32 recvBufSize;
    u8 *recvBufData;
    u32 recvLength;
} CpsSocket;

typedef struct OSThread {
    u8 pad0[0x68];
    struct OSThread *next;
    u8 pad6c[0xa4 - 0x6c];
    CpsSocket *specific[1];
} OSThread;

typedef struct {
    u8 pad0[8];
    OSThread *list;
} OSThreadInfo;

extern OSThreadInfo data_021308FC;

s32 sub_0208a63c(CpsUdpHeader *, u32, CpsIpHeader *, s32);
u32 sub_02006b84(void);
void sub_02006b98(u32);
void sub_020075bc(const void *, void *, u32);
void sub_02004db8(void *);

static inline u16 Swap(u16 value)
{
    int x = value;
    int high = x << 8;
    return (x >> 8) | high;
}

static inline u32 Address(u16 *p)
{
    return ((u32)Swap(p[0]) << 16) | Swap(p[1]);
}

void func_arm9_02087DD0(CpsIpHeader *ip, CpsUdpHeader *udp, u32 length)
{
    CpsSocket *socket;
    OSThread *thread;
    u32 enabled;

    if (udp->checksum && sub_0208a63c(udp, length, ip, 17) != 0) {
        return;
    }
    enabled = sub_02006b84();
    for (thread = data_021308FC.list; thread; thread = thread->next) {
        socket = thread->specific[0];
        if (socket && socket->thread) {
            if (socket->state == 10 && socket->localPort == Swap(udp->destPort)) {
                if (socket->remotePort && socket->remotePort != Swap(udp->sourcePort)) {
                    continue;
                }
                if (socket->remoteIp && socket->remoteIp != ~0U && socket->remoteIp != Address(ip->source)) {
                    continue;
                }
                socket->localIp = Address(ip->dest);
                if (socket->remoteIp == 0) {
                    socket->remoteIp = Address(ip->source);
                    socket->remotePort = Swap(udp->sourcePort);
                }
                if (socket->recvLength == 0) {
                    if (length - 8 > socket->recvBufSize) {
                        socket->recvLength = socket->recvBufSize;
                    } else {
                        socket->recvLength = length - 8;
                    }
                    sub_020075bc(udp + 1, socket->recvBufData, socket->recvLength);
                    if (socket->waiting == 3) {
                        socket->waiting = 0;
                        sub_02004db8(socket->thread);
                    } else if (socket->udpCallback &&
                               socket->udpCallback(socket->recvBufData, socket->recvLength, socket) != 0) {
                        socket->recvLength = 0;
                    }
                }
                break;
            }
        }
    }
    sub_02006b98(enabled);
}
