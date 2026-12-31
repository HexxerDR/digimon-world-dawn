#include "types.h"
#include "arm9_cb.h"

void sub_020dd0f8(void *, void *);

s32 func_arm9_020DCA88(u8 *base, s32 idx, void *src)
{
    if (src == 0) {
        return 0;
    }
    if (idx < 0 || idx >= 0x10) {
        return 0;
    }
    sub_020dd0f8(base + 0x100 + idx * 0x10, src);
    return 1;
}
