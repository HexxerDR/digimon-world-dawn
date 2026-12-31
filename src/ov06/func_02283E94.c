#include "types.h"
#include "ov06_v.h"

typedef struct { u32 pad0; u16 *p; u32 pad8; u32 padc; } T02283E94;
typedef struct {
    u8 pad0[0x1d]; u8 f1d; u8 f1e; u8 pad1f[0x51]; s16 f70; s16 f72; u8 pad74[0xa8]; u32 f11c;
} M02283E94;
extern s32 sub_0202e58c(s32);
extern M02283E94 *sub_02032ae4(s32);
extern s32 sub_02082090(s32);
extern s32 sub_020cdf4c(s32, void *);
extern s32 sub_020ce040(s32, void *, void *, void *);
extern void sub_02033f00(s32 *, s32 *, s32);
extern void sub_0203dbac(s16, s32, s32);
extern s32 sub_02033064(void);
extern s32 sub_02032540(M02283E94 *);
extern s32 sub_0203d720(s16);
extern void sub_0203db84(s16, s32);
extern T02283E94 g_0229663c[];
extern u8 g_021393dc[];
extern u8 g_02135a50[];

s32 func_ov06_02283E94(s32 a, s32 b)
{
    s32 h;
    M02283E94 *m;
    T02283E94 *t;
    u32 pct;
    s32 i;
    s32 r;
    s32 z;
    s32 x;
    s32 y;
    u8 b1[0x14];
    u8 b2[0x14];
    h = sub_0202e58c(a);
    m = sub_02032ae4(b);
    t = &g_0229663c[m->f1d];
    pct = (u16)(sub_02082090(t->p[10] * 100) / 100);
    i = 0;
    do {
        if (pct < t->p[i]) {
            break;
        }
        i++;
    } while (1);
    if ((u32)(i - 7) <= 2 && (m->f11c & 0x400) != 0) {
        i = 0;
    }
    switch (i) {
    case 1:
        if (m->f70 < 0x32) {
            r = 0x10;
        } else if (m->f70 < 0x5a) {
            r = 0x11;
        } else {
            r = 0x12;
        }
        break;
    case 2:
        r = m->f72;
        if (r == 0) {
            r = 0x13;
        } else if ((u16)(s16)(r - 1) <= 1) {
            r = 0x14;
        } else if ((u16)(s16)(r - 3) <= 1) {
            r = 0x15;
        } else {
            r = 0x16;
        }
        break;
    case 3:
        r = sub_020cdf4c(h, g_021393dc);
        z = sub_020ce040(h, g_02135a50, b1, b2);
        if (z == 0) {
            r = (s16)(sub_02082090(0x640) / 100);
        } else if (r == z) {
            r = 0x18;
        } else if (r <= z / 2) {
            r = 0x17;
        } else if (r >= z * 2) {
            r = 0x19;
        } else {
            r = (s16)(sub_02082090(0x640) / 100);
        }
        break;
    case 4:
        r = (s16)(sub_02082090(0x640) / 100);
        break;
    case 5:
        r = 0x20;
        sub_02033f00(&x, &y, 0);
        sub_0203dbac(0, x, 3);
        sub_0203dbac(1, y, 2);
        break;
    case 6:
        r = 0x21;
        sub_0203dbac(0, sub_02033064(), 3);
        break;
    case 7:
        r = 0x22;
        break;
    case 8:
        switch (m->f1e) {
        case 2:
            r = 0x24;
            break;
        case 3:
        case 5:
            r = 0x25;
            break;
        case 4:
            r = 0x26;
            break;
        default:
            r = 0x23;
            break;
        }
        break;
    case 9:
        r = 0x27;
        break;
    case 10:
        r = sub_02032540(m);
        if (r == 0x3a4) {
            r = (s16)(sub_02082090(0x640) / 100);
        } else if (r == -1) {
            r = 0x29;
        } else {
            sub_0203db84(0, sub_0203d720(r));
            r = 0x28;
        }
        break;
    default:
        r = (s16)(sub_02082090(0x640) / 100);
        break;
    }
    return r;
}
