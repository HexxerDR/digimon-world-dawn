#include "types.h"
#include "arm9_bb.h"

typedef struct {
    s32 w0;
    s16 h4;
    s16 h6;
    u8 b8;
    u8 b9;
    u8 pada[5];
    u8 bf;
    s32 w10;
} O020CA5F8;

typedef struct {
    u8 pad0[4];
    u8 b4;
    u8 pad5;
    s16 h6;
    s16 h8;
    u8 pada[2];
    s16 hc;
    u8 pade[10];
} T020CA5F8;

extern T020CA5F8 g_arm9_0211BE44[] __attribute__((aligned(4)));
extern u8 g_020F0DAC[];
extern s32 sub_020ccba0(s32);
extern s32 func_arm9_0202EAFC(s16);
extern void sub_020cfd94(s32, s32);
extern void sub_020cfd04(s32, s32);
extern s32 sub_020cce24(s32);
extern void sub_020cfc44(s32, s32, s32, s32);
extern void sub_0204fe74(u8, s32, s32, s32, s32, s32);
extern void sub_0204ff40(u8);
extern void sub_0207ad14(s32);
extern void *sub_0203d714(void *, s32);
extern void sub_02051724(u8, s32, s32, s32, s32, void *, s32, s32, s32);
extern s32 sub_0207aaa8(u16, s32, s32, u16, u16);
extern void sub_0207c078(s32, s32, s32);
extern void sub_0207d298(s32, u16);
extern void sub_0207d358(s32, u16);

void func_arm9_020CA5F8(O020CA5F8 *o)
{
    s32 i;
    s16 k;
    s32 s;
    s32 t;
    void *p;
    T020CA5F8 *e;
    T020CA5F8 *e2;

    if (sub_020ccba0(0) == 1 || o->h6 == o->h4) {
        return;
    }
    if (o->h4 < 0 || o->h4 >= 0x15) {
        o->h4 = -1;
    }
    k = o->h4;
    e = &g_arm9_0211BE44[k];
    if (func_arm9_0202EAFC(e->hc) != 0) {
        o->b9 = 0;
    } else {
        o->b9 = 1;
    }
    if (o->h4 >= 0 && o->h4 < 0x15) {
        e = &g_arm9_0211BE44[o->h4];
        o->b8 = e->b4;
    }
    if (o->h4 == -1) {
        sub_020cfd94(o->w10, 2);
        for (i = 0; i < 8; i++) {
            sub_020cfc44(o->w10, i + 3, sub_020cce24(-1), -1);
        }
        sub_0204fe74(o->bf, -1, -1, -1, -1, 0xffff);
        sub_0204ff40(o->bf);
        if (o->w0 >= 0) {
            sub_0207ad14(o->w0);
            o->w0 = -1;
        }
    } else {
        if (o->b9 == 0) {
            sub_020cfd94(o->w10, 2);
        } else {
            sub_020cfd04(o->w10, 2);
        }
        for (i = 0; i < 8; i++) {
            if (o->b8 & (1 << i)) {
                sub_020cfc44(o->w10, i + 3, sub_020cce24(i), -1);
            } else {
                sub_020cfc44(o->w10, i + 3, sub_020cce24(-1), -1);
            }
        }
        k = o->h4;
        e2 = &g_arm9_0211BE44[k];
        p = sub_0203d714(g_020F0DAC, e2->h8);
        sub_02051724(o->bf, 0, 0, 0xe, 2, p, 0, 0, 0x84);
        s = g_arm9_0211BE44[o->h4].h6;
        if (s != g_arm9_0211BE44[o->h6].h6) {
            if (o->w0 >= 0) {
                sub_0207ad14(o->w0);
                o->w0 = -1;
            }
            if (s >= 0) {
                t = sub_0207aaa8(s, 0x88, 0x38, 0, 0);
                o->w0 = t;
                sub_0207c078(t, 0, -1);
                sub_0207d298(o->w0, 0);
                sub_0207d358(o->w0, 4);
            }
        }
    }
    o->h6 = o->h4;
}
