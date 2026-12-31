#include "types.h"
#include "arm9_j.h"

u32 func_arm9_020778DC(void);

void func_arm9_020778C4(s32 p0, u16 p1)
{
    u32 r = func_arm9_020778DC();
    if (r != 0) {
        *(u16 *)(r + 0x26) = p1;
    }
}
