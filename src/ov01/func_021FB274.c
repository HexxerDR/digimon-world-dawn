#include "types.h"
#include "ov01_w.h"

extern u32 DAT_02207CDC[];
extern s16 DAT_02207550[];
extern u8 DAT_022000C4[];
extern u8 DAT_02201B5C[];
extern u32 DAT_02207F60[];
extern u16 DAT_02207916[];

void sub_0207df58(void *dst, void *src, u32 n);
void sub_0207dd30(void *dst, void *src);
void sub_020c7ad0(u32, void *);
void sub_0204cba0(u32 a, u32 b, u32 c);

void func_ov01_021FB274(s32 param_1, s32 param_2, u32 param_3, u32 param_4)
{
    u8 auStack_50[0x40];

    if (DAT_02207CDC[param_1] == 0 && DAT_02207550[param_1] == 0) {
        sub_0207df58(auStack_50, DAT_02201B5C, *(u32 *)(DAT_022000C4 + param_1 * 16));
        sub_0207dd30(&DAT_02207F60[param_1], auStack_50);
        sub_020c7ad0(DAT_02207F60[param_1], &DAT_02207CDC[param_1]);
    }
    if (DAT_02207916[param_1] == 0xffff) {
        DAT_02207916[param_1] = (s16)param_2;
        sub_0204cba0(param_2 << 4, 0x10, *(u32 *)(DAT_02207CDC[param_1] + 0xc));
    }
    *(s16 *)((u8 *)DAT_02207550 + param_1 * 2) = *(s16 *)((u8 *)DAT_02207550 + param_1 * 2) + 1;
}
