#include "types.h"
#include "arm9_aa.h"

typedef struct {
    u8 b0;
    u8 pad1[3];
    s32 w4;
    u32 w8;
    s32 wc;
    s32 w10;
    u32 w14;
    s32 w18;
    s32 w1c;
    u8 pad20[0xc];
    s32 w2c;
} Src20DC5D0;

typedef struct {
    u8 b0;
    u8 b1;
    u8 b2;
    u8 pad3;
    s32 w4;
    s32 w8;
    s32 wc;
    s32 w10;
    s32 w14;
} Dst20DC5D0;

extern Src20DC5D0 *g_arm9_021FA878;
extern void sub_020dd0f8(void *, void *);
extern void sub_02007528(void *, s32, s32);
extern void sub_020075bc(s32, void *, s32);
extern void sub_020dc4a4(void);

static inline s32 Chk20DC5D0(Src20DC5D0 *p)
{
    s32 q = 1;
    if (p == 0) {
        q = 0;
    }
    return q;
}

s32 func_arm9_020DC5D0(Dst20DC5D0 *d, s32 a, s32 b)
{
    s32 r;
    s32 f;
    Src20DC5D0 *s;
    u32 v;
    u32 ok;

    r = 1;
    s = g_arm9_021FA878;
    f = 0;
    ok = (s != 0);
    if (!ok) {
        return 0;
    }
    d->b1 = a;
    if (b != 0) {
        sub_020dd0f8((void *)b, (u8 *)d + 0x20);
    }
    if (g_arm9_021FA878->w2c != 0) {
        f = 1;
    }
    if (s->w4 == -1) {
        d->b0 = g_arm9_021FA878->b0;
        d->w4 = -1;
        d->wc = 0;
        d->w8 = 0;
        sub_02007528((u8 *)d + 0x30, 0, 0x40);
        d->b2 = f;
        r = 0;
    } else {
        s->w18 = s->w18 + 1;
        d->b0 = g_arm9_021FA878->b0;
        d->w4 = s->w4;
        d->wc = s->w10;
        d->w8 = s->wc;
        d->w10 = s->w8;
        sub_020075bc(s->w1c, (u8 *)d + 0x30, s->wc);
        d->b2 = f;
        d->w14 = s->w18;
        s->w1c = s->w1c + s->wc;
        s->w10 = s->w10 + s->wc;
        v = s->w18;
        v = v + 1;
        if (v < s->w14) {
            s->wc = 0x40;
        } else if (v == s->w14) {
            v = s->w8 & 0x3f;
            if (v == 0) {
                v = 0x40;
            }
            s->wc = v;
        } else if (v > s->w14) {
            sub_020dc4a4();
        }
    }
    return r;
}
