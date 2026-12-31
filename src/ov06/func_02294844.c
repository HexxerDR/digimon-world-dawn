#include "types.h"

typedef struct Bytes4_02294844 {
    u8 x;
    u8 y;
    u8 w;
    u8 h;
} Bytes4_02294844;

typedef struct Rect8_02294844 {
    u16 v[4];
} Rect8_02294844;

typedef struct Tbl_02294844 {
    Bytes4_02294844 box;
    Rect8_02294844 rect;
} Tbl_02294844;

typedef struct Obj_02294844 {
    u8 pad0[0x28];
    s8 b28;
    u8 b29;
    u8 pad2A[0x34 - 0x2A];
    s32 f34[8];
    s32 f54;
    s32 f58;
    u8 pad5C[4];
    s16 *f60;
    u8 pad64[0x7C - 0x64];
    s32 f7C;
    u8 pad80[8];
    s32 f88;
} Obj_02294844;

extern Tbl_02294844 data_02297EB8;
extern s16 data_02298964[][2];

s32 sub_020cec20(s32 a);
void sub_0204ff5c(u8 a, s8 b, Rect8_02294844 r, s32 c, s32 d);
s32 sub_0203deb4(u16 a);
void sub_02051a04(u8 a, u8 x, u8 y, u8 w, s32 h, s32 f, u16 g, s32 i, s32 j, s32 k, s32 l);
void *sub_02295fb8(s32 a);
void func_ov06_022937F8(void *p);
void sub_0203db84(s16 a, s32 b);
s32 sub_0204a05c(s32 a);
void sub_020ced7c(void *m, s32 x, s32 y, s32 *a, s32 *b);
void sub_020cee50(void *m, s32 x, s32 y, s32 *a, s32 *b);
void sub_020cef34(s32 k, void *m, s32 x, s32 y, s32 *a, s32 *b);
void sub_020cf160(s32 k, void *m, s32 x, s32 y, s32 *a, s32 *b);
void sub_020cf284(s32 k, void *m, s32 n);
u16 *func_ov06_022947E8(s32 v, s32 b, u16 *buf);
void sub_0203dbbc(s16 a, s32 b);

