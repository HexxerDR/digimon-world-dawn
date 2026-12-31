#include "types.h"

/* tcp_write_do (NitroWiFi CPS, cps_tcp_write.c) */

typedef struct {
    u8 pad0[8];
    u8 state;
    u8 pad9[0x2c - 9];
    u16 sendWindow;
    u16 mss;
    u8 pad30[4];
    u32 recvSegments;
} CpsSocket;

extern u16 data_021F344C; /* gCpsState.mss */

void func_0208938C(void *dst, u32 n, CpsSocket *ctx, u32 a, u32 b);
void func_02004CB0(void);

u32 func_arm9_02086F60(void *data, u32 length, CpsSocket *socket, s32 force)
{
    u32 count;
    u32 limit;
    u32 previous;
    u32 budget;
    u32 current;
    u32 available;
    if (force) {
        limit = 1;
    } else {
        limit = socket->sendWindow;
    }
    previous = socket->recvSegments;
    budget = previous * 2 + 4;
    while (length && socket->state == 4) {
        count = socket->mss;
        if (count >= limit) {
            count = limit;
        }
        if (data_021F344C < count) {
            count = data_021F344C;
        }
        if (!force) {
            count &= ~1u;
        }
        if (length < count) {
            count = length;
        }
        available = budget + (socket->recvSegments - previous);
        previous = socket->recvSegments;
        budget = available - 1;
        if (!available) {
            count = 0;
        }
        if (count == 0) {
            break;
        }
        limit -= count;
        func_0208938C(data, count, socket, 0x18, 0);
        func_02004CB0();
        data = (u8 *)data + count;
        length -= count;
    }
    return count;
}
