#include "types.h"
#include "arm9_cb.h"

u32 func_arm9_020DE5B8(void)
{
    u16 m;
    s32 i;
    m = sub_020db448() & 0xfffe;
    i = 0;
    if (sub_0201926C(m) != 1) {
        return 0xff;
    }
    do {
        if ((m & (1 << i)) != 0) {
            return (u8)i;
        }
        i++;
    } while (i < 0x10);
    return 0;
}
