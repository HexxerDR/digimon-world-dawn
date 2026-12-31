#include "types.h"
#include "arm9_cb.h"

typedef struct {
    u16 h0;
    u8 pad2[2];
    s32 w4;
    s32 w8;
    u8 padc[8];
    s16 h14;
    u8 pad16[2];
} Blk0207D958;

typedef struct {
    u8 pad0[0x14];
    s32 w14;
} Src0207D958;

extern s32 (*g_arm9_0211BA08[])(void);
extern void sub_02049f5c(Blk0207D958 *);

void func_arm9_0207D958(s32 idx, Src0207D958 *src, s32 off, u16 h)
{
    Blk0207D958 blk = {0};
    blk.w4 = src->w14;
    blk.w8 = g_arm9_0211BA08[idx]();
    blk.w8 = blk.w8 + off;
    blk.h14 = h;
    sub_02049f5c(&blk);
}
