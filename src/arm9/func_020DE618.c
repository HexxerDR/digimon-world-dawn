#include "types.h"

typedef struct {
    u8 pad0[4];
    u8 id[6];
    u8 pad0a[0x3c - 0x0a];
    u16 h3c;
    u8 pad3e[0x4a - 0x3e];
    u8 b4a;
    u8 pad4b[0x50 - 0x4b];
    u8 b50[0x10];
    u8 b60;
    u8 pad61[3];
    s32 w64;
} P020DE618;

typedef struct {
    u8 pad0[0x624];
    s32 w624;
} G020DE618;

extern G020DE618 *g_arm9_021FA888;
extern void sub_020df638(u8 *, P020DE618 *);
extern void sub_020df5b4(P020DE618 *);

static inline s32 same(u8 *e, P020DE618 *p)
{
    if (e != 0 && e[4] == p->id[0] && e[5] == p->id[1] && e[6] == p->id[2] && e[7] == p->id[3] && e[8] == p->id[4] && e[9] == p->id[5]) {
        return 1;
    }
    return 0;
}

void func_arm9_020DE618(P020DE618 *a)
{
    P020DE618 *p;
    u8 *e;
    s32 i;
    u8 *q;

    p = a;
    if (p->h3c == 0) {
        return;
    }
    if (p->b4a != 0x60) {
        return;
    }
    q = p->b50;
    if (q != 0) {
        if (q[0x10] < 1) {
            if (*(s32 *)(q + 0x14) != g_arm9_021FA888->w624) {
                return;
            }
        } else {
            return;
        }
    }
    e = (u8 *)g_arm9_021FA888 + 0x80;
    for (i = 0; i < 4; i++, e += 0xd0) {
        if (e != 0 && e[4] == p->id[0] && e[5] == p->id[1] && e[6] == p->id[2] && e[7] == p->id[3] && e[8] == p->id[4] && e[9] == p->id[5]) {
            sub_020df638(e, p);
            return;
        }
    }
    sub_020df5b4(p);
}
