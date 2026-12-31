#include "types.h"
#include "arm9_bb.h"

typedef struct {
    u8 pad0[0x1c];
    u16 h1c;
    u8 pad1e[2];
    u16 h20;
    u16 h22;
    u16 h24;
    u16 h26;
    s16 h28;
    s16 h2a;
    u8 *p2c;
    u8 pad30[4];
    u8 *p34;
    u8 *p38;
    u16 h3c;
    u16 h3e;
    s16 h40;
    u16 h42;
    u16 h44;
    s16 h46;
    u16 h48;
    u16 h4a;
    s16 h4c;
    u16 h4e;
    u16 h50;
    u16 h52;
    s16 h54;
    u8 b56;
    u8 b57;
    u8 b58;
    u8 b59;
    u8 b5a;
    u8 b5b;
} S02074E6C;

typedef struct {
    u8 pad0[0x1c];
    u8 *p1c;
    u8 pad20[4];
    u8 *p24;
    u8 pad28[8];
    u8 *p30;
    u8 pad34[0x10];
    u32 w44;
} G02180F84;

extern u8 g_02180F84[];
extern u8 g_02180FB4[];
extern u8 *sub_0208245c(void);
extern void func_arm9_020823D8(u8 *);
extern void sub_0207df58(u8 *, u8 *, s32);
extern void sub_02074720(u8 *, u8 *);
extern void sub_02007938(u8 *, u8 *);
extern void sub_020c7a10(u8 *, u8 *);
extern void sub_02074b08(void);
extern void sub_0200aa98(u8 *);
extern void sub_0207d958(s32, u8 *, s32, s32);
extern void sub_02074d00(u16, u16, s32);
extern void sub_02074dc8(u16, u16, u16, s32);
extern void sub_02074d94(u16, u16, s32);
extern void sub_020748c8(void);
extern void sub_02074d60(u16, u16, s32);
extern u8 g_02126C7C[];
extern u8 g_02180FBC[];

#define GG ((G02180F84 *)g_02180F84)

static inline u32 bit0(u32 v)
{
    if (v & 1) {
        return 1;
    }
    return 0;
}

void func_arm9_02074E6C(void)
{
    S02074E6C *o;
    u8 buf[0x20];
    u8 *q;
    s32 st;

    o = (S02074E6C *)sub_0208245c();
    st = o->h1c;
    switch (st) {
    case 0xff:
        sub_02074b08();
        o->h1c = 0;
        return;
    case 0:
        o->b5b = 0;
        if (o->b56 != 0) {
            func_arm9_020823D8((u8 *)o);
            return;
        }
        o->p34 = GG->p1c + 0xc400;
        sub_0207df58(buf, g_02126C7C, *(s32 *)(o->p2c + o->h24 * 12));
        sub_02074720(o->p34, buf);
        o->h1c = o->h1c + 1;
        return;
    case 1:
        o->p38 = GG->p1c;
        o->h1c = o->h1c + 1;
        return;
    case 2:
        if (bit0(GG->w44)) {
            return;
        }
        sub_0200aa98(g_02180FBC);
        sub_02007938(o->p34, o->p38);
        GG->p24 = o->p38;
        o->h1c = o->h1c + 1;
        return;
    case 3:
    sub_020c7a10(GG->p24, g_02180FB4);
    q = GG->p30;
    if (q != 0) {
        sub_0207d958(0, q, 0, *(s32 *)(q + 0x10));
    }
    o->h24 = o->h24 + 1;
    if (o->b57 != 0) {
        o->b57 = 0;
        sub_02074d00(o->h3c, o->h3e, o->h40);
    }
    if (o->b5a != 0) {
        o->b5a = 0;
        sub_02074dc8(o->h4e, o->h50, o->h52, o->h54);
        return;
    }
    if (o->h24 > o->h22 || o->h24 >= o->h26) {
        if (o->h28 != -1) {
            o->h2a = o->h2a + 1;
            if (o->h2a >= o->h28) {
                if (o->b59 != 0) {
                    o->b59 = 0;
                    sub_02074d94(o->h48, o->h4a, o->h4c);
                } else {
                    sub_020748c8();
                    return;
                }
            }
        }
        if (o->b58 != 0) {
            o->b58 = 0;
            sub_02074d60(o->h42, o->h44, o->h46);
        }
        o->h24 = o->h20;
        o->b5b = 1;
    }
    o->h1c = 0;
        break;
    }
}
