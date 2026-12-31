#include "types.h"

typedef struct Blk { u32 w[48]; } Blk;
extern u8 *g_arm9_021FA888;

void func_arm9_020DF638(Blk *a, Blk *b)
{
    *a = *b;
    *(u8 *)((u8 *)a + 0xc0) = 0xf0;
    *(s32 *)(g_arm9_021FA888 + 0x3c0) = 1;
}
