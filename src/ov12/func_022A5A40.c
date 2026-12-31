#include "types.h"

typedef struct {
    u32 w0;
    s32 w4;
    u16 h8;
    u16 ha;
    u16 hc;
    u16 he;
    s32 w10;
} Ov12Arg5A40;

typedef struct {
    u8 pad0[0x1c];
    u8 *p1c;
    u8 pad20[0x34 - 0x20];
    void *p34;
    void *p38;
    u8 pad3c[4];
    void *p40;
    u8 pad44[0x58 - 0x44];
    u16 h58;
    u16 h5a;
    s16 h5c;
    u8 pad5e[0x6c - 0x5e];
    u8 b6c;
    u8 pad6d[0x74 - 0x6d];
    s32 w74;
    s32 w78;
    s32 w7c;
    s32 w80;
    Ov12Arg5A40 s84;
} Ov12Obj5A40;

extern u8 g_021357C8[];

void *sub_0208245c(void);
void sub_0204becc(s32);
void sub_0202a610(s32);
void sub_0201a0e8(void *, void *, s32);
void sub_020d9a9c(void *);
void func_ov12_022A59B8(s32, s32);
void sub_020d9a74(void);
void sub_0202eb88(s32);
void sub_020603a0(void);
void sub_020603f0(void);
void sub_0204b62c(s32, s16, s16);
void sub_0204b64c(s32, s32, s32);
void sub_0204e82c(s32, s32);
void sub_0204e848(s32, s32);
void sub_022a69b4(void);
void sub_0207f158(u8 *, s32, s32, s32);
void sub_0207f194(u8 *, s32, s32, s32);
s32 sub_0204d180(s32, s32, s32, s32, s32);
s32 sub_0204d1b0(s32, s32, s32, s32, s32);
u8 *sub_020d9c24(void);
void sub_020075bc(void *, void *, s32);
void sub_0205b350(s32, s32);
void sub_020e8fec(Ov12Arg5A40, s32, s32, s32);
void sub_02285174(s32, s32, s32);
void sub_022a7cb8(Ov12Obj5A40 *, s32);
void sub_022a8140(Ov12Obj5A40 *, s32);
void sub_022a85c8(Ov12Obj5A40 *, s32);
void sub_022a8978(Ov12Obj5A40 *, s32);
void sub_022a9164(Ov12Obj5A40 *, s32);
void sub_022a99e4(Ov12Obj5A40 *, s32);
void sub_022aa2bc(Ov12Obj5A40 *, s32);
void sub_022aa6c8(Ov12Obj5A40 *, s32);
void sub_022aa9e4(Ov12Obj5A40 *, s32);
s32 sub_0205b318(void);
void sub_0205b32c(void);
void sub_022a5914(Ov12Obj5A40 *);
void sub_020823d8(Ov12Obj5A40 *);
void sub_020e92e4(void);
void sub_02286090(void);
void sub_0202cb34(void);
void sub_02061c68(void);
void sub_02061c88(void);
void sub_020604e8(void);
void sub_02060524(void);
s32 sub_020d9a54(void);
void sub_020d9a2c(void);

