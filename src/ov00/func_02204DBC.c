#include "types.h"
#include "ov00_t.h"

extern s32 D_02217624[];
extern s32 sub_02204e58(s32, s32, u8 *, s32, s32, s32);

void func_ov00_02204DBC(s32 a, s32 b, u8 *o)
{
    s32 k;
    s32 i;
    if (D_02217624[o[0x29]] == 0) return;
    if (*(s32 *)(o + 0x14) != 0) {
        k = 0;
        if (*(s32 *)(o + 0x10) != 0) k = 8;
    } else {
        if (*(s32 *)(o + 0x10) != 0) k = 1;
    }
    i = 0;
    do {
        if (sub_02204e58(a, b, o, k, 1, i) == 0) return;
        i++;
        k++;
    } while (i < 8);
}
