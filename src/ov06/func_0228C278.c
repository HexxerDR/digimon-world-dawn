#include "types.h"

typedef struct { u8 x, y, w, h; } B4;
typedef struct {
    u8 pad0[0x24]; u32 f24; u8 pad28; u8 f29; u8 pad2a[0x2e];
    s32 f58; s32 f5c; s32 f60; s32 f64;
} O0228C278;

extern const B4 g_02297e3c[5];

extern void sub_0204a8e0(u8, s32, s32, s32, s32, s32);
extern void sub_0204a984(u8, s32, s32, s32, s32, s32);
extern void sub_020d0f7c(s32, s32);
extern s32 sub_020d2b48(void *, s32, s32, B4, s32);
extern s32 sub_020cdf4c(s32, s32);
extern u16 *sub_0204a05c(s32);
extern s32 sub_020ce180(s32, s32, s32, u16 *);
extern s32 sub_020ce3c0(s32, s32, u16 *);
extern void sub_0203dbac(s16, s32, s32);
extern s32 sub_020cd5f4(s32);
extern s32 sub_020cdad8(s32);
extern s32 sub_020cd5a0(s32);
extern s32 sub_020cd524(s32);
extern u16 *sub_0203da18(s32, void *, s32);
extern s32 sub_020d2c94(void *, s32, B4, s32);
extern s32 sub_0203deb4(u16);
extern u16 *sub_0203c5e8(s32);
extern u16 *sub_020cd308(s32);
extern s32 sub_020cd5dc(s32);
extern u16 *sub_0203d86c(s32, s32, void *, s32);
extern s32 sub_020cda84(s32, s32);
extern s32 sub_020cda6c(s32);
extern s32 sub_020cd588(s32);
extern s32 sub_020ccfbc(s32);
extern s32 sub_020d0f38(s32, u16, s16, s16, u16, u16);
extern void sub_020d10c4(s32, s32, s32);
extern void sub_020d10a0(s32, s32, s32);

void func_ov06_0228C278(O0228C278 *o)
{
    s32 bottom;
    s32 value4;
    s32 value5;
    s32 value6;
    s32 mode;
    s32 line;
    s32 i;
    s32 msg;
    s32 num;
    s32 a;
    s32 b;
    u16 *buf;
    u16 *p;

    bottom = (o->f24 & 1) ? 1 : 0;
    if (bottom) {
        mode = 0;
        sub_0204a8e0(o->f29, 0, 0, 0x20, 0x18, 0);
    } else {
        mode = 1;
        sub_0204a984(o->f29, 0, 0, 0x20, 0x18, 0);
    }
    mode |= 2;
    if (o->f64 >= 0) {
        sub_020d0f7c(bottom, o->f64);
        o->f64 = -1;
    }
    if (o->f58 != 0) {
        u16 title[7] = { 0xea, 0xeb, 0xec, 0xed, 0xee, 0xef, 0xf0 };
        u16 text[8];
        u16 left[8];
        u16 right[8];
        B4 pos;

        line = sub_020d2b48(title, 7, mode & ~2, g_02297e3c[0], 0);

        pos = g_02297e3c[1];
        value4 = sub_020cdf4c(o->f58, o->f60);
        buf = sub_0204a05c(0x20);
        value5 = sub_020ce180(o->f58, o->f5c, o->f60, buf);
        value6 = sub_020ce3c0(o->f58, o->f60, buf);
        sub_0203dbac(0, 1, 1);
        mode |= 8;
        for (i = 0; i < 7; i++) {
            num = -1;
            switch (i) {
            case 0:
                sub_0203dbac(0, sub_020cd5f4(o->f58), 1);
                msg = 0xf1;
                break;
            case 1:
                sub_0203dbac(7, sub_020cdad8(o->f58), 1);
                msg = 0xf2;
                break;
            case 2:
                sub_0203dbac(0, sub_020cd5a0(o->f58), 2);
                msg = 0xf7;
                break;
            case 3:
                sub_0203dbac(0, sub_020cd524(o->f58), 2);
                msg = 0xf7;
                break;
            case 4:
                sub_0203dbac(0, value4, 5);
                msg = 0xf5;
                break;
            case 5:
                sub_0203dbac(0, value5, 3);
                msg = 0xf6;
                break;
            case 6:
                num = value6;
                break;
            }
            if (num >= 0) {
                p = sub_0203da18(num, text, 0);
                *p = 0xffff;
                line = sub_020d2c94(text, mode, pos, line);
            } else {
                line = sub_020d2c94(sub_0203c5e8(sub_0203deb4(msg)), mode, pos, line);
            }
            pos.y += pos.h;
        }
        mode &= ~8;

        line = sub_020d2c94(sub_020cd308(o->f58), (mode | 4) & ~2, g_02297e3c[4], line);

        a = sub_020cd5f4(o->f58);
        b = sub_020cd5dc(o->f58);
        p = sub_0203d86c(a, 1, left, 0);
        *p++ = 0xb;
        p = sub_0203d86c(b, 1, p, 0);
        *p = 0xffff;
        line = sub_020d2c94(left, mode, g_02297e3c[2], line);

        a = sub_020cda84(o->f58, o->f60);
        b = sub_020cda6c(o->f58);
        p = sub_0203d86c(a, 2, right, 0);
        *p++ = 0xb;
        p = sub_0203d86c(b, 2, p, 0);
        *p = 0xffff;
        sub_020d2c94(right, mode, g_02297e3c[3], line);

        o->f64 = sub_020d0f38(bottom, sub_020ccfbc(sub_020cd588(o->f58)), 0xc, 0x1c, 0, 0);
        sub_020d10c4(bottom, o->f64, 1);
        sub_020d10a0(bottom, o->f64, 1);
    }
}

