#include "types.h"
#include "arm9_d.h"

typedef struct {
    u8 b0;
    u8 pad1;
    s16 h2;
    s16 h4;
    s16 h6;
    s16 h8;
    u8 pada[2];
    s32 w_c;
    s16 h10;
    s16 h12;
    s16 h14;
    s16 h16;
    u8 pad18[10];
    s16 h22;
    s16 h24;
    s16 h26;
    s16 h28;
    s16 h2a;
    u8 b2c;
} Cfg0204DE68;

typedef struct {
    u8 pad0[2];
    s8 b2;
    u8 pad3[5];
    u16 h8;
} A0204DE68;

typedef struct {
    u8 pad0[2];
    s16 h2;
    s16 h4;
} B0204DE68;

typedef struct {
    u8 pad0[0xe];
    s16 h0e;
    s16 h10;
    u8 pad12[0x1c];
    u8 b2e;
} C0204DE68;

extern void *sub_0204fbdc(u8);
extern s32 sub_0202e4a0(s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 sub_0203bfac(s16);
extern void sub_02051724(u8, s32, s16, s32, s32, s32, s32, s32, s32);
extern void sub_02069768(s32, void *);
extern s32 sub_020306dc(s32);
extern B0204DE68 *sub_0208020c(u16);
extern void sub_021fc7d0(u16, s32, s32, s32, s32, s32, s32, s32, s32);
extern void sub_021fec18(s32, s32, s32);
extern void sub_021fd8f4(s32, s32, s32);

void func_arm9_0204DE68(u8 a, u8 b, u8 *c)
{
    Cfg0204DE68 cfg;
    A0204DE68 *p;
    C0204DE68 *q;
    B0204DE68 *r;
    u16 id;

    p = sub_0204fbdc(a);
    q = sub_0204fbdc(b);
    q->b2e = sub_0202e4a0(0x1e5, q->h0e << 3, q->h10 << 3, 0, 0, 0, 0, 0);
    sub_02051724(b, 9, 2, 0x14, 4, sub_0203bfac(6), 0, 2, 0x80);
    cfg.b0 = a;
    cfg.h2 = 1;
    cfg.h4 = 5;
    cfg.h6 = 1;
    cfg.h8 = 1;
    cfg.w_c = (s32)c;
    cfg.h10 = 1;
    cfg.h12 = 2;
    cfg.h14 = 3;
    cfg.h16 = 5;
    cfg.h22 = 1;
    cfg.h24 = p->b2;
    cfg.h26 = p->h8;
    cfg.h28 = 2;
    cfg.h2a = 0;
    cfg.b2c = 1;
    sub_02069768(0, &cfg);
    id = sub_020306dc(*(s32 *)(c + 4));
    r = sub_0208020c(id);
    sub_021fc7d0(id, r->h2 + 0xc0, r->h4 + r->h4 / 2 + 0xa0, 0, 0, 0, 0, 0, 0);
    sub_021fec18(0, 3, 0);
    sub_021fd8f4(0, 0x10, 0);
}
