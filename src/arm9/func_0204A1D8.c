#include "types.h"
#include "arm9_aa.h"
#include "nitro_hwreg.h"

typedef struct {
    u16 lo : 7;
    u16 big : 1;
    u16 hi : 8;
} Bg41D8;

typedef struct {
    u16 h0;
    u8 pad2[2];
    s32 w4;
    s32 w8;
    u8 padc[8];
    s16 h14;
    u8 pad16[2];
} Blk6;

extern s32 sub_0204b90c(u8, s32);
extern s32 sub_020024e0(void);
extern s32 sub_0200248c(void);
extern s32 sub_020023ec(void);
extern s32 sub_0200233c(void);
extern void sub_02049f5c(Blk6 *);

s32 func_arm9_0204A1D8(u32 type, s32 idx, s32 b, s32 c)
{
    Bg41D8 s3, s2, s1, s0;
    Blk6 blk;
    s32 base;
    s32 w;
    s32 h;
    s32 r;

    if (idx != -1) {
        r = (s16)idx;
    } else {
        r = sub_0204b90c(type, b);
    }
    switch (type) {
    case 0:
        base = sub_020024e0();
        s3 = *(Bg41D8 *)REG_DB_BG0CNT_ADDR;
        if (s3.big) {
            w = 0x40;
        } else {
            w = 0x20;
        }
        h = w;
        break;
    case 1:
        base = sub_0200248c();
        s1 = *(Bg41D8 *)REG_DB_BG1CNT_ADDR;
        if (s1.big) {
            w = 0x40;
        } else {
            w = 0x20;
        }
        h = w;
        break;
    case 2:
        base = sub_020023ec();
        s2 = *(Bg41D8 *)REG_DB_BG2CNT_ADDR;
        if (s2.big) {
            w = 0x40;
        } else {
            w = 0x20;
        }
        h = w;
        break;
    case 3:
        base = sub_0200233c();
        s0 = *(Bg41D8 *)REG_DB_BG3CNT_ADDR;
        if (s0.big) {
            w = 0x40;
        } else {
            w = 0x20;
        }
        h = w;
        break;
    case 4:
        base = 0x6600000;
        w = 0x20;
        h = 0x80;
        break;
    }
    blk.h0 = 0;
    blk.w4 = c;
    blk.w8 = r * h + base;
    blk.h14 = b * w;
    sub_02049f5c(&blk);
    return r;
}
