#include "types.h"

/* NitroWiFi CPS: CPSi_TcpWrite2Raw (older version: no "acked > sent" clamp) */
typedef struct {
    u8 pad0[8];
    u8 state;
    u8 pad9[0x28 - 9];
    u32 seqno;
    u16 remote_win;
    u8 pad2e[2];
    u32 remote_ackno;
    u32 segments;
} CPSSoc;

extern s32 (*g_arm9_021F3498)(void);

unsigned long long func_02006490(void);
void sub_02086f04(u8 *, u32, u8 *, u32, CPSSoc *, s32);
void sub_0208ab70(void);

static inline u32 CPSi_GetTick(void)
{
    return (u32)(func_02006490() >> 16);
}

static inline s32 link_is_on(void)
{
    return g_arm9_021F3498();
}

u32 func_arm9_02086CE8(u8 *data, u32 length, u8 *data2, u32 length2, CPSSoc *soc)
{
    u32 total = 0, start, sent, wait, done;
    s32 force = FALSE;

    soc->segments = 0;
    start = CPSi_GetTick();
    while (link_is_on() && length && soc->state == 4 && (s32)(CPSi_GetTick() - start) < 159) {
        sent = soc->seqno;
        sub_02086f04(data, length, data2, length2, soc, force);
        wait = CPSi_GetTick();
        do {
            sub_0208ab70();
        } while (link_is_on() && soc->state == 4 && soc->seqno != soc->remote_ackno &&
                 (s32)(CPSi_GetTick() - wait) < 15 && (!force || soc->remote_win == 0));
        done = soc->remote_ackno - sent;
        total += done;
        if (done) {
            start = CPSi_GetTick();
        }
        soc->seqno = soc->remote_ackno;
        if (soc->state == 4 && soc->remote_win == 0 && done == 0) {
            if (!force) {
                wait = CPSi_GetTick();
                while (link_is_on() && (s32)(CPSi_GetTick() - wait) < 15) {
                    sub_0208ab70();
                    if (soc->remote_win) {
                        break;
                    }
                }
                if (soc->remote_win == 0) {
                    force = TRUE;
                }
            }
        } else {
            force = FALSE;
        }
        if (done < length) {
            data += done;
            length -= done;
        } else {
            u32 n = done - length;
            data = data2 + n;
            data2 = NULL;
            length = length2 - n;
            length2 = 0;
        }
    }
    return total;
}
