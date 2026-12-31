#include "types.h"
#include "ov06_v.h"

typedef struct { u16 a, b, c, d; } Q0229298C;
typedef struct { u8 pad0[0x30]; Q0229298C q; } G0229298C;
typedef struct { u8 pad0[4]; u16 f4; u8 pad6[10]; u32 f10; u8 pad14[4]; } E0229298C;
typedef struct { u8 pad0[0x30]; s32 f30; u8 pad34[4]; s8 f38; u8 pad39; u8 f3a; u8 pad3b[9]; s16 f44; u8 pad46[6]; E0229298C *f4c; } S0229298C;
extern G0229298C g_02297e80;
extern u8 g_021393dc[] __attribute__((aligned(4)));
extern u16 *sub_0204a05c(s32);
extern u32 sub_020cda84(s32, void *);
extern u32 sub_020cda6c(s32);
extern s32 sub_020ce964(s32);
extern void sub_0204ffe4(u8, s8, Q0229298C, s32, s32);
extern s32 sub_0203deb4(s32);
extern void sub_020517e8(u8, u8, u8, u8, u8, s32, u16, s32, s32, s32, u16);
extern u16 *sub_0203d86c(u32, s32, u16 *, s32);

s32 func_ov06_0229298C(S0229298C *o)
{
    u16 *buf;
    u16 off;
    u16 color;
    u32 a;
    u32 b;
    s32 m;
    s32 ofs;
    u8 *list;
    u32 equipped;
    u16 *p;

    buf = sub_0204a05c(0x20);
    off = 0;
    if (o->f30 == 0) {
        return off;
    }
    a = sub_020cda84(o->f30, g_021393dc);
    b = sub_020cda6c(o->f30);
    ofs = o->f44 * sizeof(E0229298C);
    list = (u8 *)o->f4c;
    equipped = ((E0229298C *)(list + ofs))->f10;
    if (equipped == 0) {
        m = 1;
    } else if (equipped == o->f30) {
        m = 2;
    } else {
        m = 0;
    }
    if (m == 1) {
        a = a + sub_020ce964(((E0229298C *)(list + ofs))->f4);
    } else if (m == 2) {
        a = a - sub_020ce964(((E0229298C *)(list + ofs))->f4);
    }
    sub_0204ffe4(o->f3a, o->f38, g_02297e80.q, 1, 2);
    sub_020517e8(o->f3a, 2, 2, 7, 2, sub_0203deb4(0x150), 0, 0xb, 3, 2, 0x80);
    off = off + 0xe;
    p = sub_0203d86c(a, 2, buf, 0);
    *p = 0xffff;
    color = 0x80;
    if (m == 1) {
        if (a > b) {
            color = 0x20;
        }
    } else if (m == 2) {
        if (a < b) {
            color = 0x400;
        }
    }
    sub_020517e8(o->f3a, 0xa, 2, 2, 2, (s32)buf, off, 0xb, 3, 2, color | 2);
    *buf = 0xb;
    p = sub_0203d86c(b, 2, buf + 1, 0);
    *p = 0xffff;
    sub_020517e8(o->f3a, 0xc, 2, 3, 2, (s32)buf, off + 4, 0xb, 3, 2, 0x82);
    if (m == 1) {
        return (a > b) ? 2 : 1;
    }
    return 0;
}
