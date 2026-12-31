#include "types.h"
#include "arm9_ca.h"

extern s32 *sub_02032B4C(s32);

s32 func_arm9_02030640(u32 t)
{
    s32 i;
    s32 n;
    if (t == 5) {
        t = 3;
    }
    i = n = 0;
    do {
        s32 *p = sub_02032B4C(i);
        u32 k = *(u8 *)((u8 *)p + 0x1e);
        if (k == 5) {
            k = 3;
        }
        if (*p != 0 && k == t) {
            n++;
        }
        i++;
    } while (i < 0x28);
    return n;
}
