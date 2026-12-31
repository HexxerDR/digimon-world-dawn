#include "types.h"

extern s32 sub_020497b0(u8 *, s16);
extern s32 sub_0208118c(void);
extern s32 sub_0208119c(void);
extern s32 sub_0208117c(void);

void func_arm9_02048F90(u8 *p)
{
    s32 a = sub_020497b0(p, (*(s16 **)(p + 0x18))[1]);
    s32 b = sub_020497b0(p, (*(s16 **)(p + 0x18))[2]);
    s32 c = sub_020497b0(p, (*(s16 **)(p + 0x18))[3]);
    s32 d = sub_020497b0(p, (*(s16 **)(p + 0x18))[4]);
    s16 x = sub_0208118c();
    s16 y = sub_0208119c();

    if (sub_0208117c() == 1 && x >= a && x < a + c && y >= b && y < b + d) {
        *(u8 **)(p + 0x18) += 10;
    } else {
        u16 *q = *(u16 **)(p + 0x18);

        *(u16 **)(p + 0x18) = q + q[0];
    }
}
