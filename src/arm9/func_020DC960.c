#include "types.h"
#include "arm9_cb.h"

extern s32 sub_02096e44(void);
extern s32 sub_020dc860(u8 *);
extern void sub_020dc86c(u8 *, s32);

s32 func_arm9_020DC960(u8 *p)
{
    s32 r = sub_02096e44();
    if (r == 0) {
        if (sub_020dc860(p) == 0) {
            sub_020dc86c(p, 0);
        }
    }
    if (r == 1) {
        return 1;
    }
    return p[0x200] != 0;
}
