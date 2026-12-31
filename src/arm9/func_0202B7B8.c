#include "types.h"
#include "arm9_j.h"

u32 func_arm9_02082478(void);

void func_arm9_0202B7B8(void)
{
    u32 r = func_arm9_02082478();
    if (r != 0) {
        *(u16 *)(r + 0x22) = *(u16 *)(r + 0x22) | 0x80;
    }
}
