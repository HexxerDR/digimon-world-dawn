#include "types.h"
#include "ov06_v.h"

typedef struct { u8 pad0[8]; u16 f8; } R0228A8B0;
typedef struct { u8 pad0[0x1c]; u32 f1c; u8 pad20[0x14]; s32 f34; u8 pad38[0x22]; u8 f5a; u8 pad5b[5]; s32 f60; } S0228A8B0;
typedef struct { u16 w[7]; } T0228A8B0;
extern T0228A8B0 g_02297dfc;
extern R0228A8B0 *sub_0204fbdc(u8);
extern void sub_0203db84(s32, s32);
extern s32 sub_020cd588(s32);
extern s32 sub_020cd50c(s32);
extern s32 sub_0203decc(u16);
extern s32 sub_0203deb4(s32);
extern void sub_02051724(u8, s32, s16, s8, s32, s32, u16, u16, u16);

void func_ov06_0228A8B0(S0228A8B0 *o, s32 idx)
{
    T0228A8B0 t;
    u16 h;
    t = g_02297dfc;
    h = sub_0204fbdc(o->f5a)->f8;
    if ((o->f1c & 0x12) != 0) {
        if ((o->f1c & 2) != 0) {
            idx = 0xde;
        } else {
            idx = 0xe9;
            if (o->f60 != 0) {
                sub_0203db84(0, o->f60);
            }
        }
    } else {
        if (idx == -1) {
            idx = 0;
        }
        idx = t.w[idx];
    }
    if (idx == 0xe1) {
        if (sub_020cd588(o->f34) == 0) {
            idx = 0xe2;
        } else {
            sub_0203db84(0, sub_0203decc(sub_020cd588(o->f34)));
        }
    }
    if (idx == 0xe3) {
        if ((o->f1c & 4) != 0) {
            if (sub_020cd50c(o->f34) == 0) {
                idx = 0xe5;
            } else {
                sub_0203db84(0, sub_0203decc(sub_020cd50c(o->f34) + 0x11));
            }
        } else {
            if (sub_020cd50c(o->f34) == 0) {
                idx = 0xe4;
            } else {
                sub_0203db84(0, sub_0203decc(sub_020cd50c(o->f34) + 0x11));
            }
        }
    }
    sub_02051724(o->f5a, 0, 0, 0xb, 10, sub_0203deb4(idx), h, 2, 0x80);
}
