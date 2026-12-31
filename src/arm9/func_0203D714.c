#include "types.h"
#include "arm9_j.h"

u32 func_arm9_0203D714(u32 a, u32 i)
{
    return a + *(u32 *)(a + i * 4);
}
