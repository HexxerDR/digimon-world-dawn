#include "types.h"

/* Main state machine of the scene set up by 0x0205B53C (callback 0x0205B9E0).
   Real extent 0x0205B9E0-0x0205CBC0 (0x11E0): the function list's 0x0205C4CC and
   0x0205C598 entries are the middle of it. */

typedef struct {
    u8 pad0[0x1c];
    u16 h1c;
    u8 pad1[2];
    s32 w20;
    s32 w24;
    s32 w28;
    u8 pad2[0x8];
    s32 *w34;
    u8 b38;
    u8 b39;
    u8 b3a;
    u8 b3b;
    u8 b3c;
    u8 b3d;
    u8 b3e;
    u8 b3f;
    u8 b40;
    u8 b41;
    u8 pad3[0x16];
    s32 w58;
    u8 pad4[0xc];
    u16 h68;
} O0205B9E0;

typedef struct {
    u8 id;
    u8 pad;
    s16 b2;
    s16 b4;
    s16 b6;
} S8_0205B9E0;

typedef struct {
    u8 id;
    u8 v;
} S2_0205B9E0;

typedef struct {
    u8 pad[0x2c];
    u8 b2c;
} R02032BA4;

extern O0205B9E0 *sub_0208245c(void);
extern u8 sub_020687d0(s32, s32, s32, s32);
extern void sub_0205d338(void);
extern void sub_0205d410(O0205B9E0 *);
extern void sub_0205d4ac(O0205B9E0 *);
extern void sub_0205d8ac(O0205B9E0 *);
extern void sub_0207a6a4(s32, s32, s32, s32, s32, s32);
extern s32 sub_0204cf78(s32);
extern void sub_02067cc0(S8_0205B9E0 *);
extern s32 sub_02067db4(u8);
extern void sub_020672a4(s32, s32, s32, s32, s32, s32);
extern void sub_02067588(u16 *, s32, s32, s32, s32);
extern void sub_0207c034(s32, s32, s32);
extern void sub_02067fa8(S2_0205B9E0 *);
extern void sub_02067514(s32, s32);
extern void sub_0205d494(void);
extern void sub_0205d544(void);
extern void sub_0205db40(O0205B9E0 *);
extern void sub_020677e0(void);
extern s32 sub_02068024(u8);
extern s32 sub_0205dba8(O0205B9E0 *);
extern void sub_0204f99c(u8);
extern void sub_0205d600(O0205B9E0 *);
extern void sub_021fd8bc(s32, s32, s32);
extern void sub_0205e780(void);
extern void sub_0205e828(void);
extern void sub_0205d794(void);
extern void sub_0204bfa4(s32);
extern void sub_021fd8f4(s32, s32, s32);
extern void sub_0203d3dc(void);
extern void sub_0205d7cc(O0205B9E0 *);
extern void sub_0205d55c(O0205B9E0 *);
extern R02032BA4 *sub_02032ba4(s32);
extern void sub_0205eba0(s32, s32, s32, s32, s32, s32, s32);
extern void sub_0205e968(void);
extern void sub_0205d5e8(void);
extern void sub_0205d884(void);
extern void sub_0205ea40(O0205B9E0 *);
extern void sub_0204cd5c(s32, s32, s32, s32, s32);
extern void sub_0204cdb4(s32, s32, s32, s32, s32);
extern void sub_0205b398(O0205B9E0 *);
extern void sub_0204d87c(s32 *);
extern s32 sub_0204e354(void);
extern void sub_0205b79c(void);
extern void sub_02288af4(s32 *);
extern s32 sub_02289340(void);
extern void sub_020823d8(O0205B9E0 *);
extern void sub_0205d360(O0205B9E0 *);

