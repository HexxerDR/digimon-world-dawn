#include "types.h"

typedef struct Obj0229B0C8 {
    u8 pad0[0x1c];
    u16 state;      /* 0x1c */
    u8 pad1E[2];
    s32 f20;        /* 0x20 */
    u8 pad24[4];
    s32 f28;        /* 0x28 */
    u8 pad2C[9];
    u8 id35;        /* 0x35 */
    u8 id36;        /* 0x36 */
    u8 id37;        /* 0x37 */
    u8 id38;        /* 0x38 */
    u8 id39;        /* 0x39 */
    u8 id3A;        /* 0x3a */
    u8 id3B;        /* 0x3b */
    u8 id3C;        /* 0x3c */
    u8 pad3D[0x54 - 0x3D];
    s32 f54;        /* 0x54 */
} Obj0229B0C8;

typedef struct Move0229B0C8 {
    u8 id;
    s16 a;
    s16 b;
    s16 c;
} Move0229B0C8;

typedef struct Fade0229B0C8 {
    u8 id;
    u8 v;
} Fade0229B0C8;

Obj0229B0C8 *func_0208245C(void);
u8 sub_020687D0(s32, s32, s32, s32);
void sub_0229C63C(void);
void sub_0229C710(Obj0229B0C8 *);
void sub_0229C7D4(Obj0229B0C8 *);
void sub_0207A6A4(s32, s32, s32, s32, s32, s32);
s32 sub_0204CF78(s32);
s32 sub_0204CF8C(s32);
void sub_02067CC0(Move0229B0C8 *);
void sub_0229CC78(Obj0229B0C8 *);
s32 sub_02067DB4(u8);
void sub_020672A4(s32, s32, s32, s32, s32, s32);
void sub_02067588(u16 *, s32, s32, s32, s32);
void sub_0207C034(s32, s16, s16);
void sub_02067FA8(Fade0229B0C8 *);
void sub_02067514(s32, s32);
void sub_0229C7BC(void);
void sub_0229C894(void);
void sub_0229CF0C(Obj0229B0C8 *);
void sub_020677E0(void);
s32 sub_02068024(u8);
s32 sub_0229CF74(Obj0229B0C8 *);
void sub_0204F99C(u8);
void sub_0229C978(Obj0229B0C8 *);
void sub_021FD8BC(s32, s32, s32);
void sub_021FD8F4(s32, s32, s32);
void sub_0229DA04(void);
void sub_0204BFA4(s32);
void sub_0229DAAC(Obj0229B0C8 *);
void sub_0229CB38(void);
void sub_0229CB70(Obj0229B0C8 *);
void sub_0229C8AC(Obj0229B0C8 *);
void sub_0229BC74(void);
void sub_0229C960(void);
void sub_0229CC50(void);
void sub_0229BD9C(Obj0229B0C8 *);
void sub_0202E110(s32, s32, s32);
void sub_0202E1BC(s32, s32, s32);
void sub_0229AD08(Obj0229B0C8 *);
void sub_020823D8(void *);
void sub_0229C664(Obj0229B0C8 *);