void func_ov12_022A5A40(void)
{
    Ov12Obj5A40 *o;

    o = sub_0208245c();
    switch (o->h58) {
    case 0:
        sub_0204becc(0x1c);
        sub_0202a610(3);
        sub_0201a0e8(o->p40, g_021357C8, 0x7b2c);
        sub_020d9a9c(func_ov12_022A59B8);
        o->h58 = 1;
        break;
    case 1:
        sub_020d9a74();
        o->h58 = 0x32;
        break;
    case 0x32:
        sub_0202eb88(9);
        sub_020603a0();
        sub_020603f0();
        sub_0204b62c(0, 0, 0);
        sub_0204b62c(1, 0, 0);
        sub_0204b62c(2, 0, 0);
        sub_0204b62c(3, 0, 0);
        sub_0204b64c(0, 0, 0);
        sub_0204b64c(1, 0, 0);
        sub_0204b64c(2, 0, 0);
        sub_0204b64c(3, 0, 0);
        sub_0204e82c(3, 2);
        sub_0204e848(2, 1);
        sub_022a69b4();
        o->h58++;
        break;
    case 0x33:
        *(volatile u16 *)0x4000304 |= 0x8000;
        sub_0207f158(o->p1c, 0xbc, 0, 0);
        sub_0207f194(o->p1c + 0x18, 0xbc, 0, 0);
        o->w74 = sub_0204d180(1, 0xc, 6, 1, 0x2710);
        o->w78 = sub_0204d180(0x11, 8, 6, 1, 0x2710);
        o->w7c = sub_0204d1b0(1, 0xc, 6, 1, 0x2710);
        o->w80 = sub_0204d1b0(0x11, 8, 6, 1, 0x2710);
        if (o->b6c == 4) {
            sub_020075bc(sub_020d9c24() + 4, o->p34, 0x164);
            sub_020075bc(sub_020d9c24() + 0x168, o->p38, 0x164);
            o->h58 = 0x1f6;
        } else {
            sub_0205b350(0, 0xf);
            o->s84.w0 = 0x7f;
            o->s84.w4 = 0;
            o->s84.h8 = 0;
            o->s84.ha = 0;
            o->s84.hc = 0;
            o->s84.he = 0;
            o->s84.w10 = 0;
            o->h58 = 0x3c;
            o->h5c = 0;
        }
        break;
    case 0x3c:
        if (o->h5c++ < 2) {
            break;
        }
        sub_020e8fec(o->s84, 10, 1, 0);
        sub_02285174(0, 10, 0);
        o->h58++;
        o->h5c = 0;
        break;
    case 0x3d:
        if (o->h5c++ < 4) {
            break;
        }
        o->h5a = 0;
        o->h5c = 0;
        o->h58 = 0x64;
        switch (o->b6c) {
        case 1:
            o->h58 = 0x64;
            break;
        case 2:
            o->h58 = 0x78;
            break;
        case 3:
            o->h58 = 0x8c;
            break;
        case 0:
        case 4:
            break;
        }
        break;
    case 0x64:
        sub_022a7cb8(o, 0);
        break;
    case 0x65:
        o->h58 = 0xc8;
        o->h5a = 0;
        o->h5c = 0;
        break;
    case 0x66:
        o->h58 = 0x44c;
        o->h5a = 0;
        o->h5c = 0;
        break;
    case 0x67:
        o->h58 = 0x3c;
        o->h5a = 0;
        o->h5c = 0;
        break;
    case 0x6d:
        o->h58 = 0x578;
        o->h5a = 0;
        o->h5c = 0;
        break;
    case 0x78:
        sub_022a8140(o, 0);
        break;
    case 0x79:
        o->h58 = 0xdc;
        o->h5a = 0;
        o->h5c = 0;
        break;
    case 0x7a:
        o->h58 = 0x44c;
        o->h5a = 0;
        o->h5c = 0;
        break;
    case 0x7b:
        o->h58 = 0x3c;
        o->h5a = 0;
        o->h5c = 0;
        break;
    case 0x81:
        o->h58 = 0x578;
        o->h5a = 0;
        o->h5c = 0;
        break;
    case 0x8c:
        sub_022a85c8(o, 0);
        break;
    case 0x8d:
        o->h58 = 0xf0;
        o->h5a = 0;
        o->h5c = 0;
        break;
    case 0x8e:
        o->h58 = 0x44c;
        o->h5a = 0;
        o->h5c = 0;
        break;
    case 0x8f:
        o->h58 = 0x3c;
        o->h5a = 0;
        o->h5c = 0;
        break;
    case 0x95:
        o->h58 = 0x578;
        o->h5a = 0;
        o->h5c = 0;
        break;
    case 0xc8:
        sub_022a8978(o, 0);
        break;
    case 0xc9:
        o->h58 = 0x3c;
        o->h5a = 0;
        o->h5c = 0;
        break;
    case 0xca:
        o->h58 = 0x190;
        o->h5a = 0;
        o->h5c = 0;
        break;
    case 0xd1:
        o->h58 = 0x578;
        o->h5a = 0;
        o->h5c = 0;
        break;
    case 0xdc:
        sub_022a9164(o, 0);
        break;
    case 0xdd:
        o->h58 = 0x3c;
        o->h5a = 0;
        o->h5c = 0;
        break;
    case 0xde:
        o->h58 = 0x44c;
        o->h5a = 0;
        o->h5c = 0;
        break;
    case 0xe5:
        o->h58 = 0x578;
        o->h5a = 0;
        o->h5c = 0;
        break;
    case 0xf0:
        sub_022a99e4(o, 0);
        break;
    case 0xf1:
        o->h58 = 0x3c;
        o->h5a = 0;
        o->h5c = 0;
        break;
    case 0xf2:
        o->h58 = 0x1f4;
        o->h5a = 0;
        o->h5c = 0;
        break;
    case 0xf9:
        o->h58 = 0x578;
        o->h5a = 0;
        o->h5c = 0;
        break;
    case 0x12c:
        sub_022aa2bc(o, 0);
        break;
    case 0x12d:
        switch (o->b6c) {
        case 1:
            o->h58 = 0x190;
            break;
        case 2:
            o->h58 = 0x44c;
            break;
        case 3:
            o->h58 = 0x1f4;
            break;
        }
        o->h5a = 0;
        o->h5c = 0;
        break;
    case 0x12e:
        o->h58 = 0x270f;
        o->h5a = 0;
        o->h5c = 0;
        break;
    case 0x190:
        sub_022aa6c8(o, 0);
        break;
    case 0x191:
        o->h58 = 0x3c;
        o->h5a = 0;
        o->h5c = 0;
        break;
    case 0x192:
        o->h58 = 0x44c;
        o->h5a = 0;
        o->h5c = 0;
        break;
    case 0x199:
        o->h58 = 0x578;
        o->h5a = 0;
        o->h5c = 0;
        break;
    case 0x1f4:
        o->h58 = 0x1f7;
        break;
    case 0x1f5:
        if (sub_0205b318() == 0) {
            break;
        }
        o->h58++;
        break;
    case 0x1f6:
        sub_022aa9e4(o, 0);
        break;
    case 0x1f7:
        sub_022a5914(o);
        o->h58++;
        break;
    case 0x1f8:
        sub_020823d8(o);
        break;
    case 0x258:
        sub_0205b32c();
        o->h58++;
        break;
    case 0x259:
        if (sub_0205b318() != 0) {
            o->h58 = 0x270f;
        }
        break;
    case 0x3e8:
        if (o->h5c++ < 5) {
            break;
        }
        o->h58++;
        break;
    case 0x3e9:
        o->h5c = 0;
        o->h58 = 0x270f;
        break;
    case 0x44c:
        o->h5c = 0;
        o->h58++;
        break;
    case 0x44d:
        if (o->h5c++ < 10) {
            break;
        }
        sub_022a5914(o);
        o->h5c = 0;
        o->h58++;
        break;
    case 0x44e:
        o->h58 = 0x270f;
        break;
    case 0x514:
        sub_020e92e4();
        sub_02286090();
        sub_0202cb34();
        sub_02061c68();
        sub_02061c88();
        sub_020604e8();
        sub_02060524();
        o->h58 = 0x578;
        break;
    case 0x578:
        sub_022a5914(o);
        o->h58 = 0x57a;
        break;
    case 0x57a:
        if (sub_020d9a54() == 1) {
            sub_0201a0e8(g_021357C8, o->p40, 0x7b2c);
            sub_020d9a2c();
        }
        o->h58 = 0x270f;
        break;
    case 0x270f:
        sub_022a5914(o);
        o->h58 = 0x2711;
        break;
    case 0x2711:
        sub_020823d8(o);
        o->h58++;
        break;
    }
}
