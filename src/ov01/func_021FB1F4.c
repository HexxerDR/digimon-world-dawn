#include "types.h"
#include "ov01_w.h"

extern u32 DAT_022081E4[];
extern u8 DAT_02207A58[];
extern u8 DAT_022000C8[];
extern u8 DAT_02201B50[];

void sub_0207df58(void *dst, void *src, u32 n);
void sub_0207dd30(void *dst, void *src);

void func_ov01_021FB1F4(s32 param_1)
{
    u8 buf[0x40];

    if (DAT_022081E4[param_1] == 0 && *(s16 *)(DAT_02207A58 + param_1 * 2) == 0) {
        sub_0207df58(buf, DAT_02201B50, *(u32 *)(DAT_022000C8 + param_1 * 0x10));
        sub_0207dd30(&DAT_022081E4[param_1], buf);
    }
    *(s16 *)(DAT_02207A58 + param_1 * 2) = *(s16 *)(DAT_02207A58 + param_1 * 2) + 1;
}
