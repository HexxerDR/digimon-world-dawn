#include "types.h"
#include "arm9_d.h"

typedef struct { s16 x; s16 y; } Pt020E5064;

typedef struct {
    u8 pad0[0x39];
    u8 b39;
    s8 b3a;
    u8 pad3b;
    s32 w3c;
    u8 pad40[8];
    s32 w48;
    s32 w4c;
} O020E5064;

extern s32 func_0228CC28(void);
extern void func_0228CEE0(Pt020E5064 *);
extern void sub_0204fbf8(u8, s16, s16);
extern void sub_0207c3c8(s32, s32, s32);
extern s32 sub_0208113c(void);
extern s32 sub_0208114c(void);
extern u32 sub_0208118c(void);
extern u32 sub_0208119c(void);
extern s32 sub_0202c064(u16, s16, s16);
extern u32 sub_02080abc(void);
extern void sub_0204bfa4(s32);
extern s32 sub_020cccd4(s32);
extern void func_02286030(s32);
extern s32 sub_020e5ad0(O020E5064 *, s32);

s32 func_arm9_020E5064(O020E5064 *o)
{
    Pt020E5064 pt;
    s32 a;
    s32 b;
    s32 c;
    s32 cur;
    u32 u;
    u16 *pp;

    a = 0;
    b = 0;
    c = 0;
    pp = (u16 *)&pt;
    pp[0] = 0;
    pp[1] = 0;
    cur = func_0228CC28();
    func_0228CEE0(&pt);
    if (pt.y < 0x30 && o->b3a != 1) {
        sub_0204fbf8(o->b39, 0, 0x13);
        if (o->w3c >= 0) {
            sub_0207c3c8(o->w3c, 0x100, 0x28);
        }
        o->b3a = 1;
    } else if (pt.y > 0x90 && o->b3a != 0) {
        sub_0204fbf8(o->b39, 0, 1);
        if (o->w3c >= 0) {
            sub_0207c3c8(o->w3c, 0x100, 0xc0);
        }
        o->b3a = 0;
    }
    if (sub_0208113c() != 0) {
        if (sub_0208114c() != 0) {
            u = sub_0208118c();
            if (sub_0202c064(o->w3c, u, sub_0208119c()) != 0) {
                a = 1;
            } else if (cur >= 0 && cur == o->w4c) {
                b = 1;
            }
        }
    } else {
        if ((sub_02080abc() & 0x400) != 0) {
            a = 1;
        }
        if ((sub_02080abc() & 1) != 0) {
            if (cur >= 0 && cur == o->w4c) {
                b = 1;
            }
        }
    }
    if (a != 0) {
        sub_0204bfa4(1);
        c = 2;
    }
    if (b != 0) {
        sub_0204bfa4(1);
        c = 1;
    }
    if ((sub_020cccd4(7) == 0 || c != 0) && o->w48 != cur) {
        if (cur == -1) {
            func_02286030(0);
        } else {
            func_02286030(sub_020e5ad0(o, cur));
        }
        o->w48 = cur;
    }
    o->w4c = cur;
    return c;
}
