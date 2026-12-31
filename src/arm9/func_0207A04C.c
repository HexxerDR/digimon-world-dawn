#include "types.h"
#include "arm9_d.h"

typedef union {
    s32 w;
    struct {
        s16 lo;
        s16 hi;
    } h;
} Fx0207A04C;

typedef struct {
    u8 pad0[0x20];
    s32 w20;
    u16 h24;
    s16 h26;
    s16 h28;
    u8 pad2a[2];
    union {
        Fx0207A04C w2c;
        struct {
            s16 h2c;
            s16 h2e;
        } hh;
    } u;
    s32 w30;
    u8 b34;
    u8 b35;
    s16 h36;
} O0207A04C;

typedef struct {
    u8 pad0[0x3c];
    s16 h3c;
} P0207A04C;

extern s32 g_arm9_02181C50[];
extern u16 g_arm9_02181C38[];
extern char g_arm9_0207A2C4[];
extern O0207A04C *sub_02082320(char *, s32);
extern s32 sub_020824b8(O0207A04C *);
extern s32 sub_0203c984(s32, s32, s32, s32, s32, s32, s32, u16);
extern P0207A04C *func_arm9_02082478(s32);
extern void sub_0203d14c(s32, Fx0207A04C, Fx0207A04C);

s32 func_arm9_0207A04C(s32 a, s32 b, u16 c, s32 d, s16 e, u8 f)
{
    s32 slot;
    O0207A04C *o;
    s32 diff;
    P0207A04C *p;
    s32 i;
    Fx0207A04C W;
    Fx0207A04C D;
    Fx0207A04C T;
    s32 t;

    slot = 0;
    do {
        if (g_arm9_02181C50[slot] == -1) {
            break;
        }
        slot = slot + 1;
    } while (slot < 4);
    if (slot == 4) {
        return -1;
    }
    o = sub_02082320(g_arm9_0207A2C4, 0x123);
    g_arm9_02181C50[slot] = sub_020824b8(o);
    o->w20 = sub_0203c984(a, b, b, g_arm9_02181C38[0], 0, 0, 6, 0);
    o->u.w2c.w = 0;
    o->u.hh.h2e = b;
    diff = d - b;
    o->h24 = c;
    o->h26 = d;
    o->h28 = e;
    if (diff < 0) {
        diff *= -1;
        o->b34 = 1;
    } else {
        o->b34 = 0;
    }
    if (o->b34 == 0) {
        p = func_arm9_02082478(o->w20);
        o->u.hh.h2e = o->u.hh.h2e - p->h3c;
        o->h26 = o->h26 - p->h3c;
        o->h28 = o->h28 - p->h3c;
        T.w = 0;
        T.h.hi = c;
        sub_0203d14c(o->w20, o->u.w2c, T);
    }
    i = 0;
    D.w = 0;
    do {
        W.w = 0;
        W.h.hi = i * i;
        D.w += W.w / 16;
        t = D.h.hi;
        if (diff <= t) {
            if (o->b34 != 0) {
                t = -t;
            } else {
                t = t + p->h3c;
            }
            o->u.hh.h2e = d - t;
            break;
        }
        i = i - 1;
    } while (i >= -30000);
    o->w30 = i;
    o->b35 = f;
    o->h36 = 0;
    return g_arm9_02181C50[slot];
}
