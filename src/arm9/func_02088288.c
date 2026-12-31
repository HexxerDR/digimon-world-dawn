#include "types.h"

/* NitroWiFi CPS: dt_ack (shape of hgss cps_tcp.c; older version stores the ack unconditionally) */
typedef struct {
    u16 sourcePort;
    u16 destPort;
    u16 seq[2];
    u16 ack[2];
    u8 dataOffset;
    u8 flags;
    u16 window;
} CpsTcpHeader;

typedef struct {
    void *thread;
    s32 waiting;
    u8 state;
    u8 pad9[0x24 - 9];
    u32 recvNext;
    u8 pad28[4];
    u16 sendWindow;
    u8 pad2e[2];
    u32 sendAcked;
    u32 recvSegments;
    u8 pad38[4];
    u32 recvBufSize;
    u8 *recvBufData;
    u32 recvLength;
} CpsSocket;

typedef struct CpsIpHeader CpsIpHeader;

CpsSocket *sub_02088bdc(CpsIpHeader *, CpsTcpHeader *);
void sub_02088948(CpsIpHeader *, CpsTcpHeader *, u32, s32);
void sub_02088a98(CpsSocket *, s32);
void sub_02088a84(CpsSocket *, s32);
u32 sub_02006b84(void);
void sub_02006b98(u32);
void sub_020075bc(const void *, void *, u32);
void sub_02004db8(void *);
void sub_02004cb0(void);

static inline u16 CpsSwap16(u16 value)
{
    return (value >> 8) | (value << 8);
}

void func_arm9_02088288(CpsIpHeader *ip, CpsTcpHeader *tcp, u32 length)
{
    CpsSocket *socket = sub_02088bdc(ip, tcp);
    u32 ack, seq;
    u8 flags;
    int complete;

    if (!socket) {
        sub_02088948(ip, tcp, length, 0);
        return;
    }
    ack = (u32)CpsSwap16(tcp->ack[0]) << 16 | CpsSwap16(tcp->ack[1]);
    flags = tcp->flags;
    socket->sendAcked = ack;
    seq = (u32)CpsSwap16(tcp->seq[0]) << 16 | CpsSwap16(tcp->seq[1]);
    if (socket->state == 4 && socket->recvNext != seq) {
        sub_02088a98(socket, 0);
        return;
    }
    socket->sendWindow = CpsSwap16(tcp->window);
    switch (socket->state) {
    case 0:
    case 2:
        sub_02088948(ip, tcp, length, 0);
        break;
    case 3:
        socket->state = 4;
        if (socket->waiting == 1) {
            socket->waiting = 0;
            sub_02004db8(socket->thread);
        }
        if (!length) {
            break;
        }
    case 4:
        socket->recvSegments++;
        {
            u32 room = socket->recvBufSize - socket->recvLength;
            if (length > room) {
                complete = FALSE;
                length = room;
            } else {
                complete = TRUE;
            }
        }
        if (length) {
            u32 enabled = sub_02006b84();
            sub_020075bc((u8 *)tcp + (int)(tcp->dataOffset & 0xF0) / 4, socket->recvBufData + socket->recvLength,
                         length);
            socket->recvLength += length;
            socket->recvNext += length;
            sub_02006b98(enabled);
            if (socket->waiting == 2) {
                socket->waiting = 0;
                sub_02004db8(socket->thread);
            }
        }
        if (complete && (flags & 1)) {
            socket->state = 6;
            socket->recvNext++;
            sub_02088a84(socket, 0);
            if (length == 0 && socket->waiting == 2) {
                socket->waiting = 0;
                sub_02004db8(socket->thread);
            }
        } else if (length) {
            sub_02088a98(socket, 0);
        }
        break;
    case 7:
    case 8:
        if (flags & 1) {
            socket->recvNext += length + 1;
            sub_02088a98(socket, 0);
            socket->state = 0;
            if (socket->waiting == 2) {
                socket->waiting = 0;
                sub_02004db8(socket->thread);
            }
        } else {
            if (length) {
                socket->recvNext += length;
                sub_02088a98(socket, 0);
            }
            socket->state = 8;
        }
        break;
    case 6:
    case 9:
        socket->state = 0;
        if (socket->waiting == 2) {
            socket->waiting = 0;
            sub_02004db8(socket->thread);
        }
        break;
    default:
        if (flags & 1) {
            socket->recvNext++;
        }
        sub_02088a98(socket, 0);
        break;
    }
    sub_02004cb0();
}
