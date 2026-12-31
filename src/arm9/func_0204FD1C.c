#include "types.h"
#include "arm9_ca.h"

extern u8 *sub_0204fbdc(u8);

void func_arm9_0204FD1C(u8 id, s32 x, s32 y, s32 w, s32 h, u16 *src)
{
    u8 *o;
    s32 j;
    s32 i;

    o = sub_0204fbdc(id);
    if (*(s32 *)(o + 0x24) == 0) {
        return;
    }
    for (j = 0; j < h; j++) {
        for (i = 0; i < w; i++) {
            ((u16 *)*(s32 *)(o + 0x24))[x + (y + j) * *(s16 *)(o + 0x12) + i] = src[j * w + i];
        }
    }
}
