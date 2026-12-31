#include "types.h"
#include "arm9_bb.h"

typedef struct {
    u8 pad0[0x10];
    s32 w10;
    u8 padc[8];
    s16 h1c;
    u8 pad1[2];
    u32 w20;
    u32 w24;
    u32 w28;
    u8 pad2[0x8];
    s32 w34;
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
    u8 pad3[0xa];
    s32 w4c;
    s16 h50;
    u8 pad4[2];
    s32 w54;
    s32 w58;
    s16 h5c;
    s16 h5e;
    s16 h60;
    s16 h62;
    s16 h64;
    s16 h66;
    s16 h68;
} O0205B53C;

extern s32 g_arm9_02170ED8[];
extern char g_arm9_0205B9E0[];
extern void sub_0205b96c(void);
extern s32 g_arm9_0218EA0C[];
extern u32 g_arm9_0218EA10[];
extern void sub_0202eb88(s32);
extern void func_021FC63C(s32, s32);
extern O0205B53C *sub_02082320(char *, s32);
extern s32 sub_020824b8(O0205B53C *);
extern s32 sub_020c6d68(s32, u32, s32);
extern void sub_020807b4(void);
extern s32 sub_0202a5f4(void);
extern u32 sub_020807f4(void);
extern void sub_0201A154(u8 *, s32, s32);
extern void sub_0205cbc0(void);
extern void sub_0205cec0(void *);
extern void sub_0204e82c(s32, s32);
extern void sub_0204e848(s32, s32);
extern void sub_0205d268(void);
extern void sub_02067828(void);
extern void sub_020686c8(s32, s32);
extern void sub_0206871c(s32, s32);
extern u8 sub_020687d0(s32, s32, s32, s32);
extern u16 sub_0207aaa8(u16, s16, s16, u16, u16);
extern u16 sub_0207a944(u16, s16, s32, u16, u16);
extern void sub_0207c034(s32, s16, s32);
extern s16 sub_0204b90c(u8, s32);
extern s16 sub_0204b8e4(u8, s32);
extern s32 sub_02069dc0(s32);

void func_arm9_0205B53C(s32 p)
{
    O0205B53C *o;
    s32 r;
    u32 u;
    s32 t;

    sub_0202eb88(9);
    func_021FC63C(-1, 0x100);
    o = sub_02082320(g_arm9_0205B9E0, 0x11d);
    g_arm9_02170ED8[0] = sub_020824b8(o);
    g_arm9_02170ED8[1] = (s32)o;
    o->w10 = (s32)sub_0205b96c;
    r = sub_020c6d68(g_arm9_0218EA0C[0], 0x50, 4);
    if (r != 0) {
        sub_020807b4();
    }
    if (sub_0202a5f4() != 0) {
        u = sub_020807f4();
        if (u <= g_arm9_0218EA10[0]) {
            u = g_arm9_0218EA10[0];
        }
        g_arm9_0218EA10[0] = u;
    }
    o->w58 = r;
    sub_0201A154((u8 *)r, 0, 0x50);
    o->h1c = 0;
    o->w54 = 0;
    o->w34 = p;
    o->b38 = 0xff;
    o->b3a = 0xff;
    o->b39 = 0xff;
    o->b3b = 0xff;
    o->b3d = 0xff;
    o->b3c = 0xff;
    o->b3e = 0xff;
    o->b3f = 0xff;
    o->b40 = 0xff;
    o->b41 = 0xff;
    o->w4c = -1;
    o->h50 = 0;
    sub_0205cbc0();
    sub_0205cec0(o);
    sub_0204e82c(2, 1);
    sub_0204e848(2, 1);
    sub_0205d268();
    sub_02067828();
    sub_020686c8(1, 2);
    sub_0206871c(0, 2);
    o->b38 = sub_020687d0(10, 1, 0, 0);
    o->w24 = sub_0207aaa8(0x1e5, 0, 0, 0xf, 0);
    sub_0207c034(o->w20 = sub_0207a944(0x16d, 0x10, 0xa8, 0xf, 0), 1, -1);
    o->w28 = sub_0207a944(0x181, 0xa4, 0xb0, 0xf, 0);
    o->h5c = sub_0204b90c(2, 0x50);
    o->h5e = sub_0204b8e4(2, 0x30);
    o->h60 = sub_0204b90c(2, sub_02069dc0(0));
    o->h62 = sub_0204b90c(2, sub_02069dc0(0));
    o->h64 = sub_0204b8e4(2, sub_02069dc0(0));
    o->h66 = sub_0204b8e4(2, 0xaf);
    o->h68 = sub_0204b8e4(2, 0x12);
}
