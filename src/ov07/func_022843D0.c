#include "types.h"

typedef struct {
    u8 pad0[0x1c];
    u16 st;       /* 0x1c */
    s16 h1e;
    u8 pad20[8];
    s16 h28;
    u8 pad2a[0x58 - 0x2a];
    s32 w58;
    u8 pad5c[4];
    s32 w60;
    u8 pad64[4];
    s32 w68;
    u8 pad6c[0x85 - 0x6c];
    u8 b85;
    u8 b86;
    u8 b87;
    u8 b88;
    u8 pad89[0x94 - 0x89];
    u8 *p94;
    s16 h98;
} O43D0;

typedef struct {
    u8 id;
    u8 pad;
    s16 b2;
    s16 b4;
    s16 b6;
} S8_43D0;

typedef struct {
    u8 id;
    u8 v;
} S2_43D0;

typedef struct {
    u8 pad0[0xa];
    u8 ba;
} Ent43D0;

typedef struct {
    u8 pad0[6];
    s16 h6;
} Rec43D0;

extern O43D0 *sub_0208245c(void);
extern u8 sub_020687d0(s32, s32, s32, s32);
extern void sub_0207a6a4(s32, s32, s32, s32, s32, s32);
extern void sub_02067cc0(S8_43D0 *);
extern s32 sub_02067db4(u8);
extern s32 sub_0207a944(s32, s32, s32, s32, s32);
extern void sub_020672a4(s32, u8 *, s32, s32, s32, s32);
extern void sub_02067588(u16 *, s32, s32, s32, s32);
extern void sub_0207c034(s32, s32, s32);
extern void sub_02285f14(O43D0 *);
extern void sub_02285fa0(O43D0 *);
extern void sub_020677e0(void);
extern void sub_022860cc(O43D0 *);
extern void sub_02286378(O43D0 *);
extern void sub_02285cf4(O43D0 *);
extern void sub_02285c54(O43D0 *);
extern void sub_022863a8(O43D0 *);
extern void sub_02288138(O43D0 *);
extern void sub_022883c4(O43D0 *);
extern void sub_02285e6c(O43D0 *);
extern void sub_02285dc8(O43D0 *);
extern void sub_022883f4(O43D0 *);
extern void sub_02286ac8(O43D0 *);
extern void sub_0204bfa4(s32);
extern void sub_02285cdc(void);
extern void sub_02285db0(void);
extern void sub_02286280(O43D0 *);
extern void sub_02285e54(void);
extern void sub_02285efc(void);
extern void sub_022882ec(O43D0 *);
extern void sub_02286ba8(O43D0 *);
extern void sub_0207ac54(s32);
extern void sub_02067fa8(S2_43D0 *);
extern s32 sub_02068024(u8);
extern void sub_0204f99c(u8);
extern void sub_02286d78(O43D0 *);
extern void sub_02286e3c(O43D0 *);
extern Ent43D0 *sub_02032d88(u16);
extern void sub_0205f300(u16, s32);
extern void sub_0202ea00(s32);
extern s32 sub_0203d528(s16);
extern Rec43D0 *sub_0205f498(u16);
extern void sub_02072f30(u8, s32, s32, s32, s32, s32, s32, s32, s32);
extern void sub_02073c64(s32, s32, s32);
extern void sub_022292a4(void);
extern void sub_0222928c(void);
extern void sub_020741e0(s32, s32);
extern void sub_02286ff4(O43D0 *);
extern void sub_02074040(void);
extern void sub_022871fc(O43D0 *);
extern void sub_0202e110(s32, s32, s32);
extern void sub_0202e1bc(s32, s32, s32);
extern s32 sub_0204cf78(s32);
extern s32 sub_0204cf8c(s32);
extern void sub_02283de0(O43D0 *);
extern void sub_020823d8(O43D0 *);

