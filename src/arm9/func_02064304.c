#include "types.h"
#include "arm9_j.h"

u32 func_arm9_02062338(void);

void func_arm9_02064304(void)
{
    u32 r = func_arm9_02062338();
    if (r != 0) {
        *(u32 *)(r + 0xec) = 0;
    }
}
