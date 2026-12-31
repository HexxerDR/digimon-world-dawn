#include "types.h"
#include "arm9_j.h"

void func_arm9_02034314(u16 *dst, u8 *src)
{
    u32 i = 0;
    while (1) {
        dst[i] = src[i];
        if (src[i] == 0xff) {
            dst[i] = 0xffff;
            return;
        }
        i++;
    }
}
