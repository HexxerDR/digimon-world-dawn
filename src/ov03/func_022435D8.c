#include "types.h"
#include "ov03_hb.h"

extern void sub_022434f8(s32, void *);
extern s32 sub_0224be64(void *);

s32 func_ov03_022435D8(void)
{
    u8 buf[12];
    s32 i;
    for (i = 2; i <= 3; i++) {
        sub_022434f8(i, buf);
        if (sub_0224be64(buf) != 0) return i;
    }
    return 0;
}
