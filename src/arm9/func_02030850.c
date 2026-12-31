#include "types.h"
#include "arm9_j.h"
u8 *sub_02032BA4(s32 a);
u32 func_arm9_02030850(s32 idx) {
    if (idx < 0 || idx >= 0x309) return 0xffffffff;
    return sub_02032BA4(idx)[3];
}
