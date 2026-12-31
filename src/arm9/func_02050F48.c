#include "types.h"
#include "arm9_d.h"
#include "nitro_hwreg.h"

typedef struct {
    u16 f0; u16 pad2; s32 f4; s32 f8; s8 fc; u8 padd[3];
    s32 f10; s32 f14; s32 f18; s32 f1c;
    u16 f20; u16 f22; u16 f24; u16 f26; u16 f28; u16 pad2a; s32 f2c;
} Cfg02050F48;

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
    s32 w3c;
    s32 w40;
} Obj02050F48;

extern u16 g_arm9_0214B004;
extern s32 g_arm9_021699E8[];
extern Obj02050F48 *sub_0208245c(void);
extern void sub_0204e848(s32, s32);
extern s32 sub_0204e95c(s32, s32, s32);
extern s32 sub_0204ef08(s32, s32, s32);
extern void sub_02050a04(s16 *, u16, u16);
extern s32 sub_0204f510(Cfg02050F48 *);
extern void sub_0204bfa4(s32);
extern void sub_0207ad14(s32);
extern void sub_0203d1c0(s32);
extern void sub_0204f99c(s32);
extern void sub_0204f384(s32);
extern void sub_0204f25c(s32);
extern void func_arm9_020823D8(u8 *);

void func_arm9_02050F48(void)
{
    Obj02050F48 *o;
    Cfg02050F48 c;
    s16 pt[4];
    s32 s;

    o = sub_0208245c();
    s = o->w1c;
    switch (s) {
    case 0:
        sub_0204e848(1, 0);
        o->b24 = sub_0204e95c(0xab, -1, 0xe);
        sub_0204ef08(1, -1, 0xf);
        sub_0204ef08(2, -1, 0xf);
        o->w1c = o->w1c + 1;
        return;
    case 1:
        sub_02050a04(pt, o->h2e, o->h26);
        c.f0 = 3;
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
        sub_0204bfa4(5);
        o->w3c = 10;
        o->w40 = 10;
        reg_G2S_DB_BG0CNT = reg_G2S_DB_BG0CNT | 0x40;
        o->w1c = o->w1c + 1;
    case 2:
        *(volatile u8 *)REG_DB_MOSAIC_ADDR = o->w3c | (o->w40 << 4);
        o->w3c = o->w3c - 2;
        o->w40 = o->w40 - 2;
        if (o->w40 >= 0) {
            return;
        }
        reg_G2S_DB_BG0CNT = reg_G2S_DB_BG0CNT & ~0x40;
        g_arm9_0214B004 = g_arm9_0214B004 & ~8;
        o->w1c = 300;
        return;
    case 300:
        return;
    case 10000:
        if (o->h34 != 0xffff) {
            sub_0207ad14(o->h34);
        }
        if (o->h32 != 0xffff) {
            sub_0207ad14(o->h32);
        }
        if (o->h30 != 0xffff) {
            sub_0207ad14(o->h30);
        }
        if (o->w38 != 0) {
            sub_0203d1c0(o->w38);
        }
        o->h34 = 0xffff;
        o->h32 = 0xffff;
        o->h30 = 0xffff;
        o->w38 = 0;
        o->w3c = 0;
        o->w40 = 0;
        reg_G2S_DB_BG0CNT = reg_G2S_DB_BG0CNT | 0x40;
        o->w1c = o->w1c + 1;
    case 10001:
        *(volatile u8 *)REG_DB_MOSAIC_ADDR = o->w3c | (o->w40 << 4);
        o->w3c = o->w3c + 2;
        o->w40 = o->w40 + 1;
        if (o->w3c < 10) {
            return;
        }
        reg_G2S_DB_BG0CNT = reg_G2S_DB_BG0CNT & ~0x40;
        sub_0204f99c(o->b25);
        sub_0204f384(o->b24);
        sub_0204f25c(1);
        sub_0204f25c(2);
        func_arm9_020823D8((u8 *)o);
        g_arm9_0214B004 = g_arm9_0214B004 & ~0xa;
        g_arm9_021699E8[5] = 0;
        return;
    }
}