void func_ov07_0229B0C8(void)
{
    Obj0229B0C8 *obj;
    Move0229B0C8 k0;
    Move0229B0C8 k1;
    Move0229B0C8 k2;
    Fade0229B0C8 m0;
    Fade0229B0C8 m1;
    Fade0229B0C8 m2;
    Fade0229B0C8 m3;
    s32 a;
    s32 b;
    s32 c;
    s32 d;

    obj = func_0208245C();

    switch (obj->state) {
    case 0:
        obj->id35 = sub_020687D0(2, 1, -0x11, 7);
        obj->id36 = sub_020687D0(0, 0, -0x11, 2);
        obj->id37 = sub_020687D0(0xb, 0, 0x20, 0xe);
        sub_0229C63C();
        sub_0229C710(obj);
        sub_0229C7D4(obj);
        sub_0207A6A4(0x181, 0xa4, 0xb0, 0xf, 0, obj->f28);
        obj->state++;
        break;
    case 1:
        if (sub_0204CF78(-1) != 0) {
            break;
        }
        k0.id = obj->id35;
        k0.a = 1;
        k0.b = 7;
        k0.c = 1;
        sub_02067CC0(&k0);
        k0.id = obj->id36;
        k0.a = 1;
        k0.b = 2;
        k0.c = 1;
        sub_02067CC0(&k0);
        k0.id = obj->id37;
        k0.a = 0x11;
        k0.b = 0xe;
        k0.c = 1;
        sub_02067CC0(&k0);
        sub_0229CC78(obj);
        obj->state++;
        break;
    case 2:
        a = sub_02067DB4(obj->id35);
        b = sub_02067DB4(obj->id36);
        c = sub_02067DB4(obj->id37);
        if (a && b && c) {
            obj->state++;
        }
        break;
    case 3:
        sub_020672A4(0xb, obj->f54, 2, 0, 2, 1);
        obj->state = 0xa;
        sub_02067588(&obj->state, 0x2332, 2, 0, 0);
        sub_0207C034(obj->f20, 1, -1);
        break;
    case 0x3f2:
        m0.id = obj->id35;
        m0.v = 2;
        sub_02067FA8(&m0);
        m0.id = obj->id36;
        m0.v = 2;
        sub_02067FA8(&m0);
        m0.id = obj->id37;
        m0.v = 2;
        sub_02067FA8(&m0);
        sub_02067514(2, 0);
        sub_0229C7BC();
        sub_0229C894();
        sub_0229CF0C(obj);
        sub_020677E0();
        sub_0207C034(obj->f20, 2, -1);
        obj->state++;
        break;
    case 0x3f3:
        a = sub_02068024(obj->id35);
        b = sub_02068024(obj->id36);
        c = sub_02068024(obj->id37);
        d = sub_0229CF74(obj);
        if (a && b && c && d) {
            obj->state++;
        }
        break;
    case 0x3f4:
        if (obj->id35 != 0xff) {
            sub_0204F99C(obj->id35);
            obj->id35 = 0xff;
        }
        if (obj->id36 != 0xff) {
            sub_0204F99C(obj->id36);
            obj->id36 = 0xff;
        }
        if (obj->id37 != 0xff) {
            sub_0204F99C(obj->id37);
            obj->id37 = 0xff;
        }
        obj->state = 0x14;
        break;
    case 0x7da:
        m1.id = obj->id35;
        m1.v = 2;
        sub_02067FA8(&m1);
        m1.id = obj->id36;
        m1.v = 2;
        sub_02067FA8(&m1);
        m1.id = obj->id37;
        m1.v = 2;
        sub_02067FA8(&m1);
        sub_02067514(2, 0);
        sub_0229C7BC();
        sub_0229C894();
        sub_0229CF0C(obj);
        sub_020677E0();
        obj->state++;
        break;
    case 0x7db:
        a = sub_02068024(obj->id35);
        b = sub_02068024(obj->id36);
        c = sub_02068024(obj->id37);
        d = sub_0229CF74(obj);
        if (a && b && c && d) {
            obj->state++;
        }
        break;
    case 0x7dc:
        if (obj->id35 != 0xff) {
            sub_0204F99C(obj->id35);
            obj->id35 = 0xff;
        }
        if (obj->id36 != 0xff) {
            sub_0204F99C(obj->id36);
            obj->id36 = 0xff;
        }
        if (obj->id37 != 0xff) {
            sub_0204F99C(obj->id37);
            obj->id37 = 0xff;
        }
        obj->state = 0x28;
        break;
    case 0x14:
        obj->id3B = sub_020687D0(1, 1, 0x20, 7);
        obj->id3C = sub_020687D0(4, 0, -0x20, 3);
        obj->id36 = sub_020687D0(0, 1, -0x11, 7);
        sub_020672A4(0xc, obj->f54, 2, 0, 2, 1);
        sub_0229C978(obj);
        sub_0207A6A4(0x183, 0xa4, 0xb0, 0xf, 0, obj->f28);
        sub_021FD8BC(0, 0x10, 0x40);
        obj->state++;
        break;
    case 0x15:
        k1.id = obj->id3B;
        k1.a = 0x10;
        k1.b = 7;
        k1.c = 1;
        sub_02067CC0(&k1);
        k1.id = obj->id3C;
        k1.a = 2;
        k1.b = 3;
        k1.c = 2;
        sub_02067CC0(&k1);
        k1.id = obj->id36;
        k1.a = 1;
        k1.b = 7;
        k1.c = 1;
        sub_02067CC0(&k1);
        obj->state++;
        break;
    case 0x16:
        a = sub_02067DB4(obj->id3B);
        b = sub_02067DB4(obj->id3C);
        c = sub_02067DB4(obj->id36);
        if (a && b && c) {
            obj->state++;
        }
        break;
    case 0x17:
        sub_0229DA04();
        sub_02067588(&obj->state, 0x406, 2, 0, 0);
        obj->state = 0x1e;
        break;
    case 0x406:
        sub_0204BFA4(3);
        sub_0229DAAC(obj);
        m2.id = obj->id3B;
        m2.v = 2;
        sub_02067FA8(&m2);
        m2.id = obj->id3C;
        m2.v = 2;
        sub_02067FA8(&m2);
        m2.id = obj->id36;
        m2.v = 2;
        sub_02067FA8(&m2);
        sub_0229CB38();
        obj->state++;
        break;
    case 0x407:
        a = sub_02068024(obj->id3B);
        b = sub_02068024(obj->id3C);
        c = sub_02068024(obj->id36);
        if (a && b && c) {
            obj->state++;
        }
        break;
    case 0x408:
        if (obj->id3B != 0xff) {
            sub_0204F99C(obj->id3B);
            obj->id3B = 0xff;
        }
        if (obj->id3C != 0xff) {
            sub_0204F99C(obj->id3C);
            obj->id3C = 0xff;
        }
        if (obj->id36 != 0xff) {
            sub_0204F99C(obj->id36);
            obj->id36 = 0xff;
        }
        sub_021FD8F4(0, 0x10, 0x40);
        obj->state = 0;
        break;
    case 0x28:
        obj->id38 = sub_020687D0(0, 1, -0x11, 7);
        obj->id39 = sub_020687D0(0x10, 0, -0x11, 2);
        obj->id3A = sub_020687D0(8, 0, 0x20, 4);
        sub_020672A4(0xe, obj->f54, 2, 0, 2, 1);
        sub_0229CB70(obj);
        sub_0229C8AC(obj);
        sub_0207A6A4(0x182, 0xa4, 0xb0, 0xf, 0, obj->f28);
        obj->state++;
        break;
    case 0x29:
        k2.id = obj->id38;
        k2.a = 1;
        k2.b = 7;
        k2.c = 1;
        sub_02067CC0(&k2);
        k2.id = obj->id39;
        k2.a = 1;
        k2.b = 2;
        k2.c = 1;
        sub_02067CC0(&k2);
        k2.id = obj->id3A;
        k2.a = 0x10;
        k2.b = 4;
        k2.c = 1;
        sub_02067CC0(&k2);
        obj->state++;
        break;
    case 0x2a:
        a = sub_02067DB4(obj->id38);
        b = sub_02067DB4(obj->id39);
        c = sub_02067DB4(obj->id3A);
        if (a && b && c) {
            obj->state++;
        }
        break;
    case 0x2b:
        sub_0229BC74();
        sub_02067588(&obj->state, 0x41a, 2, 0, 0);
        obj->state = 0x32;
        break;
    case 0x41a:
        sub_0204BFA4(3);
        m3.id = obj->id38;
        m3.v = 2;
        sub_02067FA8(&m3);
        m3.id = obj->id39;
        m3.v = 2;
        sub_02067FA8(&m3);
        m3.id = obj->id3A;
        m3.v = 2;
        sub_02067FA8(&m3);
        sub_0229C960();
        sub_0229CC50();
        sub_0229BD9C(obj);
        obj->state++;
        break;
    case 0x41b:
        a = sub_02068024(obj->id38);
        b = sub_02068024(obj->id39);
        c = sub_02068024(obj->id3A);
        if (a && b && c) {
            obj->state++;
        }
        break;
    case 0x41c:
        if (obj->id38 != 0xff) {
            sub_0204F99C(obj->id38);
            obj->id38 = 0xff;
        }
        if (obj->id39 != 0xff) {
            sub_0204F99C(obj->id39);
            obj->id39 = 0xff;
        }
        if (obj->id3A != 0xff) {
            sub_0204F99C(obj->id3A);
            obj->id3A = 0xff;
        }
        obj->state = 0;
        break;
    case 0x2332:
        sub_0202E110(0, 0, 4);
        sub_0202E1BC(0, 0, 4);
        sub_0204BFA4(3);
        obj->state = 0x384;
        break;
    case 0x384:
        if (sub_0204CF78(-1) != 0) {
            break;
        }
        if (sub_0204CF8C(-1) != 0) {
            break;
        }
        sub_0229AD08(obj);
        obj->state++;
        break;
    case 0x385:
        sub_020823D8(obj);
        break;
    case 0xa:
    case 0x1e:
    case 0x32:
        break;
    }
    sub_0229C664(obj);
}

