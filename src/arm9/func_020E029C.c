#include "types.h"
#include "arm9_d.h"
#include "nitro_hwreg.h"

typedef struct {
    u16 f0; u16 pad2; s32 f4; s32 f8; s8 fc; u8 padd[3];
    s32 f10; s32 f14; s32 f18; s32 f1c;
    u16 f20; u16 f22; u16 f24; u16 f26; u16 f28; u16 pad2a; s32 f2c;
} Cfg020E029C;

typedef struct {
    u8 pad0[0x1c];
    s32 state;
    u16 h20;
    u8 pad22[2];
    s16 h24;
    u8 b26;
    u8 pad27;
    s16 h28;
    s16 h2a;
    s16 h2c;
    s16 h2e;
} Obj020E029C;

extern Obj020E029C *sub_0208245c(void);
extern u32 sub_02080aac(void);
extern void sub_0204a984(s32, s32, s32, s32, s32, s32);
extern void sub_0204e848(s32, s32);
extern s32 sub_0204ef08(s32, s32, s32);
extern s32 sub_0204f510(Cfg020E029C *);
extern u8 *sub_0203441c(s32);
extern void sub_02051724(u8, s32, s16, s8, s32, void *, s32, u16, u16);
extern void sub_0204b694(s32, s16 *, s16 *);
extern void sub_0204f99c(u8);
extern void sub_020823d8(void *);
extern Cfg020E029C g_arm9_0212F954;

void func_arm9_020E029C(void)
{
    Obj020E029C *o;
    u32 k;

    o = sub_0208245c();
    k = sub_02080aac();
    if (o->h20 != 0) {
        o->h20--;
        return;
    }
    switch (o->state) {
    case 0:
        sub_0204a984(0, 0, 0, 0x40, 0x40, 0);
        sub_0204e848(0, 1);
        sub_0204ef08(7, -1, 0xf);
        o->state = o->state + 1;
        break;
    case 1: {
        Cfg020E029C c;
        c = g_arm9_0212F954;
        o->b26 = sub_0204f510(&c);
        sub_02051724(o->b26, 0, 0, 0x1e, 2, sub_0203441c(o->h24), 0, 7, 8);
        sub_0204b694(0, &o->h2c, &o->h2e);
        reg_G2S_DB_BG0CNT |= 0x40;
        o->h28 = 0x64;
        o->state = o->state + 1;
    }
    case 2:
        if (o->h28 < 1) {
            reg_G2S_DB_BG0CNT &= ~0x40;
            o->state = 300;
            o->h20 = 10;
            o->h2a = 90;
        } else {
            s32 v = (o->h28 * 15) / 100;
            *(volatile u8 *)REG_DB_MOSAIC_ADDR = v | (v << 4);
            o->h28 -= 20;
        }
        break;
    case 300:
        o->h2a--;
        if (o->h2a >= 1) {
            if ((k & 0x4f0) == 0) return;
        }
        o->h28 = 0;
        reg_G2S_DB_BG0CNT |= 0x40;
        o->state = o->state + 1;
        break;
    case 301:
        if (o->h28 > 0x64) {
            sub_0204f99c(o->b26);
            o->state = 10000;
        } else {
            s32 v = (o->h28 * 15) / 100;
            *(volatile u8 *)REG_DB_MOSAIC_ADDR = v | (v << 4);
            o->h28 += 20;
        }
        break;
    case 10000:
        sub_020823d8(o);
        break;
    }
}
