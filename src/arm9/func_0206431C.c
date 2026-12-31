#include "types.h"
#include "arm9_j.h"

u32 func_arm9_02062370(void);

void func_arm9_0206431C(void)
{
    u32 r = func_arm9_02062370();
    if (r != 0) {
        *(u32 *)(r + 0xec) = 0;
    }
}
