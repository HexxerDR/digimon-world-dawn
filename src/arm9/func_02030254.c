#include "types.h"
#include "arm9_j.h"
#include "nitro_hwreg.h"

void func_arm9_02030254(u32 a) {
    volatile u32 *r = (volatile u32 *)REG_DB_DISPCNT_ADDR;
    *r = (*r & 0xFFCFFFEF) | a;
}
