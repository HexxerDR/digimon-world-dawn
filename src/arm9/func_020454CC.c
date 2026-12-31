#include "types.h"
#include "arm9_j.h"

extern u8 data_02045310[];
u8 *sub_02082320(void *p, s32 n);

void func_arm9_020454CC(void) {
    u32 *p = (u32 *)sub_02082320(data_02045310, 0x103);
    p[7] = 0;
    p[8] = 0;
}