void func_ov06_02294844(Obj_02294844 *obj)
{
    Bytes4_02294844 box;
    s32 a;
    s32 b;
    u16 acc;
    s16 v;
    s32 neg;
    s32 msg;
    u16 *buf;
    u16 *p;
    s16 *q;
    s32 n;
    void *res;

    box = data_02297EB8.box;
    acc = 0;
    switch (obj->f58) {
    case 0:
    default:
        q = obj->f60;
        v = q[1];
        break;
    case 1:
        q = obj->f60;
        v = q[2];
        break;
    case 2:
        q = obj->f60;
        v = q[3];
        break;
    case 3:
        q = obj->f60;
        v = q[4];
        break;
    }
    if (v < 0) {
        neg = 1;
    } else {
        neg = 0;
    }
    msg = data_02298964[sub_020cec20((u16)q[0])][neg];
    sub_0204ff5c(obj->b29, obj->b28, data_02297EB8.rect, 0, 0);

    box.x = 1;
    box.y = 1;
    box.w = 0x12;
    box.h = 2;
    if (obj->f58 == 1) {
        box.y += 2;
    }
    sub_02051a04(obj->b29, box.x, box.y, box.w, box.h, sub_0203deb4(obj->f58 + 0x110), 0, 9, 3, 2, 4);
    acc += box.w * box.h;

    if (obj->f58 == 1) {
        func_ov06_022937F8(sub_02295fb8(obj->f34[obj->f54]));
        return;
    }

    sub_0203db84(0, sub_0203deb4(((u16)obj->f60[0] & 0xff) + 0x123));
    box.x = 1;
    box.y = 3;
    box.h = 2;
    box.w = 0x12;
    sub_02051a04(obj->b29, box.x, box.y, box.w, box.h, sub_0203deb4(msg), acc, 9, 3, 2, 4);
    acc += box.w * box.h;

    buf = (u16 *)sub_0204a05c(0x20);
    a = 0x54d;
    b = 0x9a4;
    n = 0;
    res = sub_02295fb8(obj->f34[obj->f54]);
    box.x = 1;
    box.y = 5;
    box.w = 0x12;
    box.h = 2;

    switch ((u16)obj->f60[0]) {
    default:
        a = 0;
        b = 0;
        break;
    case 0x101:
        sub_020ced7c(res, obj->f7C, obj->f88, &a, &b);
        break;
    case 0x102:
        sub_020cee50(res, obj->f7C, obj->f88, &a, &b);
        break;
    case 0x103:
        sub_020cef34(0, res, obj->f7C, obj->f88, &a, &b);
        break;
    case 0x104:
        sub_020cef34(1, res, obj->f7C, obj->f88, &a, &b);
        break;
    case 0x105:
        sub_020cef34(2, res, obj->f7C, obj->f88, &a, &b);
        break;
    case 0x106:
        sub_020cef34(3, res, obj->f7C, obj->f88, &a, &b);
        break;
    case 0x107:
        sub_020cef34(4, res, obj->f7C, obj->f88, &a, &b);
        break;
    case 0x108:
        sub_020cef34(5, res, obj->f7C, obj->f88, &a, &b);
        break;
    case 0x20b:
        sub_020cf160(2, res, obj->f7C, obj->f88, &a, &b);
        break;
    case 0x20d:
        sub_020cf160(4, res, obj->f7C, obj->f88, &a, &b);
        break;
    case 0x210:
        sub_020cf160(7, res, obj->f7C, obj->f88, &a, &b);
        break;
    case 0x20f:
        sub_020cf160(6, res, obj->f7C, obj->f88, &a, &b);
        break;
    case 0x20e:
        sub_020cf160(5, res, obj->f7C, obj->f88, &a, &b);
        break;
    case 0x209:
        sub_020cf160(0, res, obj->f7C, obj->f88, &a, &b);
        break;
    case 0x20a:
        sub_020cf160(1, res, obj->f7C, obj->f88, &a, &b);
        break;
    case 0x20c:
        sub_020cf160(3, res, obj->f7C, obj->f88, &a, &b);
        break;
    case 0x211:
        a = 0;
        b = 0;
        break;
    case 0x314:
        n = obj->f7C;
        if (n > 0) {
            sub_020cf284(2, res, n);
        }
        break;
    case 0x315:
        n = obj->f7C;
        if (n > 0) {
            sub_020cf284(3, res, n);
        }
        break;
    case 0x318:
        n = obj->f7C;
        if (n > 0) {
            sub_020cf284(6, res, n);
        }
        break;
    case 0x316:
        n = obj->f7C;
        if (n > 0) {
            sub_020cf284(4, res, n);
        }
        break;
    case 0x319:
        n = obj->f7C;
        if (n > 0) {
            sub_020cf284(7, res, n);
        }
        break;
    case 0x317:
        n = obj->f7C;
        if (n > 0) {
            sub_020cf284(5, res, n);
        }
        break;
    case 0x313:
        n = obj->f7C;
        if (n > 0) {
            sub_020cf284(1, res, n);
        }
        break;
    case 0x312:
        n = obj->f7C;
        if (n > 0) {
            sub_020cf284(0, res, n);
        }
        break;
    }

    if (n == 0) {
        p = func_ov06_022947E8(a, 8, buf);
        *p = 0x57;
        p = func_ov06_022947E8(b, 8, p + 1);
        *p = 0xffff;
        box.h = 2;
        sub_02051a04(obj->b29, box.x, box.y, box.w, box.h, (s32)buf, acc, 9, 3, 2, 6);
    } else {
        sub_0203dbbc(0, n);
        box.h = 2;
        sub_02051a04(obj->b29, box.x, box.y, box.w, box.h, sub_0203deb4(0x11e), acc, 9, 3, 2, 4);
    }
    func_ov06_022937F8(res);
}








