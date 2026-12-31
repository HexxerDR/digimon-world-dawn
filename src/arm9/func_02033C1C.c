#include "types.h"
#include "arm9_j.h"

u32 *sub_02033c34(void);

u32 func_arm9_02033C1C(void) {
    u32 *p = sub_02033c34();
    return (*p << 2) >> 22;
}
