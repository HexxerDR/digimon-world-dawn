#include "types.h"

typedef struct {
    u16 h0;
    u8 pad2[2];
    s32 w4;
    s32 w8;
    u8 padc[8];
    u16 h14;
    u8 pad16[2];
} Blk6;

extern s32 sub_0204b078(s16, s16, s16);
extern void sub_02049f5c(Blk6 *);
extern void sub_02005ce4(u16 *, u32);

void func_arm9_0204ABB4(s16 x, s16 y, s16 w, s16 rows, u16 *dst, s32 off, s16 key)
{
    Blk6 blk;
    s16 first;
    s16 rest;
    s32 i;

    if (x < 0x20 && x + w > 0x20) {
        first = 0x20 - x;
        rest = w - first;
    } else {
        first = w;
        rest = 0;
    }
    for (i = 0; i < rows; i++) {
        blk.h0 = 2;
        blk.w4 = (s32)(dst + i * w);
        blk.w8 = off + sub_0204b078(key, x, y + i);
        blk.h14 = first * 2;
        sub_02049f5c(&blk);
        if (rest != 0) {
            blk.h0 = 2;
            blk.w4 = (s32)(dst + i * w + first);
            blk.w8 = off + sub_0204b078(key, x + first, y + i);
            blk.h14 = rest * 2;
            sub_02049f5c(&blk);
        }
    }
    sub_02005ce4(dst, w * rows);
}
