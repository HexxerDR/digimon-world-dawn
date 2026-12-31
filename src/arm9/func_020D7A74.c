#include "types.h"

typedef struct {
    u8 pad0[0x1c];
    s32 state;  /* 0x1c */
    s32 w20;
    s32 w24;
    s32 w28;
    s32 w2c;
    s32 w30;
    s32 w34;
    s32 w38;
    s32 w3c;
    s32 w40;
    s32 w44;
    s32 w48;
    s32 w4c;
    s32 w50;
    s32 w54;
    u8 b58[4];
} Obj020D7A74;

typedef struct {
    u16 h[8];
} Blk020D7A74;

typedef struct {
    u8 b[4];
} Pack020D7A74;

typedef struct {
    Pack020D7A74 a;
    Pack020D7A74 b;
} G0211C074;

typedef struct {
    u8 b0;
    u8 b1;
    u8 b2[14];
    s32 w10;
    u8 pad14[0x3c];
} Rec020D7A74;

typedef struct {
    u8 pad0[0x20];
    u8 sub[0x218];   /* 0x021357E8 */
    s16 arr[1];      /* 0x02135A00 */
} G021357C8_7A74;

extern G021357C8_7A74 g_arm9_021357C8;
extern Blk020D7A74 g_arm9_0211C084;
extern G0211C074 g_arm9_0211C074;

extern Obj020D7A74 *sub_0208245c(void);
extern void sub_020d2ee8(s32, s32, s32);
extern void sub_020e7090(s32, s32);
extern void sub_020d760c(Obj020D7A74 *);
extern void sub_020cc960(s32, s32, s32);
extern void sub_020cca80(s32, s32, s32);
extern s32 sub_020ccba0(s32);
extern void sub_020d3598(s32, s32, s32, s32);
extern s32 sub_020d3618(void);
extern void sub_020dbf34(s32, s32);
extern void sub_020dc114(void *, s32);
extern s32 sub_020dc018(s32, s32);
extern void sub_020dc28c(void *);
extern void sub_020df874(void *, void *, s32);
extern void sub_020dc204(void *, s32);
extern s32 sub_020dc0d4(s32);
extern void sub_020d3ab4(u16, s32);
extern void sub_020d3ac4(s32, s32);
extern s32 sub_020d3ae4(s32);
extern void sub_020d3b34(void);
extern s32 sub_020d3b28(void);
extern void sub_020d8e5c(void);
extern void sub_020d8e94(void);
extern s32 sub_020dc960(void *);
extern void sub_020dc9b0(void *);
extern void sub_020dcf18(void *);
extern u32 sub_02080abc(void);
extern void sub_0204bfa4(s32);
extern void sub_020d2f58(void);
extern void sub_020e7100(void);
extern s32 sub_020d2f78(void);
extern s32 sub_020e7120(void);
extern void sub_020d7804(Obj020D7A74 *);
extern void sub_020cfec4(s32, s32, s32, s32);
extern void sub_020cfe24(s32, s32, s32, s32);
extern void sub_020d8a0c(Obj020D7A74 *);
extern s32 sub_0208113c(void);
extern s32 sub_0208114c(void);
extern s32 sub_0208118c(void);
extern s32 sub_0208119c(void);
extern s32 sub_020ccd2c(Pack020D7A74, s32, s32, s32);
extern s32 sub_020cfb40(s32, s32, s32, s32);
extern s32 sub_020ccbdc(s32, s32);
extern s32 sub_020dc1c8(s32, Rec020D7A74 *);
extern void sub_020d78f4(Obj020D7A74 *);
extern void sub_020d7a10(void);
extern void sub_020d7948(void);
extern s32 sub_020dc194(void);
extern void *sub_0204a05c(u32);
extern u16 *sub_020df8c8(u8 *, void *, u8);
extern void sub_0203db84(s16, void *);
extern void *sub_0203df14(u16);

