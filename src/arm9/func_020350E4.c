#include "types.h"

extern s32 Rand(s32);
extern u8 *sub_02034760(s16);

s16 func_arm9_020350E4(s16 id)
{
    s32 r;
    s32 res;
    u8 *e;
    s32 i;
    res = -1;
    r = Rand(0x2710) / 100;
    e = sub_02034760(id);
    i = 0;
    do {
        if (r < ((s8 *)(e + i))[0x18]) {
            res = ((s16 *)(e + 0x10))[i];
            break;
        }
        i++;
    } while (i < 4);
    return res;
}