void func_ov07_022843D0(void)
{
    O43D0 *o;
    s32 a;
    s32 b;

    o = sub_0208245c();
    switch (o->st) {
    case 0:
        o->b85 = sub_020687d0(1, 1, 0x20, 8);
        o->b86 = sub_020687d0(5, 0, -0x1f, 4);
        sub_0207a6a4(0x184, 0xa4, 0xb0, 0xe, 0, o->w60);
        o->st++;
        break;
    case 1: {
        S8_43D0 s;
        s.id = o->b85; s.b2 = 0x10; s.b4 = 8; s.b6 = 1;
        sub_02067cc0(&s);
        s.id = o->b86; s.b2 = 1; s.b4 = 4; s.b6 = 2;
        sub_02067cc0(&s);
        o->st++;
        break;
    }
    case 2:
        a = sub_02067db4(o->b85);
        b = sub_02067db4(o->b86);
        if (a == 0 || b == 0) {
            break;
        }
        o->st++;
        o->w68 = sub_0207a944(0x1fd, -0x18, 0, 0xb, 0);
        break;
    case 3:
        sub_020672a4(0x11, o->p94 + 0x64, 2, 0, 2, 1);
        sub_02067588(&o->st, 0x2332, 2, 0, 0);
        sub_0207c034(o->w58, 1, -1);
        sub_02285f14(o);
        o->st = 0xa;
        break;
    case 0x3f2:
        sub_02285fa0(o);
        sub_020677e0();
        o->st++;
        break;
    case 0x3f3:
        sub_022860cc(o);
        sub_02286378(o);
        o->st++;
        break;
    case 0x3f4:
        sub_02285cf4(o);
        sub_02285c54(o);
        o->st++;
        break;
    case 0x3f5:
        sub_020672a4(0x12, o->p94 + 0x64, 2, 0, 2, 1);
        sub_02067588(&o->st, 0x233c, 2, 0, 0);
        sub_022863a8(o);
        o->st = 0x14;
        break;
    case 0x7da:
        sub_02285fa0(o);
        sub_020677e0();
        sub_0207c034(o->w58, 2, -1);
        o->st++;
        break;
    case 0x7db:
        sub_02288138(o);
        sub_022883c4(o);
        o->st++;
        break;
    case 0x7dc:
        sub_02285e6c(o);
        sub_02285dc8(o);
        o->st++;
        break;
    case 0x7dd:
        sub_020672a4(0x12, o->p94 + 0x64, 2, 0, 2, 1);
        sub_02067588(&o->st, 0x2346, 2, 0, 0);
        sub_022883f4(o);
        o->st = 0x1e;
        break;
    case 0x3fc:
        sub_02286378(o);
        sub_020677e0();
        o->st++;
        break;
    case 0x3fd:
        sub_02067588(&o->st, 0x235a, 2, 0, 0);
        sub_02286ac8(o);
        sub_020672a4(0x13, o->p94 + 0x64, 2, 0, 2, 1);
        o->st = 0x32;
        break;
    case 0x233c:
        sub_0204bfa4(3);
        sub_02285cdc();
        sub_02285db0();
        sub_02286280(o);
        o->st++;
        break;
    case 0x2346:
        sub_0204bfa4(3);
        sub_02285e54();
        sub_02285efc();
        sub_022882ec(o);
        o->st++;
        break;
    case 0x2347:
        o->st = 3;
        break;
    case 0x41a: {
        S2_43D0 t;
        sub_02286ba8(o);
        sub_02286280(o);
        sub_020677e0();
        sub_02285db0();
        sub_02285cdc();
        sub_0207ac54(o->w68);
        t.id = o->b86; t.v = 2;
        sub_02067fa8(&t);
        t.id = o->b85; t.v = 2;
        sub_02067fa8(&t);
        o->st++;
        break;
    }
    case 0x41b:
        a = sub_02068024(o->b86);
        b = sub_02068024(o->b85);
        if (a == 0 || b == 0) {
            break;
        }
        o->st++;
        break;
    case 0x41c:
        if (o->b86 != 0xff) {
            sub_0204f99c(o->b86);
            o->b86 = 0xff;
        }
        if (o->b85 != 0xff) {
            sub_0204f99c(o->b85);
            o->b85 = 0xff;
        }
        o->st++;
        break;
    case 0x41d:
        o->st = 0x64;
        break;
    case 0x802:
        sub_02286ba8(o);
        o->st++;
        break;
    case 0x803:
        sub_02286d78(o);
        sub_02067588(&o->st, 0xfd2, 2, 0, 0);
        o->st = 0xbea;
        break;
    case 0xfd2:
        sub_020677e0();
        sub_02286e3c(o);
        o->st++;
        break;
    case 0xfd3:
        sub_02067588(&o->st, 0x233c, 2, 0, 0);
        sub_022863a8(o);
        o->st = 0x14;
        break;
    case 0x13ba:
        sub_02285cdc();
        sub_02285db0();
        sub_02286280(o);
        sub_020677e0();
        sub_02286e3c(o);
        o->st++;
        break;
    case 0x13bb:
        sub_022860cc(o);
        sub_02286378(o);
        o->st++;
        break;
    case 0x13bc:
        sub_02285cf4(o);
        sub_02285c54(o);
        o->st++;
        break;
    case 0x13bd:
        o->st++;
        break;
    case 0x13be:
        sub_020672a4(0x12, o->p94 + 0x64, 2, 0, 2, 1);
        sub_02067588(&o->st, 0x233c, 2, 0, 0);
        sub_022863a8(o);
        o->st = 0x14;
        break;
    case 0x235a:
        sub_0204bfa4(3);
        sub_02286ba8(o);
        sub_020677e0();
        o->st++;
        break;
    case 0x235b:
        sub_020672a4(0x12, o->p94 + 0x64, 2, 0, 2, 1);
        sub_02067588(&o->st, 0x233c, 2, 0, 0);
        sub_022863a8(o);
        o->st = 0x14;
        break;
    case 0x64:
        if (sub_02032d88(o->h98)->ba == 0xc) {
            sub_0205f300(o->h98, -1);
            sub_0202ea00(0xbc1);
            o->st = 0x384;
            break;
        }
        o->b87 = sub_020687d0(0xd, 1, -0x1f, 0xa);
        o->b88 = sub_020687d0(0xc, 0, 2, -5);
        a = sub_0203d528(o->h98);
        sub_02072f30(o->b88, 2, 1, 0, 0, 0x201, 0xc, a, sub_0205f498(o->h98)->h6);
        o->st++;
        break;
    case 0x65: {
        S8_43D0 s;
        s.id = o->b87; s.b2 = 1; s.b4 = 0xa; s.b6 = 2;
        sub_02067cc0(&s);
        s.id = o->b88; s.b2 = 2; s.b4 = 1; s.b6 = 1;
        sub_02067cc0(&s);
        o->st++;
        break;
    }
    case 0x66:
        a = sub_02067db4(o->b87);
        b = sub_02067db4(o->b88);
        if (a == 0 || b == 0) {
            break;
        }
        sub_02073c64(0x100, 0, 0xb);
        o->st++;
        o->h1e = 0;
        break;
    case 0x67:
        sub_022292a4();
        sub_0222928c();
        if (o->h1e++ < 8) {
            break;
        }
        sub_020741e0(0, 0);
        sub_02067588(&o->st, 0x2396, 2, 0, 0);
        sub_02286ff4(o);
        sub_020672a4(0x14, o->p94 + 0x64, 2, 0, 2, 1);
        o->st = 0x6e;
        o->h1e = 0;
        break;
    case 0x6e:
        sub_022292a4();
        sub_0222928c();
        break;
    case 0x2396: {
        S2_43D0 t;
        sub_0204bfa4(3);
        t.id = o->b87; t.v = 2;
        sub_02067fa8(&t);
        t.id = o->b88; t.v = 2;
        sub_02067fa8(&t);
        sub_02074040();
        sub_022871fc(o);
        o->st++;
        break;
    }
    case 0x2397:
        a = sub_02068024(o->b87);
        b = sub_02068024(o->b88);
        if (a == 0 || b == 0) {
            break;
        }
        o->st++;
        break;
    case 0x2398:
        if (o->b87 != 0xff) {
            sub_0204f99c(o->b87);
            o->b87 = 0xff;
        }
        if (o->b88 != 0xff) {
            sub_0204f99c(o->b88);
            o->b88 = 0xff;
        }
        o->st++;
        break;
    case 0x78:
        o->b85 = sub_020687d0(1, 1, 0x20, 8);
        o->b86 = sub_020687d0(5, 0, -0x1f, 4);
        sub_022860cc(o);
        sub_02286378(o);
        o->st++;
        break;
    case 0x79:
        sub_02285cf4(o);
        sub_02285c54(o);
        o->st++;
        break;
    case 0x7a: {
        S8_43D0 s;
        s.id = o->b85; s.b2 = 0x10; s.b4 = 8; s.b6 = 1;
        sub_02067cc0(&s);
        s.id = o->b86; s.b2 = 1; s.b4 = 4; s.b6 = 2;
        sub_02067cc0(&s);
        o->st++;
        break;
    }
    case 0x7b:
        a = sub_02067db4(o->b85);
        b = sub_02067db4(o->b86);
        if (a == 0 || b == 0) {
            break;
        }
        o->st++;
        o->w68 = sub_0207a944(0x1fd, -0x18, 0, 0xb, 0);
        sub_0207c034(o->w68, o->h28 + 1, -1);
        break;
    case 0x7c:
        o->st++;
        break;
    case 0x7d:
        sub_020672a4(0x12, o->p94 + 0x64, 2, 0, 2, 1);
        sub_022863a8(o);
        sub_02067588(&o->st, 0x233c, 2, 0, 0);
        o->st = 0x14;
        break;
    case 0x2332:
        sub_0204bfa4(3);
        sub_02285fa0(o);
        o->st = 0x384;
        break;
    case 0x384:
        sub_0202e110(0, 0, 4);
        sub_0202e1bc(0, 0, 4);
        o->st++;
        break;
    case 0x385:
        if (sub_0204cf78(-1) != 0) {
            break;
        }
        if (sub_0204cf8c(-1) != 0) {
            break;
        }
        sub_02283de0(o);
        o->st++;
        break;
    case 0x386:
        sub_020823d8(o);
        break;
    case 0x233d:
        o->st = 3;
        break;
    case 0x2399:
        o->st = 0x78;
        break;
    case 10:
    case 0x14:
    case 0x1e:
    case 0x32:
    case 0xbea:
        break;
    }
}
