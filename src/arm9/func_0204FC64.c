#include "types.h"
#include "arm9_j.h"

u16 *sub_0204FBDC(u8 a);

s32 func_arm9_0204FC64(u8 a) {
    u16 *p = sub_0204FBDC(a);
    if (p == 0 || (*p & 0x200) == 0) return 0;
    return 1;
}
