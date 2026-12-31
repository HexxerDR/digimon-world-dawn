#include "types.h"
#include "arm9_cb.h"

extern s16 *sub_0205f498(u16);
extern s16 *sub_0204a05c(u32);
extern void sub_0203d86c(u32, u32, u8 *, s32);

s16 *func_arm9_020734D8(s32 id)
{
    s16 *e = sub_0205f498(id);
    s16 *r;

    if (e == 0) {
        return 0;
    }
    r = sub_0204a05c(8);
    sub_0203d86c(e[3], 2, (u8 *)(r + 1), 0);
    r[0] = 0x37;
    return r;
}
