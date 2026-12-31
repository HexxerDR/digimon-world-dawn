#include "types.h"
#include "ov07_oc.h"

typedef struct {
    u8 pad0[0x63];
    s8 b63;
    u8 pad1[0x66 - 0x64];
    s16 h66;
    u8 pad2[0x7c - 0x68];
    u16 h7c;
} Obj022A0014;

extern struct {
    u8 pad0[0x10];
    u16 *tbl;
} g_022A4880;

s32 sub_02030698(u16);
void sub_0206143c(u16, s32, s32, s32, u16);
void sub_02066e84(s32, s32);
void sub_0206486c(s32, s32, s32, s16, s16);
void *sub_02062370(s32);
s32 sub_02065048(s32);
void sub_02066c44(s32);
void sub_02062b9c(void *, s32);
void sub_020650a4(s32);
void sub_02066c24(s32);
void sub_02061d5c(u16);

void func_ov07_022A0014(Obj022A0014 *o)
{
    void *s;
    switch (o->h7c) {
    case 0:
        break;
    case 1:
        if ((u16)(g_022A4880.tbl[o->h66 + o->b63] + 2) <= 1) {
            o->h7c = 0;
            return;
        }
        o->h7c = o->h7c + 1;
        sub_0206143c(sub_02030698(g_022A4880.tbl[o->h66 + o->b63]), -0x20, 0x38, 0x10, 0);
        sub_02066e84(0, 0);
        sub_0206486c(0, 0, 0xe0, 0x38, 2);
        break;
    case 2:
        if (sub_02062370(0) == 0) {
            o->h7c = 0;
            return;
        }
        if (sub_02065048(0) == 0) {
            return;
        }
        o->h7c = o->h7c + 1;
        break;
    case 3:
        s = sub_02062370(0);
        if (s == 0) {
            o->h7c = 0;
            return;
        }
        sub_02066c44(0);
        sub_02062b9c(s, 0x11);
        o->h7c = 0;
        break;
    case 0x3e9:
        sub_020650a4(0);
        sub_02066c24(0);
        sub_0206486c(0, 0, -0x20, 0x38, 3);
        o->h7c = o->h7c + 1;
        break;
    case 0x3ea:
        if (sub_02062370(0) == 0) {
            o->h7c = 0;
            return;
        }
        if (sub_02065048(0) == 0) {
            return;
        }
        o->h7c = o->h7c + 1;
        break;
    case 0x3eb:
        sub_02061d5c(0);
        o->h7c = 0;
        break;
    }
}
