#include "types.h"

extern u8 *sub_02032c38(s32);

void func_arm9_02054E8C(s32 mode, s32 id, u8 *src, s16 *dst)
{
    s32 i;
    if (mode != 1) {
        i = 0;
        do {
            dst[i] = ((s16 *)(src + 0x22))[i];
            i++;
        } while (i < 4);
        return;
    }
    if (mode == 1) {
        u8 *q = sub_02032c38(id);
        i = 0;
        do {
            dst[i] = ((s16 *)(q + 0x26))[i];
            i++;
        } while (i < 4);
    }
}
