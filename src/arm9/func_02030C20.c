#include "types.h"
#include "arm9_j.h"

u16 func_arm9_02030C20(u8 *p)
{
    if (p != NULL) {
        return *(u16 *)(p + 0x120);
    }
    return 0;
}
