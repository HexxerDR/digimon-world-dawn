#include "types.h"
#include "ov03_hb.h"

extern void sub_022434f8(s32, void *);
extern s32 sub_0224bd8c(void *);
extern s32 sub_0224bdf8(void *);

s32 func_ov03_02243624(void)
{
    s32 buf[3];
    s32 i;
    sub_022434f8(1, buf);
    if (sub_0224bd8c(buf) != 0) {
        return 1;
    }
    for (i = 2; i <= 3; i++) {
        sub_022434f8(i, buf);
        if (sub_0224bd8c(buf) != 0) {
            return i;
        }
    }
    sub_022434f8(4, buf);
    return sub_0224bdf8(buf) != 0 ? 4 : 0;
}
