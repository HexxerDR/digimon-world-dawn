#include "types.h"
#include "arm9_d.h"
#include "nitro_hwreg.h"

typedef struct {
    u16 f0; u16 pad2; s32 f4; s32 f8; s8 fc; u8 padd[3];
    s32 f10; s32 f14; s32 f18; s32 f1c;
    u16 f20; u16 f22; u16 f24; u16 f26; u16 f28; u16 pad2a; s32 f2c;
} Cfg02050D10;

typedef struct {
    u8 pad0[0x1c];
    s32 w1c;
    u8 pad20[4];
    s8 b24;
    u8 b25;
    u16 h26;
    u8 pad28[6];
    u16 h2e;
    u16 h30;
    u16 h32;
    u16 h34;
    u8 pad36[2];
    s32 w38;
} Obj02050D10;

extern u16 g_arm9_0214B004;
extern s32 g_arm9_021699E8[];
extern Obj02050D10 *sub_0208245c(void);
extern void sub_02049d94(s32, s32, s32, s32);
extern s8 sub_0204e8d4(s32, s32, u8);
extern void sub_0204edbc(s32, s32, s8);
extern void sub_0205093c(s16 *, u16, u16);
extern s32 sub_0204f510(Cfg02050D10 *);
extern void sub_0207ac54(s32);
extern void sub_0203d174(s32);
extern void sub_0204f99c(s32);
extern void sub_0204f384(s32);
extern void sub_0204f208(s32);
extern void func_arm9_020823D8(u8 *);

void func_arm9_02050D10(void)
{
    Obj02050D10 *o;
    Cfg02050D10 c;
    s16 pt[4];
    s32 s;

    o = sub_0208245c();
    s = o->w1c;
    switch (s) {
    case 0:
        sub_02049d94(1, 0, 3, 2);
        reg_G2_BLDCNT = 0;
        o->b24 = sub_0204e8d4(0xab, -1, 0xe);
        sub_0204edbc(1, -1, 0xf);
        sub_0204edbc(2, -1, 0xf);
        o->w1c = o->w1c + 1;
        return;
    case 1:
        sub_0205093c(pt, o->h2e, o->h26);
        c.f0 = 2;
        c.f4 = pt[0];
        c.f8 = pt[1];
        c.fc = o->b24;
        c.f10 = 0;
        c.f14 = 0;
        c.f18 = 0x17;
        c.f1c = 8;
        c.f20 = 0;
        c.f22 = 0;
        c.f24 = 0xffff;
        c.f26 = 0xffff;
        c.f28 = 0xffff;
        c.f2c = 0;
        o->b25 = sub_0204f510(&c);
        o->h30 = 0xffff;
        o->h32 = 0xffff;
        o->h34 = 0xffff;
        o->w38 = 0;
        g_arm9_0214B004 = g_arm9_0214B004 & ~4;
        o->w1c = 300;
        return;
    case 300:
        return;
    case 10000:
        if (o->h34 != 0xffff) {
            sub_0207ac54(o->h34);
        }
        if (o->h32 != 0xffff) {
            sub_0207ac54(o->h32);
        }
        if (o->h30 != 0xffff) {
            sub_0207ac54(o->h30);
        }
        if (o->w38 != 0) {
            sub_0203d174(o->w38);
        }
        sub_0204f99c(o->b25);
        sub_0204f384(o->b24);
        sub_0204f208(1);
        sub_0204f208(2);
        sub_02049d94(0, 1, 3, 2);
        func_arm9_020823D8((u8 *)o);
        g_arm9_0214B004 = g_arm9_0214B004 & ~5;
        g_arm9_021699E8[2] = 0;
        break;
    }
}
