#include "types.h"

extern u8 g_arm9_02134A58[];
extern u8 *func_arm9_02082478(s32);

s32 func_arm9_0202BBEC(s32 idx, s32 id)
{
    u8 *o = func_arm9_02082478(id);
    s32 i;

    if (o == 0) {
        return 0;
    }
    if (idx == -1) {
        for (i = 0; i < 0x20; i++) {
            u8 t = o[i + 0x2c];

            if (t == 0xff) {
                continue;
            }
            *(u16 *)(g_arm9_02134A58 + t * 12) = 0;
            o[i + 0x2c] = 0xff;
            *(s16 *)(o + 0x24) -= 1;
        }
    } else {
        u8 t = (o + 0x2c)[idx];

        if (t != 0xff) {
            *(u16 *)(g_arm9_02134A58 + t * 12) = 0;
            (o + 0x2c)[idx] = 0xff;
            *(s16 *)(o + 0x24) -= 1;
        }
    }
    return *(s16 *)(o + 0x24);
}
