#include "types.h"
#include "arm9_cb.h"

extern s32 sub_02096e44(void);
extern s32 sub_020dc860(u8 *);
extern void sub_020dc86c(u8 *, s32);
extern void sub_02096c84(u8 *, u8 *);
extern s32 sub_02096f9c(u8 *);

s32 func_arm9_020DCA24(u8 *a, u8 *b)
{
    if (sub_02096e44() == 0) {
        if (sub_020dc860(a) == 0) {
            sub_020dc86c(a, 0);
        }
    }
    sub_02096c84(a, b);
    sub_02096f9c(b);
    return 1;
}
