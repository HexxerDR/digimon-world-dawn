#include "types.h"

/* no template: search a u8-indexed s32 table for id, then chain three calls on the byte at the found index */
extern u8 *g_arm9_021F50D8;

s32 func_0209CEB4(u8 v);
s32 func_0209CE84(s32 v);
s32 func_0209CE10(s32 v);

s32 func_arm9_0209CD9C(s32 id, s32 n)
{
    s32 pad;
    u8 i;

    i = 0;
    if (n > 0) {
        do {
            if (*(s32 *)(g_arm9_021F50D8 + (i << 2) + 0x448) == id) {
                break;
            }
            i = i + 1;
        } while (i < n);
    }
    if (i >= n) {
        return 0;
    }
    return func_0209CE10(func_0209CE84(func_0209CEB4(*(u8 *)(g_arm9_021F50D8 + i + 0x624))));
}