void func_arm9_020D7A74(void)
{
    Obj020D7A74 *o;
    s32 v;
    u16 i;
    s32 sel;
    s32 flags;
    s32 res;
    s32 b;
    s32 a;
    s32 t;
    void *p;
    void *s;
    Blk020D7A74 tmp;
    Rec020D7A74 rec;

    o = sub_0208245c();
    o->w34 = 0;
    switch (o->state) {
    case 0:
        sub_020d2ee8(0, 0, 0);
        sub_020e7090(2, 8);
        sub_020d760c(o);
        sub_020cc960(1, 0, 4);
        sub_020cc960(0, 0, 4);
        o->state = 0x64;
        break;
    case 0x64:
        if (sub_020ccba0(0) == 1) {
            break;
        }
        if (sub_020ccba0(1) == 1) {
            break;
        }
        if (o->w38 == 5) {
            o->state = 0xc8;
            break;
        }
        sub_020d3598(0xb, 0, 6, 0);
        o->state = 0x65;
        break;
    case 0x65:
        o->w30 = sub_020d3618();
        if (o->w30 == -1) {
            break;
        }
        if (o->w30 == 1) {
            o->state = 0xc8;
        } else {
            o->state = 0x514;
        }
        break;
    case 0xc8:
        v = 0x800;
        if (o->w40 == 1) {
            v = 0x3d80;
        }
        sub_020dbf34(1, v);
        sub_020dc114(o->b58, 4);
        sub_020d3ab4(0x2d, 1);
        o->state = 0xc9;
        break;
    case 0xc9:
        v = sub_020d3ae4(1);
        if (v == -1) {
            break;
        }
        sub_020d3b34();
        if (v == 1) {
            o->state = 0x514;
            break;
        }
        sub_020d8e5c();
        o->state = 0x1f4;
        break;
    case 0x1f4:
        sub_020dc018(1, o->w40);
        sub_020dc28c(g_arm9_021357C8.sub);
        tmp = g_arm9_0211C084;
        i = 0;
        while (g_arm9_021357C8.arr[i] != -1) {
            i++;
        }
        sub_020df874(g_arm9_021357C8.arr, &tmp, i);
        sub_020dc204(&tmp, i);
        sub_020dc018(3, 0);
        sub_020d7804(o);
        o->w50 = 0;
        sub_020cfec4(o->w48, 3, (o->w50 << 4) + 0x40, 0);
        o->state = 0x1f5;
        break;
    case 0x1f5:
        sub_020d8a0c(o);
        flags = 0;
        if (sub_0208113c() != 0) {
            a = sub_0208118c();
            b = sub_0208119c();
            res = sub_020ccd2c(g_arm9_0211C074.b, 4, a, b);
            sel = o->w50;
            if (res >= 0 && res <= 3) {
                sel = res;
            } else if (sub_020cfb40(o->w48, 2, a, b) != -1) {
                res = 4;
                sel = res;
            }
            if (sub_0208114c() != 0) {
                if (sub_020cfb40(o->w48, 1, a, b) != -1) {
                    flags |= 2;
                } else if (o->w50 == sel && res != -1) {
                    flags |= 1;
                }
            }
        } else {
            sel = o->w50;
            if (sub_020ccbdc(0x40, sel == 0) != 0) {
                sel = (o->w50 + 4) % 5;
            } else if (sub_020ccbdc(0x80, o->w50 == 4) != 0) {
                sel = (o->w50 + 6) % 5;
            } else if ((sub_02080abc() & 0x10) && o->w50 != 4) {
                sel = 4;
            } else if ((sub_02080abc() & 0x20) && o->w50 == 4) {
                sel = 3;
            } else if (sub_02080abc() & 2) {
                flags |= 2;
            } else if (sub_02080abc() & 1) {
                flags |= 1;
            }
        }
        if (sel != o->w50) {
            if (sel >= 0 && sel <= 3) {
                sub_020cfe24(o->w48, 3, 0x20, 1);
                sub_020cfec4(o->w48, 3, (sel << 4) + 0x40, 1);
            } else {
                sub_020cfe24(o->w48, 3, 0xa8, 1);
                sub_020cfec4(o->w48, 3, 0xa8, 1);
            }
            sub_0204bfa4(0);
            o->w50 = sel;
        }
        if (flags & 1) {
            if (o->w50 == 4) {
                flags = (flags & ~1) | 4;
            }
        }
        if ((flags & 1) && o->w50 >= 0 && o->w50 <= 3) {
            if (sub_020dc1c8(o->w50, 0) == 1) {
                if (sub_020dc018(5, o->w50) == 1) {
                    sub_0204bfa4(1);
                    sub_020d78f4(o);
                    o->state = 0x1fe;
                    break;
                }
            } else {
                sub_0204bfa4(4);
            }
        }
        if (flags & 2) {
            sub_0204bfa4(3);
            sub_020d78f4(o);
            sub_020dc018(4, 0);
            o->state = 0x1f6;
            break;
        }
        if (flags & 4) {
            sub_0204bfa4(1);
            sub_020d78f4(o);
            sub_020dc018(4, 0);
            o->state = 0x1f7;
        }
        break;
    case 0x1f6:
        if (sub_020dc0d4(0) != 0) {
            o->state = 0x514;
        }
        break;
    case 0x1f7:
        if (sub_020dc0d4(0) != 0) {
            o->state = 0x2bc;
        }
        break;
    case 0x1fe:
        sub_020d3ab4(0x2e, -1);
        o->state = 0x1ff;
        break;
    case 0x1ff:
        if (sub_020dc0d4(4) != 0) {
            sub_020d3b34();
            sub_020dc018(4, 0);
            o->state = 0x203;
            break;
        }
        if (sub_020dc0d4(5) == 0) {
            break;
        }
        sub_020d3b34();
        sub_020cca80(1, 0, 4);
        sub_020cca80(0, 0, 4);
        o->state = 0x208;
        break;
    case 0x200:
        if (sub_020dc0d4(0) != 0) {
            o->state = 0x1f4;
        }
        break;
    case 0x203:
        sub_020d3ab4(0x39, -1);
        o->state = 0x204;
        break;
    case 0x204:
        if (sub_020d3ae4(0) == -1) {
            break;
        }
        sub_020d3b34();
        o->state = 0x200;
        break;
    case 0x208:
        if (sub_020ccba0(0) == 1) {
            break;
        }
        if (sub_020ccba0(1) == 1) {
            break;
        }
        sub_020d2f58();
        sub_020e7100();
        o->state = 0x209;
        break;
    case 0x209:
        if (sub_020d2f78() == 0) {
            break;
        }
        if (sub_020e7120() == 0) {
            break;
        }
        sub_020d7a10();
        o->w28 = 1;
        o->w34 = 1;
        o->state = 0x3e8;
        break;
    case 0x2bc:
        sub_020dc018(1, o->w40);
        sub_020dc018(2, 0);
        sub_020d3ab4(0x30, -1);
        o->state = 0x2bd;
        break;
    case 0x2bd:
        if (sub_02080abc() & 2) {
            sub_0204bfa4(3);
            sub_020d3b34();
            sub_020dc018(4, 0);
            o->state = 0x2be;
            break;
        }
        if (sub_020dc194() > 0) {
            sub_0204bfa4(0x14);
            sub_020d3b34();
            o->state = 0x2c6;
        }
        break;
    case 0x2be:
        if (sub_020dc0d4(0) != 0) {
            o->state = 0x1f4;
        }
        break;
    case 0x2c6:
        if (sub_020dc1c8(0, &rec) == 0) {
            sub_020dc018(4, 0);
            o->state = 0x2be;
            break;
        }
        if (rec.b1 == 0) {
            break;
        }
        p = sub_0204a05c(0x18);
        *sub_020df8c8(rec.b2, p, rec.b1) = 0xffff;
        sub_0203db84(0, p);
        t = rec.b0 & 0xf;
        if (t == 0) {
            s = sub_0203df14(0x3a);
        } else if (t == 1) {
            s = sub_0203df14(0x3b);
        } else {
            s = sub_0203df14(0x3c);
        }
        sub_0203db84(1, s);
        sub_020d3ac4(0x31, 0);
        o->state = 0x2c7;
        break;
    case 0x2c7:
        v = sub_020d3ae4(1);
        if (sub_020dc194() == 0) {
            v = -2;
        }
        if (v == -1) {
            break;
        }
        sub_020d3b34();
        if (v == 1) {
            sub_020dc018(4, 0);
            o->state = 0x1f7;
            break;
        }
        if (v == -2) {
            sub_020dc018(4, 0);
            o->state = 0x2cb;
            break;
        }
        sub_020cca80(1, 0, 4);
        sub_020cca80(0, 0, 4);
        o->state = 0x2c8;
        break;
    case 0x2c8:
        if (sub_020ccba0(0) == 1) {
            break;
        }
        if (sub_020ccba0(1) == 1) {
            break;
        }
        sub_020d2f58();
        sub_020e7100();
        o->state = 0x2c9;
        break;
    case 0x2c9:
        if (sub_020d2f78() == 0) {
            break;
        }
        if (sub_020e7120() == 0) {
            break;
        }
        sub_020d7a10();
        sub_020dc018(5, 0);
        o->w28 = 1;
        o->w34 = 1;
        o->state = 0x3e8;
        break;
    case 0x2cb:
        sub_020d3ab4(0x39, -1);
        o->state = 0x2cc;
        break;
    case 0x2cc:
        if (sub_020d3ae4(0) == -1) {
            break;
        }
        sub_020d3b34();
        o->state = 0x1f7;
        break;
    case 0x3e8:
        if (o->w2c == 0) {
            break;
        }
        o->w28 = 0;
        sub_020d7948();
        sub_020d8e5c();
        sub_020d2ee8(0, 0, 0);
        sub_020e7090(2, 8);
        sub_020d760c(o);
        sub_020cc960(1, 0, 4);
        sub_020cc960(0, 0, 4);
        o->state = 0x3e9;
        break;
    case 0x3e9:
        if (sub_020ccba0(0) == 1) {
            break;
        }
        if (sub_020ccba0(1) != 1) {
            o->state = 0x44c;
        }
        break;
    case 0x44c:
        sub_020d3ab4(0x32, -1);
        o->state = 0x44d;
        break;
    case 0x44d:
        if (sub_020d3b28() == 1) {
            break;
        }
        sub_020dc018(4, 0);
        o->w54 = 0x1e;
        o->state = 0x44e;
        break;
    case 0x44e:
        if (o->w54 > 0) {
            o->w54--;
            break;
        }
        if (sub_020dc0d4(0) == 0) {
            break;
        }
        sub_020d3b34();
        o->state = 0x514;
        break;
    case 0x4b0:
        if (o->w28 == 0) {
            sub_020d3b34();
            o->state = 0x4ba;
            break;
        }
        if (o->w24 == 0) {
            break;
        }
        sub_020d3b34();
        if (o->w28 == 1) {
            o->state = 0x4b1;
        } else {
            o->state = 0x4ba;
        }
        break;
    case 0x4b1:
        sub_020d7948();
        sub_020d8e5c();
        sub_020d2ee8(0, 0, 0);
        sub_020e7090(2, 8);
        sub_020d760c(o);
        sub_020cc960(1, 0, 4);
        sub_020cc960(0, 0, 4);
        o->state = 0x4b2;
        break;
    case 0x4b2:
        if (sub_020ccba0(0) == 1) {
            break;
        }
        if (sub_020ccba0(1) != 1) {
            o->state = 0x4ba;
        }
        break;
    case 0x4ba:
        sub_020d3ab4(0x38, -1);
        o->state = 0x4bb;
        break;
    case 0x4bb:
        if (sub_020d3ae4(0) == -1) {
            break;
        }
        sub_020d3b34();
        o->state = 0x44c;
        break;
    case 0x514:
        sub_020d8e94();
        sub_020dcf18(g_arm9_021357C8.sub);
        if (sub_020dc960(g_arm9_021357C8.sub) == 0) {
            o->state = 0x51e;
            break;
        }
        sub_020dc9b0(g_arm9_021357C8.sub);
        sub_020d3598(1, 0, 6, 0);
        o->state = 0x515;
        break;
    case 0x515:
        o->w30 = sub_020d3618();
        if (o->w30 == -1) {
            break;
        }
        if (o->w30 == 1) {
            o->state = 0x51e;
        }
        break;
    case 0x51e:
        sub_020dbf34(0, 0);
        sub_020cca80(1, 0, 4);
        sub_020cca80(0, 0, 4);
        o->state = 0x51f;
        break;
    case 0x51f:
        if (sub_020ccba0(0) == 1) {
            break;
        }
        if (sub_020ccba0(1) == 1) {
            break;
        }
        sub_020d2f58();
        sub_020e7100();
        o->state = 0x520;
        break;
    case 0x520:
        if (sub_020d2f78() == 0) {
            break;
        }
        if (sub_020e7120() != 0) {
            o->state = 0x521;
        }
        break;
    case 0x521:
        o->w34 = 2;
        break;
    }

    if (sub_020dc0d4(0) != 0 || o->w20 != 0) {
        return;
    }
    if (sub_020dc0d4(4) == 1) {
        o->state = 0x4b0;
        o->w20 = 1;
        o->w24 = 0;
        o->w34 = 3;
    }
    if (sub_020dc0d4(0xb) != 1) {
        return;
    }
    o->state = 0x4b0;
    o->w20 = 1;
    o->w24 = 0;
    o->w34 = 3;
}