void func_arm9_0205B9E0(void)
{
    O0205B9E0 *o = sub_0208245c();

    switch (o->h1c) {
    case 0:
        o->b39 = sub_020687d0(2, 1, -17, 7);
        o->b3a = sub_020687d0(0, 0, -17, 2);
        o->b3b = sub_020687d0(0xb, 0, 0x20, 0xe);
        sub_0205d338();
        sub_0205d410(o);
        sub_0205d4ac(o);
        sub_0205d8ac(o);
        sub_0207a6a4(0x181, 0xa4, 0xb0, 0xf, 0, o->w28);
        o->h1c++;
        break;
    case 1: {
        S8_0205B9E0 s;
        if (sub_0204cf78(-1) != 0) break;
        s.id = o->b39; s.b2 = 1; s.b4 = 7; s.b6 = 1;
        sub_02067cc0(&s);
        s.id = o->b3a; s.b2 = 1; s.b4 = 2; s.b6 = 1;
        sub_02067cc0(&s);
        s.id = o->b3b; s.b2 = 0x11; s.b4 = 0xe; s.b6 = 1;
        sub_02067cc0(&s);
        o->h1c++;
        break;
    }
    case 2: {
        s32 a = sub_02067db4(o->b39);
        s32 b = sub_02067db4(o->b3a);
        s32 c = sub_02067db4(o->b3b);
        if (a != 0 && b != 0 && c != 0) o->h1c++;
        break;
    }
    case 3:
        sub_020672a4(0xb, o->w58, 2, 0, 2, 1);
        o->h1c = 10;
        sub_02067588(&o->h1c, 9010, 2, 0, 0);
        sub_0207c034(o->w20, 1, -1);
        break;
    case 10:
        break;
    case 1010: {
        S2_0205B9E0 s;
        sub_0207c034(o->w20, 2, -1);
        s.id = o->b39; s.v = 2;
        sub_02067fa8(&s);
        s.id = o->b3a; s.v = 2;
        sub_02067fa8(&s);
        s.id = o->b3b; s.v = 2;
        sub_02067fa8(&s);
        sub_02067514(2, 0);
        sub_0205d494();
        sub_0205d544();
        sub_0205db40(o);
        sub_020677e0();
        o->h1c++;
        break;
    }
    case 1011: {
        s32 a = sub_02068024(o->b39);
        s32 b = sub_02068024(o->b3a);
        s32 c = sub_02068024(o->b3b);
        s32 d = sub_0205dba8(o);
        if (a != 0 && b != 0 && c != 0 && d != 0) o->h1c++;
        break;
    }
    case 1012:
        if (o->b39 != 0xff) { sub_0204f99c(o->b39); o->b39 = 0xff; }
        if (o->b3a != 0xff) { sub_0204f99c(o->b3a); o->b3a = 0xff; }
        if (o->b3b != 0xff) { sub_0204f99c(o->b3b); o->b3b = 0xff; }
        o->h1c = 20;
        break;
    case 2010: {
        S2_0205B9E0 s;
        s.id = o->b39; s.v = 2;
        sub_02067fa8(&s);
        s.id = o->b3a; s.v = 2;
        sub_02067fa8(&s);
        s.id = o->b3b; s.v = 2;
        sub_02067fa8(&s);
        sub_02067514(2, 0);
        sub_0205d494();
        sub_0205d544();
        sub_0205db40(o);
        sub_020677e0();
        o->h1c++;
        break;
    }
    case 2011: {
        s32 a = sub_02068024(o->b39);
        s32 b = sub_02068024(o->b3a);
        s32 c = sub_02068024(o->b3b);
        s32 d = sub_0205dba8(o);
        if (a != 0 && b != 0 && c != 0 && d != 0) o->h1c++;
        break;
    }
    case 2012:
        if (o->b39 != 0xff) { sub_0204f99c(o->b39); o->b39 = 0xff; }
        if (o->b3a != 0xff) { sub_0204f99c(o->b3a); o->b3a = 0xff; }
        if (o->b3b != 0xff) { sub_0204f99c(o->b3b); o->b3b = 0xff; }
        o->h1c = 40;
        break;
    case 3010: {
        S2_0205B9E0 s;
        s.id = o->b39; s.v = 2;
        sub_02067fa8(&s);
        s.id = o->b3a; s.v = 2;
        sub_02067fa8(&s);
        s.id = o->b3b; s.v = 2;
        sub_02067fa8(&s);
        sub_02067514(2, 0);
        sub_0205d494();
        sub_0205d544();
        sub_0205db40(o);
        sub_020677e0();
        o->h1c++;
        break;
    }
    case 3011: {
        s32 a = sub_02068024(o->b39);
        s32 b = sub_02068024(o->b3a);
        s32 c = sub_02068024(o->b3b);
        s32 d = sub_0205dba8(o);
        if (a != 0 && b != 0 && c != 0 && d != 0) o->h1c++;
        break;
    }
    case 3012:
        if (o->b39 != 0xff) { sub_0204f99c(o->b39); o->b39 = 0xff; }
        if (o->b3a != 0xff) { sub_0204f99c(o->b3a); o->b3a = 0xff; }
        if (o->b3b != 0xff) { sub_0204f99c(o->b3b); o->b3b = 0xff; }
        o->h1c = 60;
        break;
    case 4010: {
        S2_0205B9E0 s;
        s.id = o->b39; s.v = 2;
        sub_02067fa8(&s);
        s.id = o->b3a; s.v = 2;
        sub_02067fa8(&s);
        s.id = o->b3b; s.v = 2;
        sub_02067fa8(&s);
        sub_02067514(2, 0);
        sub_0205d494();
        sub_0205d544();
        sub_0205db40(o);
        sub_020677e0();
        o->h1c++;
        break;
    }
    case 4011: {
        s32 a = sub_02068024(o->b39);
        s32 b = sub_02068024(o->b3a);
        s32 c = sub_02068024(o->b3b);
        s32 d = sub_0205dba8(o);
        if (a != 0 && b != 0 && c != 0 && d != 0) o->h1c++;
        break;
    }
    case 4012:
        if (o->b39 != 0xff) { sub_0204f99c(o->b39); o->b39 = 0xff; }
        if (o->b3a != 0xff) { sub_0204f99c(o->b3a); o->b3a = 0xff; }
        if (o->b3b != 0xff) { sub_0204f99c(o->b3b); o->b3b = 0xff; }
        o->h1c = 80;
        break;
    case 20:
        o->b3f = sub_020687d0(1, 1, 0x20, 7);
        o->b40 = sub_020687d0(4, 0, -32, 3);
        o->b3a = sub_020687d0(0, 1, -17, 7);
        sub_020672a4(0xc, o->w58, 2, 0, 2, 1);
        sub_0205d600(o);
        sub_0207a6a4(0x183, 0xa4, 0xb0, 0xf, 0, o->w28);
        sub_021fd8bc(0, 0x10, 0x40);
        sub_0207c034(o->w20, 2, -1);
        o->h1c++;
        break;
    case 21: {
        S8_0205B9E0 s;
        s.id = o->b3f; s.b2 = 0x10; s.b4 = 7; s.b6 = 1;
        sub_02067cc0(&s);
        s.id = o->b40; s.b2 = 2; s.b4 = 3; s.b6 = 2;
        sub_02067cc0(&s);
        s.id = o->b3a; s.b2 = 1; s.b4 = 7; s.b6 = 1;
        sub_02067cc0(&s);
        o->h1c++;
        break;
    }
    case 22: {
        s32 a = sub_02067db4(o->b3f);
        s32 b = sub_02067db4(o->b40);
        s32 c = sub_02067db4(o->b3a);
        if (a != 0 && b != 0 && c != 0) o->h1c++;
        break;
    }
    case 23:
        sub_0205e780();
        sub_02067588(&o->h1c, 1030, 2, 0, 0);
        o->h1c = 30;
        break;
    case 30:
        break;
    case 1030: {
        S2_0205B9E0 s;
        sub_0205e828();
        s.id = o->b3f; s.v = 2;
        sub_02067fa8(&s);
        s.id = o->b40; s.v = 2;
        sub_02067fa8(&s);
        s.id = o->b3a; s.v = 2;
        sub_02067fa8(&s);
        sub_0205d794();
        sub_0204bfa4(3);
        o->h1c++;
        break;
    }
    case 1031: {
        s32 a = sub_02068024(o->b3f);
        s32 b = sub_02068024(o->b40);
        s32 c = sub_02068024(o->b3a);
        if (a != 0 && b != 0 && c != 0) o->h1c++;
        break;
    }
    case 1032:
        if (o->b3f != 0xff) { sub_0204f99c(o->b3f); o->b3f = 0xff; }
        if (o->b40 != 0xff) { sub_0204f99c(o->b40); o->b40 = 0xff; }
        if (o->b3a != 0xff) { sub_0204f99c(o->b3a); o->b3a = 0xff; }
        sub_021fd8f4(0, 0x10, 0x40);
        o->h1c = 0;
        sub_0203d3dc();
        break;
    case 40:
        o->b3c = sub_020687d0(0, 1, -17, 7);
        o->b3d = sub_020687d0(0x10, 0, -17, 2);
        o->b3e = sub_020687d0(8, 0, 0x20, 4);
        o->b41 = sub_020687d0(0xe, 0, 0x20, 0xf);
        sub_020672a4(0xe, o->w58, 2, 0, 2, 1);
        sub_0205d7cc(o);
        sub_0205d55c(o);
        sub_0207a6a4(0x182, 0xa4, 0xb0, 0xf, 0, o->w28);
        o->h1c++;
        break;
    case 41: {
        S8_0205B9E0 s;
        s.id = o->b3c; s.b2 = 1; s.b4 = 7; s.b6 = 1;
        sub_02067cc0(&s);
        s.id = o->b3d; s.b2 = 1; s.b4 = 2; s.b6 = 1;
        sub_02067cc0(&s);
        s.id = o->b3e; s.b2 = 0x10; s.b4 = 4; s.b6 = 1;
        sub_02067cc0(&s);
        s.id = o->b41; s.b2 = 0x10; s.b4 = 0xf; s.b6 = 1;
        sub_02067cc0(&s);
        sub_0205eba0(sub_02032ba4(o->w34[1])->b2c, o->b41, 2, 1, o->h68, 2, 0);
        o->h1c++;
        break;
    }
    case 42: {
        s32 a = sub_02067db4(o->b3c);
        s32 b = sub_02067db4(o->b3d);
        s32 c = sub_02067db4(o->b3e);
        s32 d = sub_02067db4(o->b41);
        if (a != 0 && b != 0 && c != 0 && d != 0) o->h1c++;
        break;
    }
    case 43:
        sub_0205e968();
        sub_02067588(&o->h1c, 1050, 2, 0, 0);
        o->h1c = 50;
        break;
    case 50:
        break;
    case 1050: {
        S2_0205B9E0 s;
        s.id = o->b3c; s.v = 2;
        sub_02067fa8(&s);
        s.id = o->b3d; s.v = 2;
        sub_02067fa8(&s);
        s.id = o->b3e; s.v = 2;
        sub_02067fa8(&s);
        s.id = o->b41; s.v = 2;
        sub_02067fa8(&s);
        sub_0205d5e8();
        sub_0205d884();
        sub_0205ea40(o);
        sub_0204bfa4(3);
        o->h1c++;
        break;
    }
    case 1051: {
        s32 a = sub_02068024(o->b3c);
        s32 b = sub_02068024(o->b3d);
        s32 c = sub_02068024(o->b3e);
        s32 d = sub_02068024(o->b41);
        if (a != 0 && b != 0 && c != 0 && d != 0) o->h1c++;
        break;
    }
    case 1052:
        if (o->b3c != 0xff) { sub_0204f99c(o->b3c); o->b3c = 0xff; }
        if (o->b3d != 0xff) { sub_0204f99c(o->b3d); o->b3d = 0xff; }
        if (o->b3e != 0xff) { sub_0204f99c(o->b3e); o->b3e = 0xff; }
        if (o->b41 != 0xff) { sub_0204f99c(o->b41); o->b41 = 0xff; }
        o->h1c = 0;
        sub_0203d3dc();
        break;
    case 60:
        sub_0204cd5c(0, 0x100, 0, 0, 4);
        sub_0204cd5c(0x900, 0x100, 0, 0, 4);
        sub_0204cd5c(0xa00, 0x7fd, 0, 0, 4);
        sub_0204cdb4(0, 0x100, 0, 0, 4);
        sub_0204cdb4(0x900, 0x100, 0, 0, 4);
        sub_0204cdb4(0xa00, 0x7fd, 0, 0, 4);
        o->h1c++;
        return;
    case 61:
        if (sub_0204cf78(-1) == 1) return;
        sub_0205b398(o);
        o->h1c++;
        return;
    case 62:
        sub_0204d87c(o->w34);
        o->h1c++;
        return;
    case 63:
        if (sub_0204e354() == 0) o->h1c++;
        return;
    case 64:
        sub_0205b79c();
        return;
    case 80:
        sub_0204cd5c(0, 0x100, 0, 0, 4);
        sub_0204cd5c(0x900, 0x100, 0, 0, 4);
        sub_0204cd5c(0xa00, 0x7fd, 0, 0, 4);
        sub_0204cdb4(0, 0x100, 0, 0, 4);
        sub_0204cdb4(0x900, 0x100, 0, 0, 4);
        sub_0204cdb4(0xa00, 0x7fd, 0, 0, 4);
        o->h1c++;
        return;
    case 81:
        if (sub_0204cf78(-1) == 1) return;
        sub_0205b398(o);
        o->h1c++;
        return;
    case 82:
        sub_02288af4(o->w34);
        o->h1c++;
        return;
    case 83:
        if (sub_02289340() == 1) o->h1c++;
        return;
    case 84:
        sub_0205b79c();
        return;
    case 9010:
        sub_0204bfa4(3);
        o->h1c = 900;
        break;
    case 900:
        if (sub_0204cf78(-1) != 0) break;
        sub_0205b398(o);
        o->h1c++;
        break;
    case 901:
        sub_020823d8(o);
        break;
    }
    sub_0205d360(o);
}
