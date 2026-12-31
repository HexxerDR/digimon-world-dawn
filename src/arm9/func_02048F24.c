#include "types.h"

extern s32 sub_020497b0(u8 *, s16);
extern s32 sub_02030b1c(s32);
extern s32 *func_arm9_02032AE4(void);

void func_arm9_02048F24(u8 *p)
{
    s32 i;
    s32 r;
    u16 *q;
    r = sub_020497b0(p, *(s16 *)(*(u8 **)(p + 0x18) + 2));
    i = 0;
    do {
        if (sub_02030b1c(i) != 0) { s32 v = func_arm9_02032AE4()[1]; if (v == r) {
            *(u8 **)(p + 0x18) += 4;
            return;
        } }
        i++;
    } while (i < 10);
    q = *(u16 **)(p + 0x18);
    *(u16 **)(p + 0x18) = q + *q;
}

