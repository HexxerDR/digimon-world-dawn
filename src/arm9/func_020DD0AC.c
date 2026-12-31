#include "types.h"
#include "arm9_cb.h"

void func_arm9_020DD0AC(u8 *dst, u8 *src, u32 n, u8 id)
{
    sub_02007528(dst, 0, 0x10);
    if (n > 7) {
        n = 7;
    }
    dst[0] = id;
    dst[1] = n;
    if ((n & 0xff) == 0) {
        return;
    }
    sub_020075bc(src, dst + 2, (n & 0xff) << 1);
}
