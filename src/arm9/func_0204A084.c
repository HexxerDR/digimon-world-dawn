#include "types.h"
#include "arm9_aa.h"
#include "nitro_hwreg.h"

typedef struct {
    u16 lo : 7;
    u16 big : 1;
    u16 hi : 8;
} Bg4084;

typedef struct {
    u16 h0;
    u8 pad2[2];
    s32 w4;
    s32 w8;
    u8 padc[8];
    s16 h14;
    u8 pad16[2];
} Blk6;

extern s32 sub_0204b8e4(u8, s32);
extern s32 sub_02002500(void);
extern s32 sub_020024ac(void);
extern s32 sub_02002434(void);
extern s32 sub_0200238c(void);
extern void sub_02049f5c(Blk6 *);

s32 func_arm9_0204A084(u32 type, s32 idx, s32 b, s32 c)
{
    Bg4084 s3, s2, s1, s0;
    Blk6 blk;
    s32 base;
    s32 w;
    s32 h;
    s32 r;

    if (idx != -1) {
        r = (s16)idx;
    } else {
        r = sub_0204b8e4(type, b);
    }
    switch (type) {
    case 0:
        base = sub_02002500();
        s3 = *(Bg4084 *)REG_BG0CNT_ADDR;
        if (s3.big) {
            w = 0x40;
        } else {
            w = 0x20;
        }
        h = w;
        break;
    case 1:
        base = sub_020024ac();
        s1 = *(Bg4084 *)REG_BG1CNT_ADDR;
        if (s1.big) {
            w = 0x40;
        } else {
            w = 0x20;
        }
        h = w;
        break;
    case 2:
        base = sub_02002434();
        s2 = *(Bg4084 *)REG_BG2CNT_ADDR;
        if (s2.big) {
            w = 0x40;
        } else {
            w = 0x20;
        }
        h = w;
        break;
    case 3:
        base = sub_0200238c();
        s0 = *(Bg4084 *)REG_BG3CNT_ADDR;
        if (s0.big) {
            w = 0x40;
        } else {
            w = 0x20;
        }
        h = w;
        break;
    case 4:
        base = 0x6400000;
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
